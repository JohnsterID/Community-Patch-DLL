/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllFeatureInfo.h"

void* CvDllFeatureInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvFeatureInfo1::GetInterfaceId())
	{
		return static_cast<ICvFeatureInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllFeatureInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllFeatureInfo::GetType()
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllFeatureInfo::GetDescription()
{
	return description.c_str();
}
//------------------------------------------------------------------------------
bool CvDllFeatureInfo::IsNoCoast()
{
	return noCoast;
}
//------------------------------------------------------------------------------
bool CvDllFeatureInfo::IsNoRiver()
{
	return noRiver;
}
//------------------------------------------------------------------------------
bool CvDllFeatureInfo::IsNoAdjacent()
{
	return noAdjacent;
}
//------------------------------------------------------------------------------
bool CvDllFeatureInfo::IsRequiresFlatlands()
{
	return requiresFlatlands;
}
//------------------------------------------------------------------------------
bool CvDllFeatureInfo::IsRequiresRiver()
{
	return requiresRiver;
}
//------------------------------------------------------------------------------
bool CvDllFeatureInfo::IsNaturalWonder()
{
	return naturalWonder;
}
//------------------------------------------------------------------------------
const char* CvDllFeatureInfo::GetArtDefineTag()
{
	return artDefineTag.c_str();
}
//------------------------------------------------------------------------------
int CvDllFeatureInfo::GetWorldSoundscapeScriptId()
{
	return soundscape;
}
//------------------------------------------------------------------------------
const char* CvDllFeatureInfo::GetEffectTypeTag()
{
	return effectTypeTag.c_str();
}
//------------------------------------------------------------------------------
bool CvDllFeatureInfo::IsTerrain(int i)
{
	return Legacy::entry(terrains, i);
}
//------------------------------------------------------------------------------