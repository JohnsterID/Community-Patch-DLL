/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "CvMapGenerator.h"
#include "CvGame.h"
#include "cvStopWatch.h"
#include "!VpScripting.h"

// The map script runs in a state of its own (IRemoteLuaState). Results come back through receiver functions that the
// gamecore sets as globals for the duration of one command: the script passes plain values to them, so the gamecore
// never reads a Lua table. A receiver has no pointer of its own, so it writes through the file-static target set
// around the command (map generation runs on the main thread, one command at a time).

namespace
{
	MapInitData* s_pkMapInitData = NULL;
	CvGameInitialItemsOverrides* s_pkOverrides = NULL;
	bool s_bReceived = false;

	//! VPReceiveMapInitData(Width, Height, WrapX, WrapY, TopLatitude, BottomLatitude): the fields of GetMapInitData's
	//! table; nil leaves a field alone.
	int lReceiveMapInitData(ScriptCall* call)
	{
		MapInitData* pkData = s_pkMapInitData;
		if(pkData == NULL)
			return 0;
		if(!call->argIsNil(0)) pkData->m_iGridW = (int)call->argInteger(0);
		if(!call->argIsNil(1)) pkData->m_iGridH = (int)call->argInteger(1);
		if(!call->argIsNil(2)) pkData->m_bWrapX = call->argBoolean(2);
		if(!call->argIsNil(3)) pkData->m_bWrapY = call->argBoolean(3);
		if(!call->argIsNil(4)) pkData->m_iTopLatitude = (int)call->argInteger(4);
		if(!call->argIsNil(5)) pkData->m_iBottomLatitude = (int)call->argInteger(5);
		s_bReceived = true;
		return 0;
	}

