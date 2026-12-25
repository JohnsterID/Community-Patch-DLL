/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */

#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllPlot.h"
#include "CvDllContext.h"
#include "CvDllCity.h"
#include "CvDllUnit.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyObjects.h"

CvDllPlot::CvDllPlot(IPlot* pPlot)
	: m_uiRefCount(1)
	, m_pPlot(pPlot)
{
	ASSERT(pPlot != NULL, "SHOULD NOT HAPPEN");
}
//------------------------------------------------------------------------------
CvDllPlot::~CvDllPlot()
{
}
//------------------------------------------------------------------------------
void* CvDllPlot::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvPlot1::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllPlot::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllPlot::DecrementReference()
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
unsigned int CvDllPlot::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllPlot::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllPlot::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllPlot::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
TeamTypes CvDllPlot::GetTeam() const
{
	return (TeamTypes)m_pPlot->getTeam();
}
//------------------------------------------------------------------------------
FogOfWarModeTypes CvDllPlot::GetActiveFogOfWarMode() const
{
	return (FogOfWarModeTypes)m_pPlot->getActiveFogOfWarMode();
}
//------------------------------------------------------------------------------
void CvDllPlot::UpdateCenterUnit()
{
	Legacy::gameUnsafe()->updateCenterUnit(m_pPlot->getPlotIndex());
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsAdjacent(ICvPlot1* pPlot) const
{
	return pPlot != NULL && m_pPlot->isAdjacent(Legacy::unwrapPlot(pPlot));
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsRiver() const
{
	return m_pPlot->isRiver();
}
//------------------------------------------------------------------------------
ICvPlot1* CvDllPlot::GetNeighboringPlot(DirectionTypes eDirection) const
{
	LEGACY_UNUSED_FUNCTION();
	return NULL;
}
//------------------------------------------------------------------------------
int CvDllPlot::GetBuildTime(BuildTypes eBuild, PlayerTypes ePlayer) const
{
	return m_pPlot->getBuildTime(eBuild, ePlayer);
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsVisible(TeamTypes eTeam, bool bDebug) const
{
	return m_pPlot->isVisible(eTeam, bDebug);
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsCity() const
{
	return m_pPlot->isCity();
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsEnemyCity(ICvUnit1* pUnit) const
{
	return m_pPlot->isEnemyCity(Legacy::unwrap(pUnit));
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsFighting() const
{
	return m_pPlot->isFighting();
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsTradeRoute(PlayerTypes ePlayer) const
{
	return m_pPlot->isCityConnection(ePlayer);
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsImpassable() const
{
	return m_pPlot->isImpassable();
}
//------------------------------------------------------------------------------
void CvDllPlot::GetPosition(int& iX, int& iY) const
{
	iX = m_pPlot->getX();
	iY = m_pPlot->getY();
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsNEOfRiver() const
{
	return m_pPlot->isNEOfRiver();
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsWOfRiver() const
{
	return m_pPlot->isWOfRiver();
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsNWOfRiver() const
{
	return m_pPlot->isNWOfRiver();
}
//------------------------------------------------------------------------------
FlowDirectionTypes CvDllPlot::GetRiverEFlowDirection() const
{
	return (FlowDirectionTypes)m_pPlot->getRiverEFlowDirection();
}
//------------------------------------------------------------------------------
FlowDirectionTypes CvDllPlot::GetRiverSEFlowDirection() const
{
	return (FlowDirectionTypes)m_pPlot->getRiverSEFlowDirection();
}
//------------------------------------------------------------------------------
FlowDirectionTypes CvDllPlot::GetRiverSWFlowDirection() const
{
	return (FlowDirectionTypes)m_pPlot->getRiverSWFlowDirection();
}
//------------------------------------------------------------------------------
PlayerTypes CvDllPlot::GetOwner() const
{
	return (PlayerTypes)m_pPlot->getOwner();
}
//------------------------------------------------------------------------------
PlotTypes CvDllPlot::GetPlotType() const
{
	return (PlotTypes)m_pPlot->getPlotType();
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsWater() const
{
	return m_pPlot->isWater();
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsHills() const
{
	return m_pPlot->isHills();
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsOpenGround() const
{
	LEGACY_UNUSED_FUNCTION();
	return false;
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsMountain() const
{
	return m_pPlot->isMountain();
}
//------------------------------------------------------------------------------
TerrainTypes CvDllPlot::GetTerrainType() const
{
	return (TerrainTypes)m_pPlot->getTerrainType();
}
//------------------------------------------------------------------------------
FeatureTypes CvDllPlot::GetFeatureType() const
{
	return (FeatureTypes)m_pPlot->getFeatureType();
}
//------------------------------------------------------------------------------
ResourceTypes CvDllPlot::GetResourceType(TeamTypes eTeam) const
{
	return (ResourceTypes)m_pPlot->getResourceType(eTeam);
}
//------------------------------------------------------------------------------
int CvDllPlot::GetNumResource() const
{
	return m_pPlot->getNumResource();
}
//------------------------------------------------------------------------------
ImprovementTypes CvDllPlot::GetImprovementType() const
{
	return (ImprovementTypes)m_pPlot->getImprovementType();
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsImprovementPillaged() const
{
	LEGACY_UNUSED_FUNCTION();
	return false;
}
//------------------------------------------------------------------------------
GenericWorldAnchorTypes CvDllPlot::GetWorldAnchor() const
{
	return (GenericWorldAnchorTypes)m_pPlot->getWorldAnchor();
}
//------------------------------------------------------------------------------
int CvDllPlot::GetWorldAnchorData() const
{
	return m_pPlot->getWorldAnchorData();
}
//------------------------------------------------------------------------------
RouteTypes CvDllPlot::GetRouteType() const
{
	return (RouteTypes)m_pPlot->getRouteType();
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsRoutePillaged() const
{
	return m_pPlot->isRoutePillaged();
}
//------------------------------------------------------------------------------
ICvCity1* CvDllPlot::GetPlotCity() const
{
	return Legacy::newWrapper(m_pPlot->getCity());
}
//------------------------------------------------------------------------------
ICvCity1* CvDllPlot::GetWorkingCity() const
{
	LEGACY_UNUSED_FUNCTION();
	return NULL;
}
//------------------------------------------------------------------------------
bool CvDllPlot::IsRevealed(TeamTypes eTeam, bool bDebug) const
{
	return m_pPlot->isRevealed(eTeam, bDebug);
}
//------------------------------------------------------------------------------
ImprovementTypes CvDllPlot::GetRevealedImprovementType(TeamTypes eTeam, bool bDebug) const
{
	LEGACY_UNUSED_FUNCTION();
	return NO_IMPROVEMENT;
}
//------------------------------------------------------------------------------
int CvDllPlot::GetBuildProgress(BuildTypes eBuild) const
{
	return m_pPlot->getBuildProgress(eBuild);
}
//------------------------------------------------------------------------------
bool CvDllPlot::GetAnyBuildProgress() const
{
	LEGACY_UNUSED_FUNCTION();
	return false;
}
//------------------------------------------------------------------------------
void CvDllPlot::UpdateLayout(bool bDebug)
{
	Legacy::gameUnsafe()->updatePlotLayout(m_pPlot->getPlotIndex(), bDebug);
}
//------------------------------------------------------------------------------
ICvUnit1* CvDllPlot::GetCenterUnit()
{
	return Legacy::newWrapper(m_pPlot->getCenterUnit());
}
//------------------------------------------------------------------------------
int CvDllPlot::GetNumUnits() const
{
	return m_pPlot->getNumUnits();
}
//------------------------------------------------------------------------------
ICvUnit1* CvDllPlot::GetUnitByIndex(int iIndex) const
{
	return Legacy::newWrapper(m_pPlot->getUnitByIndex(iIndex));
}
//------------------------------------------------------------------------------
void CvDllPlot::AddUnit(ICvUnit1* pUnit, bool bUpdate)
{
	// Nothing to do: the exe calls this after a sync check that changed a unit's position, but the gamecore has already
	// moved the unit itself.
}
//------------------------------------------------------------------------------
void CvDllPlot::RemoveUnit(ICvUnit1* pUnit, bool bUpdate)
{
	// Nothing to do, see AddUnit
}
//------------------------------------------------------------------------------
const IDInfo* CvDllPlot::NextUnitNode(const IDInfo* pNode) const
{
	// The overload that the exe uses
	return const_cast<CvDllPlot*>(this)->NextUnitNode(const_cast<IDInfo*>(pNode));
}
//------------------------------------------------------------------------------
IDInfo* CvDllPlot::NextUnitNode(IDInfo* pNode)
{
	for (size_t i = 0; i + 1 < m_unitNodes.size(); ++i)
	{
		if (&m_unitNodes[i] == pNode)
			return &m_unitNodes[i + 1];
	}
	return NULL;
}
//------------------------------------------------------------------------------
IDInfo* CvDllPlot::HeadUnitNode()
{
	// The exe walks the list at once, with this object, and changes nothing meanwhile
	m_unitNodes.clear();
	const int iNumUnits = m_pPlot->getNumUnits();
	for (int i = 0; i < iNumUnits; ++i)
	{
		const IUnit* pUnit = m_pPlot->getUnitByIndex(i);
		if (pUnit != NULL)
			m_unitNodes.push_back(IDInfo((PlayerTypes)pUnit->getOwner(), pUnit->getId()));
	}
	return m_unitNodes.empty() ? NULL : &m_unitNodes[0];
}
//------------------------------------------------------------------------------
int CvDllPlot::GetPlotIndex() const
{
	return m_pPlot->getPlotIndex();
}
//------------------------------------------------------------------------------
char CvDllPlot::GetContinentType() const
{
	return (char)m_pPlot->getContinentType();
}
//------------------------------------------------------------------------------
FAutoArchive& CvDllPlot::GetSyncArchive()
{
	return m_syncArchive.get(m_pPlot->getSyncArchive());
}
//------------------------------------------------------------------------------