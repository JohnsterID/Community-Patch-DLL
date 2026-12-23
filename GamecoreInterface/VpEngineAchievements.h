#pragma once
#ifndef INCLUDED_VP_ENGINE_ACHIEVEMENTS
#define INCLUDED_VP_ENGINE_ACHIEVEMENTS

// DRAFT for review.
//
// IEngineAchievements: achievements, Steam stats and leaderboards.
// Optional: the engine may provide none (the IEngine getter returns NULL). The gamecore then uses a stand-in of its own
// whose isPresent() is false, whose methods do nothing and whose getters return the neutral value given (nothing
// unlocked, every stat query fails).
// Reached through IEngine::get*(), queried in oneTimeInit. Valid from then until the dll is unloaded; gamecore
// thread.

#include "!VpBasicTypes.h"

struct IEngineAchievements {
	//! true for the engine's implementation, false for the gamecore's stand-in. Lets call sites skip preparing
	//! expensive arguments (texts, paths, combat data) when nothing would receive them.
	virtual bool isPresent() = 0;

	// Achievements (EAchievement)
	virtual void unlockAchievement(VpInterface::int32 achievement) = 0;
	virtual bool isAchievementUnlocked(VpInterface::int32 achievement) = 0;

	// Stats (ESteamStat). false: the stat is unavailable.
	virtual bool getSteamStat(VpInterface::int32 stat, VpInterface::int32* value) = 0;
	virtual bool setSteamStat(VpInterface::int32 stat, VpInterface::int32 value) = 0;
	virtual bool incrementSteamStat(VpInterface::int32 stat) = 0;
	//! Increments stat and unlocks achievement once the stat reaches threshold.
	virtual bool incrementSteamStatAndUnlock(VpInterface::int32 stat, VpInterface::int32 threshold,
		VpInterface::int32 achievement) = 0;

	// End of game
	virtual bool recordVictoryInformation(VpInterface::int32 score) = 0;
	virtual bool recordLeaderboardScore(VpInterface::int32 score) = 0;
};

#endif
