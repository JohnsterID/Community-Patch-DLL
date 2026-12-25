/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllBuildingInfo.h"

void* CvDllBuildingInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvBuildingInfo1::GetInterfaceId())
	{
		return static_cast<ICvBuildingInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllBuildingInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllBuildingInfo::GetType() const
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllBuildingInfo::GetText() const
{
	return getText();
}
//------------------------------------------------------------------------------
int CvDllBuildingInfo::GetPreferredDisplayPosition() const
{
	return displayPosition;
}
//------------------------------------------------------------------------------
bool CvDllBuildingInfo::IsBorderObstacle() const
{
	return borderObstacle;
}
//------------------------------------------------------------------------------
bool CvDllBuildingInfo::IsPlayerBorderObstacle() const
{
	return playerBorderObstacle;
}
//------------------------------------------------------------------------------
const char* CvDllBuildingInfo::GetArtDefineTag() const
{
	return artDefineTag.c_str();
}
//------------------------------------------------------------------------------
const bool CvDllBuildingInfo::GetArtInfoCulturalVariation() const
{
	return artCulturalVariation;
}
//------------------------------------------------------------------------------
const bool CvDllBuildingInfo::GetArtInfoEraVariation() const
{
	return artEraVariation;
}
//------------------------------------------------------------------------------
const bool CvDllBuildingInfo::GetArtInfoRandomVariation() const
{
	return artRandomVariation;
}
//------------------------------------------------------------------------------
const char* CvDllBuildingInfo::GetWonderSplashAudio() const
{
	return wonderSplashAudio.c_str();
}
//------------------------------------------------------------------------------