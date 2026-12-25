#pragma once
#ifndef INCLUDED_LEGACY_LUA_HOST
#define INCLUDED_LEGACY_LUA_HOST

// The Lua host of the scripting interface (legacy): runs the gamecore's script functions (!VPScripting.h) from the
// engine's real Lua states. Only for files that use the real Lua headers.

#include "lua.hpp"
#include "!VPScripting.h"

namespace LuaSupport {

	// LegacyLuaScriptCall.cpp
	//! Pushes a Lua function that calls function through api (IScriptApi::execute).
	void PushFunction(lua_State* L, IScriptApi* api, ScriptFunction function, VPInterface::uint32 info);
	//! The same, with aux as the function's aux function (ScriptType::AuxFunction).
	void PushFunctionWithAux(lua_State* L, IScriptApi* api, ScriptFunction function, VPInterface::uint32 info, ScriptFunction aux, VPInterface::uint32 auxInfo);
	//! Reads a replay (IScriptApi::readReplay) and pushes it as the table that the replay viewer expects, nil if that fails.
	void PushReplay(lua_State* L, VPStreamBase* stream);
	//! Pushes the userdata of a gamecore object (nil for UID 0).
	void PushObject(lua_State* L, VPInterface::uint64 uid);
	//! The UID of the gamecore object at idx; 0 if it is something else. The object may be gone.
	VPInterface::uint64 ToUID(lua_State* L, int idx);
	//! Raises the Lua error for an argument at idx that is not a living object of the type (IScriptApiCollector::addGameCoreType).
	void RaiseObjectError(lua_State* L, int idx, const char* typeName);

	// LegacyLuaSupport.cpp
	namespace LuaVp {
		void* luaVp_pushCreateUIDObject(lua_State* L, size_t size, VPInterface::uint32 index, VPInterface::int32 typeTag);
		void* luaVp_tryPushUIDObject(lua_State* L, VPInterface::uint32 index);
		//! Pops the function table on top of the stack and registers it as the __index of typeTag's metatable
		void luaVp_registerMetatable(lua_State* L, VPInterface::int32 typeTag, const char* hint = NULL);
		void luaVp_applyMetatable(lua_State* L, int idx, VPInterface::int32 typeTag);
		//! Whether typeTag was registered with this hint
		bool luaVp_hasHint(lua_State* L, VPInterface::int32 typeTag, const char* hint);
	}
}

#endif
