#pragma once
#ifndef INCLUDED_VP_VERSION
#define INCLUDED_VP_VERSION

// The version of the interface: of all headers in this folder together. Both sides are built with it. The engine passes
// its own to isGameCoreInterfaceCompatible (VPCore.h) before it calls getGameCore.
//
// It stays 1 until the interface is final: until then both sides are always built together. From then on:
// Raise it with every change to a function table (also a new function at its end: the other side may call it), to a
// signature, a struct layout or an enum value, and when one of them gets another meaning.
//
// It includes !VPConstants.h, so a file that includes it cannot include the legacy CvDLLUtilDefines.h too.

#include "!VPBasicTypes.h"
#include "!VPConstants.h"
#include "!VPGameObjects.h"
#include "!VPScriptEvents.h"
#include "!VPScripting.h"
#include "!VPSettings.h"
#include "VPCoreGame.h"
#include "VPCoreNetwork.h"
#include "VPCoreUnit.h"
#include "VPCoreWorldBuilder.h"
#include "VPEngineBinaryPatches.h"
#include "VPEngineGameplayEvents.h"
#include "VPEngineUserInterface.h"
#include "VPEngineWorldBuilder.h"

static const VPInterface::uint32 VP_INTERFACE_VERSION = 1;

//! One number for how this side was built: the number of civilizations (MOD_GLOBAL_MAX_MAJOR_CIVS) and the sizes of all
//! structs with a size assert (VP_ASSERT_SIZE). It finds a struct whose size changed when the author forgot to raise the
//! version; it does not find fields that changed places. Add new structs at the end.
//! It is the same in a 32-bit and a 64-bit build of the same headers: it takes the 32-bit sizes, and the size asserts
//! make sure that every build has the sizes that belong to them.
inline VPInterface::uint32 getInterfaceBuildNumber() {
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
		EventStreamStats_SIZE_32
	};
	VPInterface::uint32 result = 0;
	for(size_t i = 0; i < sizeof(values) / sizeof(values[0]); ++i)
		result = result * 31 + (VPInterface::uint32)values[i];
	return result;
}

#endif
