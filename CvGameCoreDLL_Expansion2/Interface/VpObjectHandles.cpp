#include "CvGameCoreDLLPCH.h"
#include "VpObjectHandles.h"
#include "VpInterfaceGlobals.h"

using VpInterface::int32;
using VpInterface::uint32;

namespace ObjectHandles
{
	CvUnit* unit(UnitHandle h) { return (CvUnit*)ScriptingUID::fromRaw(h.uid).validObject(CvUnit::getTypeTag()); }
	CvCity* city(CityHandle h) { return (CvCity*)ScriptingUID::fromRaw(h.uid).validObject(CvCity::getTypeTag()); }
	CvDeal* deal(DealHandle h) { return (CvDeal*)ScriptingUID::fromRaw(h.uid).validObject(CvDeal::getTypeTag()); }
	CvPlot* plot(int32 index) { return GC.getMap().plotByIndex(index); }

	UnitHandle handle(const CvUnit* p) { return UnitHandle::fromUID(ScriptingUID(const_cast<CvUnit*>(p)).raw()); }
	CityHandle handle(const CvCity* p) { return CityHandle::fromUID(ScriptingUID(const_cast<CvCity*>(p)).raw()); }
	DealHandle handle(const CvDeal* p) { return DealHandle::fromUID(ScriptingUID(const_cast<CvDeal*>(p)).raw()); }
	int32 plotIndex(const CvPlot* p) { return p ? p->GetPlotIndex() : -1; }

	IPlayer* interfaceOf(const CvPlayer* p) { return p ? p->getInterface() : NULL; }
	ITeam* interfaceOf(const CvTeam* p) { return p ? p->getInterface() : NULL; }
	IPlot* interfaceOf(const CvPlot* p) { return p ? p->getInterface() : NULL; }
	IUnit* interfaceOf(const CvUnit* p) { return p ? p->getInterface() : NULL; }
	ICity* interfaceOf(const CvCity* p) { return p ? p->getInterface() : NULL; }
	IDeal* interfaceOf(const CvDeal* p) { return p ? p->getInterface() : NULL; }

	CvUnit* headSelectedUnit() { UnitHandle h; gUI->getHeadSelectedUnit(&h); return unit(h); }
	CvUnit* lastSelectedUnit() { UnitHandle h; gUI->getLastSelectedUnit(&h); return unit(h); }
	CvCity* headSelectedCity() { CityHandle h; gUI->getHeadSelectedCity(&h); return city(h); }
	CvPlot* selectionPlot() { return plot(gUI->getSelectionPlot()); }
	CvDeal* scratchDeal() { DealHandle h; gUI->getScratchDeal(&h); return deal(h); }

	void selectedUnits(std::vector<CvUnit*>& units)
	{
		std::vector<UnitHandle> handles(16);
		uint32 count = gUI->getSelectedUnits(Array<UnitHandle>::make(&handles[0], (uint32)handles.size()));
		if (count > handles.size())
		{
			handles.resize(count);
			count = gUI->getSelectedUnits(Array<UnitHandle>::make(&handles[0], (uint32)handles.size()));
		}
		units.clear();
		for (uint32 i = 0; i < count && i < handles.size(); ++i)
			if (CvUnit* pUnit = unit(handles[i]))
				units.push_back(pUnit);
	}

	void selectedCities(std::vector<CvCity*>& cities)
	{
		std::vector<CityHandle> handles(16);
		uint32 count = gUI->getSelectedCities(Array<CityHandle>::make(&handles[0], (uint32)handles.size()));
		if (count > handles.size())
		{
			handles.resize(count);
			count = gUI->getSelectedCities(Array<CityHandle>::make(&handles[0], (uint32)handles.size()));
		}
		cities.clear();
		for (uint32 i = 0; i < count && i < handles.size(); ++i)
			if (CvCity* pCity = city(handles[i]))
				cities.push_back(pCity);
	}

	CombatInfoView::CombatInfoView(const CvCombatInfo& kInfo)
	{
		for (int i = 0; i < CombatInfo::SIDE_COUNT && i < BATTLE_UNIT_COUNT; ++i)
		{
			m_info.units[i] = handle(kInfo.getUnit((BattleUnitTypes)i));
			m_info.cities[i] = handle(kInfo.getCity((BattleUnitTypes)i));
			m_info.damageInflicted[i] = kInfo.getDamageInflicted((BattleUnitTypes)i);
			m_info.finalDamage[i] = kInfo.getFinalDamage((BattleUnitTypes)i);
		}
		m_info.plot = plotIndex(kInfo.getPlot());
		m_info.nuclearDamageLevel = kInfo.getAttackNuclearLevel();
		m_info.attackerAdvances = kInfo.getAttackerAdvances();
		m_info.visualize = kInfo.getVisualizeCombat();
		m_info.defenderRetaliates = kInfo.getDefenderRetaliates();
		m_info.attackIsRanged = kInfo.getAttackIsRanged();
		m_info.attackIsBombingMission = kInfo.getAttackIsBombingMission();
		m_info.attackIsAirSweep = kInfo.getAttackIsAirSweep();
		m_info.defenderCaptured = kInfo.getDefenderCaptured();

		const CvCombatMemberEntry* pEntries = kInfo.getDamageMembers();
		for (int i = 0; i < kInfo.getDamageMemberCount(); ++i)
		{
			const CvCombatMemberEntry& entry = pEntries[i];
			const bool bValidPlayer = entry.GetPlayer() >= 0 && entry.GetPlayer() < MAX_PLAYERS;
			CombatMember member;
			member.unit = handle(entry.IsUnit() && bValidPlayer ? GET_PLAYER(entry.GetPlayer()).getUnit(entry.GetID()) : NULL);
			member.city = handle(entry.IsCity() && bValidPlayer ? GET_PLAYER(entry.GetPlayer()).getCity(entry.GetID()) : NULL);
			member.combatType = entry.GetCombatType();
			member.era = entry.GetEra();
			member.weaponType = entry.GetWeaponType();
			member.weaponOption = entry.GetWeaponOption();
			member.damage = (VpInterface::int16)entry.GetDamage();
			member.finalDamage = (VpInterface::int16)entry.GetFinalDamage();
			member.maxHitPoints = (VpInterface::int16)entry.GetMaxHitPoints();
			member.x = (VpInterface::int16)entry.GetX();
			member.y = (VpInterface::int16)entry.GetY();
			m_members.push_back(member);
		}
		m_info.damageMembers = m_members.empty() ? ConstArray<CombatMember>::empty()
			: ConstArray<CombatMember>::make(&m_members[0], (uint32)m_members.size());
	}
}
