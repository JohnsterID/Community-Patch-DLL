#pragma once
#ifndef INCLUDED_LEGACY_LUA_HOST
#define INCLUDED_LEGACY_LUA_HOST

// The Lua host of the scripting interface (legacy): runs the gamecore's script functions (!VpScripting.h) from the
// engine's real Lua states. Only for files that use the real Lua headers.

#include "lua.hpp"
#include "!VpScripting.h"
#include "Lua/!CvScriptingUID.h"

namespace LuaSupport {

	// LegacyLuaScriptCall.cpp
	//! Pushes a Lua function that calls function through api (IScriptApi::execute).
	void PushFunction(lua_State* L, IScriptApi* api, ScriptFunction function, VpInterface::uint32 info);
	//! The same, with aux as the function's aux function (ScriptType::AuxFunction).
	void PushFunctionWithAux(lua_State* L, IScriptApi* api, ScriptFunction function, VpInterface::uint32 info, ScriptFunction aux, VpInterface::uint32 auxInfo);
	//! Pushes the userdata of a gamecore object (nil for an invalid UID).
	void PushObject(lua_State* L, uid_ttag_t typeTag, uid_uid_t uid);
	//! The gamecore object at idx, if it is a valid one of typeTag. Raises a Lua error otherwise if bErrorOnFail.
	void* ToObject(lua_State* L, int idx, uid_ttag_t typeTag, bool bErrorOnFail);

	template<class T> void PushInstance(lua_State* L, T* p) { PushObject(L, T::getTypeTag(), ScriptingUID(p).raw()); }
	template<class T> T* ToInstance(lua_State* L, int idx, bool bErrorOnFail) { return static_cast<T*>(ToObject(L, idx, T::getTypeTag(), bErrorOnFail)); }

	// LegacyLuaSupport.cpp
	namespace LuaVp {
		void* luaVp_pushCreateUIDObject(lua_State* L, size_t size, uid_index_t index, uid_ttag_t type_tag);
		void* luaVp_tryPushUIDObject(lua_State* L, uid_index_t index);
		//! Pops the function table on top of the stack and registers it as the __index of typeTag's metatable
		void luaVp_registerMetatable(lua_State* L, uid_ttag_t typeTag, const char* hint = NULL);
		void luaVp_applyMetatable(lua_State* L, int idx, uid_ttag_t typeTag);
	}
}

#endif
