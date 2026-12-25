#pragma once
#ifndef INCLUDED_VP_ENGINE_BINARY_PATCHES
#define INCLUDED_VP_ENGINE_BINARY_PATCHES

// DRAFT for review.
//
// IEngineBinaryPatches: fixes and queries that reach into the engine past its own interfaces.
// Optional: the engine may provide none (the IEngine getter returns NULL). The gamecore then uses a stand-in of its own
// whose isPresent() is false and which refuses everything with REASON_UNSUPPORTED_EXE. An engine that is present may
// still refuse single features, so always check the result.
// Every can*/try* returns a BinaryPatch::Reason: can* only checks, try* checks and acts.
// Reached through IEngine::get*(), queried in oneTimeInit. Valid from then until the dll is unloaded. Any thread:
// features that must not run on the gamecore thread refuse there with REASON_NOT_UI_THREAD.

#include "!VPBasicTypes.h"
#include "!VPGameObjects.h"

namespace BinaryPatch {
	//! Why a can*/try* refused.
	enum Reason {
		REASON_OK,
		REASON_BIN_HOOKS_OFF,
		REASON_UNSUPPORTED_EXE,
		REASON_NOT_NETWORK_GAME,
		REASON_NOT_HOST,
		REASON_UNAVAILABLE,
		REASON_NOT_UI_THREAD,
		REASON_WRONG_EVENT_CHANNEL,
		REASON_NOT_MULTIPLAYER,
		REASON_TUNER_OFF,
		REASON_ALREADY_ENABLED,
		REASON_PENDING,
		REASON_NOT_IMPLEMENTED,
		REASON_BUSY,
		NUM_REASONS
	};
}

//! The engine's stream of events to the graphics ("LocalMachineEventStream" in its debug info), in bytes.
struct EventStreamStats {
	VPInterface::uint32 swapCounter;      //!< The low bit picks the buffer being written
	VPInterface::uint32 publishedSize[2]; //!< Per buffer
	VPInterface::uint32 bufferCapacity;
	VPInterface::uint32 maxPublishedSize;
};
VP_ASSERT_SIZE(EventStreamStats, 20, 20);

struct IEngineBinaryPatches {
	//! true for the engine's implementation, false for the gamecore's stand-in.
	virtual bool isPresent() = 0;

	//! The running engine build: "DX11", "DX9", "Tablet" or "Unknown". Static text.
	virtual const char* getBuildName() = 0;
	//! The name of a BinaryPatch::Reason, as scripts receive it (e.g. "not_host"). Static text.
	virtual const char* getReasonName(VPInterface::int32 reason) = 0;

	// Multiplayer
	//! Schedules a resync of all clients. Host only.
	virtual VPInterface::int32 canScheduleResync() = 0;
	virtual VPInterface::int32 tryScheduleResync() = 0;
	//! Opens the FireTuner port in a multiplayer game and announces it in the chat.
	virtual VPInterface::int32 canEnableTunerInMultiplayer() = 0;
	virtual VPInterface::int32 tryEnableTunerInMultiplayer() = 0;

	// User interface
	//! Turns the engine's own yield icons off.
	virtual VPInterface::int32 canDisableEngineYieldIconManager() = 0;
	virtual VPInterface::int32 tryDisableEngineYieldIconManager() = 0;
	//! Enlarges the buffers of the engine's UI drawing commands. REASON_PENDING: call again in a later frame.
	virtual VPInterface::int32 canGrowUICommandStream() = 0;
	virtual VPInterface::int32 tryGrowUICommandStream() = 0;
	//! used and capacity (bytes) are only written with REASON_OK.
	virtual VPInterface::int32 canGetUICommandStreamUsage() = 0;
	virtual VPInterface::int32 tryGetUICommandStreamUsage(VPInterface::uint32* used, VPInterface::uint32* capacity) = 0;

	// Graphics
	//! Cheap enough for every frame; a refusal is not logged. stats is only written with REASON_OK.
	virtual VPInterface::int32 tryReadEventStreamStats(EventStreamStats* stats) = 0;
	//! Removes a Palace model the engine kept in a city that no longer has the building. Only for a city without any
	//! building at the Palace's display position (32): the engine does not check that. REASON_OK: nothing (more) to do.
	//! REASON_BUSY: the engine is not taking changes now, try again later.
	virtual VPInterface::int32 canRepairCityArt() = 0;
	virtual VPInterface::int32 tryRepairCityArt(CityHandle city) = 0;
};

#endif
