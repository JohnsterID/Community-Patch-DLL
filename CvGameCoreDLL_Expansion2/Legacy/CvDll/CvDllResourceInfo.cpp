/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllResourceInfo.h"

void* CvDllResourceInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvResourceInfo1::GetInterfaceId())
	{
		return static_cast<ICvResourceInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllResourceInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllResourceInfo::GetType()
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllResourceInfo::GetDescription()
{
	return description.c_str();
}
//------------------------------------------------------------------------------
int CvDllResourceInfo::GetResourceClassType()
{
	return resourceClass;
}
//------------------------------------------------------------------------------
ResourceUsageTypes CvDllResourceInfo::GetResourceUsage()
{
	return (ResourceUsageTypes)usage;
}
//------------------------------------------------------------------------------
const char* CvDllResourceInfo::GetIconString()
{
	return iconString.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllResourceInfo::GetArtDefineTag()
{
	return artDefineTag.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllResourceInfo::GetArtDefineTagHeavy()
{
	return artDefineTagHeavy.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllResourceInfo::GetAltArtDefineTag()
{
	return altArtDefineTag.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllResourceInfo::GetAltArtDefineTagHeavy()
{
	return altArtDefineTagHeavy.c_str();
}
//------------------------------------------------------------------------------
bool CvDllResourceInfo::IsTerrain(int i)
{
	return Legacy::entry(terrains, i);
}
//------------------------------------------------------------------------------
bool CvDllResourceInfo::IsFeature(int i)
{
	return Legacy::entry(features, i);
}
//------------------------------------------------------------------------------
bool CvDllResourceInfo::IsFeatureTerrain(int i)
{
	return Legacy::entry(featureTerrains, i);
}
//------------------------------------------------------------------------------