	//! VPReceiveInitialItemsOverride(0): GetGameInitialItemsOverrides returned a table.
	//! VPReceiveInitialItemsOverride(kind, index, value): one entry of one of its subtables (kind 1-5, see below);
	//! entries other than number -> boolean are ignored.
	int lReceiveInitialItemsOverride(ScriptCall* call)
	{
		CvGameInitialItemsOverrides* pkOverrides = s_pkOverrides;
		if(pkOverrides == NULL)
			return 0;
		const int iKind = (int)call->argInteger(0);
		if(iKind == 0)
		{
			s_bReceived = true;
			return 0;
		}
		if(!call->argIsNumber(1) || call->arg(2).type != ScriptType::Boolean)
			return 0;
		const int iIndex = (int)call->argInteger(1);
		const bool bOverride = call->argBoolean(2);
		if(iKind == 1)
		{
			if(iIndex >= 0 && iIndex < MAX_TEAMS)
				pkOverrides->GrantInitialFreeTechsPerTeam[iIndex] = bOverride;
			return 0;
		}
		if(iIndex < 0 || iIndex >= MAX_PLAYERS)
			return 0;
		switch(iKind)
		{
		case 2: pkOverrides->GrantInitialGoldPerPlayer[iIndex] = bOverride; break;
		case 3: pkOverrides->GrantInitialCulturePerPlayer[iIndex] = bOverride; break;
		case 4: pkOverrides->ClearResearchQueuePerPlayer[iIndex] = bOverride; break;
		case 5: pkOverrides->GrantInitialUnitsPerPlayer[iIndex] = bOverride; break;
		}
		return 0;
	}
}
//------------------------------------------------------------------------------
CvMapGenerator::CvMapGenerator(const char* szMapScriptName)
	: m_pkLuaState(NULL)
{
	m_pkLuaState = gEngineSafe->createRemoteLuaState("Map Script");
	const bool bLoaded = m_pkLuaState != NULL && m_pkLuaState->runScript(szMapScriptName);
	DEBUG_VARIABLE(bLoaded);
	ASSERT(bLoaded, "Cannot load mapscript.");
}
//------------------------------------------------------------------------------
CvMapGenerator::~CvMapGenerator()
{
	if(m_pkLuaState != NULL)
	{
		// The script is done: free the fractals it did not destroy itself
		m_pkLuaState->runCommand("if Fractal and Fractal.DestroyAll then Fractal.DestroyAll() end");
		m_pkLuaState->release();
	}
}
//------------------------------------------------------------------------------
bool CvMapGenerator::GetMapInitData(MapInitData& kData, WorldSizeTypes eWorldSize)
{
	CvWorldInfo	kWorldInfo;
	Database::Connection& db = *GC.GetGameDatabase();

	//Query
	Database::Results kQuery;
	db.Execute(kQuery, "SELECT * from Worlds where ID = ? LIMIT 1");
	kQuery.Bind(1, eWorldSize);

	if(kQuery.Step())
	{
		kWorldInfo.CacheResult(kQuery);
	}
	else
	{
		ASSERT(false, "Could not find world size entry.")
	}

	kData.m_iGridH = kWorldInfo.getGridHeight();
	kData.m_iGridW = kWorldInfo.getGridWidth();

	if(m_pkLuaState == NULL)
		return false;

	cvStopWatch stopWatch("CvMapGenerator - GetMapInitData()");
	s_pkMapInitData = &kData;
	s_bReceived = false;
	m_pkLuaState->setGlobalFunction("VPReceiveMapInitData", &lReceiveMapInitData);

	char szCommand[512];
	sprintf_s(szCommand, sizeof(szCommand),
		"if type(GetMapInitData) == 'function' then\n"
		"	local t = GetMapInitData(%d)\n"
		"	if type(t) == 'table' then\n"
		"		VPReceiveMapInitData(t.Width, t.Height, t.WrapX, t.WrapY, t.TopLatitude, t.BottomLatitude)\n"
		"	end\n"
		"end", kWorldInfo.GetID());
	m_pkLuaState->runCommand(szCommand);

	m_pkLuaState->runCommand("VPReceiveMapInitData = nil");
	s_pkMapInitData = NULL;
	return s_bReceived;
}
//------------------------------------------------------------------------------------------------
void CvMapGenerator::GenerateRandomMap()
{
	if(m_pkLuaState == NULL)
		return;

	{
		cvStopWatch stopWatch("CvMapGenerator - GenerateRandomMap()");
		m_pkLuaState->runCommand(
			"if GenerateMap == nil then error('Cannot find map script entry point GenerateMap()') end\n"
			"GenerateMap()");
	}

	m_pkLuaState->runCommand("collectgarbage('collect')");
}
//------------------------------------------------------------------------------
bool CvMapGenerator::GetGameInitialItemsOverrides(CvGameInitialItemsOverrides& kOverrides)
{
	if(m_pkLuaState == NULL)
		return false;

	cvStopWatch stopWatch("CvMapGenerator - GetGameInitialItemsOverrides()");
	s_pkOverrides = &kOverrides;
	s_bReceived = false;
	m_pkLuaState->setGlobalFunction("VPReceiveInitialItemsOverride", &lReceiveInitialItemsOverride);

	// The kinds are the indices into this list (see lReceiveInitialItemsOverride)
	m_pkLuaState->runCommand(
		"if type(GetGameInitialItemsOverrides) == 'function' then\n"
		"	local t = GetGameInitialItemsOverrides()\n"
		"	if type(t) == 'table' then\n"
		"		VPReceiveInitialItemsOverride(0)\n"
		"		local fields = { 'GrantInitialFreeTechsPerTeam', 'GrantInitialGoldPerPlayer', 'GrantInitialCulturePerPlayer',\n"
		"			'ClearResearchQueuePerPlayer', 'GrantInitialUnitsPerPlayer' }\n"
		"		for kind, field in ipairs(fields) do\n"
		"			local m = t[field]\n"
		"			if type(m) == 'table' then\n"
		"				for k, v in pairs(m) do VPReceiveInitialItemsOverride(kind, k, v) end\n"
		"			end\n"
		"		end\n"
		"	end\n"
		"end");

	m_pkLuaState->runCommand("VPReceiveInitialItemsOverride = nil");
	s_pkOverrides = NULL;
	return s_bReceived;
}
