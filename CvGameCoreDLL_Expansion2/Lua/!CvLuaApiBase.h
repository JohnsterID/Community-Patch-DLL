#pragma once
#ifndef INCLUDED_CVLUAAPIBASE
#define INCLUDED_CVLUAAPIBASE

// A mirror of the part of the Lua 5.1 C API that the gamecore's script functions use, implemented on a ScriptCall
// (!VpScripting.h) instead of a real Lua state. lua_State is ScriptCall, so the existing API functions compile unchanged
// against the scripting interface and can be moved to the ScriptCall functions one call at a time. Must not be
// combined with the real Lua headers in one translation unit.
//
// Stack model: only the arguments can be read, as indices 1..argCount or negative from the last argument. Everything pushed
// is a result, in push order, and is never read back or popped: there is no lua_settop/lua_pop. The number a function
// returns has no meaning any more (debug builds log it if it differs from the number of pushed values). Values that go into
// records, tables or lists are not pushed (objects via luaEx_value<Type>).
// Errors (luaL_error, failed luaL_check*) throw; the executor catches them and fails the call.
// There are no table functions: functions that return structured data use the ScriptCall builders directly (L is the
// ScriptCall): L->pushCreateRecord(), L->pushCreateTable(columns), L->pushCreateList().

#ifdef lua_h
#error "!CvLuaApiBase.h replaces the Lua headers; do not include both"
#endif

#include "!VpScripting.h"
#include "!VpScriptingSupport.h" // ScriptingSupport::throwError, throwAbort
#include <string.h> // strlen

typedef int (*CvLuaApiFunction)(ScriptCall*);

#define lua_State ScriptCall
#define lua_CFunction CvLuaApiFunction

typedef VpInterface::int32 lua_Integer; // not ptrdiff_t as in lua.h: same width in 32 and 64 bit builds
typedef double lua_Number;

#define LUA_TNONE          (-1)
#define LUA_TNIL           0
#define LUA_TBOOLEAN       1
#define LUA_TLIGHTUSERDATA 2
#define LUA_TNUMBER        3
#define LUA_TSTRING        4
#define LUA_TTABLE         5
#define LUA_TFUNCTION      6
#define LUA_TUSERDATA      7
#define LUA_TTHREAD        8
#define LUA_TOTHER         9 // not Lua: ScriptType::Other (a value the gamecore does not take)

namespace CvLuaApiBase {
	//! luaL_typerror: "bad argument #narg (tname expected, got <type>)"
	__declspec(noreturn) void throwTypeError(ScriptCall* L, int narg, int expectedType);

	extern const ScriptValue NilValue;

	// Only the arguments can be read: the stack is the arguments, and pushed values are results that are never read
	// back. Negative indices count from the last argument.
	inline int top(const ScriptCall* L) { return L->argCount(); }
	inline int absIndex(const ScriptCall* L, int idx) { return idx < 0 ? top(L) + idx + 1 : idx; }
	inline bool isNone(const ScriptCall* L, int idx) { idx = absIndex(L, idx); return idx < 1 || idx > top(L); }

	//! The argument at a stack index; nil for indices outside the arguments.
	inline const ScriptValue& at(const ScriptCall* L, int idx) { return L->arg(absIndex(L, idx) - 1); }

	inline void check(bool ok) { if(!ok) ScriptingSupport::throwAbort(); }
}

//------------------------------------------------------------------------------
// Stack

inline int lua_gettop(lua_State* L) { return CvLuaApiBase::top(L); }
inline void lua_pushvalue(lua_State* L, int idx) { L->pushValue(CvLuaApiBase::at(L, idx)); }

//------------------------------------------------------------------------------
// Push

inline void lua_pushnil(lua_State* L) { L->push(); }
inline void lua_pushinteger(lua_State* L, lua_Integer n) { L->pushInteger(n); }
inline void lua_pushboolean(lua_State* L, int b) { L->pushBoolean(b != 0); }
inline void lua_pushnumber(lua_State* L, lua_Number n) { L->pushNumber(n); }
inline void lua_pushlstring(lua_State* L, const char* s, size_t len) { L->newString(L->push(), s, (VpInterface::uint32)len); }
inline void lua_pushstring(lua_State* L, const char* s) { if(s) lua_pushlstring(L, s, strlen(s)); else lua_pushnil(L); }

//------------------------------------------------------------------------------
// Type checks

