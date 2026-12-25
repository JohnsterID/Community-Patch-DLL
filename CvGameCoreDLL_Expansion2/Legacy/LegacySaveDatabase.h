#pragma once
#ifndef INCLUDED_LEGACY_SAVE_DATABASE
#define INCLUDED_LEGACY_SAVE_DATABASE

#include "!VpBasicTypes.h"

// The saved game database: Civ5SavedGameDatabase.db in the cache folder, where mods keep values that belong to the running
// game (Modding.OpenSaveData). The exe opens it for them, the gamecore never looks inside. A save holds the whole file
// after the game's own part (VpCoreGameSetup.h): its size in 4 bytes, then its bytes.
namespace Legacy
{
	//! Replaces the file with an empty database, for a game that starts or is about to be loaded.
	void resetSaveDatabase();
	//! Replaces the file with the one in the save.
	void readSaveDatabase(VpStreamBase* stream);
	void writeSaveDatabase(VpStreamBase* stream);
}

#endif
