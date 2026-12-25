/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllImprovementInfo.h"

void* CvDllImprovementInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvImprovementInfo1::GetInterfaceId())
	{
		return static_cast<ICvImprovementInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllImprovementInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllImprovementInfo::GetType() const
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllImprovementInfo::GetText() const
{
	return getText();
}
//------------------------------------------------------------------------------
bool CvDllImprovementInfo::IsWater() const
{
	return water;
}
//------------------------------------------------------------------------------
bool CvDllImprovementInfo::IsDestroyedWhenPillaged() const
{
	return destroyedWhenPillaged;
}
//------------------------------------------------------------------------------
bool CvDllImprovementInfo::IsGoody() const
{
	return goody;
}
//------------------------------------------------------------------------------
const char* CvDllImprovementInfo::GetArtDefineTag() const
{
	return artDefineTag.c_str();
}
//------------------------------------------------------------------------------
ImprovementUsageTypes CvDllImprovementInfo::GetImprovementUsage() const
{
	return buildableOnResources ? IMPROVEMENTUSAGE_LANDMARK : IMPROVEMENTUSAGE_BASIC;
}
//------------------------------------------------------------------------------
int CvDllImprovementInfo::GetWorldSoundscapeScriptId() const
{
	return soundscape;
}
//------------------------------------------------------------------------------
bool CvDllImprovementInfo::GetTerrainMakesValid(int i) const
{
	return Legacy::entry(validTerrains, i);
}
//------------------------------------------------------------------------------
bool CvDllImprovementInfo::IsImprovementResourceMakesValid(int i) const
{
	return Legacy::entry(resourceMakesValid, i);
}
//------------------------------------------------------------------------------