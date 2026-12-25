#pragma once
#ifndef INCLUDED_LEGACY_SCRIPTING
#define INCLUDED_LEGACY_SCRIPTING

#include "VPEngineScripting.h"

typedef struct lua_State lua_State;

// The scripting part of the legacy engine: Lua states of the exe's script system (ICvEngineScriptSystem1).

//! An exe Lua state as an IRemoteLuaState. Owned: a thread of the exe's script system, freed by release() (which also
//! deletes the object). Borrowed: a state the exe passed into an inbound call; the boundary keeps the object (usually
//! on its stack) for the duration of the call, and release() does nothing.
class LegacyLuaState : public IRemoteLuaState {
public:
	LegacyLuaState(lua_State* L, bool owned) : L(L), owned(owned) {}
	~LegacyLuaState() {}

	virtual bool runCommand(const char* code);
	virtual bool runScript(const char* filename);
	virtual void setGlobalFunction(const char* name, ScriptFunction function, VPInterface::uint32 info);
	virtual void release();

private:
	LegacyLuaState(const LegacyLuaState&);
	LegacyLuaState& operator=(const LegacyLuaState&);

	lua_State* L;
	bool owned;
};

IRemoteLuaState* legacyCreateRemoteLuaState(const char* name);

//! IEngine::fireScriptEvent: the exe's GameEvents, called by the event's name.
bool legacyFireScriptEvent(VPInterface::uint32 eventId, const ScriptValue* args, VPInterface::int32 argCount, ScriptValue* result);

#endif
