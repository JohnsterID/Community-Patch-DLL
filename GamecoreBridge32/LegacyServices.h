#pragma once
#ifndef INCLUDED_LEGACY_SERVICES
#define INCLUDED_LEGACY_SERVICES

#include "VpEngine.h"

// The engine services of the legacy engine (IEngine::get*), on the exe's ICvEngineUtility4 (gDLL) and
// ICvUserInterface2. The objects exist from the start, and every call looks up the exe's interface when it is made: the
// gamecore queries the services in oneTimeInit, before the exe has handed over its user interface. The legacy engine always has a user
// interface, gameplay events and achievements.

//! The legacy engine itself, for IGamecore::oneTimeInit (LegacyBridge.cpp)
IEngine* legacyEngine();

IEngineSession* legacySession();
IEngineNetwork* legacyNetwork();
IEngineUserInterface* legacyUserInterface();
IEngineGameplayEvents* legacyGameplayEvents();
IEngineAchievements* legacyAchievements();
IEngineBinaryPatches* legacyBinaryPatches();

// The remaining small services of ICvEngineUtility4 (IEngine)
bool legacyIsModActivated(const char* modId);
bool legacyIsScenarioActive(VpInterface::int32 scenario);
bool legacyIsDLCValid(VpInterface::int32 package);
//! The GUID the exe uses for a package (FiraxisPackage); empty for -1.
GUID legacyPackageGUID(VpInterface::int32 package);
//! The FiraxisPackage of the exe's GUID; -1 for any other.
VpInterface::int32 legacyPackageFromGUID(const GUID& id);
bool legacyShouldValidateGameDatabase();
bool legacyGetEvaluatedMapScriptPath(const char* path, const Array<char>& buffer);
bool legacyGetPlayerOption(VpInterface::int32 playerOption);
bool legacyGetDone();
bool legacyTunerEverConnected();

#endif
