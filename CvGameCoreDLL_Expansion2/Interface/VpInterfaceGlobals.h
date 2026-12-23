#pragma once
#ifndef INCLUDED_VP_INTERFACE_GLOBALS
#define INCLUDED_VP_INTERFACE_GLOBALS

#include "VpEngine.h"
#include "!VpSettings.h"

//! The gamecore's one instance of the settings it shares with the engine (IGamecore::getSettings).
extern CoreSettings gSettings;

//! The engine the gamecore was handed in IGamecore::oneTimeInit.
IEngine* getEngine();
IEngine* getEngineSafe();

//! The engine services, queried in oneTimeInit. Never NULL after it: the optional ones fall back to the gamecore's
//! stand-ins (VpEngineStandIns.h), whose isPresent() is false.
IEngineSession* getEngineSession();
IEngineNetwork* getEngineNetwork();
IEngineUserInterface* getEngineUserInterface();
IEngineGameplayEvents* getEngineGameplayEvents();
IEngineAchievements* getEngineAchievements();
IEngineBinaryPatches* getEngineBinaryPatches();

#define gEngine (getEngine())
#define gEngineSafe (getEngineSafe())
#define gSession (getEngineSession())
#define gNetwork (getEngineNetwork())
#define gUI (getEngineUserInterface())
#define gEvents (getEngineGameplayEvents())
#define gAchievements (getEngineAchievements())
#define gBinaryPatches (getEngineBinaryPatches())

#endif
