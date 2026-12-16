/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "CvDllWorldBuilderMapLoader.h"
#include "CvDllContext.h"

#include "CvMapGenerator.h"
#include "CvWorldBuilderMapLoader.h"
#define I_NEED_LEGACY_ACCESS
#include "lua.hpp"
#include "Interface/Legacy/LegacyScripting.h"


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
	return CvWorldBuilderMapLoader::GetCurrentMapInfo();
}
//------------------------------------------------------------------------------
bool CvDllWorldBuilderMapLoader::Preload(const wchar_t* wszFilename, bool bScenario)
{
	return CvWorldBuilderMapLoader::Preload(wszFilename, bScenario);
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::SetupGameOptions()
{
	CvWorldBuilderMapLoader::SetupGameOptions();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::SetupPlayers()
{
	CvWorldBuilderMapLoader::SetupPlayers();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::SetInitialItems(bool bFirstCall)
{
	CvWorldBuilderMapLoader::SetInitialItems(bFirstCall);
}
//------------------------------------------------------------------------------
bool CvDllWorldBuilderMapLoader::InitMap()
{
	return CvWorldBuilderMapLoader::InitMap();
}
//------------------------------------------------------------------------------
bool CvDllWorldBuilderMapLoader::Save(const wchar_t* wszFilename, const char* szMapName)
{
	return CvWorldBuilderMapLoader::Save(wszFilename, szMapName);
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::LoadModData(lua_State* L)
{
	// The exe's state, for the duration of the call
	LegacyLuaState kLua(L, false);
	CvWorldBuilderMapLoader::LoadModData(kLua);
	return 0;
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::ValidateTerrain()
{
	CvWorldBuilderMapLoader::ValidateTerrain();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::ValidateCoast()
{
	CvWorldBuilderMapLoader::ValidateCoast();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::ClearResources()
{
	CvWorldBuilderMapLoader::ClearResources();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::ClearGoodies()
{
	CvWorldBuilderMapLoader::ClearGoodies();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::ResetPlayerSlots()
{
	CvWorldBuilderMapLoader::ResetPlayerSlots();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::MapPlayerToSlot(uint uiPlayer, PlayerTypes ePlayerSlot)
{
	CvWorldBuilderMapLoader::MapPlayerToSlot(uiPlayer, ePlayerSlot);
}
//------------------------------------------------------------------------------
unsigned int CvDllWorldBuilderMapLoader::PreviewPlayableCivCount(const wchar_t* wszFilename)
{
	return CvWorldBuilderMapLoader::PreviewPlayableCivCount(wszFilename);
}
//------------------------------------------------------------------------------
// The exe's Lua callers get the preview as tables (the shapes the setup screens expect)
int CvDllWorldBuilderMapLoader::GetMapPreview(lua_State* L)
{
	const char* szUTF8MapFile = luaL_checkstring(L, 1);

	CvWorldBuilderMapPreview kPreview;
	if(!CvWorldBuilderMapLoader::GetMapPreview(szUTF8MapFile, kPreview))
	{
		lua_pushnil(L);
		return 1;
	}

	lua_createtable(L, 0, 8);

	lua_pushinteger(L, kPreview.eMapSize);
	lua_setfield(L, -2, "MapSize");
	lua_pushstring(L, kPreview.szName);
	lua_setfield(L, -2, "Name");
	lua_pushstring(L, kPreview.szDescription);
	lua_setfield(L, -2, "Description");
	lua_pushinteger(L, kPreview.iPlayerCount);
	lua_setfield(L, -2, "PlayerCount");
	lua_pushinteger(L, kPreview.iCityStateCount);
	lua_setfield(L, -2, "CityStateCount");
	lua_pushinteger(L, kPreview.iMaxTurns);
	lua_setfield(L, -2, "MaxTurns");
	lua_pushstring(L, kPreview.szStartEra);
	lua_setfield(L, -2, "StartEra");
	lua_pushinteger(L, kPreview.eDefaultSpeed);
	lua_setfield(L, -2, "DefaultSpeed");

	const int iVictoryTypes = (int)kPreview.aszVictoryTypes.size();
	lua_createtable(L, iVictoryTypes, 0);
	for(int i = 0; i < iVictoryTypes; ++i)
	{
		lua_pushstring(L, kPreview.aszVictoryTypes[i]);
		lua_rawseti(L, -2, i + 1);
	}
	lua_setfield(L, -2, "VictoryTypes");

	return 1;
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::GetMapPlayers(lua_State* L)
{
	const char* szUTF8MapFile = luaL_checkstring(L, 1);

	std::vector<CvWorldBuilderMapPlayer> aPlayers;
	if(!CvWorldBuilderMapLoader::GetMapPlayers(szUTF8MapFile, aPlayers))
	{
		lua_pushnil(L);
		return 1;
	}

	lua_createtable(L, (int)aPlayers.size(), 0);
	for(size_t i = 0; i < aPlayers.size(); ++i)
	{
		lua_createtable(L, 0, 3);
		lua_pushinteger(L, aPlayers[i].eCivType);
		lua_setfield(L, -2, "CivType");
		lua_pushboolean(L, aPlayers[i].bPlayable);
		lua_setfield(L, -2, "Playable");
		lua_pushinteger(L, aPlayers[i].eDefaultHandicap);
		lua_setfield(L, -2, "DefaultHandicap");
		lua_rawseti(L, -2, (int)i + 1);
	}
	return 1;
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::AddRandomItems(lua_State* L)
{
	LegacyLuaState kLua(L, false);
	CvWorldBuilderMapLoader::AddRandomItems(kLua);
	return 0;
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::ScatterResources(lua_State* L)
{
	LegacyLuaState kLua(L, false);
	CvWorldBuilderMapLoader::ScatterResources(kLua);
	return 0;
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::ScatterGoodies(lua_State* L)
{
	LegacyLuaState kLua(L, false);
	CvWorldBuilderMapLoader::ScatterGoodies(kLua);
	return 0;
}
//------------------------------------------------------------------------------
PlayerTypes CvDllWorldBuilderMapLoader::GetMapPlayerSlot(uint uiPlayer)
{
	return CvWorldBuilderMapLoader::GetMapPlayerSlot(uiPlayer);
}
//------------------------------------------------------------------------------
int CvDllWorldBuilderMapLoader::GetMapPlayerCount()
{
	return CvWorldBuilderMapLoader::GetMapPlayerCount();
}
//------------------------------------------------------------------------------
void CvDllWorldBuilderMapLoader::GenerateRandomMap(const char* szMapScript)
{
	CvMapGenerator kGenerator(szMapScript);
	kGenerator.GenerateRandomMap();
}
//------------------------------------------------------------------------------
WorldSizeTypes CvDllWorldBuilderMapLoader::GetWorldSizeType() const
{
	return CvWorldBuilderMapLoader::GetCurrentWorldSizeType();
}
