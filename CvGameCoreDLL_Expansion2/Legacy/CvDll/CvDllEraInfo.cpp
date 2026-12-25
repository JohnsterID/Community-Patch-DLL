/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllEraInfo.h"

void* CvDllEraInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvEraInfo1::GetInterfaceId())
	{
		return static_cast<ICvEraInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllEraInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllEraInfo::GetType()
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllEraInfo::GetDescription()
{
	return description.c_str();
}
//------------------------------------------------------------------------------
int CvDllEraInfo::GetNumEraVOs()
{
	return (int)newEraVOs.size();
}
//------------------------------------------------------------------------------
const char* CvDllEraInfo::GetEraVO(int iIndex)
{
	return Legacy::entry(newEraVOs, iIndex, "");
}
//------------------------------------------------------------------------------
const char* CvDllEraInfo::GetArtPrefix()
{
	return artPrefix.c_str();
}
//------------------------------------------------------------------------------