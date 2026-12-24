/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllPlayer.h"
#include "CvDllContext.h"
#include "CvDllDealAI.h"
#include "CvDllDiplomacyAI.h"
#include "CvDllCity.h"
#include "CvDllPlot.h"
#include "CvDllUnit.h"

#include "Legacy/LegacySyncArchive.h"
#include "Legacy/LegacyStream.h"
#include "Legacy/LegacySaveReader.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyExe.h"
#include "Legacy/LegacyObjects.h"


CvDllPlayer::CvDllPlayer(PlayerTypes ePlayer)
	: m_uiRefCount(1)
	, m_ePlayer(ePlayer)
	, m_pPlayer(Legacy::game()->getPlayer(ePlayer))
{
	if(Legacy::exe())
		Legacy::exe()->GetGameCoreLock();
}
//------------------------------------------------------------------------------
CvDllPlayer::~CvDllPlayer()
{
	if(Legacy::exe())
		Legacy::exe()->ReleaseGameCoreLock();
}
//------------------------------------------------------------------------------
void* CvDllPlayer::QueryInterface(GUID guidInterface)
{
	if(	guidInterface == ICvUnknown::GetInterfaceId() ||
		guidInterface == ICvPlayer1::GetInterfaceId() ||
		guidInterface == ICvPlayer2::GetInterfaceId() ||
		guidInterface == ICvPlayer3::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllPlayer::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllPlayer::DecrementReference()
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
unsigned int CvDllPlayer::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllPlayer::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllPlayer::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllPlayer::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
void CvDllPlayer::Init(PlayerTypes eID)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPlayer::SetupGraphical()
{
	Legacy::gameSetup()->setupPlayerGraphical(m_ePlayer);
}
//------------------------------------------------------------------------------
void CvDllPlayer::LaterInit()
{
	Legacy::gameSetup()->laterInitPlayer(m_ePlayer);
}
//------------------------------------------------------------------------------
void CvDllPlayer::Uninit()
{
	Legacy::gameSetup()->uninitPlayer(m_ePlayer);
}
//------------------------------------------------------------------------------
bool CvDllPlayer::IsHuman() const
{
	return m_pPlayer->isHuman();
}
//------------------------------------------------------------------------------
bool CvDllPlayer::IsBarbarian() const
{
	return m_pPlayer->isBarbarian();
}
//------------------------------------------------------------------------------
const char* CvDllPlayer::GetName() const
{
	return m_pPlayer->getName();
}
//------------------------------------------------------------------------------
const char* const CvDllPlayer::GetNickName() const
{
	return m_pPlayer->getNickName();
}
//------------------------------------------------------------------------------
ArtStyleTypes CvDllPlayer::GetArtStyleType() const
{
	return (ArtStyleTypes)m_pPlayer->getArtStyleType();
}
//------------------------------------------------------------------------------
ICvUnit1* CvDllPlayer::GetFirstReadyUnit()
{
	return Legacy::newWrapper(m_pPlayer->getFirstReadyUnit());
}
//------------------------------------------------------------------------------
bool CvDllPlayer::HasBusyUnit() const
{
	return m_pPlayer->hasBusyUnit();
}
//------------------------------------------------------------------------------
bool CvDllPlayer::HasBusyUnitOrCity() const
{
	return m_pPlayer->hasBusyUnitOrCity();
}
//------------------------------------------------------------------------------
int CvDllPlayer::GetScore(bool bFinal, bool bVictory) const
{
	return m_pPlayer->getScore(bFinal, bVictory);
}
//------------------------------------------------------------------------------
ICvPlot1* CvDllPlayer::GetStartingPlot() const
{
	return Legacy::newPlotWrapper(m_pPlayer->getStartingPlot());
}
//------------------------------------------------------------------------------
ICvCity1* CvDllPlayer::GetCapitalCity()
{
	return Legacy::newWrapper(m_pPlayer->getCapitalCity());
}
//------------------------------------------------------------------------------
bool CvDllPlayer::IsHasLostCapital() const
{
	return m_pPlayer->hasLostCapital();
}
//------------------------------------------------------------------------------
void CvDllPlayer::SetStartTime(uint uiStartTime)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
bool CvDllPlayer::IsMinorCiv() const
{
	return m_pPlayer->isMinorCiv();
}
//------------------------------------------------------------------------------
bool CvDllPlayer::IsAlive() const
{
	return m_pPlayer->isAlive();
}
//------------------------------------------------------------------------------
bool CvDllPlayer::IsEverAlive() const
{
	return m_pPlayer->isEverAlive();
}
//------------------------------------------------------------------------------
bool CvDllPlayer::IsTurnActive() const
{
	return m_pPlayer->isTurnActive();
}
//------------------------------------------------------------------------------
void CvDllPlayer::SetTurnActive(bool bNewValue, bool bDoTurn)
{
	Legacy::gameUnsafe()->setTurnActive(m_ePlayer, bNewValue, bDoTurn);
}
//------------------------------------------------------------------------------
bool CvDllPlayer::IsSimultaneousTurns() const
{
	return m_pPlayer->isSimultaneousTurns();
}
//------------------------------------------------------------------------------
PlayerTypes CvDllPlayer::GetID() const
{
	return (PlayerTypes)m_pPlayer->getId();
}
//------------------------------------------------------------------------------
HandicapTypes CvDllPlayer::GetHandicapType() const
{
	LEGACY_UNUSED_FUNCTION();
	return NO_HANDICAP;
}
//------------------------------------------------------------------------------
CivilizationTypes CvDllPlayer::GetCivilizationType() const
{
	return (CivilizationTypes)m_pPlayer->getCivilizationType();
}
//------------------------------------------------------------------------------
LeaderHeadTypes CvDllPlayer::GetLeaderType() const
{
	return (LeaderHeadTypes)m_pPlayer->getLeaderType();
}
//------------------------------------------------------------------------------
const char* CvDllPlayer::GetLeaderTypeKey() const
{
	return m_pPlayer->getLeaderTypeKey();
}
//------------------------------------------------------------------------------
EraTypes CvDllPlayer::GetCurrentEra() const
{
	return (EraTypes)m_pPlayer->getCurrentEra();
}
//------------------------------------------------------------------------------
TeamTypes CvDllPlayer::GetTeam() const
{
	return (TeamTypes)m_pPlayer->getTeam();
}
//------------------------------------------------------------------------------
PlayerColorTypes CvDllPlayer::GetPlayerColor() const
{
	return (PlayerColorTypes)m_pPlayer->getPlayerColor();
}
//------------------------------------------------------------------------------
bool CvDllPlayer::IsOption(PlayerOptionTypes eIndex) const
{
	return m_pPlayer->isOption(eIndex);
}
//------------------------------------------------------------------------------
bool CvDllPlayer::IsOptionKey(PlayerOptionTypes eOptionID) const
{
	return m_pPlayer->isOption(eOptionID);
}
//------------------------------------------------------------------------------
ICvCity1* CvDllPlayer::FirstCity(int* pIterIdx, bool bRev)
{
	// The iterator is the index in the player's list
	*pIterIdx = bRev ? m_pPlayer->getNumCities() - 1 : 0;
	return Legacy::newWrapper(m_pPlayer->getCityByIndex(*pIterIdx));
}
//------------------------------------------------------------------------------
ICvCity1* CvDllPlayer::NextCity(int* pIterIdx, bool bRev)
{
	*pIterIdx += bRev ? -1 : 1;
	return Legacy::newWrapper(m_pPlayer->getCityByIndex(*pIterIdx));
}
//------------------------------------------------------------------------------
int CvDllPlayer::GetNumCities() const
{
	return m_pPlayer->getNumCities();
}
//------------------------------------------------------------------------------
ICvCity1* CvDllPlayer::GetCity(int iID)
{
	return Legacy::newWrapper(m_pPlayer->getCity(iID));
}
//------------------------------------------------------------------------------
ICvUnit1* CvDllPlayer::GetUnit(int iID)
{
	return Legacy::newWrapper(m_pPlayer->getUnit(iID));
}
//------------------------------------------------------------------------------
ICvUnit1* CvDllPlayer::FirstUnit(int* pIterIdx, bool bRev)
{
	// The iterator is the index in the player's list
	*pIterIdx = bRev ? m_pPlayer->getNumUnits() - 1 : 0;
	return Legacy::newWrapper(m_pPlayer->getUnitByIndex(*pIterIdx));
}
//------------------------------------------------------------------------------
ICvUnit1* CvDllPlayer::NextUnit(int* pIterIdx, bool bRev)
{
	*pIterIdx += bRev ? -1 : 1;
	return Legacy::newWrapper(m_pPlayer->getUnitByIndex(*pIterIdx));
}
//------------------------------------------------------------------------------
int CvDllPlayer::GetPlotDanger(ICvPlot1* pPlot) const
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
int CvDllPlayer::GetCityDistanceHighwaterMark() const
{
	return m_pPlayer->getCityDistanceHighwaterMark();
}
//------------------------------------------------------------------------------
void CvDllPlayer::Disconnected()
{
	Legacy::gameUnsafe()->playerDisconnected(m_ePlayer);
}
//------------------------------------------------------------------------------
void CvDllPlayer::Reconnected()
{
	Legacy::gameUnsafe()->playerReconnected(m_ePlayer);
}
//------------------------------------------------------------------------------
void CvDllPlayer::SetBusyUnitUpdatesRemaining(int iUpdateCount)
{
	Legacy::gameUnsafe()->setBusyUnitUpdatesRemaining(m_ePlayer, iUpdateCount);
}
//------------------------------------------------------------------------------
bool CvDllPlayer::HasUnitsThatNeedAIUpdate() const
{
	return m_pPlayer->hasUnitsThatNeedAIUpdate();
}
//------------------------------------------------------------------------------
int CvDllPlayer::GetNumPolicyBranchesFinished() const
{
	return m_pPlayer->getNumPolicyBranchesFinished();
}
//------------------------------------------------------------------------------
void CvDllPlayer::Read(FStream_Type& legacyStream)
{
	Legacy::StreamScope kStream(legacyStream, Legacy::SaveReader::get(legacyStream));
	Legacy::gameSetup()->readPlayer(m_ePlayer, kStream.base());
}
//------------------------------------------------------------------------------
void CvDllPlayer::Write(FStream_Type& legacyStream) const
{
	Legacy::StreamScope kStream(legacyStream);
	m_pPlayer->write(kStream.base());
}
//------------------------------------------------------------------------------
FAutoArchive& CvDllPlayer::GetSyncArchive()
{
	return legacyEmptySyncArchive();
}
//------------------------------------------------------------------------------
int CvDllPlayer::GetGold() const
{
	return m_pPlayer->getGold();
}
//------------------------------------------------------------------------------
int CvDllPlayer::CalculateBaseNetGold()
{
	return m_pPlayer->calculateBaseNetGold();
}
//------------------------------------------------------------------------------
const char* CvDllPlayer::GetEmbarkedGraphicOverride()
{
	return m_pPlayer->getEmbarkedGraphicOverride();
}
//------------------------------------------------------------------------------
MinorCivTypes CvDllPlayer::GetMinorCivType() const
{
	return (MinorCivTypes)m_pPlayer->getMinorCivType();
}
//------------------------------------------------------------------------------
ICvDiplomacyAI1* CvDllPlayer::GetDiplomacyAI()
{
	return new CvDllDiplomacyAI(m_ePlayer);
}
//------------------------------------------------------------------------------
ICvDealAI1* CvDllPlayer::GetDealAI()
{
	return new CvDllDealAI(m_ePlayer);
}
//------------------------------------------------------------------------------
bool CvDllPlayer::MayNotAnnex()
{
	return m_pPlayer->mayNotAnnex();
}

//------------------------------------------------------------------------------
bool CvDllPlayer::AddDiplomacyRequest(PlayerTypes ePlayerID, DiploUIStateTypes eDiploType, const char* pszMessage, LeaderheadAnimationTypes eAnimationType, int iExtraGameData)
{
	LEGACY_UNUSED_FUNCTION();
	return false;
}
//------------------------------------------------------------------------------
void CvDllPlayer::ActiveDiplomacyRequestComplete()
{
	Legacy::gameUnsafe()->activeDiplomacyRequestComplete(m_ePlayer);
}
//------------------------------------------------------------------------------
int CvDllPlayer::AddNotification(NotificationTypes eNotificationType, const char* strMessage, const char* strSummary, int iX, int iY, int iGameDataIndex, int iExtraGameData)
{
	return Legacy::gameUnsafe()->addNotification(m_ePlayer, eNotificationType, strMessage, strSummary, iX, iY,
		iGameDataIndex, iExtraGameData);
}
//------------------------------------------------------------------------------
void CvDllPlayer::ActivateNotification(int iLookupIndex)
{
	Legacy::gameUnsafe()->activateNotification(m_ePlayer, iLookupIndex);
}
//------------------------------------------------------------------------------
void CvDllPlayer::DismissNotification(int iLookupIndex, bool bUserInvoked)
{
	Legacy::gameUnsafe()->dismissNotification(m_ePlayer, iLookupIndex, bUserInvoked);
}
//------------------------------------------------------------------------------
bool CvDllPlayer::MayUserDismissNotification(int iLookupIndex)
{
	return m_pPlayer->mayUserDismissNotification(iLookupIndex);
}
//------------------------------------------------------------------------------
void CvDllPlayer::RebroadcastNotifications(void)
{
	Legacy::gameUnsafe()->rebroadcastNotifications(m_ePlayer);
}
//------------------------------------------------------------------------------
bool CvDllPlayer::GetCurrentResearchTech(TechTypes* pkTech, int *pkTurnsLeft) const
{
	LEGACY_UNUSED_FUNCTION();
	return false;
}

//------------------------------------------------------------------------------
bool CvDllPlayer::HasTurnTimerExpired()
{
	return Legacy::gameUnsafe()->hasTurnTimerExpired(m_ePlayer);
}

//------------------------------------------------------------------------------
