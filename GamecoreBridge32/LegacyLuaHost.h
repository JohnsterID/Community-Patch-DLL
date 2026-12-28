#pragma once
#ifndef INCLUDED_LEGACY_LUA_HOST
#define INCLUDED_LEGACY_LUA_HOST

// The Lua host of the scripting interface (legacy): runs the gamecore's script functions (!VpScripting.h) from the
// engine's real Lua states. Only for files that use the real Lua headers.

#include "lua.hpp"
#include "!VpScripting.h"

namespace LuaSupport {

	// LegacyLuaScriptCall.cpp
	//! Pushes a Lua function that calls function through api (IScriptApi::execute).
	void PushFunction(lua_State* L, IScriptApi* api, ScriptFunction function, VpInterface::uint32 info);
	//! The same, with aux as the function's aux function (ScriptType::AuxFunction).
	void PushFunctionWithAux(lua_State* L, IScriptApi* api, ScriptFunction function, VpInterface::uint32 info, ScriptFunction aux, VpInterface::uint32 auxInfo);
	//! Reads a replay (IScriptApi::readReplay) and pushes it as the table that the replay viewer expects, nil if that fails.
	void PushReplay(lua_State* L, VpStreamBase* stream);
	//! Pushes the userdata of a gamecore object (nil for UID 0).
	void PushObject(lua_State* L, VpInterface::uint64 uid);
	//! The UID of the gamecore object at idx; 0 if it is something else. The object may be gone.
	VpInterface::uint64 ToUID(lua_State* L, int idx);
	//! Raises the Lua error for an argument at idx that is not a living object of the type (IScriptApiCollector::addGamecoreType).
	void RaiseObjectError(lua_State* L, int idx, const char* typeName);

	// LegacyLuaSupport.cpp
	namespace LuaVp {
		void* luaVp_pushCreateUIDObject(lua_State* L, size_t size, VpInterface::uint32 index, VpInterface::int32 typeTag);
		void* luaVp_tryPushUIDObject(lua_State* L, VpInterface::uint32 index);
		//! Pops the function table on top of the stack and registers it as the __index of typeTag's metatable
		void luaVp_registerMetatable(lua_State* L, VpInterface::int32 typeTag, const char* hint = NULL);
		void luaVp_applyMetatable(lua_State* L, int idx, VpInterface::int32 typeTag);
		//! Whether typeTag was registered with this hint
		bool luaVp_hasHint(lua_State* L, VpInterface::int32 typeTag, const char* hint);
	}
}

#endif
