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

class CvDllBuildingInfo : public ICvBuildingInfo1, public Legacy::BuildingInfo
{
public:
	void* DLLCALL QueryInterface(GUID guidInterface);

	const char* DLLCALL GetType() const;
	const char* DLLCALL GetText() const;
	int DLLCALL GetPreferredDisplayPosition() const;
	bool DLLCALL IsBorderObstacle() const;
	bool DLLCALL IsPlayerBorderObstacle() const;
	const char* DLLCALL GetArtDefineTag() const;
	const bool DLLCALL GetArtInfoCulturalVariation() const;
	const bool DLLCALL GetArtInfoEraVariation() const;
	const bool DLLCALL GetArtInfoRandomVariation() const;
	const char* DLLCALL GetWonderSplashAudio() const;

private:
	void DLLCALL Destroy();
};
