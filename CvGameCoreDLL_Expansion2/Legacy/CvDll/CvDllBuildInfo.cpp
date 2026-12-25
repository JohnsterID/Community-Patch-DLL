/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllBuildInfo.h"

void* CvDllBuildInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvBuildInfo1::GetInterfaceId())
	{
		return static_cast<ICvBuildInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllBuildInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllBuildInfo::GetType()
{
	return type.c_str();
}
//------------------------------------------------------------------------------
int CvDllBuildInfo::GetImprovement()
{
	return improvement;
}
//------------------------------------------------------------------------------
int CvDllBuildInfo::GetRoute()
{
	return route;
}
//------------------------------------------------------------------------------