inline int lua_type(lua_State* L, int idx) {
	if(CvLuaApiBase::isNone(L, idx)) return LUA_TNONE;
	switch(CvLuaApiBase::at(L, idx).type) {
	case ScriptType::Nil:      return LUA_TNIL;
	case ScriptType::Boolean:  return LUA_TBOOLEAN;
	case ScriptType::Integer:
	case ScriptType::Number:   return LUA_TNUMBER;
	case ScriptType::UID:      return LUA_TUSERDATA;
	case ScriptType::String:   return LUA_TSTRING;
	case ScriptType::Record:
	case ScriptType::Table:
	case ScriptType::List:     return LUA_TTABLE;
	case ScriptType::AuxFunction: return LUA_TFUNCTION;
	default:                   return LUA_TOTHER;
	}
}
inline bool lua_isnone(lua_State* L, int idx) { return CvLuaApiBase::isNone(L, idx); }
inline bool lua_isnil(lua_State* L, int idx) { return !CvLuaApiBase::isNone(L, idx) && CvLuaApiBase::at(L, idx).type == ScriptType::Nil; }
inline bool lua_isnoneornil(lua_State* L, int idx) { return CvLuaApiBase::at(L, idx).type == ScriptType::Nil; }
inline bool lua_isboolean(lua_State* L, int idx) { return CvLuaApiBase::at(L, idx).type == ScriptType::Boolean; }
inline bool lua_isuserdata(lua_State* L, int idx) { return CvLuaApiBase::at(L, idx).type == ScriptType::UID; }
inline int lua_isnumber(lua_State* L, int idx) {
	const ScriptValue& v = CvLuaApiBase::at(L, idx);
	if(v.type == ScriptType::Integer || v.type == ScriptType::Number) return 1;
	double d;
	return v.type == ScriptType::String && L->toNumber(v, &d) ? 1 : 0;
}
inline int lua_isstring(lua_State* L, int idx) {
	const VpInterface::int32 t = CvLuaApiBase::at(L, idx).type;
	return (t == ScriptType::String || t == ScriptType::Integer || t == ScriptType::Number) ? 1 : 0;
}

//------------------------------------------------------------------------------
// Read

inline int lua_toboolean(lua_State* L, int idx) {
	const ScriptValue& v = CvLuaApiBase::at(L, idx);
	if(v.type == ScriptType::Nil) return 0;
	if(v.type == ScriptType::Boolean) return v.i ? 1 : 0;
	return 1;
}
inline lua_Integer lua_tointeger(lua_State* L, int idx) {
	const ScriptValue& v = CvLuaApiBase::at(L, idx);
	if(v.type == ScriptType::Integer && v.i == (lua_Integer)v.i) return (lua_Integer)v.i;
	if(v.type == ScriptType::Nil) return 0;
	VpInterface::int64 r = 0;
	L->toInteger(v, &r); // other types and integers outside lua_Integer: the language's conversion
	return (lua_Integer)r;
}
inline lua_Number lua_tonumber(lua_State* L, int idx) {
	const ScriptValue& v = CvLuaApiBase::at(L, idx);
	if(v.type == ScriptType::Integer) return (lua_Number)v.i;
	if(v.type == ScriptType::Number) return v.n;
	double r = 0;
	return v.type == ScriptType::Nil ? 0 : (L->toNumber(v, &r) ? r : 0);
}
inline const char* lua_tolstring(lua_State* L, int idx, size_t* len) {
	const ScriptValue& v = CvLuaApiBase::at(L, idx);
	VpInterface::uint32 n = 0;
	const char* s = (v.type == ScriptType::Nil || v.type == ScriptType::Boolean) ? NULL : L->toString(v, &n);
	if(len) *len = s ? n : 0;
	return s;
}
inline const char* lua_tostring(lua_State* L, int idx) { return lua_tolstring(L, idx, NULL); }
inline size_t lua_objlen(lua_State* L, int idx) {
	const ScriptValue& v = CvLuaApiBase::at(L, idx);
	if(v.type == ScriptType::String) return (size_t)v.tag;
	if(ScriptType::isOpaque(v.type) || v.type == ScriptType::Integer || v.type == ScriptType::Number) return L->length(v);
	return 0;
}

//------------------------------------------------------------------------------
// Auxiliary library

#define luaL_error CvLuaApiBase::throwError_L
namespace CvLuaApiBase {
	//! The int is only for "return luaL_error(...)", as in Lua itself.
	__declspec(noreturn) int throwError_L(ScriptCall* L, const char* fmt, ...);
}

inline lua_Integer luaL_checkinteger(lua_State* L, int narg) {
	const lua_Integer d = lua_tointeger(L, narg);
	if(d == 0 && !lua_isnumber(L, narg)) CvLuaApiBase::throwTypeError(L, narg, LUA_TNUMBER);
	return d;
}
inline lua_Integer luaL_optinteger(lua_State* L, int narg, lua_Integer def) { return lua_isnoneornil(L, narg) ? def : luaL_checkinteger(L, narg); }
inline int luaL_checkint(lua_State* L, int narg) { return (int)luaL_checkinteger(L, narg); }
inline int luaL_optint(lua_State* L, int narg, int def) { return (int)luaL_optinteger(L, narg, def); }

inline lua_Number luaL_checknumber(lua_State* L, int narg) {
	const lua_Number d = lua_tonumber(L, narg);
	if(d == 0 && !lua_isnumber(L, narg)) CvLuaApiBase::throwTypeError(L, narg, LUA_TNUMBER);
	return d;
}
inline lua_Number luaL_optnumber(lua_State* L, int narg, lua_Number def) { return lua_isnoneornil(L, narg) ? def : luaL_checknumber(L, narg); }

inline const char* luaL_checklstring(lua_State* L, int narg, size_t* len) {
	const char* s = lua_tolstring(L, narg, len);
	if(!s) CvLuaApiBase::throwTypeError(L, narg, LUA_TSTRING);
	return s;
}
inline const char* luaL_checkstring(lua_State* L, int narg) { return luaL_checklstring(L, narg, NULL); }
inline const char* luaL_optstring(lua_State* L, int narg, const char* def) { return lua_isnoneornil(L, narg) ? def : luaL_checkstring(L, narg); }

inline void luaL_checktype(lua_State* L, int narg, int t) { if(lua_type(L, narg) != t) CvLuaApiBase::throwTypeError(L, narg, t); }

#endif
