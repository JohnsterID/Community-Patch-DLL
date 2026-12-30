#include "LegacyPCH.h"
#include "LegacyExe.h"
#include "LegacyServices.h"
#include "LegacyCore.h"
#include "CvExe.h"

namespace
{
	//! Scripts can call these from any thread (GameEvents hooks run on the gamecore thread), but they are for the UI thread.
	vp_int32 onUIThread(Exe::Reason (*pfnCall)())
	{
		return Legacy::exe()->IsGameCoreThread() ? Exe::REASON_NOT_UI_THREAD : pfnCall();
	}

	//! On the binding to the exe's own addresses (Exe/CvExe.h).
	struct LegacyBinaryPatches : IEngineBinaryPatches
	{
		bool isPresent() { return true; }

		const char* getBuildName() { return Exe::GetBuildName(); }
		const char* getReasonName(vp_int32 reason) { return Exe::GetReasonName((Exe::Reason)reason); }

		// Multiplayer
		vp_int32 canScheduleResync() { return onUIThread(Exe::CanScheduleResync); }
		vp_int32 tryScheduleResync() { return onUIThread(Exe::TryScheduleResync); }
		vp_int32 canEnableTunerInMultiplayer() { return onUIThread(Exe::CanEnableTunerInMultiplayer); }
		vp_int32 tryEnableTunerInMultiplayer() { return onUIThread(Exe::TryEnableTunerInMultiplayer); }

		// User interface
		vp_int32 canDisableEngineYieldIconManager() { return onUIThread(Exe::CanDisableEngineYieldIconManager); }
		vp_int32 tryDisableEngineYieldIconManager() { return onUIThread(Exe::TryDisableEngineYieldIconManager); }
		vp_int32 canGrowUICommandStream() { return onUIThread(Exe::CanGrowUICommandStream); }
		vp_int32 tryGrowUICommandStream() { return onUIThread(Exe::TryGrowUICommandStream); }
		vp_int32 canGetUICommandStreamUsage() { return onUIThread(Exe::CanGetUICommandStreamUsage); }
		vp_int32 tryGetUICommandStreamUsage(vp_uint32* used, vp_uint32* capacity)
		{
			if (Legacy::exe()->IsGameCoreThread())
				return Exe::REASON_NOT_UI_THREAD;

			unsigned int uiUsed = 0;
			unsigned int uiCapacity = 0;
			const Exe::Reason eReason = Exe::TryGetUICommandStreamUsage(uiUsed, uiCapacity);
			if (eReason == Exe::REASON_OK)
			{
				*used = uiUsed;
				*capacity = uiCapacity;
			}
			return eReason;
		}

		// Graphics
		vp_int32 tryReadEventStreamStats(EventStreamStats* stats)
		{
			Exe::LocalMachineEventStreamStats kStats;
			const Exe::Reason eReason = Exe::TryReadLocalMachineEventStreamStats(kStats);
			if (eReason == Exe::REASON_OK)
			{
				stats->swapCounter = kStats.dwSwapCounter;
				stats->publishedSize[0] = kStats.adwPublishedSize[0];
				stats->publishedSize[1] = kStats.adwPublishedSize[1];
				stats->bufferCapacity = kStats.dwBufferCapacity;
				stats->maxPublishedSize = kStats.dwMaxPublishedSize;
			}
			return eReason;
		}
		vp_int32 canRepairCityArt() { return Exe::CanRepairCityArt(); }
		vp_int32 tryRepairCityArt(CityHandle city)
		{
			const ICity* pCity = Legacy::game()->resolveCity(city);
			return pCity ? Exe::TryRepairCityArt(*pCity) : Exe::REASON_UNAVAILABLE;
		}
	};
}

IEngineBinaryPatches* legacyBinaryPatches()
{
	static LegacyBinaryPatches s_binaryPatches; // function-local: constructed on the first query, also during static init
	return &s_binaryPatches;
}
