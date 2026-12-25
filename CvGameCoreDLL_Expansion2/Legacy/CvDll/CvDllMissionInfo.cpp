/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllMissionInfo.h"

void* CvDllMissionInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvMissionInfo1::GetInterfaceId())
	{
		return static_cast<ICvMissionInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllMissionInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllMissionInfo::GetType()
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllMissionInfo::GetDescription()
{
	return description.c_str();
}
//------------------------------------------------------------------------------
