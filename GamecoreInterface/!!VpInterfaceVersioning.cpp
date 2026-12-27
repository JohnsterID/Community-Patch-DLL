#pragma once

// The version of the interface: of all headers in this folder together. Both sides are built with it. The engine asks
// the gamecore for its version (getGamecoreInterfaceVersionV1), and calls getGamecore only if the two fit
// (areInterfacesCompatible).
//
// This is a .cpp that is included, by exactly one .cpp of each dll; it is not in the list of files to compile. Its
// functions are not inline, so a second file that includes it fails to link: each dll has one version, made in one
// place.
//
// VP_INTERFACE_VERSION is 0 until the interface is final: until then both sides are always built together. The first
// release is 1. From then on:
// Raise it with every change to a function table (also a new function at its end: the other side may call it), to a
// signature, a struct layout or an enum value, and when one of them gets another meaning.
//
// VP_INTERFACE_PATCH64 is for the 64-bit patch, which adds to the interface before its additions are taken over here.
// It counts the revisions of the patch on top of VP_INTERFACE_VERSION and is 0 without it. The patch only changes this
// number, never VP_INTERFACE_VERSION. When its additions are taken over, VP_INTERFACE_VERSION goes up and the patch
// starts again at 0.
//
// VP_INTERFACE_FORK is for forks that change the interface in their own way: they set a random number here and then use
// the other two numbers as they like. It is 0 in VP and in the 64-bit patch.
//
// The file that includes this one defines VP_INTERFACE_COMMIT first: the git version of its dll, a static text.
//
// It includes !VpConstants.h, so a file that includes it cannot include the legacy CvDLLUtilDefines.h too.

#ifndef VP_INTERFACE_COMMIT
#error Define VP_INTERFACE_COMMIT before including this file: the git version of the dll
#endif

#include "!VpBasicTypes.h"
#include "!VpConstants.h"
#include "!VpEnums.h"
#include "!VpGameObjects.h"
#include "!VpScripting.h"
#include "!VpSettings.h"
#include "!VpWorldBuilderMap.h"
#include "VpCoreGame.h"
#include "VpCoreNetwork.h"
#include "VpCoreUnit.h"
#include "VpCoreWorldBuilder.h"
#include "VpEngineBinaryPatches.h"
#include "VpEngineFiles.h"
#include "VpEngineGameplayEvents.h"
#include "VpEngineUserInterface.h"

static const VpInterface::uint32 VP_INTERFACE_VERSION = 0;
static const VpInterface::uint32 VP_INTERFACE_PATCH64 = 0;
static const VpInterface::uint64 VP_INTERFACE_FORK = 0;
//! Shown to the player if the two sides do not fit, e.g. where to get the right files. May be NULL.
static const char* const VP_INTERFACE_MISMATCH_MESSAGE = NULL;

//! What a side was built with. V1 stands for the whole contract of this struct and of getGamecoreInterfaceVersionV1: it
//! never changes, so all fields can be read whatever the other side is. Any change, also a new field at the end, needs
//! a new struct and a new function, V2. A side that only knows the other one does not find its function and refuses.
//! This holds for the 64-bit patch and for forks too.
struct InterfaceVersionV1 {
	VpInterface::uint32 version;       //!< VP_INTERFACE_VERSION
	VpInterface::uint32 patch64;       //!< VP_INTERFACE_PATCH64
	VpInterface::uint64 interfaceHash; //!< getInterfaceHash()
	VpInterface::uint64 fork;          //!< VP_INTERFACE_FORK
	//! VP_INTERFACE_COMMIT (e.g. "Release-5.5.1-189-g34321e069"), for logs and messages only. Never NULL; static text.
	const char* commit;
	const char* mismatchMessage;       //!< VP_INTERFACE_MISMATCH_MESSAGE. May be NULL; static text, UTF-8.

	//! The version of the side that calls it.
	InterfaceVersionV1();
};
VP_ASSERT_SIZE(InterfaceVersionV1, 32, 40);

//! Can the two sides work together? Everything must be the same, also the patch: an addition of the patch and a later
//! one of the interface can have the same place in a function table. The two texts may differ.
bool areInterfacesCompatible(const InterfaceVersionV1& a, const InterfaceVersionV1& b) {
	return a.version == b.version && a.patch64 == b.patch64 && a.interfaceHash == b.interfaceHash && a.fork == b.fork;
}

