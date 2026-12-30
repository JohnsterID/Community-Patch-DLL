/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#pragma once
#include "CvDllInterfaces.h"

//! The world size as it is set in the pregame, at the time of each call. It has no data of its own, so there is only one
//! object (CvDllPreGame::GetWorldInfo) and nothing to count.
class CvDllWorldInfo : public ICvWorldInfo1
{
public:
	void* DLLCALL QueryInterface(GUID guidInterface);

	const char* DLLCALL GetType();
	const char* DLLCALL GetDescriptionKey();
	int DLLCALL GetDefaultPlayers();
	int DLLCALL GetDefaultMinorCivs();

private:
	void DLLCALL Destroy();
};
