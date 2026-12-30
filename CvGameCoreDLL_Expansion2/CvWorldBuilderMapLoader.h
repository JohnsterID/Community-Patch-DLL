/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#pragma once

#ifndef CIV5_WORLD_BUILDER_MAP_LOADER_H
#define CIV5_WORLD_BUILDER_MAP_LOADER_H

class VPWorldBuilderMap;
struct IRemoteLuaState;

//! The size of the loaded map and what it holds (GetCurrentMapInfo)
struct CvWorldBuilderMapInfo
{
	unsigned int uiWidth;
	unsigned int uiHeight;
	unsigned int uiPlayers;
	unsigned int uiCityStates;
	unsigned int uiMajorCivStartingPositions;
	unsigned int uiMinorCivStartingPositions;
	bool bWorldWrap;
	bool bRandomResources;

	CvWorldBuilderMapInfo() 
		: uiWidth(0)
		, uiHeight(0)
		, uiPlayers(0)
		, uiCityStates(0)
		, uiMajorCivStartingPositions(0)
		, uiMinorCivStartingPositions(0)
		, bWorldWrap(false)
		, bRandomResources(false)
	{
	}
};

//! A map file's properties for the setup screens (GetMapPreview). Texts stay valid until the next preview call.
struct CvWorldBuilderMapPreview
{
	WorldSizeTypes eMapSize;
	const char* szName;
	const char* szDescription;
	int iPlayerCount;
	int iCityStateCount;
	int iMaxTurns;
	const char* szStartEra;
	GameSpeedTypes eDefaultSpeed;
	std::vector<const char*> aszVictoryTypes; //!< the type of every victory, in VictoryTypes order
};

//! One player of a map file (GetMapPlayers)
struct CvWorldBuilderMapPlayer
{
	CivilizationTypes eCivType;
	bool bPlayable;
	HandicapTypes eDefaultHandicap;
};

class CvWorldBuilderMapLoader
{
public:

	static const CvWorldBuilderMapInfo& GetCurrentMapInfo();

	// Map Loading.  Start with preload.  Then call setup functions.
	static bool Preload(_In_z_ const wchar_t* wszFilename, bool bScenario);
	static void SetupGameOptions();
	static void SetupPlayers();
	static void SetInitialItems(bool bFirstCall);
	static bool InitMap();

	// Deprecated load function
	static bool Load(_In_z_ const wchar_t* wszFilename);

	// Map Saving
	static bool Save(_In_z_ const wchar_t* wszFilename, const char* szMapName = NULL);

	// Post-Load Utilities
	// The script utilities run in a Lua state the caller provides
	static bool LoadModData(IRemoteLuaState& kLua);
	static bool RunPostProcessScript(IRemoteLuaState& kLua);
	static void ValidateTerrain();
	static void ValidateCoast();
	static void ClearResources();
	static void ClearGoodies();

	static WorldSizeTypes GetCurrentWorldSizeType();
	static WorldSizeTypes GetWorldSizeType(const VPWorldBuilderMap& kMap);
	
	// Player slot mapping utilities
	static void ResetPlayerSlots();
	static void MapPlayerToSlot(uint uiPlayer, PlayerTypes ePlayerSlot);
	static PlayerTypes GetMapPlayerSlot(uint uiPlayer);
	static int GetMapPlayerCount();

	// Map Preview Functions
	static uint PreviewPlayableCivCount(_In_z_ const wchar_t* wszFilename);
	//! false if the map file does not load. szUTF8MapFile: the file's path.
	static bool GetMapPreview(const char* szUTF8MapFile, CvWorldBuilderMapPreview& kPreview);
	static bool GetMapPlayers(const char* szUTF8MapFile, std::vector<CvWorldBuilderMapPlayer>& aPlayers);

	// Used to place random goodies when loading a naked map (no scenario data)
	static void AddRandomItems(IRemoteLuaState& kLua);
	static void ScatterResources(IRemoteLuaState& kLua);
	static void ScatterGoodies(IRemoteLuaState& kLua);

};

#endif // CIV5_WORLD_BUILDER_MAP_LOADER_H