//! A hash of how this side was built: the number of civilizations (MOD_GLOBAL_MAX_MAJOR_CIVS), the sizes of all
//! structs with a size assert (VP_ASSERT_SIZE) and the number of values of the enums that cross the boundary and have a
//! count. It finds a struct whose size changed or an enum that got a new value when the author forgot to raise the
//! version; it does not find fields or values that changed places, or new functions. Add new entries at the end.
//! It is the same in a 32-bit and a 64-bit build of the same headers: it takes the 32-bit sizes, and the size asserts
//! make sure that every build has the sizes that belong to them.
VpInterface::uint64 getInterfaceHash() {
	const size_t values[] = {
		MAX_MAJOR_CIVS, MAX_CIV_PLAYERS,
		UnitHandle_SIZE_32, CityHandle_SIZE_32, DealHandle_SIZE_32,
		ScriptEventDesc_SIZE_32, ScriptValue_SIZE_32, ScriptCall_SIZE_32, CoreSettings_SIZE_32,
		PathPreviewStep_SIZE_32, SyncRandomState_SIZE_32, UnitMission_SIZE_32, CombatMember_SIZE_32, CombatInfo_SIZE_32,
		PopupInfo_SIZE_32,
		WorldBuilderMapInfo_SIZE_32, WorldBuilderMapPreview_SIZE_32, WorldBuilderMapPlayer_SIZE_32,
		WbHandle_SIZE_32, WbPlotMapData_SIZE_32, WbPlotScenarioData_SIZE_32, WbUnitName_SIZE_32, WbUnit_SIZE_32,
		WbCity_SIZE_32, WbTeam_SIZE_32, WbPlayer_SIZE_32, WbModValue_SIZE_32, WbModEnum_SIZE_32, WbModField_SIZE_32,
		WbModType_SIZE_32, WbModData_SIZE_32, WbTypeGroup_SIZE_32, WbTypeDesc_SIZE_32, WbMapData_SIZE_32, WbMap_SIZE_32,
		EventStreamStats_SIZE_32,
		BATTLE_UNIT_COUNT, NUM_DIPLO_STATEMENT_TYPES, NUM_DIPLO_MESSAGE_TYPES, NUM_DIRECTION_TYPES,
		NUM_FLOWDIRECTION_TYPES, NUM_INTERFACEMODE_TYPES, NUM_INTERFACE_MESSAGE_TYPES, NUM_INTERFACE_DIRTY_BITS,
		NUM_FIXED_BUTTONPOPUP_TYPES, NUM_WORLDSIZE_TYPES, NUM_TERRAIN_TYPES, NUM_PLOT_TYPES, NUM_GAMEOPTION_TYPES,
		NUM_MPOPTION_TYPES, NUM_PLAYEROPTION_TYPES, NUM_FEATURE_TYPES, NUM_ROUTE_TYPES, NUM_CITYSIZE_TYPES,
		NUM_DOMAIN_TYPES, NUM_FOGOFWARMODE_TYPES, NUM_GAMEMODES, NUM_SLOTCLAIMS, NUM_ADVANCEDSTARTACTIONS,
		NUM_DIPLO_UI_STATES, NUM_ENDTURN_BLOCKING_TYPES, NUM_CITY_AI_FOCUS_TYPES, NUM_ACHIEVEMENTS, NUM_STEAM_STATS,
		NUM_WORLD_ANCHORS, FiraxisPackage::COUNT, FiraxisScenario::COUNT, BinaryPatch::NUM_REASONS, NUM_ENGINE_PATHS
	};
	VpInterface::uint64 result = 14695981039346656037ULL; // FNV-1a, with whole values instead of bytes
	for(size_t i = 0; i < sizeof(values) / sizeof(values[0]); ++i)
		result = (result ^ (VpInterface::uint32)values[i]) * 1099511628211ULL;
	return result;
}

InterfaceVersionV1::InterfaceVersionV1()
	: version(VP_INTERFACE_VERSION), patch64(VP_INTERFACE_PATCH64), interfaceHash(getInterfaceHash()),
	fork(VP_INTERFACE_FORK), commit(VP_INTERFACE_COMMIT), mismatchMessage(VP_INTERFACE_MISMATCH_MESSAGE) {
}

#ifdef BUILD_VP_GAMECORE
//! An export of the gamecore, like getGamecore in VpCore.h. Link using GetProcAddress!
//! Call it first: what the gamecore was built with. If it does not fit the engine's own version
//! (areInterfacesCompatible), or if this function is missing, the engine must not call getGamecore. Never NULL; valid
//! until the dll is unloaded. The function and its struct never change: a change gets a new name, V2.
extern "C" __declspec(dllexport) const InterfaceVersionV1* getGamecoreInterfaceVersionV1() {
	static const InterfaceVersionV1 version;
	return &version;
}
#endif
