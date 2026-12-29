#include "CvGameCoreDLLPCH.h"
#include "VpCoreImplementations.h"
#include "VpObjectHandles.h"

// IPlot: every function forwards to its CvPlot, m_object.

using VpInterface::int32;
using ObjectHandles::interfaceOf;

int32 PlotImplementation::getPlotIndex() const { return m_object->GetPlotIndex(); }
VpInterface::uint64 PlotImplementation::getUID() const { return ScriptingUID(m_object).raw(); }
int32 PlotImplementation::getX() const { return m_object->getX(); }
int32 PlotImplementation::getY() const { return m_object->getY(); }
int32 PlotImplementation::getContinentType() const { return m_object->GetContinentType(); }
bool PlotImplementation::isAdjacent(int32 plot) const { return m_object->isAdjacent(ObjectHandles::plot(plot)); }
int32 PlotImplementation::getPlotType() const { return m_object->getPlotType(); }
int32 PlotImplementation::getTerrainType() const { return m_object->getTerrainType(); }
int32 PlotImplementation::getFeatureType() const { return m_object->getFeatureType(); }
bool PlotImplementation::isWater() const { return m_object->isWater(); }
bool PlotImplementation::isHills() const { return m_object->isHills(); }
bool PlotImplementation::isMountain() const { return m_object->isMountain(); }
bool PlotImplementation::isImpassable() const
{
	const PlayerTypes eOwner = m_object->getOwner();
	return m_object->isImpassable(eOwner != NO_PLAYER ? GET_PLAYER(eOwner).getTeam() : BARBARIAN_TEAM);
}
bool PlotImplementation::isRiver() const { return m_object->isRiver(); }
bool PlotImplementation::isNEOfRiver() const { return m_object->isNEOfRiver(); }
bool PlotImplementation::isWOfRiver() const { return m_object->isWOfRiver(); }
bool PlotImplementation::isNWOfRiver() const { return m_object->isNWOfRiver(); }
int32 PlotImplementation::getRiverEFlowDirection() const { return m_object->getRiverEFlowDirection(); }
int32 PlotImplementation::getRiverSEFlowDirection() const { return m_object->getRiverSEFlowDirection(); }
int32 PlotImplementation::getRiverSWFlowDirection() const { return m_object->getRiverSWFlowDirection(); }
int32 PlotImplementation::getResourceType(int32 team) const { return m_object->getResourceType((TeamTypes)team); }
int32 PlotImplementation::getNumResource() const { return m_object->getNumResource(); }
int32 PlotImplementation::getImprovementType() const { return m_object->getImprovementType(); }
int32 PlotImplementation::getRouteType() const { return m_object->getRouteType(); }
bool PlotImplementation::isImprovementPillaged() const { return m_object->IsImprovementPillaged(); }
bool PlotImplementation::isRoutePillaged() const { return m_object->IsRoutePillaged(); }
bool PlotImplementation::isCityConnection(int32 player) const
{
	return m_object->IsCityConnection((PlayerTypes)player);
}
int32 PlotImplementation::getWorldAnchor() const { return m_object->GetWorldAnchor(); }
int32 PlotImplementation::getWorldAnchorData() const { return m_object->GetWorldAnchorData(); }
int32 PlotImplementation::getBuildTime(int32 build, int32 player) const
{
	return m_object->getBuildTime((BuildTypes)build, (PlayerTypes)player);
}
int32 PlotImplementation::getBuildProgress(int32 build) const { return m_object->getBuildProgress((BuildTypes)build); }
int32 PlotImplementation::getOwner() const { return m_object->getOwner(); }
int32 PlotImplementation::getTeam() const { return m_object->getTeam(); }
bool PlotImplementation::isVisible(int32 team, bool debug) const
{
	return m_object->isVisible((TeamTypes)team, debug);
}
bool PlotImplementation::isRevealed(int32 team, bool debug) const
{
	return m_object->isRevealed((TeamTypes)team, debug);
}
int32 PlotImplementation::getRevealedOwner(int32 team) const { return m_object->getRevealedOwner((TeamTypes)team); }
int32 PlotImplementation::getRevealedImprovementType(int32 team) const
{
	return m_object->getRevealedImprovementType((TeamTypes)team);
}
int32 PlotImplementation::getRevealedRouteType(int32 team) const
{
	return m_object->getRevealedRouteType((TeamTypes)team);
}
int32 PlotImplementation::getActiveFogOfWarMode() const { return m_object->GetActiveFogOfWarMode(); }
bool PlotImplementation::isCity() const { return m_object->isCity(); }
ICity* PlotImplementation::getCity() const { return interfaceOf(m_object->getPlotCity()); }
bool PlotImplementation::isEnemyCity(UnitHandle unit) const
{
	const CvUnit* pUnit = ObjectHandles::unit(unit);
	return pUnit && m_object->isEnemyCity(*pUnit);
}
bool PlotImplementation::isFighting() const { return m_object->isFighting(); }
IUnit* PlotImplementation::getCenterUnit() const { return interfaceOf(m_object->getCenterUnit()); }
int32 PlotImplementation::getNumUnits() const { return m_object->getNumUnits(); }
IUnit* PlotImplementation::getUnitByIndex(int32 index) const { return interfaceOf(m_object->getUnitByIndex(index)); }
ISyncArchive* PlotImplementation::getSyncArchive() const { return &m_object->getSyncArchive(); }
