/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllGameAsynch.h"
#include "CvDllContext.h"
#include "Legacy/LegacyCore.h"

CvDllGameAsynch::CvDllGameAsynch()
: m_uiRefCount(1)
{

}
//------------------------------------------------------------------------------
CvDllGameAsynch::~CvDllGameAsynch()
{

}
//------------------------------------------------------------------------------
void* CvDllGameAsynch::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
		guidInterface == ICvGame1::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllGameAsynch::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllGameAsynch::DecrementReference()
{
	if(m_uiRefCount == 1)
	{
		delete this;
		return 0;
	}
	else
	{
		--m_uiRefCount;
		return m_uiRefCount;
	}
}
//------------------------------------------------------------------------------
unsigned int CvDllGameAsynch::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllGameAsynch::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllGameAsynch::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllGameAsynch::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}

//------------------------------------------------------------------------------
PlayerTypes CvDllGameAsynch::GetActivePlayer()
{
	return (PlayerTypes)Legacy::game()->getActivePlayer();
}
//------------------------------------------------------------------------------
TeamTypes CvDllGameAsynch::GetActiveTeam()
{
	return (TeamTypes)Legacy::game()->getActiveTeam();
}
//------------------------------------------------------------------------------
int CvDllGameAsynch::GetGameTurn() const
{
	return Legacy::game()->getGameTurn();
}
//------------------------------------------------------------------------------
GameSpeedTypes CvDllGameAsynch::GetGameSpeedType() const
{
	LEGACY_UNUSED_FUNCTION();
	return NO_GAMESPEED;
}
//------------------------------------------------------------------------------
GameStateTypes CvDllGameAsynch::GetGameState()
{
	return (GameStateTypes)Legacy::game()->getGameState();
}
//------------------------------------------------------------------------------
HandicapTypes CvDllGameAsynch::GetHandicapType() const
{
	LEGACY_UNUSED_FUNCTION();
	return NO_HANDICAP;
}
//------------------------------------------------------------------------------
int CvDllGameAsynch::IsAction(int iKeyStroke, bool bAlt, bool bShift, bool bCtrl)
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
bool CvDllGameAsynch::IsDebugMode() const
{
	return Legacy::game()->isDebugMode();
}
//------------------------------------------------------------------------------
bool CvDllGameAsynch::IsFinalInitialized() const
{
	return Legacy::game()->isFinalInitialized();
}
//------------------------------------------------------------------------------
bool CvDllGameAsynch::IsGameMultiPlayer() const
{
	return Legacy::game()->isGameMultiPlayer();
}
//------------------------------------------------------------------------------
bool CvDllGameAsynch::IsHotSeat() const
{
	return Legacy::game()->isHotSeat();
}
//------------------------------------------------------------------------------
bool CvDllGameAsynch::IsMPOption(MultiplayerOptionTypes eIndex) const
{
	return Legacy::game()->isMPOption(eIndex);
}
//------------------------------------------------------------------------------
bool CvDllGameAsynch::IsNetworkMultiPlayer() const
{
	return Legacy::game()->isNetworkMultiPlayer();
}
//------------------------------------------------------------------------------
bool CvDllGameAsynch::IsOption(GameOptionTypes eIndex) const
{
	return Legacy::game()->isOption(eIndex);
}
//------------------------------------------------------------------------------
bool CvDllGameAsynch::IsPaused()
{
	return Legacy::game()->isPaused();
}
//------------------------------------------------------------------------------
bool CvDllGameAsynch::IsPbem() const
{
	return Legacy::game()->isPbem();
}
//------------------------------------------------------------------------------
bool CvDllGameAsynch::IsTeamGame() const
{
	LEGACY_UNUSED_FUNCTION();
	return false;
}
//------------------------------------------------------------------------------
bool CvDllGameAsynch::TunerEverConnected() const
{
	return Legacy::game()->wasTunerEverConnected();
}
