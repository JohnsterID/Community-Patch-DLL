#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
#include "LegacyExe.h"
#include "LegacyServices.h"

// The small services of the exe's ICvEngineUtility4 (gDLL) that sit on IEngine itself, and the achievements.

using VpInterface::int32;

bool legacyIsModActivated(const char* modId)
{
	return Legacy::exe()->IsModActivated(modId);
}

namespace
{
	// The package GUIDs, indexed by FiraxisPackage::Type
	static const GUID s_packageGUIDs[FiraxisPackage::COUNT] = {
		{ 0x293C1EE3, 0x1176, 0x44f6, { 0xAC, 0x1F, 0x59, 0x66, 0x38, 0x26, 0xDE, 0x74 } }, // DLC_01
		{ 0xB685D5DE, 0x7CCA, 0x4e75, { 0x81, 0xB4, 0x2F, 0x60, 0x75, 0x4E, 0x63, 0x30 } }, // DLC_02
		{ 0xECF7C605, 0xBA11, 0x4CAC, { 0x8D, 0x80, 0xD7, 0x13, 0x06, 0xAA, 0xC4, 0x71 } }, // DLC_03
		{ 0xB3030D39, 0xC0D8, 0x4bc7, { 0x91, 0xB1, 0x7A, 0xD1, 0xCA, 0xF5, 0x85, 0xAB } }, // DLC_04
		{ 0x112C22B2, 0x5308, 0x42b6, { 0xB7, 0x34, 0x17, 0x1C, 0xCA, 0xB3, 0x03, 0x7B } }, // DLC_05
		{ 0xBBB0D085, 0xA0B1, 0x4475, { 0xB0, 0x07, 0x3E, 0x54, 0x9C, 0xF3, 0xAD, 0xC3 } }, // DLC_06
		{ 0xEA67AED5, 0x5859, 0x4875, { 0xBF, 0x3A, 0x36, 0x0F, 0xE9, 0xE5, 0x5D, 0x1B } }, // DLC_07
		{ 0x7459BA32, 0x5764, 0x44ae, { 0x8E, 0x95, 0x01, 0xAD, 0x0E, 0x0E, 0xFD, 0x48 } }, // DLC_DELUXE
		{ 0x3F49DF54, 0x68B6, 0x44d1, { 0xA9, 0x30, 0xA1, 0x68, 0x62, 0x8F, 0xAA, 0x59 } }, // DLC_SP_MAPS
		{ 0x46EAEFFC, 0x7B1D, 0x443d, { 0xBF, 0xC8, 0xF8, 0x25, 0xDF, 0xEF, 0xB0, 0x94 } }, // DLC_SP_MAPS_2
		{ 0x4255F5F7, 0xD3AB, 0x4e55, { 0xAC, 0xEE, 0x46, 0x70, 0x08, 0x20, 0x40, 0xED } }, // DLC_SP_MAPS_3
		{ 0x0E3751A1, 0xF840, 0x4e1b, { 0x97, 0x06, 0x51, 0x9B, 0xF4, 0x84, 0xE5, 0x9D } }, // EXPANSION_1
		{ 0x6DA07636, 0x4123, 0x4018, { 0xB6, 0x43, 0x65, 0x75, 0xB4, 0xEC, 0x33, 0x6B } }, // EXPANSION_2
		{ 0x8871E748, 0x29A4, 0x4910, { 0x8C, 0x57, 0x8C, 0x99, 0xE3, 0x2D, 0x01, 0x67 } }, // SHARED
		{ 0xCBE91AF6, 0x0683, 0x4326, { 0xBC, 0x77, 0x58, 0xBB, 0x48, 0x9E, 0x50, 0x9F } }, // TABLET
	};

	bool packageGUID(int32 package, GUID& id)
	{
		if (package < 0 || package >= FiraxisPackage::COUNT)
			return false;
		id = s_packageGUIDs[package];
		return true;
	}
}

bool legacyIsDLCValid(int32 package)
{
	GUID guid;
	return packageGUID(package, guid) && Legacy::exe()->IsDLCValid(guid);
}

GUID legacyPackageGUID(int32 package)
{
	GUID guid;
	if (!packageGUID(package, guid))
		memset(&guid, 0, sizeof(guid));
	return guid;
}

int32 legacyPackageFromGUID(const GUID& id)
{
	for (int32 i = 0; i < FiraxisPackage::COUNT; ++i)
	{
		GUID guid;
		if (packageGUID(i, guid) && memcmp(&guid, &id, sizeof(GUID)) == 0)
			return i;
	}
	return -1;
}

bool legacyShouldValidateGameDatabase()
{
	return Legacy::exe()->ShouldValidateGameDatabase();
}

bool legacyGetEvaluatedMapScriptPath(const char* path, const Array<char>& buffer)
{
	if (buffer.count == 0)
		return false;
	buffer[0] = '\0';
	return Legacy::exe()->GetEvaluatedMapScriptPath(path, buffer.data, buffer.count);
}

bool legacyGetPlayerOption(int32 playerOption)
{
	return Legacy::exe()->getPlayerOption((PlayerOptionTypes)playerOption);
}

bool legacyGetDone()
{
	// The exe is gone while the dll is being unloaded
	return Legacy::exe() == NULL || Legacy::exe()->GetDone();
}

bool legacyTunerEverConnected()
{
	return Legacy::exe()->TunerEverConnected();
}

namespace
{
	struct LegacyAchievements : IEngineAchievements
	{
		bool isPresent() { return true; }

		void unlockAchievement(int32 achievement) { Legacy::exe()->UnlockAchievement((EAchievement)achievement); }
		bool isAchievementUnlocked(int32 achievement) { return Legacy::exe()->IsAchievementUnlocked((EAchievement)achievement); }

		bool getSteamStat(int32 stat, int32* value) { return Legacy::exe()->GetSteamStat((ESteamStat)stat, value); }
		bool setSteamStat(int32 stat, int32 value) { return Legacy::exe()->SetSteamStat((ESteamStat)stat, value); }
		bool incrementSteamStat(int32 stat) { return Legacy::exe()->IncrementSteamStat((ESteamStat)stat); }
		bool incrementSteamStatAndUnlock(int32 stat, int32 threshold, int32 achievement)
		{
			return Legacy::exe()->IncrementSteamStatAndUnlock((ESteamStat)stat, threshold, (EAchievement)achievement);
		}

		bool recordVictoryInformation(int32 score) { return Legacy::exe()->RecordVictoryInformation(score); }
		bool recordLeaderboardScore(int32 score) { return Legacy::exe()->RecordLeaderboardScore(score); }
	};
}

IEngineAchievements* legacyAchievements()
{
	static LegacyAchievements s_achievements; // function-local: constructed on the first query, also during static init
	return &s_achievements;
}
