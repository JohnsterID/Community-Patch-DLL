#pragma once
#ifndef INCLUDED_VP_OBJECT_HANDLES
#define INCLUDED_VP_OBJECT_HANDLES

// The gamecore objects behind the outbound interfaces' object references (!VpGameObjects.h), and back.

#include <vector>
#include "!VpGameObjects.h"
#include "VpEngineGameplayEvents.h"

class CvUnit;
class CvCity;
class CvDeal;
class CvPlot;
class CvPlayer;
class CvTeam;
class CvCombatInfo;

namespace ObjectHandles
{
	//! The unit, city or deal of a handle; NULL for none or a stale handle.
	CvUnit* unit(UnitHandle h);
	CvCity* city(CityHandle h);
	CvDeal* deal(DealHandle h);
	//! The plot of a plot index; NULL for -1 (or any index off the map).
	CvPlot* plot(VpInterface::int32 index);

	//! The handle of an object; none for NULL.
	UnitHandle handle(const CvUnit* p);
	CityHandle handle(const CvCity* p);
	DealHandle handle(const CvDeal* p);
	//! The index of a plot; -1 for NULL.
	VpInterface::int32 plotIndex(const CvPlot* p);

	//! The interface of an object; NULL for NULL.
	IPlayer* interfaceOf(const CvPlayer* p);
	ITeam* interfaceOf(const CvTeam* p);
	IPlot* interfaceOf(const CvPlot* p);
	IUnit* interfaceOf(const CvUnit* p);
	ICity* interfaceOf(const CvCity* p);
	IDeal* interfaceOf(const CvDeal* p);

	//! What the user interface (gUI) has selected, as gamecore objects; NULL for nothing.
	CvUnit* headSelectedUnit();
	CvUnit* lastSelectedUnit();
	CvCity* headSelectedCity();
	CvPlot* selectionPlot();
	CvDeal* scratchDeal();

	//! The local user's selected units, in selection order (stale handles left out).
	void selectedUnits(std::vector<CvUnit*>& units);
	//! The local user's selected cities (stale handles left out).
	void selectedCities(std::vector<CvCity*>& cities);

	//! A combat as the gameplay events' CombatInfo, for gEvents->unitCombat and cityCombat. Holds the damage members.
	class CombatInfoView
	{
	public:
		explicit CombatInfoView(const CvCombatInfo& kInfo);
		const CombatInfo& get() const { return m_info; }

	private:
		CombatInfoView(const CombatInfoView&);
		CombatInfoView& operator=(const CombatInfoView&);

		CombatInfo m_info;
		std::vector<CombatMember> m_members;
	};
}

#endif
