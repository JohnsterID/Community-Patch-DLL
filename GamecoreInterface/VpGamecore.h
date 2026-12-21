#pragma once
#ifndef INCLUDED_VP_GAMECORE
#define INCLUDED_VP_GAMECORE

#include "VpEngine.h"
#include "VpScripting.h"
#include "VpScriptEvents.h"

struct IGamecore {
	//! Must be called exactly once immediately after the gamecore dll has been loaded.
	virtual void oneTimeInit(IEngine* engine) = 0;
	//! The scripting API (VpScripting.h). Valid from oneTimeInit until the dll is unloaded.
	virtual IScriptApi* getScriptApi() = 0;
	//! The registry of all script events the gamecore fires (VpScriptEvents.h): *count entries, indexed by event id.
	//! Valid from oneTimeInit until the dll is unloaded; it never changes in between.
	virtual const ScriptEventDesc* getScriptEvents(VpInterface::uint32* count) = 0;
};

#ifdef FXS_IS_DLL
//! The only export in the new interface. Link using GetProcAddress!
extern "C" __declspec(dllexport) IGamecore* getGamecore();
#endif

#endif