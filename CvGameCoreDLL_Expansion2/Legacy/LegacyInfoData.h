#pragma once
#ifndef INCLUDED_LEGACY_INFO_DATA
#define INCLUDED_LEGACY_INFO_DATA

// Database columns that only the exe wants, through its info interfaces. The gamecore does not load them.
namespace Legacy
{
	//! Reads all of them from the game database. Together with IGamecore::cacheGameData; no other thread may ask
	//! meanwhile.
	void cacheInfoData();

	enum SoundscapeTable { SOUNDSCAPE_TERRAINS, SOUNDSCAPE_FEATURES, SOUNDSCAPE_IMPROVEMENTS, NUM_SOUNDSCAPE_TABLES };
	//! World soundscape of a row of the table, as the id of the exe's audio script; -1 for none.
	int soundscape(SoundscapeTable table, int id);

	//! Row of Colors; all 0 if there is none. Valid until the next cacheInfoData.
	const CvColorA& color(int id);

	//! How a unit type is animated when moving numHexes plots (MovementRates, for 1 plot and up; numHexes is a 0-based
	//! index and is limited to the range).
	UnitMoveRate moveRate(int unitType, int numHexes);
}

#endif
