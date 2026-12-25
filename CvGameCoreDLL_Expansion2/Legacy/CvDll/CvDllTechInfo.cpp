/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllTechInfo.h"

void* CvDllTechInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvTechInfo1::GetInterfaceId())
	{
		return static_cast<ICvTechInfo1*>(this);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllTechInfo::Destroy()
{
	// Nothing to do: the object belongs to Legacy::infoData()
}
//------------------------------------------------------------------------------
const char* CvDllTechInfo::GetDescription() const
{
	return description.c_str();
}
//------------------------------------------------------------------------------
int CvDllTechInfo::GetEra() const
{
	return era;
}
//------------------------------------------------------------------------------
const char* CvDllTechInfo::GetSound() const
{
	return sound.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllTechInfo::GetSoundMP() const
{
	return soundMP.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllTechInfo::GetType() const
{
	return type.c_str();
}
//------------------------------------------------------------------------------
const char* CvDllTechInfo::GetText() const
{
	return getText();
}
//------------------------------------------------------------------------------