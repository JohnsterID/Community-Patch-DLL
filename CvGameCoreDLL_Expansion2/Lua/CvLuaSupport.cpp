/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//!	 \file		CvLuaSupport.cpp
//!  \brief     Private implementation of the Gamecore Lua framework.
//!
//!		This file includes methods for registering game data w/ Lua.
//!
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#include "CvGameCoreDLLPCH.h"
#include "../CvGameCoreDLLPCH.h"
#include "../CustomMods.h"
#include "ICvDLLScriptSystem.h"
#include "CvLuaSupport.h"
#include "CvLuaHost.h"
#include "!CvScriptingUID.h"
#include "!VpScriptingSupport.h"
#include "VpGamecore.h"

#pragma warning(disable:4800 ) //forcing value to bool 'true' or 'false'

using namespace LuaSupport::LuaVp;

// A few small helpers
static inline void luaEx_quickset(lua_State* L,int table,const char* key,int v) { lua_pushvalue(L,table); lua_pushinteger(L,v); lua_setfield(L,-2,key); lua_pop(L,1); }
static inline void luaEx_quickset(lua_State* L,int table,const char* key,bool v) { lua_pushvalue(L,table); lua_pushboolean(L,v); lua_setfield(L,-2,key); lua_pop(L,1); }
static inline void luaEx_quickset(lua_State* L,int table,const char* key,const char* v) { lua_pushvalue(L,table); lua_pushstring(L,v); lua_setfield(L,-2,key); lua_pop(L,1); }
static inline void luaEx_pushtag(lua_State* L,uid_ttag_t tag) { lua_pushlightuserdata(L,(void*)(size_t)tag); }


namespace UIDSystem {

	namespace {
		static const size_t PAGE_BITS = 16;
		static const size_t PAGE_NUM_RECORDS = 1 << PAGE_BITS;
		static const size_t INDEX_IN_PAGE_BITMASK = PAGE_NUM_RECORDS-1;
		static const size_t MAX_PAGES = 1 << (INDEX_BITS - PAGE_BITS);
		static const index_t MAX_INDEX = (index_t)INDEX_BITMASK;
		
		struct RecordPage { UID_RECORD data[PAGE_NUM_RECORDS]; };
		
		// Pages are allocated once and never move, so reading a record needs no lock:
		// a page pointer is always written before high_index is raised past it.
		// No constructor on purpose: the members are zero-initialized before any dynamic
		// initialization, so objects with static storage in other TUs can acquire UIDs safely.
		static struct PageTable {
			RecordPage* pages[MAX_PAGES];
			volatile index_t high_index;
			bool deleted;
			~PageTable() {
				deleted = true;
				for (size_t i = 0; i < MAX_PAGES; ++i) { delete pages[i]; pages[i] = NULL; }
			}
		} page_table;
		
		static serial_t serial_number = 0;
		static index_t unused_chain_start_index = 0;
		
		static ttag_t tag_counter = 0;
		
		UID_RECORD& idxToRecUnsafe(index_t index) { --index; return page_table.pages[index>>PAGE_BITS]->data[index&INDEX_IN_PAGE_BITMASK]; }
	}

	bool isShutdown() { return page_table.deleted; }
	
	const UID_RECORD* getRecordFromIndex(index_t index) {
		return (index && index <= page_table.high_index && !page_table.deleted) ? &idxToRecUnsafe(index) : NULL;
	}
	
	void* validObject(uid_t uid) {
		const UID_RECORD* rec = getRecordFromIndex((index_t)(uid&INDEX_BITMASK));
		return (rec && (*rec)==uid) ? rec->obj : NULL ;
	}
	
	void UIDObjectBase::syncRegisterType(ttag_t* tag, const char* name)
	{
		DLLLOCK_BEGIN();
		if(tag && !(*tag))
		{
			ASSERT(tag_counter != (ttag_t)-1, "UIDSystem: out of type tags");
			*tag = ++tag_counter;
		}
		DLLLOCK_END();
	}

