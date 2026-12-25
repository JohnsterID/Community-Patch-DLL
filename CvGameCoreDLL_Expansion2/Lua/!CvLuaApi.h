#pragma once
#ifndef INCLUDED_CVLUAAPI
#define INCLUDED_CVLUAAPI

#include "!CvLuaApiBase.h" // the Lua API on top of the scripting interface; no real Lua here
#include "!CvScriptingUID.h"

typedef unsigned long DWORD;

inline bool luaL_optbool(lua_State* L, int idx, bool bdefault) { return lua_isnone(L,idx) ? bdefault : (lua_toboolean(L,idx)==1) ; }

// Pushes the Aux function of a function registered with addFunctionWithAux
inline void luaEx_pushAux(lua_State* L) { L->pushAuxFunction(); }

//-------------------------------------------------------------------//
// luaEx_to and luaEx_push - overloaded templates for typed push/get //
//-------------------------------------------------------------------//

template<class T> T luaEx_to(lua_State* L, int idx) { return static_cast<T>(lua_tointeger(L,idx)); }

template<> inline int luaEx_to(lua_State* L, int idx) { return lua_tointeger(L,idx); }
template<> inline bool luaEx_to(lua_State* L, int idx) { return lua_toboolean(L,idx)!=0; }
template<> inline const char* luaEx_to(lua_State* L, int idx) { return lua_tostring(L,idx); }

template<class T> void luaEx_push(lua_State* L, T in) { lua_pushinteger(L,in); }

template<> inline void luaEx_push(lua_State* L,const int in) { lua_pushinteger(L,in); }
template<> inline void luaEx_push(lua_State* L,const bool in) { lua_pushboolean(L,in); }
template<> inline void luaEx_push(lua_State* L,const char* in) { lua_pushstring(L,in); }

//----------------------------//
// Type & Traits declarations //
//----------------------------//

// TypeHelper<CLASS> connects a gamecore class to its binding (Implementer) for the generic
// luaEx_to/luaEx_push/luaEx_exec templates. Declare here, define next to the binding.
namespace VPScripting { template<class T> struct TypeHelper; }

#define LuaTypes_DeclareStatic( CLASS ) class CLASS;\
namespace VPScripting { template<> struct TypeHelper<CLASS> {\
	static const bool IsStatic = true;\
	static CLASS* GetInstance(lua_State* L,int idx,bool err=true);\
};}

#define LuaTypes_DefineStatic( CLASS, Implementer ) \
CLASS* VPScripting::TypeHelper<CLASS>::GetInstance(lua_State*,int,bool) { return Implementer::GetInstance(); }

#define LuaTypes_DeclareInstanced( Name, CLASS ) class CLASS ;\
namespace VPScripting { template<> struct TypeHelper<CLASS> {\
	static const bool IsStatic = false;\
	static void PushInstance(lua_State* L,CLASS* inst);\
	static ScriptValue Value(CLASS* inst);\
	static CLASS* GetInstance(lua_State* L,int idx,bool err=true);\
};}\
\
template<> inline CLASS* luaEx_to(lua_State* L,int idx) { return VPScripting::TypeHelper<CLASS>::GetInstance(L,idx); }\
template<> inline const CLASS* luaEx_to(lua_State* L,int idx) { return VPScripting::TypeHelper<CLASS>::GetInstance(L,idx); }\
template<> inline CLASS& luaEx_to(lua_State* L,int idx) { return *VPScripting::TypeHelper<CLASS>::GetInstance(L,idx); }\
template<> inline const CLASS& luaEx_to(lua_State* L,int idx) { return *VPScripting::TypeHelper<CLASS>::GetInstance(L,idx); }\
template<> inline void luaEx_push(lua_State* L,CLASS* inst) { VPScripting::TypeHelper<CLASS>::PushInstance(L,inst); }\
template<> inline void luaEx_push(lua_State* L,CLASS& inst) { VPScripting::TypeHelper<CLASS>::PushInstance(L,&inst); }\
template<> inline void luaEx_push(lua_State* L,const CLASS& inst) { VPScripting::TypeHelper<CLASS>::PushInstance(L,const_cast<CLASS*>(&inst)); }\
inline CLASS* luaEx_to##Name(lua_State* L,int idx,bool err=true) { return VPScripting::TypeHelper<CLASS>::GetInstance(L,idx,err); }\
inline void luaEx_push##Name(lua_State* L,CLASS* inst) { VPScripting::TypeHelper<CLASS>::PushInstance(L,inst); }\
/* The object as a value (nil for NULL), e.g. for a record field or an array cell */\
inline ScriptValue luaEx_value##Name(CLASS* inst) { return VPScripting::TypeHelper<CLASS>::Value(inst); }

#define LuaTypes_DefineInstanced( CLASS, Implementer ) \
void VPScripting::TypeHelper<CLASS>::PushInstance(lua_State* L,CLASS* inst) { Implementer::Push(L,inst); }\
CLASS* VPScripting::TypeHelper<CLASS>::GetInstance(lua_State* L,int idx,bool err) { return Implementer::GetInstance(L,idx,err); }\
ScriptValue VPScripting::TypeHelper<CLASS>::Value(CLASS* inst) { return Implementer::Value(inst); }

LuaTypes_DeclareStatic( CvMap );
LuaTypes_DeclareStatic( CvGame );

LuaTypes_DeclareInstanced( Area, CvArea );
LuaTypes_DeclareInstanced( City, CvCity );
LuaTypes_DeclareInstanced( Deal, CvDeal );
LuaTypes_DeclareInstanced( League, CvLeague );

LuaTypes_DeclareInstanced( PlayerBase, CvPlayer );
LuaTypes_DeclareInstanced( Player, CvPlayerAI );

LuaTypes_DeclareInstanced( Plot, CvPlot );
LuaTypes_DeclareInstanced( Team, CvTeam );
LuaTypes_DeclareInstanced( TeamTechs, CvTeamTechs );
LuaTypes_DeclareInstanced( Unit, CvUnit );

#endif