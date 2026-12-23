/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//!	 \file		LegacyLuaSupport.cpp
//!  \brief     Private implementation of the Gamecore Lua framework.
//!
//!		This file includes methods for registering game data w/ Lua.
//!
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
#include "CustomMods.h"
#include "ICvDLLScriptSystem.h"
#include "LegacyExe.h"
#include "LegacyLuaSupport.h"
#include "LegacyLuaHost.h"
#include "Lua/!CvScriptingUID.h"
#include "Lua/!VpScriptingSupport.h"
#include "VpCore.h"

#pragma warning(disable:4800 ) //forcing value to bool 'true' or 'false'

using namespace LuaSupport::LuaVp;

// A few small helpers
static inline void luaEx_quickset(lua_State* L,int table,const char* key,int v) { lua_pushvalue(L,table); lua_pushinteger(L,v); lua_setfield(L,-2,key); lua_pop(L,1); }
static inline void luaEx_quickset(lua_State* L,int table,const char* key,bool v) { lua_pushvalue(L,table); lua_pushboolean(L,v); lua_setfield(L,-2,key); lua_pop(L,1); }
static inline void luaEx_quickset(lua_State* L,int table,const char* key,const char* v) { lua_pushvalue(L,table); lua_pushstring(L,v); lua_setfield(L,-2,key); lua_pop(L,1); }
static inline void luaEx_pushtag(lua_State* L,uid_ttag_t tag) { lua_pushlightuserdata(L,(void*)(size_t)tag); }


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

		// The EXE may close Lua before it unloads the DLL, and doesn't tell us. A userdata in the registry does: its
		// finalizer runs when Lua closes. It must not outlive the DLL, so it is disarmed when the DLL is unloaded first.
		char closeWatchKey = 0; // its address is the registry key

		int onLuaClosed(lua_State*) {
			supportState = NULL;
			return 0;
		}

		void armCloseWatch(lua_State* L) {
			lua_pushlightuserdata(L,&closeWatchKey);
			lua_newuserdata(L,1);
			lua_createtable(L,0,1);
			lua_pushcfunction(L,onLuaClosed);
			lua_setfield(L,-2,"__gc");
			lua_setmetatable(L,-2);
			lua_rawset(L,LUA_REGISTRYINDEX);
		}

		void disarmCloseWatch(lua_State* L) {
			lua_pushlightuserdata(L,&closeWatchKey);
			lua_rawget(L,LUA_REGISTRYINDEX);
			if( lua_isuserdata(L,-1) ) {
				lua_pushnil(L);
				lua_setmetatable(L,-2);
			}
			lua_pop(L,1);
			lua_pushlightuserdata(L,&closeWatchKey);
			lua_pushnil(L);
			lua_rawset(L,LUA_REGISTRYINDEX);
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
			ICvEngineScriptSystem1* sys = Legacy::exe()->GetScriptSystem();
			skipGamecoreCreation = true;
			supportState = sys->CreateLuaThread("!VPDLL");
			skipGamecoreCreation = false;
			armCloseWatch(supportState);
			RegisterSupportStuff(supportState); 
			RunScript(supportState,"GamecoreInit.lua");
		}
		executeSupportEvent("gc_reset");
	}

	void NotifyDllUnload(bool bProcessExit) {
		// At process exit there is nothing to clean up. supportState is NULL if the EXE has already closed Lua.
		if( bProcessExit || supportState == NULL ) return;
		disarmCloseWatch(supportState);
		executeSupportEvent("shutdown"); // engine's FreeLuaThread seems to not work at this point. Tell our lua context to manually clean up!
	}

	void LuaPCall(lua_State* L,lua_CFunction f) { luaVp_pcall(L,f); }
	void LuaPCall(lua_State* L,lua_CVoidFunc f) { luaVp_pcall(L,f); }

	void RegisterScriptData( lua_State* L ) { if( !skipGamecoreCreation ) DoRegisterScriptData(L); }
	void RunScript(lua_State* L, const char* script) { Legacy::exe()->GetScriptSystem()->LoadFile(L,script); }
}