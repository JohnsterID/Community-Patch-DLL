#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
#include "LegacyExe.h"
#include "LegacyServices.h"
#include "LegacyCore.h"
#include "Exe/CvExe.h"

using VpInterface::int32;
using VpInterface::uint32;

namespace
{
	//! Scripts can call these from any thread (GameEvents hooks run on the gamecore thread), but they are for the UI thread.
	int32 onUIThread(Exe::Reason (*pfnCall)())
	{
		return Legacy::exe()->IsGameCoreThread() ? Exe::REASON_NOT_UI_THREAD : pfnCall();
	}

	//! On the binding to the exe's own addresses (Exe/CvExe.h).
	struct LegacyBinaryPatches : IEngineBinaryPatches
	{
		bool isPresent() { return true; }

		const char* getBuildName() { return Exe::GetBuildName(); }
		const char* getReasonName(int32 reason) { return Exe::GetReasonName((Exe::Reason)reason); }

		// Multiplayer
		int32 canScheduleResync() { return onUIThread(Exe::CanScheduleResync); }
		int32 tryScheduleResync() { return onUIThread(Exe::TryScheduleResync); }
		int32 canEnableTunerInMultiplayer() { return onUIThread(Exe::CanEnableTunerInMultiplayer); }
		int32 tryEnableTunerInMultiplayer() { return onUIThread(Exe::TryEnableTunerInMultiplayer); }

		// User interface
		int32 canDisableEngineYieldIconManager() { return onUIThread(Exe::CanDisableEngineYieldIconManager); }
		int32 tryDisableEngineYieldIconManager() { return onUIThread(Exe::TryDisableEngineYieldIconManager); }
		int32 canGrowUICommandStream() { return onUIThread(Exe::CanGrowUICommandStream); }
		int32 tryGrowUICommandStream() { return onUIThread(Exe::TryGrowUICommandStream); }
		int32 canGetUICommandStreamUsage() { return onUIThread(Exe::CanGetUICommandStreamUsage); }
		int32 tryGetUICommandStreamUsage(uint32* used, uint32* capacity)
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
		int32 tryReadEventStreamStats(EventStreamStats* stats)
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
		int32 canRepairCityArt() { return Exe::CanRepairCityArt(); }
		int32 tryRepairCityArt(CityHandle city)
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
