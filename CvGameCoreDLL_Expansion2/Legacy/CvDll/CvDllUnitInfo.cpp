/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllUnitInfo.h"

void* CvDllUnitInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvUnitInfo1::GetInterfaceId())
	{
		return static_cast<ICvUnitInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllUnitInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
int CvDllUnitInfo::GetCombat() const
{
	return combat;
}
//------------------------------------------------------------------------------
int CvDllUnitInfo::GetDomainType() const
{
	return domain;
}
//------------------------------------------------------------------------------
const char* CvDllUnitInfo::GetType() const
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllUnitInfo::GetText() const
{
	return getText();
}
//------------------------------------------------------------------------------
UnitMoveRate CvDllUnitInfo::GetMoveRate(int numHexes) const
{
	return moveRates[max(0, min(numHexes, Legacy::UnitInfo::NUM_MOVE_RATES - 1))];
}
//------------------------------------------------------------------------------
const char* CvDllUnitInfo::GetUnitArtInfoTag() const
{
	return artInfoTag.c_str();
}
//------------------------------------------------------------------------------
bool CvDllUnitInfo::GetUnitArtInfoCulturalVariation() const
{
	return artCulturalVariation;
}
//------------------------------------------------------------------------------
bool CvDllUnitInfo::GetUnitArtInfoEraVariation() const
{
	return artEraVariation;
}
//------------------------------------------------------------------------------
int CvDllUnitInfo::GetUnitFlagIconOffset() const
{
	return flagIconOffset;
}
//------------------------------------------------------------------------------