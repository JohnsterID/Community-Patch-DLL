#include "CvGameCoreDLLPCH.h"
// Add every function registered here to LuaCATS/Exe.d.lua as well.
#include "!CvLuaApi.h"
#include "!VpScriptingSupport.h"

namespace
{
//! Pushes `ok` and, when refused, the reason name. Returns the number pushed.
int PushResult(lua_State* L, VpInterface::int32 iReason)
{
	lua_pushboolean(L, iReason == BinaryPatch::REASON_OK);

	if (iReason == BinaryPatch::REASON_OK)
	{
		return 1;
	}

	lua_pushstring(L, gBinaryPatches->getReasonName(iReason));

	return 2;
}
} // namespace

namespace CvLuaExe {

//------------------------------------------------------------------------------
static int lGetBuildName(lua_State* L)
{
	lua_pushstring(L, gBinaryPatches->getBuildName());
	return 1;
}

static int lCanScheduleResync(lua_State* L)
{
	return PushResult(L, gBinaryPatches->canScheduleResync());
}

static int lTryScheduleResync(lua_State* L)
{
	return PushResult(L, gBinaryPatches->tryScheduleResync());
}

static int lCanDisableEngineYieldIconManager(lua_State* L)
{
	return PushResult(L, gBinaryPatches->canDisableEngineYieldIconManager());
}

static int lTryDisableEngineYieldIconManager(lua_State* L)
{
	return PushResult(L, gBinaryPatches->tryDisableEngineYieldIconManager());
}

static int lCanEnableTunerInMultiplayer(lua_State* L)
{
	return PushResult(L, gBinaryPatches->canEnableTunerInMultiplayer());
}

static int lTryEnableTunerInMultiplayer(lua_State* L)
{
	return PushResult(L, gBinaryPatches->tryEnableTunerInMultiplayer());
}

static int lCanGrowUICommandStream(lua_State* L)
{
	return PushResult(L, gBinaryPatches->canGrowUICommandStream());
}

static int lTryGrowUICommandStream(lua_State* L)
{
	return PushResult(L, gBinaryPatches->tryGrowUICommandStream());
}

static int lCanGetUICommandStreamUsage(lua_State* L)
{
	return PushResult(L, gBinaryPatches->canGetUICommandStreamUsage());
}

static int lTryGetUICommandStreamUsage(lua_State* L)
{
	VpInterface::uint32 uiUsed = 0;
	VpInterface::uint32 uiCapacity = 0;
	const VpInterface::int32 iReason =
		gBinaryPatches->tryGetUICommandStreamUsage(&uiUsed, &uiCapacity);

	if (iReason != BinaryPatch::REASON_OK)
	{
		return PushResult(L, iReason);
	}

	lua_pushboolean(L, true);
	ScriptCall::Record usage = L->pushCreateRecord(2);
	usage.setField("used", ScriptValue::integer(uiUsed));
	usage.setField("capacity", ScriptValue::integer(uiCapacity));

	return 2;
}

//------------------------------------------------------------------------------
static void RegisterExe(IScriptApiCollector* coll)
{
	IScriptApiTable& exe = *coll->addGamecoreUtility("Exe");
	exe.addFunction("GetBuildName", lGetBuildName);
	exe.addFunction("CanScheduleResync", lCanScheduleResync);
	exe.addFunction("TryScheduleResync", lTryScheduleResync);
	exe.addFunction("CanDisableEngineYieldIconManager", lCanDisableEngineYieldIconManager);
	exe.addFunction("TryDisableEngineYieldIconManager", lTryDisableEngineYieldIconManager);
	exe.addFunction("CanEnableTunerInMultiplayer", lCanEnableTunerInMultiplayer);
	exe.addFunction("TryEnableTunerInMultiplayer", lTryEnableTunerInMultiplayer);
	exe.addFunction("CanGrowUICommandStream", lCanGrowUICommandStream);
	exe.addFunction("TryGrowUICommandStream", lTryGrowUICommandStream);
	exe.addFunction("CanGetUICommandStreamUsage", lCanGetUICommandStreamUsage);
	exe.addFunction("TryGetUICommandStreamUsage", lTryGetUICommandStreamUsage);
}

REGISTER_SCRIPTING_LIBRARY(Exe, RegisterExe);

} // namespace CvLuaExe
