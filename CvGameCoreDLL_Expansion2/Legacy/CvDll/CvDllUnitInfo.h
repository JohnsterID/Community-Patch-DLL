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

class CvDllUnitInfo : public ICvUnitInfo1, public Legacy::UnitInfo
{
public:
	void* DLLCALL QueryInterface(GUID guidInterface);

	int DLLCALL GetCombat() const;
	int DLLCALL GetDomainType() const;
	const char* DLLCALL GetType() const;
	const char* DLLCALL GetText() const;
	UnitMoveRate DLLCALL GetMoveRate(int numHexes) const;
	const char* DLLCALL GetUnitArtInfoTag() const;
	bool DLLCALL GetUnitArtInfoCulturalVariation() const;
	bool DLLCALL GetUnitArtInfoEraVariation() const;
	int DLLCALL GetUnitFlagIconOffset() const;

private:
	void DLLCALL Destroy();
};
