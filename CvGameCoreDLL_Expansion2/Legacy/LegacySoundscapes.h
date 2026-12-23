#pragma once
#ifndef INCLUDED_LEGACY_SOUNDSCAPES
#define INCLUDED_LEGACY_SOUNDSCAPES

// The world soundscapes of the terrains, features and improvements. Only the exe wants them, through its info
// interfaces, as ids of its own audio scripts.
namespace Legacy
{
	enum SoundscapeTable { SOUNDSCAPE_TERRAINS, SOUNDSCAPE_FEATURES, SOUNDSCAPE_IMPROVEMENTS, NUM_SOUNDSCAPE_TABLES };

	//! Reads them from the game database. Together with IGamecore::cacheGameData; no other thread may ask meanwhile.
	void cacheSoundscapes();
	//! The audio script id of a row of the table; -1 for none.
	int soundscape(SoundscapeTable table, int id);
}

#endif