	void UIDObjectBase::syncAcquireUID(UID_RECORD** rec, void* obj, ttag_t type_tag)
	{
		if (page_table.deleted) {*rec = NULL; return;}
		
		DLLLOCK_BEGIN();
		
		index_t index = 0;
		if (unused_chain_start_index)
		{
			index = unused_chain_start_index;
			*rec = &idxToRecUnsafe(index);
			unused_chain_start_index = (**rec).index();
		}
		else
		{
			index = page_table.high_index + 1;
			if (index > MAX_INDEX)
			{
				ASSERT(false, "UIDSystem: out of UID records");
				*rec = NULL;
				return;
			}
			RecordPage*& page = page_table.pages[(index-1) >> PAGE_BITS];
			if (!page) { page = new RecordPage; }
			*rec = &idxToRecUnsafe(index);
			// Make sure the page pointer is visible before readers can see the new high_index.
			MemoryBarrier();
			page_table.high_index = index;
		}
		UID_RECORD& record = **rec;
		record.obj = obj;
		record.setIndex(index);
		record.setTypeTag(type_tag);
		record.setSerial(++serial_number);
		
		DLLLOCK_END();
	}

	void UIDObjectBase::syncReleaseUID(UID_RECORD** rec)
	{
		if (!rec || !(*rec)) return;
		if (page_table.deleted) {*rec = NULL; return;}
		
		DLLLOCK_BEGIN();
		
		UID_RECORD& record = **rec;
		*rec = NULL;
		index_t index = unused_chain_start_index;
		unused_chain_start_index = record.index();
		record.invalidate(index);
		
		DLLLOCK_END();
		
		// Static objects are destroyed after DllMain has cleared gDLL (the support positions of the tactical AI hold plots).
		if (!gDLL) return;
		
		ICvEngineScriptSystem1* pkScriptSystem = gDLL->GetScriptSystem();
		if(pkScriptSystem)
		{
			CvLuaArgsHandle args;
			bool bResult = false;
			LuaSupport::CallHook(pkScriptSystem, "INVALIDATE_OBJECT_SYNC", args.get(), bResult);
		}
		
	}
}

//---------------------------//
// Implement luaVp functions //
//---------------------------//

namespace LuaSupport { namespace LuaVp {

	namespace {
		
		void pushInternalsTable(lua_State* L) { 
			lua_pushvalue(L, LUA_REGISTRYINDEX);
			lua_getfield(L,-1,"vpdllinternals");
			if( !lua_istable(L,-1) ) {
				lua_pop(L,1);
				lua_createtable(L,0,0);
				lua_pushvalue(L,-1);
				lua_setfield(L,-3,"vpdllinternals");
				lua_createtable(L,1000,0); // uidtable = newtable(1000,0)
				lua_rawseti(L,-2,1); // vpdllinternals[1] = uidtable
			}
			lua_replace(L,-2);
			return;
		}
		
		void pushCreateInternalTypeTable(lua_State* L,uid_ttag_t typeTag,const char* hint) {
			pushInternalsTable(L);
			lua_newtable(L);
			luaEx_pushtag(L,typeTag);
			lua_pushvalue(L,-2);
			lua_settable(L,-4);
			lua_replace(L,-2);
			if(hint) { luaEx_quickset(L,-1,"__hint",hint); }
		}
		
		void pushInternalTypeTable(lua_State* L,uid_ttag_t typeTag) {
			pushInternalsTable(L);
			luaEx_pushtag(L,typeTag);
			lua_rawget(L,-2);
			lua_replace(L,-2);
		}
		
		void pushUIDTable(lua_State* L) {
			pushInternalsTable(L);
			lua_rawgeti(L,-1,1);
			lua_replace(L,-2);
		}
		
		int fCFunctionExec(lua_State* L) {
			lua_CFunction f = (lua_CFunction)lua_touserdata(L,1);
			if(f) { lua_pop(L,1); f(L); return 0; }
			luaL_error(L,"??? - LuaSupport::LuaPCall");
		}
		
		int fCVoidFuncExec(lua_State* L) {
			lua_CVoidFunc f = (lua_CVoidFunc)lua_touserdata(L,1);
			if(f) { lua_pop(L,1); f(L); return 0; }
			luaL_error(L,"??? - LuaSupport::LuaPCall");
		}
		
		void handleCPCallError(lua_State*) { //TODO: ???
			ASSERT(true,"lua function failed!");
		}
	}

	int luaVp_pcall(lua_State* L, lua_CFunction f) {
		int code = lua_cpcall(L,fCFunctionExec,(void*)f) ;
		if( code!=0 ) handleCPCallError(L);
		return code ;
	}

	int luaVp_pcall(lua_State* L,lua_CVoidFunc f) {
		int code = lua_cpcall(L,fCVoidFuncExec,(void*)f) ;
		if( code!=0 ) handleCPCallError(L);
		return code ;
	}

