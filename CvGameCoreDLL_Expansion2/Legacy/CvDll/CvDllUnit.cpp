/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllUnit.h"
#include "CvDllContext.h"
#include "CvDllMissionData.h"
#include "CvDllPlot.h"
#include "CvDllUnitInfo.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyInfoData.h"
#include "Legacy/LegacyObjects.h"

CvDllUnit::CvDllUnit(IUnit* pUnit)
	: m_uiRefCount(1)
	, m_pUnit(pUnit)
	, m_handle(pUnit->getHandle())
{
}
//------------------------------------------------------------------------------
CvDllUnit::~CvDllUnit()
{
}
//------------------------------------------------------------------------------
void* CvDllUnit::QueryInterface(GUID guidInterface)
{
	if(	guidInterface == ICvUnknown::GetInterfaceId()	||
	    guidInterface == ICvUnit1::GetInterfaceId()		||
		guidInterface == ICvUnit2::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllUnit::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllUnit::DecrementReference()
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
unsigned int CvDllUnit::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllUnit::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllUnit::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllUnit::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
int CvDllUnit::GetID() const
{
	return m_pUnit->getId();
}
//------------------------------------------------------------------------------
PlayerTypes CvDllUnit::GetOwner() const
{
	return (PlayerTypes)m_pUnit->getOwner();
}
//------------------------------------------------------------------------------
int CvDllUnit::GetDamage() const
{
	return m_pUnit->getDamage();
}
//------------------------------------------------------------------------------
int CvDllUnit::GetMoves() const
{
	return m_pUnit->getMoves();
}
//------------------------------------------------------------------------------
bool CvDllUnit::IsSelected() const
{
	return m_pUnit->isSelected();
}
//------------------------------------------------------------------------------
int CvDllUnit::GetMaxHitPoints() const
{
	return m_pUnit->getMaxHitPoints();
}
//------------------------------------------------------------------------------
CivilizationTypes CvDllUnit::GetCivilizationType() const
{
	return (CivilizationTypes)m_pUnit->getCivilizationType();
}
//------------------------------------------------------------------------------
TeamTypes CvDllUnit::GetTeam() const
{
	return (TeamTypes)m_pUnit->getTeam();
}
//------------------------------------------------------------------------------
DomainTypes CvDllUnit::GetDomainType() const
{
	return (DomainTypes)m_pUnit->getDomainType();
}
//------------------------------------------------------------------------------
bool CvDllUnit::IsCombatUnit() const
{
	return m_pUnit->isCombatUnit();
}
//------------------------------------------------------------------------------
bool CvDllUnit::IsBarbarian() const
{
	return m_pUnit->isBarbarian();
}
//------------------------------------------------------------------------------
bool CvDllUnit::IsHoveringUnit() const
{
	return m_pUnit->isHoveringUnit();
}
//------------------------------------------------------------------------------
bool CvDllUnit::IsInvisible(TeamTypes eTeam, bool bDebug) const
{
	return m_pUnit->isInvisible(eTeam, bDebug);
}
//------------------------------------------------------------------------------
bool CvDllUnit::CanMoveImpassable() const
{
	return m_pUnit->canMoveImpassable();
}
//------------------------------------------------------------------------------
DirectionTypes CvDllUnit::GetFacingDirection(bool checkLineOfSightProperty) const
{
	return (DirectionTypes)m_pUnit->getFacingDirection(checkLineOfSightProperty);
}
//------------------------------------------------------------------------------
ICvPlot1* CvDllUnit::GetPlot() const
{
	return Legacy::newPlotWrapper(m_pUnit->getPlotIndex());
}
//------------------------------------------------------------------------------
ICvUnitInfo1* DLLCALL CvDllUnit::GetUnitInfo() const
{
	return Legacy::infoData().units.get(m_pUnit->getUnitType());
}
//------------------------------------------------------------------------------
bool CvDllUnit::IsEmbarked() const
{
	return m_pUnit->isEmbarked();
}
//------------------------------------------------------------------------------
bool CvDllUnit::IsGarrisoned() const
{
	return m_pUnit->isGarrisoned();
}
//------------------------------------------------------------------------------
ICvMissionData1* CvDllUnit::GetHeadMissionData() const
{
	UnitMission kMission;
	return m_pUnit->getHeadMission(&kMission) ? new CvDllMissionData(kMission) : NULL;
}
//------------------------------------------------------------------------------
UnitCombatTypes CvDllUnit::GetUnitCombatType()
{
	return (UnitCombatTypes)m_pUnit->getUnitCombatType();
}
//------------------------------------------------------------------------------
int CvDllUnit::GetX() const
{
	return m_pUnit->getX();
}
//------------------------------------------------------------------------------
int CvDllUnit::GetY() const
{
	return m_pUnit->getY();
}
//------------------------------------------------------------------------------
void CvDllUnit::GetPosition(int& iX, int& iY) const
{
	iX = m_pUnit->getX();
	iY = m_pUnit->getY();
}
//------------------------------------------------------------------------------
bool CvDllUnit::CanSwapWithUnitHere(ICvPlot1* pPlot) const
{
	return pPlot != NULL && m_pUnit->canSwapWithUnitHere(Legacy::unwrapPlot(pPlot));
}
//------------------------------------------------------------------------------
bool CvDllUnit::CanEmbarkOnto(ICvPlot1* pOriginPlot, ICvPlot1* pTargetPlot, bool bOverrideEmbarkedCheck) const
{
	return pOriginPlot != NULL && pTargetPlot != NULL
		&& m_pUnit->canEmbarkOnto(Legacy::unwrapPlot(pOriginPlot), Legacy::unwrapPlot(pTargetPlot),
			bOverrideEmbarkedCheck);
}
//------------------------------------------------------------------------------
bool CvDllUnit::CanDisembarkOnto(ICvPlot1* pOriginPlot, ICvPlot1* pTargetPlot, bool bOverrideEmbarkedCheck) const
{
	return pOriginPlot != NULL && pTargetPlot != NULL
		&& m_pUnit->canDisembarkOnto(Legacy::unwrapPlot(pOriginPlot), Legacy::unwrapPlot(pTargetPlot),
			bOverrideEmbarkedCheck);
}
//------------------------------------------------------------------------------
bool CvDllUnit::IsFirstTimeSelected() const
{
	return m_pUnit->isFirstTimeSelected();
}
//------------------------------------------------------------------------------
UnitTypes CvDllUnit::GetUnitType() const
{
	return (UnitTypes)m_pUnit->getUnitType();
}
//------------------------------------------------------------------------------
bool CvDllUnit::IsDelayedDeathExported() const
{
	return m_pUnit->isDelayedDeathExported();
}
//------------------------------------------------------------------------------
bool CvDllUnit::IsBusy() const
{
	return m_pUnit->isBusy();
}
//------------------------------------------------------------------------------
void CvDllUnit::SetupGraphical()
{
	Legacy::gameUnsafe()->setupUnitGraphical(m_handle);
}
//------------------------------------------------------------------------------
CvString CvDllUnit::GetName() const
{
	char szName[256];
	const uint uiLength = m_pUnit->getName(Array<char>::make(szName, sizeof(szName)));
	if (uiLength < sizeof(szName))
		return szName;
	std::vector<char> longName(uiLength + 1);
	m_pUnit->getName(Array<char>::make(&longName[0], uiLength + 1));
	return &longName[0];
}
//------------------------------------------------------------------------------
void CvDllUnit::DoCommand(CommandTypes eCommand, int iData1, int iData2)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
bool CvDllUnit::CanDoInterfaceMode(InterfaceModeTypes eInterfaceMode, bool bTestVisibility)
{
	return m_pUnit->canDoInterfaceMode(eInterfaceMode, bTestVisibility);
}
//------------------------------------------------------------------------------
IDInfo CvDllUnit::GetIDInfo() const
{
	return IDInfo((PlayerTypes)m_pUnit->getOwner(), m_pUnit->getId());
}
//------------------------------------------------------------------------------
int CvDllUnit::MovesLeft() const
{
	return max(0, (int)m_pUnit->getMoves());
}
//------------------------------------------------------------------------------
bool CvDllUnit::CanMoveInto(ICvPlot1* pPlot, byte bMoveFlags) const
{
	return pPlot != NULL && m_pUnit->canMoveInto(Legacy::unwrapPlot(pPlot), bMoveFlags);
}
//------------------------------------------------------------------------------
TeamTypes CvDllUnit::GetDeclareWarMove(ICvPlot1* pPlot) const
{
	return pPlot != NULL ? (TeamTypes)m_pUnit->getDeclareWarMove(Legacy::unwrapPlot(pPlot)) : NO_TEAM;
}
//------------------------------------------------------------------------------
bool CvDllUnit::ReadyToSelect() const
{
	return m_pUnit->readyToSelect();
}
//------------------------------------------------------------------------------
bool CvDllUnit::CanFound() const
{
	return m_pUnit->canFound();
}
//------------------------------------------------------------------------------
bool CvDllUnit::CanWork() const
{
	return m_pUnit->canWork();
}
//------------------------------------------------------------------------------
bool CvDllUnit::IsTrade() const
{
	return m_pUnit->isTrade();
}
//------------------------------------------------------------------------------
FAutoArchive& CvDllUnit::GetSyncArchive()
{
	return m_syncArchive.get(m_pUnit->getSyncArchive());
}
//------------------------------------------------------------------------------