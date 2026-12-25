/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllCivilizationInfo.h"

void* CvDllCivilizationInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvCivilizationInfo1::GetInterfaceId())
	{
		return static_cast<ICvCivilizationInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllCivilizationInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllCivilizationInfo::GetType()
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllCivilizationInfo::GetDescription()
{
	return description.c_str();
}
//------------------------------------------------------------------------------
bool CvDllCivilizationInfo::IsAIPlayable()
{
	return aiPlayable;
}
//------------------------------------------------------------------------------
bool CvDllCivilizationInfo::IsPlayable()
{
	return playable;
}
//------------------------------------------------------------------------------
const char* CvDllCivilizationInfo::GetShortDescription()
{
	return shortDescription.c_str();
}
//------------------------------------------------------------------------------
int CvDllCivilizationInfo::GetDefaultPlayerColor()
{
	return defaultPlayerColor;
}
//------------------------------------------------------------------------------
int CvDllCivilizationInfo::GetArtStyleType()
{
	return artStyleType;
}
//------------------------------------------------------------------------------
int CvDllCivilizationInfo::GetNumCityNames()
{
	return (int)cityNames.size();
}
//------------------------------------------------------------------------------
const char* CvDllCivilizationInfo::GetArtStylePrefix()
{
	return artStylePrefix.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllCivilizationInfo::GetArtStyleSuffix()
{
	return artStyleSuffix.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllCivilizationInfo::GetDawnOfManAudio()
{
	return dawnOfManAudio.c_str();
}
//------------------------------------------------------------------------------
int CvDllCivilizationInfo::GetCivilizationBuildings(int i)
{
	return Legacy::entry(buildings, i, -1);
}
//------------------------------------------------------------------------------
bool CvDllCivilizationInfo::IsLeaders(int i)
{
	return Legacy::entry(leaders, i);
}
//------------------------------------------------------------------------------
const char* CvDllCivilizationInfo::GetCityNames(int i)
{
	return i >= 0 ? Legacy::entry(cityNames, i, "") : "vilanova";
}
//------------------------------------------------------------------------------
const char* CvDllCivilizationInfo::GetSoundtrackKey()
{
	return soundtrackKey.c_str();
}
//------------------------------------------------------------------------------