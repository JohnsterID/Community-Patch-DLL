/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllWorldInfo.h"
#include "Legacy/LegacyCore.h"


void* CvDllWorldInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvWorldInfo1::GetInterfaceId())
	{
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllWorldInfo::Destroy()
{
	// Nothing to do: there is only one object, and it stays
}
//------------------------------------------------------------------------------
const char* CvDllWorldInfo::GetType()
{
	return Legacy::pregame()->getWorldType();
}
//------------------------------------------------------------------------------
const char* CvDllWorldInfo::GetDescriptionKey()
{
	return Legacy::pregame()->getWorldDescriptionKey();
}
//------------------------------------------------------------------------------
int CvDllWorldInfo::GetDefaultPlayers()
{
	return Legacy::pregame()->getWorldDefaultPlayers();
}
//------------------------------------------------------------------------------
int CvDllWorldInfo::GetDefaultMinorCivs()
{
	return Legacy::pregame()->getWorldDefaultMinorCivs();
}
//------------------------------------------------------------------------------