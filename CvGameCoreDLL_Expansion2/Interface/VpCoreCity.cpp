#include "CvGameCoreDLLPCH.h"
#include "VpCoreImplementations.h"
#include "VpObjectHandles.h"
#include "CvCityCitizens.h"

// ICity: every function forwards to its CvCity, m_object.

using VpInterface::int32;
using VpInterface::uint64;
using ObjectHandles::handle;
using ObjectHandles::plotIndex;

uint64 CityImplementation::getUID() const { return handle(m_object).uid; }
int32 CityImplementation::getId() const { return m_object->GetID(); }
int32 CityImplementation::getOwner() const { return m_object->getOwner(); }
int32 CityImplementation::getTeam() const { return m_object->getTeam(); }
const char* CityImplementation::getNameKey() const { return m_object->getNameKey(); }
int32 CityImplementation::getPlotIndex() const { return plotIndex(m_object->plot()); }
int32 CityImplementation::getX() const { return m_object->getX(); }
int32 CityImplementation::getY() const { return m_object->getY(); }
int32 CityImplementation::getCityPlot(int32 index) const
{
	return plotIndex(m_object->GetCityCitizens()->GetCityPlotFromIndex(index));
}
int32 CityImplementation::getNumWorkablePlots() const { return m_object->GetNumWorkablePlots(); }
bool CityImplementation::isWorkingPlot(int32 plot) const
{
	const CvPlot* pPlot = ObjectHandles::plot(plot);
	return pPlot && m_object->GetCityCitizens()->IsWorkingPlot(pPlot);
}
bool CityImplementation::canWork(int32 plot) const
{
	CvPlot* pPlot = ObjectHandles::plot(plot);
	return pPlot && m_object->GetCityCitizens()->IsCanWork(pPlot);
}
bool CityImplementation::canBuyPlot(int32 plot, bool ignoreCost) const
{
	const CvPlot* pPlot = ObjectHandles::plot(plot);
	return pPlot && m_object->CanBuyPlot(pPlot->getX(), pPlot->getY(), ignoreCost);
}
int32 CityImplementation::getPopulation() const { return m_object->getPopulation(); }
int32 CityImplementation::getCitySizeType() const { return m_object->getCitySizeType(); }
bool CityImplementation::isPuppet() const { return m_object->IsPuppet(); }
int32 CityImplementation::getMaxHitPoints() const { return m_object->GetMaxHitPoints(); }
int32 CityImplementation::getDamage() const { return m_object->getDamage(); }
int32 CityImplementation::getStrengthValue(bool forRangeStrike) const
{
	return m_object->getStrengthValue(forRangeStrike);
}
const char* CityImplementation::getCityBombardEffectTag() const { return m_object->GetCityBombardEffectTag(); }
int32 CityImplementation::getYieldRate(int32 yield) const
{
	if (yield < 0 || yield >= NUM_YIELD_TYPES)
		return 0;
	return m_object->getYieldRateTimes100((YieldTypes)yield) / 100;
}
int32 CityImplementation::getFoodTurnsLeft() const { return m_object->getFoodTurnsLeft(); }
ISyncArchive* CityImplementation::getSyncArchive() const { return &m_object->getSyncArchive(); }
