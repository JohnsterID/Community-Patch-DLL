#pragma once
#ifndef INCLUDED_VP_CORE_WORLD_BUILDER
#define INCLUDED_VP_CORE_WORLD_BUILDER

// DRAFT for review.
//
// IWorldBuilderMaps: maps made with the World Builder. Reads a map file and sets up the pregame settings from it. The
// map itself is built by IGameSetup::initPlayersAndMap, if the pregame map script is a World Builder map.
//
// The functions change the pregame settings or the loaded map: call them only while no game is running, one thread at a
// time. Reading the file: IEngine::loadWbMap (VPEngineWorldBuilder.h).

#include "!VPArray.h"
#include "!VPBasicTypes.h"

//! The size of the loaded map and what it holds.
struct WorldBuilderMapInfo {
	VPInterface::uint32 width;
	VPInterface::uint32 height;
	VPInterface::uint32 players;
	VPInterface::uint32 cityStates;
	VPInterface::uint32 majorCivStartingPositions;
	VPInterface::uint32 minorCivStartingPositions;
	VPInterface::int32 worldSize;                 //!< WorldSizeTypes
	bool wrapX;
	bool randomResources;
	VPInterface::uint8 reserved[2];               //!< 0
};
VP_ASSERT_SIZE(WorldBuilderMapInfo, 32, 32);

//! What a setup screen shows about a map file. The texts (UTF-8) stay valid until the next call to a function of
//! IWorldBuilderMaps.
struct WorldBuilderMapPreview {
	const char* name;
	const char* description;
	const char* startEra;            //!< the era's type
	ConstArray<const char*> victoryTypes; //!< the type of every victory, in VictoryTypes order
	VPInterface::int32 mapSize;                   //!< WorldSizeTypes
	VPInterface::int32 playerCount;
	VPInterface::int32 cityStateCount;
	VPInterface::int32 maxTurns;
	VPInterface::int32 defaultSpeed;              //!< GameSpeedTypes
	VPInterface::int32 reserved;                  //!< 0
};
VP_ASSERT_SIZE(WorldBuilderMapPreview, 44, 64);

//! One player of a map file.
struct WorldBuilderMapPlayer {
	VPInterface::int32 civilization;              //!< CivilizationTypes
	VPInterface::int32 defaultHandicap;           //!< HandicapTypes
	VPInterface::int32 playable;                  //!< 0 or 1
};
VP_ASSERT_SIZE(WorldBuilderMapPlayer, 12, 12);

struct IRemoteLuaState;

struct IWorldBuilderMaps {
	// A look into a map file, without loading it. mapFile: UTF-8.
	//! false: the file cannot be read.
	virtual bool getMapPreview(const char* mapFile, WorldBuilderMapPreview* preview) = 0;
	//! Fills players as far as it reaches; returns how many the map has, -1 if the file cannot be read.
	virtual VPInterface::int32 getMapPlayers(const char* mapFile, const Array<WorldBuilderMapPlayer>& players) = 0;

	// Load a map, then set up the pregame settings from it.
	//! scenario: also the scenario data. false: the file cannot be read.
	virtual bool preload(const wchar_t* filename, bool scenario) = 0;
	virtual void setupGameOptions() = 0;
	virtual void setupPlayers() = 0;

	// The loaded map
	virtual void getCurrentMapInfo(WorldBuilderMapInfo* info) const = 0;
	virtual VPInterface::int32 getMapPlayerCount() const = 0;
	//! The player slot (PlayerTypes) that the map's player number mapPlayer goes to; NO_PLAYER: none.
	virtual VPInterface::int32 getMapPlayerSlot(VPInterface::uint32 mapPlayer) const = 0;
	virtual void mapPlayerToSlot(VPInterface::uint32 mapPlayer, VPInterface::int32 player) = 0;
	//! Back to: every player of the map in the slot with their number.
	virtual void resetPlayerSlots() = 0;

	// For the World Builder's own tools, which change a map file without a game: load it (preload), remove what is to
	// be placed anew, build the map (IGameSetup::initMap with the size of the loaded map, then initMap), scatter, save.
	virtual void clearResources() = 0; //!< from the loaded map
	virtual void clearGoodies() = 0;   //!< from the loaded map
	//! Fills the game's map with the loaded one; both must have the same size. false: failed.
	virtual bool initMap() = 0;
	//! Runs a map script on the game's map, which must be empty (IGameSetup::initMapFromPregame). mapScript: UTF-8.
	virtual void generateRandomMap(const char* mapScript) = 0;
	//! Place resources or goody huts on the game's map at random. They run WorldBuilderRandomItems.lua in scripts.
	virtual void scatterResources(IRemoteLuaState* scripts) = 0;
	virtual void scatterGoodies(IRemoteLuaState* scripts) = 0;
	//! Writes the game's map to a file; it becomes the loaded map. mapName: UTF-8, NULL: the name of the file. false:
	//! failed.
	virtual bool save(const wchar_t* filename, const char* mapName) = 0;
};

#endif