	void luaVp_registerMetatable(lua_State* L, uid_ttag_t typeTag, const char* hint) {
		// [functable]
		pushCreateInternalTypeTable(L,typeTag,hint);
		lua_createtable(L,0,2);
		lua_pushvalue(L,-3);
		lua_setfield(L,-2,"__index");
		lua_pushboolean(L,false);
		lua_setfield(L,-2,"__metatable");
		lua_setfield(L,-2,"__meta");
		lua_pop(L,2);
	}

	void luaVp_applyMetatable(lua_State* L, int idx, uid_ttag_t typeTag) {
		lua_pushvalue(L,idx);
		pushInternalTypeTable(L,typeTag);
		lua_getfield(L,-1,"__meta");
		lua_setmetatable(L,-3);
		lua_pop(L,2);
	}

	void* luaVp_pushCreateUIDObject(lua_State* L, size_t size, uid_index_t index, uid_ttag_t opt_metatable_hint) {
		pushUIDTable(L);
		void* ret = lua_newuserdata(L,size);
		luaVp_applyMetatable(L,-1,opt_metatable_hint);
		lua_pushvalue(L,-1);
		lua_rawseti(L,-3,index);
		lua_replace(L,-2);
		return ret;
	}

	void* luaVp_tryPushUIDObject(lua_State* L, uid_index_t index) {
		pushUIDTable(L);
		lua_rawgeti(L,-1,index);
		if( void* ret = lua_touserdata(L,-1) ) { lua_replace(L,-2); return ret; }
		lua_pop(L,2);
		return NULL;
	}

}}


//----------------------------------//
// Implement Lua::Support functions //
//----------------------------------//
namespace LuaSupport {

	// Anyonymous namespace for helper functions 
	namespace {
		struct LuaScriptingContext : ScriptingContext {
				virtual void notifyDatabaseCached() {
					LuaSupport::NotifyDatabaseCached();
				}
				virtual void notifyGamecoreDllUnload(bool processExit) {
					LuaSupport::NotifyDllUnload(processExit);
				}
		};
		LuaScriptingContext LUACONTEXT;
		//ScriptingContextHandle* LUACONTEXT_HANDLE = ScriptingSupport::registerContext(&LUACONTEXT);
		
		
		// Writes the API straight into L's globals while it is registered. Every object's table stays on L's stack
		// (Object::tableid) until the collection is destroyed, which restores L's stack.
		struct LuaScriptingCollection : IScriptApiCollector {
			lua_State* L;
			IScriptApi* api;
			int prev_top;
			LuaScriptingCollection(lua_State* L, IScriptApi* api) : L(L), api(api), prev_top(lua_gettop(L)) {}
			
			struct Object : IScriptApiTable, IScriptApiArray {
				int tableid;
				lua_State* L;
				IScriptApi* api;
				
				Object(int tableid, lua_State* L, IScriptApi* api) : tableid(tableid), L(L), api(api) {}
				
				virtual void addFunction( const char* name, ScriptFunction function, VpInterface::uint32 info ) {
					LuaSupport::PushFunction(L,api,function,info);
					lua_setfield(L,tableid,name);
				}
				virtual void addFunctionWithAux( const char* name, ScriptFunction function, ScriptFunction aux, VpInterface::uint32 info, VpInterface::uint32 auxInfo ) {
					LuaSupport::PushFunctionWithAux(L,api,function,info,aux,auxInfo);
					lua_setfield(L,tableid,name);
				}
				virtual void addString( const char* name, const char* val ) { luaEx_quickset(L,tableid,name,val); }
				virtual void addInteger( const char* name, VpInterface::int32 val ) { luaEx_quickset(L,tableid,name,(int)val); }
				virtual void addBoolean( const char* name, bool val ) { luaEx_quickset(L,tableid,name,val); }
				
				template<class T>
				void arrset( VpInterface::uint32 row, const char* col, T val ) {
					lua_rawgeti(L,tableid,row);
					if(lua_isnil(L,-1))
					{
						lua_pop(L,1);
						lua_createtable(L,0,0);
						lua_pushvalue(L,-1);
						lua_rawseti(L,tableid,row);
					}
					luaEx_quickset(L,-1,col,val);
					lua_pop(L,1);
				}
				
				virtual void setString( VpInterface::uint32 row, const char* col, const char* val ) { if(!val) return; arrset(row,col,val); }
				virtual void setInteger( VpInterface::uint32 row, const char* col, VpInterface::int32 val ) { arrset(row,col,(int)val); }
				virtual void setBoolean( VpInterface::uint32 row, const char* col, bool val ) { arrset(row,col,val); }
			};
			
