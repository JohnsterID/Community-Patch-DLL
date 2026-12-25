/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllCombatInfo.h"
#include "CvDllContext.h"
#include "CvDllCity.h"
#include "CvDllPlot.h"
#include "CvDllUnit.h"
#include "Legacy/LegacyObjects.h"
#include "Legacy/LegacyCore.h"
#include "VpCoreCity.h"
#include "VpCoreUnit.h"

VP_STATIC_ASSERT((int)BATTLE_UNIT_COUNT == (int)CombatInfo::SIDE_COUNT, CombatInfo_sides_differ);

#define CHECK_BATTLE_UNIT_TYPE(unitType) ASSERT((unitType) >= 0 && (unitType) < BATTLE_UNIT_COUNT, "Invalid battle unit type.")

CvDllCombatInfo::CvDllCombatInfo(const CombatInfo& info)
	: m_uiRefCount(1)
	, m_info(info)
	, m_iDamageMemberCount(0)
{
	m_info.damageMembers = ConstArray<CombatMember>::empty();

	for(VpInterface::uint32 i = 0; i < info.damageMembers.count && m_iDamageMemberCount < CombatInfo::MAX_DAMAGE_MEMBERS; ++i)
	{
		const CombatMember& member = info.damageMembers[i];
		CvCombatMemberEntry& entry = m_kDamageMembers[m_iDamageMemberCount];
		if(const IUnit* pUnit = Legacy::game()->resolveUnit(member.unit))
		{
			entry.SetPlayer((PlayerTypes)pUnit->getOwner());
			entry.SetID(pUnit->getId(), CvCombatMemberEntry::MEMBER_UNIT);
		}
		else if(const ICity* pCity = Legacy::game()->resolveCity(member.city))
		{
			entry.SetPlayer((PlayerTypes)pCity->getOwner());
			entry.SetID(pCity->getId(), CvCombatMemberEntry::MEMBER_CITY);
		}
		else
			continue; // gone: the exe would find nothing to show
		entry.SetCombatType((UnitCombatTypes)member.combatType);
		entry.SetEra((EraTypes)member.era);
		entry.SetWeaponType(member.weaponType);
		entry.SetWeaponOption(member.weaponOption);
		entry.SetDamage(member.damage);
		entry.SetFinalDamage(member.finalDamage);
		entry.SetMaxHitPoints(member.maxHitPoints);
		entry.SetPlot(member.x, member.y);
		++m_iDamageMemberCount;
	}
}
//------------------------------------------------------------------------------
CvDllCombatInfo::~CvDllCombatInfo()
{
}
//------------------------------------------------------------------------------
void* CvDllCombatInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvCombatInfo1::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllCombatInfo::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllCombatInfo::DecrementReference()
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
unsigned int CvDllCombatInfo::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllCombatInfo::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllCombatInfo::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllCombatInfo::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
ICvUnit1* CvDllCombatInfo::GetUnit(BattleUnitTypes unitType) const
{
	CHECK_BATTLE_UNIT_TYPE(unitType);
	return Legacy::newWrapper(Legacy::game()->resolveUnit(m_info.units[unitType]));
}
//------------------------------------------------------------------------------
ICvCity1* CvDllCombatInfo::GetCity(BattleUnitTypes unitType) const
{
	CHECK_BATTLE_UNIT_TYPE(unitType);
	return Legacy::newWrapper(Legacy::game()->resolveCity(m_info.cities[unitType]));
}
//------------------------------------------------------------------------------
ICvPlot1* CvDllCombatInfo::GetPlot() const
{
	return Legacy::newPlotWrapper(m_info.plot);
}
//------------------------------------------------------------------------------
bool CvDllCombatInfo::GetAttackerAdvances() const
{
	return m_info.attackerAdvances;
}
//------------------------------------------------------------------------------
bool CvDllCombatInfo::GetVisualizeCombat() const
{
	return m_info.visualize;
}
//------------------------------------------------------------------------------
int CvDllCombatInfo::GetDamageInflicted(BattleUnitTypes unitType) const
{
	CHECK_BATTLE_UNIT_TYPE(unitType);
	return m_info.damageInflicted[unitType];
}
//------------------------------------------------------------------------------
int CvDllCombatInfo::GetFinalDamage(BattleUnitTypes unitType) const
{
	CHECK_BATTLE_UNIT_TYPE(unitType);
	return m_info.finalDamage[unitType];
}
//------------------------------------------------------------------------------
void* CvDllCombatInfo::TEMPGetRawCombatInfo() const
{
	LEGACY_UNUSED_FUNCTION();
	return NULL;
}
//------------------------------------------------------------------------------
const CvCombatMemberEntry* CvDllCombatInfo::GetDamageMember(int iIndex) const
{
	if(iIndex >= 0 && iIndex < CombatInfo::MAX_DAMAGE_MEMBERS)
		return &m_kDamageMembers[iIndex];
	return NULL;
}
//------------------------------------------------------------------------------
int CvDllCombatInfo::GetDamageMemberCount() const
{
	return m_iDamageMemberCount;
}
//------------------------------------------------------------------------------
int CvDllCombatInfo::GetMaxDamageMemberCount() const
{
	return CombatInfo::MAX_DAMAGE_MEMBERS;
}
//------------------------------------------------------------------------------
bool CvDllCombatInfo::GetDefenderRetaliates() const
{
	return m_info.defenderRetaliates;
}
//------------------------------------------------------------------------------
int	CvDllCombatInfo::GetNuclearDamageLevel() const
{
	return m_info.nuclearDamageLevel;
}
//------------------------------------------------------------------------------
bool CvDllCombatInfo::GetAttackIsRanged() const
{
	return m_info.attackIsRanged;
}
//------------------------------------------------------------------------------
bool CvDllCombatInfo::GetAttackIsBombingMission() const
{
	return m_info.attackIsBombingMission;
}
//------------------------------------------------------------------------------
bool CvDllCombatInfo::GetAttackIsAirSweep() const
{
	return m_info.attackIsAirSweep;
}
//------------------------------------------------------------------------------
bool CvDllCombatInfo::GetDefenderCaptured() const
{
	return m_info.defenderCaptured;
}
