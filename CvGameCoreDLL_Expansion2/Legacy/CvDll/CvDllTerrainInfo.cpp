/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllTerrainInfo.h"

void* CvDllTerrainInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvTerrainInfo1::GetInterfaceId())
	{
		return static_cast<ICvTerrainInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllTerrainInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllTerrainInfo::GetType()
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllTerrainInfo::GetDescription()
{
	return description.c_str();
}
//------------------------------------------------------------------------------
bool CvDllTerrainInfo::IsWater()
{
	return water;
}
//------------------------------------------------------------------------------
const char* CvDllTerrainInfo::GetArtDefineTag()
{
	return artDefineTag.c_str();
}
//------------------------------------------------------------------------------
int CvDllTerrainInfo::GetWorldSoundscapeScriptId()
{
	return soundscape;
}
//------------------------------------------------------------------------------
const char* CvDllTerrainInfo::GetEffectTypeTag()
{
	return effectTypeTag.c_str();
}
//------------------------------------------------------------------------------