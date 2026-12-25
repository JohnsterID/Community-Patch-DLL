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

class CvDllResourceInfo : public ICvResourceInfo1, public Legacy::ResourceInfo
{
public:
	void* DLLCALL QueryInterface(GUID guidInterface);

	const char* DLLCALL GetType();
	const char* DLLCALL GetDescription();
	int DLLCALL GetResourceClassType();
	ResourceUsageTypes DLLCALL GetResourceUsage();
	const char* DLLCALL GetIconString();
	const char* DLLCALL GetArtDefineTag();
	const char* DLLCALL GetArtDefineTagHeavy();
	const char* DLLCALL GetAltArtDefineTag();
	const char* DLLCALL GetAltArtDefineTagHeavy();
	bool DLLCALL IsTerrain(int i);
	bool DLLCALL IsFeature(int i);
	bool DLLCALL IsFeatureTerrain(int i);

private:
	void DLLCALL Destroy();
};