			std::list<Object> objlist;
			
			Object& getobj( const char* name, int rows_hint = 0 ) {
				// one slot stays for the table; the Object functions need up to 3 more on top
				luaL_checkstack(L,4,"LuaScriptingCollection: too many objects");
				lua_createtable(L,rows_hint,0);
				lua_pushvalue(L,-1);
				lua_setglobal(L,name);
				
				objlist.push_back(Object(lua_gettop(L),L,api));
				return objlist.back();
			}
			
			virtual IScriptApiTable* addUtility( const char* name ) { return &getobj(name); }
			virtual IScriptApiTable* addGamecoreUtility( const char* name ) { return &getobj(name); }
			//negative rows are UB
			virtual IScriptApiArray* addGamecoreArray( const char* name, VpInterface::int32 rows_hint ) { return &getobj(name,rows_hint); }
			virtual IScriptApiTable* addGamecoreType( const char* name, VpInterface::int32 type_tag ) {
				Object& gctype = getobj(name);
				
				lua_getglobal(L,"LuaTypes");
				if( lua_isnil(L,-1) ) {
					lua_pop(L,1);
					lua_createtable(L,0,0);
					lua_pushvalue(L,-1);
					lua_setglobal(L,"LuaTypes");
				}
				lua_pushvalue(L,gctype.tableid);
				lua_setfield(L,-2,name);
				lua_pop(L,1);
				
				lua_pushvalue(L,gctype.tableid);
				luaVp_registerMetatable(L,(uid_ttag_t)type_tag,name);
				
				return &gctype;
			}
			
			~LuaScriptingCollection() { lua_settop(L,prev_top); }
			
		};
		
		void DoRegisterScriptDataNew(lua_State* L) {
			IScriptApi* api = getGamecore()->getScriptApi();
			LuaScriptingCollection coll(L, api);
			api->registerApi(&coll);
		}
		
		//-------------------------------------------------------------------------------------------------//
		
		void RegisterSupportStuff(lua_State* L) {}
		
		bool skipGamecoreCreation = false ;
		lua_State* supportState = NULL ;

		void executeSupportEvent(const char* event) {
			lua_getglobal(supportState,"_eventfunc");
			lua_pushstring(supportState,event);
			lua_pcall(supportState,1,0,0);
		}
		

		//! Runs GamecorePostProcess.lua in L, the context the API was just registered into: loading it defines
		//! do_gamecore_post, which is called with (L's globals, vpdllinternals, debug) and removed again.
		void DoPostProcess(lua_State* L)
		{
			if( !lua_checkstack(L,4) ) return;
			const int top = lua_gettop(L);
			RunScript(L,"GamecorePostProcess.lua");
			lua_settop(L,top);
			lua_getglobal(L,"do_gamecore_post");
			if( lua_isfunction(L,-1) ) {
				lua_pushvalue(L,LUA_GLOBALSINDEX); // core
				lua_getfield(L,LUA_REGISTRYINDEX,"vpdllinternals"); // vpreg
				lua_getfield(L,LUA_REGISTRYINDEX,"_LOADED");
				lua_getfield(L,-1,"debug");
				lua_remove(L,-2); // debug (a context may remove it from _G, not from _LOADED)
				if( lua_pcall(L,3,0,0) != 0 ) {
					const char* msg = lua_tostring(L,-1);
					lua_getglobal(L,"print");
					if( lua_isfunction(L,-1) ) {
						lua_pushfstring(L,"GamecorePostProcess failed: %s", msg ? msg : "?");
						lua_pcall(L,1,0,0);
					}
				}
			}
			lua_settop(L,top);
			lua_pushnil(L);
			lua_setglobal(L,"do_gamecore_post");
		}

		void DoRegisterScriptData(lua_State* L)
		{
			DoRegisterScriptDataNew(L);
			DoPostProcess(L);
		}
	}

	void NotifyDatabaseCached() {
		if( supportState == NULL ) {
			ICvEngineScriptSystem1* sys = gDLL->GetScriptSystem();
			skipGamecoreCreation = true;
			supportState = sys->CreateLuaThread("!VPDLL");
			skipGamecoreCreation = false;
			RegisterSupportStuff(supportState); 
			RunScript(supportState,"GamecoreInit.lua");
		}
		executeSupportEvent("gc_reset");
	}

