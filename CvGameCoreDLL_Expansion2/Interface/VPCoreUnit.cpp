#include "CvGameCoreDLLPCH.h"
#include "VPCoreImplementations.h"
#include "VPObjectHandles.h"

// IUnit: every function forwards to its CvUnit, m_object.

using VPInterface::int32;
using VPInterface::uint32;
using VPInterface::uint64;
using ObjectHandles::handle;
using ObjectHandles::plotIndex;

uint64 UnitImplementation::getUID() const { return handle(m_object).uid; }
int32 UnitImplementation::getId() const { return m_object->GetID(); }
int32 UnitImplementation::getOwner() const { return m_object->getOwner(); }
int32 UnitImplementation::getTeam() const { return m_object->getTeam(); }
int32 UnitImplementation::getUnitType() const { return m_object->getUnitType(); }
int32 UnitImplementation::getUnitCombatType() const { return m_object->getUnitCombatType(); }
int32 UnitImplementation::getDomainType() const { return m_object->getDomainType(); }
int32 UnitImplementation::getCivilizationType() const { return m_object->getCivilizationType(); }
uint32 UnitImplementation::getName(const Array<char>& buffer) const { return copyText(m_object->getName(), buffer); }
int32 UnitImplementation::getPlotIndex() const { return plotIndex(m_object->plot()); }
int32 UnitImplementation::getX() const { return m_object->getX(); }
int32 UnitImplementation::getY() const { return m_object->getY(); }
int32 UnitImplementation::getFacingDirection(bool checkLineOfSight) const
{
	return m_object->getFacingDirection(checkLineOfSight);
}
int32 UnitImplementation::getDamage() const { return m_object->getDamage(); }
int32 UnitImplementation::getMaxHitPoints() const { return m_object->GetMaxHitPoints(); }
int32 UnitImplementation::getMoves() const { return m_object->getMoves(); }
bool UnitImplementation::isEmbarked() const { return m_object->isEmbarked(); }
bool UnitImplementation::isGarrisoned() const { return m_object->IsGarrisoned(); }
bool UnitImplementation::isBusy() const { return m_object->IsBusy(); }
bool UnitImplementation::isDelayedDeathExported() const { return m_object->isDelayedDeathExported(); }
bool UnitImplementation::isInvisible(int32 team, bool debug) const
{
	return m_object->isInvisible((TeamTypes)team, debug);
}
bool UnitImplementation::getHeadMission(UnitMission* mission) const
{
	const MissionData* pData = m_object->GetHeadMissionData();
	if (pData == NULL)
		return false;
	mission->mission = pData->eMissionType;
	mission->data1 = pData->iData1;
	mission->data2 = pData->iData2;
	mission->flags = pData->iFlags;
	mission->pushTurn = pData->iPushTurn;
	return true;
}
bool UnitImplementation::isBarbarian() const { return m_object->isBarbarian(); }
bool UnitImplementation::isCombatUnit() const { return m_object->IsCombatUnit(); }
bool UnitImplementation::isHoveringUnit() const { return m_object->IsHoveringUnit(); }
bool UnitImplementation::isTrade() const { return m_object->isTrade(); }
bool UnitImplementation::canFound() const { return m_object->isFound(); }
bool UnitImplementation::canWork() const { return m_object->IsWork(); }
bool UnitImplementation::canMoveImpassable() const { return m_object->canMoveImpassable(); }
bool UnitImplementation::isSelected() const { return m_object->IsSelected(); }
bool UnitImplementation::isFirstTimeSelected() const { return m_object->IsFirstTimeSelected(); }
bool UnitImplementation::readyToSelect() const { return m_object->ReadyToSelect(); }
bool UnitImplementation::canMoveInto(int32 plot, int32 moveFlags) const
{
	const CvPlot* pPlot = ObjectHandles::plot(plot);
	return pPlot && m_object->canMoveInto(*pPlot, moveFlags);
}
bool UnitImplementation::canSwapWithUnitHere(int32 plot) const
{
	const CvPlot* pPlot = ObjectHandles::plot(plot);
	return pPlot && m_object->CanSwapWithUnitHere(*pPlot);
}
bool UnitImplementation::canEmbarkOnto(int32 fromPlot, int32 toPlot, bool ignoreEmbarked) const
{
	const CvPlot* pFrom = ObjectHandles::plot(fromPlot);
	const CvPlot* pTo = ObjectHandles::plot(toPlot);
	return pFrom && pTo && m_object->canEmbarkOnto(*pFrom, *pTo, ignoreEmbarked);
}
bool UnitImplementation::canDisembarkOnto(int32 fromPlot, int32 toPlot, bool ignoreEmbarked) const
{
	const CvPlot* pFrom = ObjectHandles::plot(fromPlot);
	const CvPlot* pTo = ObjectHandles::plot(toPlot);
	return pFrom && pTo && m_object->canDisembarkOnto(*pFrom, *pTo, ignoreEmbarked);
}
int32 UnitImplementation::getDeclareWarMove(int32 plot) const
{
	const CvPlot* pPlot = ObjectHandles::plot(plot);
	return pPlot ? m_object->GetDeclareWarMove(*pPlot) : NO_TEAM;
}
bool UnitImplementation::canDoInterfaceMode(int32 interfaceMode, bool testVisibility) const
{
	return m_object->CanDoInterfaceMode((InterfaceModeTypes)interfaceMode, testVisibility);
}
ISyncArchive* UnitImplementation::getSyncArchive() const { return &m_object->getSyncArchive(); }
