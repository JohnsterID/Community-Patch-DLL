/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllNetworkSyncronization.h"
#include "CvDllContext.h"

#include "Legacy/LegacyCore.h"


CvDllNetworkSyncronization::CvDllNetworkSyncronization()
{
}
//------------------------------------------------------------------------------
CvDllNetworkSyncronization::~CvDllNetworkSyncronization()
{
}
//------------------------------------------------------------------------------
void* CvDllNetworkSyncronization::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvNetworkSyncronization1::GetInterfaceId())
	{
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllNetworkSyncronization::Destroy()
{
	// Do nothing.
	// This is a static class whose instance is managed externally.
}
//------------------------------------------------------------------------------
void CvDllNetworkSyncronization::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllNetworkSyncronization::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
// The exe also asks to clear the changes recorded so far. That never had an effect: every change is recorded as sent in
// the same call that sends it.
void CvDllNetworkSyncronization::ClearCityDeltas()
{
}
//------------------------------------------------------------------------------
void CvDllNetworkSyncronization::ClearPlayerDeltas()
{
}
//------------------------------------------------------------------------------
void CvDllNetworkSyncronization::ClearPlotDeltas()
{
}
//------------------------------------------------------------------------------
void CvDllNetworkSyncronization::ClearRandomDeltas()
{
}
//------------------------------------------------------------------------------
void CvDllNetworkSyncronization::ClearUnitDeltas()
{
}
//------------------------------------------------------------------------------
void CvDllNetworkSyncronization::SyncCities()
{
	Legacy::networkResponses()->sendSyncChecks(SYNC_OBJECT_CITIES);
}
//------------------------------------------------------------------------------
void CvDllNetworkSyncronization::SyncPlayers()
{
	Legacy::networkResponses()->sendSyncChecks(SYNC_OBJECT_PLAYERS);
}
//------------------------------------------------------------------------------
void CvDllNetworkSyncronization::SyncPlots()
{
	Legacy::networkResponses()->sendSyncChecks(SYNC_OBJECT_PLOTS);
}
//------------------------------------------------------------------------------
void CvDllNetworkSyncronization::SyncUnits()
{
	Legacy::networkResponses()->sendSyncChecks(SYNC_OBJECT_UNITS);
}
//------------------------------------------------------------------------------