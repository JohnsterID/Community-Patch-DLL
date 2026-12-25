/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllMinorCivInfo.h"

#include "CvMinorCivAI.h"

void* CvDllMinorCivInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvMinorCivInfo1::GetInterfaceId())
	{
		return static_cast<ICvMinorCivInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllMinorCivInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllMinorCivInfo::GetType()
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllMinorCivInfo::GetDescription()
{
	return description.c_str();
}
//------------------------------------------------------------------------------
int CvDllMinorCivInfo::GetDefaultPlayerColor() const
{
	return defaultPlayerColor;
}
//------------------------------------------------------------------------------
int CvDllMinorCivInfo::GetArtStyleType() const
{
	return artStyleType;
}
//------------------------------------------------------------------------------
int CvDllMinorCivInfo::GetNumCityNames() const
{
	return (int)cityNames.size();
}
//------------------------------------------------------------------------------
const char* CvDllMinorCivInfo::GetArtStylePrefix() const
{
	return artStylePrefix.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllMinorCivInfo::GetArtStyleSuffix() const
{
	return artStyleSuffix.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllMinorCivInfo::GetCityNames(int i) const
{
	return Legacy::entry(cityNames, i, "");
}
//------------------------------------------------------------------------------