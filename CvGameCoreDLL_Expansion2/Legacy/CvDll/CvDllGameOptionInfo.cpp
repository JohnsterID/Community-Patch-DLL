/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllGameOptionInfo.h"

void* CvDllGameOptionInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvGameOptionInfo1::GetInterfaceId())
	{
		return static_cast<ICvGameOptionInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllGameOptionInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllGameOptionInfo::GetType()
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllGameOptionInfo::GetDescription()
{
	return description.c_str();
}
//------------------------------------------------------------------------------
bool CvDllGameOptionInfo::GetDefault()
{
	return defaultValue;
}
//------------------------------------------------------------------------------