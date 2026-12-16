#include "CvGameCoreDLLPCH.h"
#define I_NEED_LEGACY_ACCESS
#include "lua.hpp"
#include "ICvDLLScriptSystem.h"
#include "LegacyScripting.h"
#include "LegacyLogging.h"
#include "../../Lua/CvLuaHost.h"
#include "VpGamecore.h"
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
		ICvEngineScriptSystem1* pkScriptSystem = gDLL->GetScriptSystem();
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

void LegacyLuaState::setGlobalFunction(const char* name, ScriptFunction function, VpInterface::uint32 info)
{
	if(name == NULL || function == NULL || !lua_checkstack(L, 4))
		return;
	LuaSupport::PushFunction(L, getGamecore()->getScriptApi(), function, info);
	lua_setglobal(L, name);
}

void LegacyLuaState::release()
{
	if(!owned)
		return;
	if(ICvEngineScriptSystem1* pkScriptSystem = gDLL->GetScriptSystem())
		pkScriptSystem->FreeLuaThread(L);
	delete this;
}

IRemoteLuaState* legacyCreateRemoteLuaState(const char* name)
{
	ICvEngineScriptSystem1* pkScriptSystem = gDLL->GetScriptSystem();
	if(pkScriptSystem == NULL)
		return NULL;
	lua_State* L = pkScriptSystem->CreateLuaThread(name ? name : "Gamecore");
	if(L == NULL)
		return NULL;
	return new LegacyLuaState(L, true);
}
