#include "LegacyPCH.h"
#include "LegacyExe.h"
#include "lua.hpp"
#include "ICvDLLScriptSystem.h"
#include "LegacyScripting.h"
#include "LegacyLogging.h"
#include "LegacyLuaHost.h"
#include "LegacyCore.h"
#include <string.h>

// Every chunk runs protected (CallCFunction), like the exe-driven map scripts always did: a script error is reported
// by the exe's script system and ends only that chunk.

namespace
{
	struct ChunkArgs
	{
		ICvEngineScriptSystem1* pkScriptSystem;
		const char* szCode;     // runCommand: the code
		const char* szFilename; // runScript: the file
		bool bSuccess;
	};

	int runChunk(lua_State* L)
	{
		ChunkArgs* pArgs = static_cast<ChunkArgs*>(lua_touserdata(L, 1));
		if(pArgs->szFilename)
		{
			pArgs->bSuccess = pArgs->pkScriptSystem->LoadFile(L, pArgs->szFilename);
			return 0;
		}
		if(luaL_loadbuffer(L, pArgs->szCode, strlen(pArgs->szCode), "=(gamecore command)") != 0)
		{
			const char* szError = lua_tostring(L, -1);
			legacyLog("Lua.log", szError ? szError : "A gamecore command does not compile", 0);
			return 0;
		}
		pArgs->bSuccess = pArgs->pkScriptSystem->CallFunction(L, 0, 0);
		return 0;
	}

	bool runProtected(lua_State* L, const char* szCode, const char* szFilename)
	{
		ICvEngineScriptSystem1* pkScriptSystem = Legacy::exe()->GetScriptSystem();
		if(pkScriptSystem == NULL || L == NULL)
			return false;
		ChunkArgs kArgs = { pkScriptSystem, szCode, szFilename, false };
		const bool bCalled = pkScriptSystem->CallCFunction(L, runChunk, &kArgs);
		return bCalled && kArgs.bSuccess;
	}
}

bool LegacyLuaState::runCommand(const char* code)
{
	return code != NULL && runProtected(L, code, NULL);
}

bool LegacyLuaState::runScript(const char* filename)
{
	return filename != NULL && runProtected(L, NULL, filename);
}

void LegacyLuaState::setGlobalFunction(const char* name, ScriptFunction function, VPInterface::uint32 info)
{
	if(name == NULL || function == NULL || !lua_checkstack(L, 4))
		return;
	LuaSupport::PushFunction(L, getGameCore()->getScriptApi(), function, info);
	lua_setglobal(L, name);
}

void LegacyLuaState::release()
{
	if(!owned)
		return;
	if(ICvEngineScriptSystem1* pkScriptSystem = Legacy::exe()->GetScriptSystem())
		pkScriptSystem->FreeLuaThread(L);
	delete this;
}

IRemoteLuaState* legacyCreateRemoteLuaState(const char* name)
{
	ICvEngineScriptSystem1* pkScriptSystem = Legacy::exe()->GetScriptSystem();
	if(pkScriptSystem == NULL)
		return NULL;
	lua_State* L = pkScriptSystem->CreateLuaThread(name ? name : "Gamecore");
	if(L == NULL)
		return NULL;
	return new LegacyLuaState(L, true);
}

// ---------------------------------------------------------------------------------------------------------------------
// Script events: the exe's GameEvents, called by name

bool legacyFireScriptEvent(VPInterface::uint32 eventId, const ScriptValue* args, VPInterface::int32 argCount, ScriptValue* result)
{
	// The gamecore's static objects are destroyed while Windows unloads its dll (the support positions of the tactical AI
	// hold plots, and releasing a plot's scripting UID fires an event). The exe is still there then, but Lua no longer
	// needs to be told, and nothing may call into the exe from there.
	if(getGameCore() == NULL)
		return false;

	// The registry never changes while the dll is loaded
	static const ScriptEventDesc* s_events = NULL;
	static VPInterface::uint32 s_eventCount = 0;
	if(s_events == NULL)
		s_events = getGameCore()->getScriptEvents(&s_eventCount);
	if(eventId >= s_eventCount)
		return false;
	const ScriptEventDesc& desc = s_events[eventId];

	ICvEngineScriptSystem1* pkScriptSystem = Legacy::exe()->GetScriptSystem();
	if(pkScriptSystem == NULL)
		return false;

	ICvEngineScriptSystemArgs1* pkArgs = pkScriptSystem->CreateArgs();
	for(VPInterface::int32 i = 0; i < argCount; ++i)
	{
		const ScriptValue& value = args[i];
		switch(value.type)
		{
		case ScriptType::Boolean: pkArgs->Push(value.i != 0); break;
		case ScriptType::Integer: pkArgs->Push((int)value.i); break;
		case ScriptType::Number:  pkArgs->Push((float)value.n); break;
		case ScriptType::String:  pkArgs->Push(value.text, value.tag); break;
		default:                  pkArgs->PushNULL(); break;
		}
	}

	// Must release the gamecore lock: if the main thread holds the Lua lock and waits for the gamecore lock, we would
	// freeze
	const bool bHadLock = Legacy::exe()->HasGameCoreLock();
	if(bHadLock)
		Legacy::exe()->ReleaseGameCoreLock();

	bool bRan = false;
	switch(desc.kind)
	{
	case ScriptEventKind::Hook:
	{
		bool bIgnored = false;
		bRan = pkScriptSystem->CallHook(desc.name, pkArgs, bIgnored);
		break;
	}
	case ScriptEventKind::TestAll:
	case ScriptEventKind::TestAny:
	{
		bool bValue = false;
		bRan = desc.kind == ScriptEventKind::TestAll
			? pkScriptSystem->CallTestAll(desc.name, pkArgs, bValue)
			: pkScriptSystem->CallTestAny(desc.name, pkArgs, bValue);
		if(bRan && result)
			*result = ScriptValue::boolean(bValue);
		break;
	}
	case ScriptEventKind::Accumulate:
	{
		int iValue = 0;
		bRan = pkScriptSystem->CallAccumulator(desc.name, pkArgs, iValue);
		if(bRan && result)
			*result = ScriptValue::integer(iValue);
		break;
	}
	}

	if(bHadLock)
		Legacy::exe()->GetGameCoreLock();
	pkScriptSystem->DestroyArgs(pkArgs);
	return bRan;
}
