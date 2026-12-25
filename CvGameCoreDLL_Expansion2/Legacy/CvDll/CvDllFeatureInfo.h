/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#pragma once
#include "CvDllInterfaces.h"
#include "Legacy/LegacyInfoTypes.h"

class CvDllFeatureInfo : public ICvFeatureInfo1, public Legacy::FeatureInfo
{
public:
	void* DLLCALL QueryInterface(GUID guidInterface);

	const char* DLLCALL GetType();
	const char* DLLCALL GetDescription();
	bool DLLCALL IsNoCoast();
	bool DLLCALL IsNoRiver();
	bool DLLCALL IsNoAdjacent();
	bool DLLCALL IsRequiresFlatlands();
	bool DLLCALL IsRequiresRiver();
	bool DLLCALL IsNaturalWonder();
	const char* DLLCALL GetArtDefineTag();
	int DLLCALL GetWorldSoundscapeScriptId();
	const char* DLLCALL GetEffectTypeTag();
	bool DLLCALL IsTerrain(int i);

private:
	void DLLCALL Destroy();
};
