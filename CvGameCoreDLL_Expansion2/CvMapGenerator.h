/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#pragma once

#ifndef CIV5_MAPGENERATOR_H
#define CIV5_MAPGENERATOR_H

class CvMapGenerator
{
public:
	CvMapGenerator(const char* szMapScriptName);
	virtual ~CvMapGenerator();

	//! Call the map script to obtain map overrides.
	bool GetMapInitData(CvMapInitData& kData, WorldSizeTypes eWorldSize);

	//! Call the map script to generate random map.
	void GenerateRandomMap();

	//! Call the map script to obtain initial game items overrides.
	bool GetGameInitialItemsOverrides(CvGameInitialItemsOverrides& kOverrides);

private:
	CvMapGenerator(const CvMapGenerator&);	//Stub to prevent compiler generated function.
	CvMapGenerator& operator=(const CvMapGenerator&);	//Stub to prevent compiler generated function.

	IRemoteLuaState* m_pkLuaState;
};

#endif
