/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllWorldBuilderMapLoader.h"
#include "CvDllContext.h"

#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyScripting.h"
#define I_NEED_LEGACY_ACCESS
#include "lua.hpp"


CvDllWorldBuilderMapLoader::CvDllWorldBuilderMapLoader()
{
}
//------------------------------------------------------------------------------
CvDllWorldBuilderMapLoader::~CvDllWorldBuilderMapLoader()
{
}
//------------------------------------------------------------------------------
void* CvDllWorldBuilderMapLoader::QueryInterface(GUID guidInterface)
{
	if(	guidInterface == ICvUnknown::GetInterfaceId() ||
	    guidInterface == ICvWorldBuilderMapLoader1::GetInterfaceId() || 
		guidInterface == ICvWorldBuilderMapLoader2::GetInterfaceId())
	{
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::Destroy()
{
	// Do nothing.
	// This is a static class whose instance is managed externally.
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllWorldBuilderMapLoader::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
const CvWorldBuilderMapLoaderMapInfo& CvDllWorldBuilderMapLoader::GetCurrentMapInfo()
{
	// The exe gets a reference, so the struct needs a place that stays
	static CvWorldBuilderMapLoaderMapInfo s_kInfo;
	WorldBuilderMapInfo kInfo;
	Legacy::worldBuilderMaps()->getCurrentMapInfo(&kInfo);
	s_kInfo.uiWidth = kInfo.width;
	s_kInfo.uiHeight = kInfo.height;
	s_kInfo.uiPlayers = kInfo.players;
	s_kInfo.uiCityStates = kInfo.cityStates;
	s_kInfo.uiMajorCivStartingPositions = kInfo.majorCivStartingPositions;
	s_kInfo.uiMinorCivStartingPositions = kInfo.minorCivStartingPositions;
	s_kInfo.bWorldWrap = kInfo.wrapX != 0;
	s_kInfo.bRandomResources = kInfo.randomResources != 0;
	return s_kInfo;
}
//------------------------------------------------------------------------------
bool CvDllWorldBuilderMapLoader::Preload(const wchar_t* wszFilename, bool bScenario)
{
	return Legacy::worldBuilderMaps()->preload(wszFilename, bScenario);
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::SetupGameOptions()
{
	Legacy::worldBuilderMaps()->setupGameOptions();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::SetupPlayers()
{
	Legacy::worldBuilderMaps()->setupPlayers();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::SetInitialItems(bool bFirstCall)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
bool CvDllWorldBuilderMapLoader::InitMap()
{
	return Legacy::worldBuilderMaps()->initMap();
}
//------------------------------------------------------------------------------
bool CvDllWorldBuilderMapLoader::Save(const wchar_t* wszFilename, const char* szMapName)
{
	return Legacy::worldBuilderMaps()->save(wszFilename, szMapName);
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::LoadModData(lua_State* L)
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::ValidateTerrain()
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::ValidateCoast()
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::ClearResources()
{
	Legacy::worldBuilderMaps()->clearResources();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::ClearGoodies()
{
	Legacy::worldBuilderMaps()->clearGoodies();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::ResetPlayerSlots()
{
	Legacy::worldBuilderMaps()->resetPlayerSlots();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::MapPlayerToSlot(uint uiPlayer, PlayerTypes ePlayerSlot)
{
	Legacy::worldBuilderMaps()->mapPlayerToSlot(uiPlayer, ePlayerSlot);
}
//------------------------------------------------------------------------------
unsigned int CvDllWorldBuilderMapLoader::PreviewPlayableCivCount(const wchar_t* wszFilename)
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
// The exe's Lua callers get the preview as tables (the shapes the setup screens expect)
int CvDllWorldBuilderMapLoader::GetMapPreview(lua_State* L)
{
	const char* szUTF8MapFile = luaL_checkstring(L, 1);

	WorldBuilderMapPreview kPreview;
	if(!Legacy::worldBuilderMaps()->getMapPreview(szUTF8MapFile, &kPreview))
	{
		lua_pushnil(L);
		return 1;
	}

	lua_createtable(L, 0, 8);

	lua_pushinteger(L, kPreview.mapSize);
	lua_setfield(L, -2, "MapSize");
	lua_pushstring(L, kPreview.name);
	lua_setfield(L, -2, "Name");
	lua_pushstring(L, kPreview.description);
	lua_setfield(L, -2, "Description");
	lua_pushinteger(L, kPreview.playerCount);
	lua_setfield(L, -2, "PlayerCount");
	lua_pushinteger(L, kPreview.cityStateCount);
	lua_setfield(L, -2, "CityStateCount");
	lua_pushinteger(L, kPreview.maxTurns);
	lua_setfield(L, -2, "MaxTurns");
	lua_pushstring(L, kPreview.startEra);
	lua_setfield(L, -2, "StartEra");
	lua_pushinteger(L, kPreview.defaultSpeed);
	lua_setfield(L, -2, "DefaultSpeed");

	const int iVictoryTypes = (int)kPreview.victoryTypes.count;
	lua_createtable(L, iVictoryTypes, 0);
	for(int i = 0; i < iVictoryTypes; ++i)
	{
		lua_pushstring(L, kPreview.victoryTypes[i]);
		lua_rawseti(L, -2, i + 1);
	}
	lua_setfield(L, -2, "VictoryTypes");

	return 1;
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::GetMapPlayers(lua_State* L)
{
	const char* szUTF8MapFile = luaL_checkstring(L, 1);

	WorldBuilderMapPlayer aPlayers[MAX_PLAYERS];
	int iPlayers = Legacy::worldBuilderMaps()->getMapPlayers(szUTF8MapFile, Array<WorldBuilderMapPlayer>::make(aPlayers, MAX_PLAYERS));
	if(iPlayers == -1)
	{
		lua_pushnil(L);
		return 1;
	}

	iPlayers = min(iPlayers, (int)MAX_PLAYERS);
	lua_createtable(L, iPlayers, 0);
	for(int i = 0; i < iPlayers; ++i)
	{
		lua_createtable(L, 0, 3);
		lua_pushinteger(L, aPlayers[i].civilization);
		lua_setfield(L, -2, "CivType");
		lua_pushboolean(L, aPlayers[i].playable);
		lua_setfield(L, -2, "Playable");
		lua_pushinteger(L, aPlayers[i].defaultHandicap);
		lua_setfield(L, -2, "DefaultHandicap");
		lua_rawseti(L, -2, i + 1);
	}
	return 1;
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::AddRandomItems(lua_State* L)
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::ScatterResources(lua_State* L)
{
	LegacyLuaState kScripts(L, false);
	Legacy::worldBuilderMaps()->scatterResources(&kScripts);
	return 0;
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::ScatterGoodies(lua_State* L)
{
	LegacyLuaState kScripts(L, false);
	Legacy::worldBuilderMaps()->scatterGoodies(&kScripts);
	return 0;
}
//------------------------------------------------------------------------------
PlayerTypes CvDllWorldBuilderMapLoader::GetMapPlayerSlot(uint uiPlayer)
{
	return (PlayerTypes)Legacy::worldBuilderMaps()->getMapPlayerSlot(uiPlayer);
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::GetMapPlayerCount()
{
	return Legacy::worldBuilderMaps()->getMapPlayerCount();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::GenerateRandomMap(const char* szMapScript)
{
	Legacy::worldBuilderMaps()->generateRandomMap(szMapScript);
}
//------------------------------------------------------------------------------
WorldSizeTypes CvDllWorldBuilderMapLoader::GetWorldSizeType() const
{
	WorldBuilderMapInfo kInfo;
	Legacy::worldBuilderMaps()->getCurrentMapInfo(&kInfo);
	return (WorldSizeTypes)kInfo.worldSize;
}
