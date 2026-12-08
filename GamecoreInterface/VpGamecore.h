#pragma once
#ifndef INCLUDED_VP_GAMECORE
#define INCLUDED_VP_GAMECORE

#include "VpEngine.h"

struct IGamecore {
	//! Must be called exactly once immediately after the gamecore dll has been loaded.
	virtual void oneTimeInit(IEngine* engine) = 0;
};

#ifdef FXS_IS_DLL
//! The only export in the new interface. Link using GetProcAddress!
extern "C" __declspec(dllexport) IGamecore* getGamecore();
#endif

#endif