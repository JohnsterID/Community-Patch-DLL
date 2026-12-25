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

class CvDllTechInfo : public ICvTechInfo1, public Legacy::TechInfo
{
public:
	void* DLLCALL QueryInterface(GUID guidInterface);

	const char* DLLCALL GetDescription() const;
	int DLLCALL GetEra() const;
	const char* DLLCALL GetSound() const;
	const char* DLLCALL GetSoundMP() const;
	const char* DLLCALL GetType() const;
	const char* DLLCALL GetText() const;

private:
	void DLLCALL Destroy();
};