	void NotifyDllUnload(bool bProcessExit) {
		// At process exit the EXE has already closed Lua: supportState is freed memory by then.
		if( bProcessExit || supportState == NULL ) return;
		executeSupportEvent("shutdown"); // engine's FreeLuaThread seems to not work at this point. Tell our lua context to manually clean up!
	}

	void LuaPCall(lua_State* L,lua_CFunction f) { luaVp_pcall(L,f); }
	void LuaPCall(lua_State* L,lua_CVoidFunc f) { luaVp_pcall(L,f); }

	void RegisterScriptData( lua_State* L ) { if( !skipGamecoreCreation ) DoRegisterScriptData(L); }
	void RunScript(lua_State* L, const char* script) { gDLL->GetScriptSystem()->LoadFile(L,script); }


	//------------------------------------------------------------------------------
	bool CallHook(ICvEngineScriptSystem1* pkScriptSystem, const char* szName, ICvEngineScriptSystemArgs1* args, bool& value)
	{
		if (MOD_API_DISABLE_LUA_HOOKS)
			return false;

		// Must release our lock so that if the main thread has the Lua lock and is waiting for the Game Core lock, we don't freeze
		bool bHadLock = gDLL->HasGameCoreLock();
		if(bHadLock)
			gDLL->ReleaseGameCoreLock();
		bool bResult = pkScriptSystem->CallHook(szName, args, value);
		if(bHadLock)
			gDLL->GetGameCoreLock();
		return bResult;
	}

	//------------------------------------------------------------------------------
	bool CallTestAll(ICvEngineScriptSystem1* pkScriptSystem, const char* szName, ICvEngineScriptSystemArgs1* args, bool& value)
	{
		if (MOD_API_DISABLE_LUA_HOOKS)
			return false;

		// Must release our lock so that if the main thread has the Lua lock and is waiting for the Game Core lock, we don't freeze
		bool bHadLock = gDLL->HasGameCoreLock();
		if(bHadLock)
			gDLL->ReleaseGameCoreLock();
		bool bResult = pkScriptSystem->CallTestAll(szName, args, value);
		if(bHadLock)
			gDLL->GetGameCoreLock();
		return bResult;
	}

	//------------------------------------------------------------------------------
	bool CallTestAny(ICvEngineScriptSystem1* pkScriptSystem, const char* szName, ICvEngineScriptSystemArgs1* args, bool& value)
	{
		if (MOD_API_DISABLE_LUA_HOOKS)
			return false;

		// Must release our lock so that if the main thread has the Lua lock and is waiting for the Game Core lock, we don't freeze
		bool bHadLock = gDLL->HasGameCoreLock();
		if(bHadLock)
			gDLL->ReleaseGameCoreLock();
		bool bResult = pkScriptSystem->CallTestAny(szName, args, value);
		if(bHadLock)
			gDLL->GetGameCoreLock();
		return bResult;
	}

	//------------------------------------------------------------------------------
	bool CallAccumulator(_In_ ICvEngineScriptSystem1* pkScriptSystem, _In_z_ const char* szName, _In_opt_ ICvEngineScriptSystemArgs1* args, int& value)
	{
		if (MOD_API_DISABLE_LUA_HOOKS)
			return false;

		// Must release our lock so that if the main thread has the Lua lock and is waiting for the Game Core lock, we don't freeze
		bool bHadLock = gDLL->HasGameCoreLock();
		if(bHadLock)
			gDLL->ReleaseGameCoreLock();
		bool bResult = pkScriptSystem->CallAccumulator(szName, args, value);
		if(bHadLock)
			gDLL->GetGameCoreLock();
		return bResult;
	}

	//------------------------------------------------------------------------------
	bool CallAccumulator(_In_ ICvEngineScriptSystem1* pkScriptSystem, _In_z_ const char* szName, _In_opt_ ICvEngineScriptSystemArgs1* args, float& value)
	{
		if (MOD_API_DISABLE_LUA_HOOKS)
			return false;

		// Must release our lock so that if the main thread has the Lua lock and is waiting for the Game Core lock, we don't freeze
		bool bHadLock = gDLL->HasGameCoreLock();
		if(bHadLock)
			gDLL->ReleaseGameCoreLock();
		bool bResult = pkScriptSystem->CallAccumulator(szName, args, value);
		if(bHadLock)
			gDLL->GetGameCoreLock();
		return bResult;
	}

	//------------------------------------------------------------------------------
}