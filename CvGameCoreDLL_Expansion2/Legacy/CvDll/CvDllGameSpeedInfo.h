/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#pragma once
#include "CvDllInterfaces.h"
#include "Legacy/LegacyInfoTypes.h"

class CvDllGameSpeedInfo : public ICvGameSpeedInfo1, public Legacy::GameSpeedInfo
{
public:
	void* DLLCALL QueryInterface(GUID guidInterface);

	const char* DLLCALL GetType();
	const char* DLLCALL GetDescription();
	int DLLCALL GetBarbPercent();

private:
	void DLLCALL Destroy();
};
