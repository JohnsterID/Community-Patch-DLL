#pragma once
#ifndef INCLUDED_LEGACY_STRUCTS
#define INCLUDED_LEGACY_STRUCTS

// The legacy CvStructs.h, for the bridge only (through LegacyInterfaces.h). The gamecore has its own versions of these
// structs and gives them the legacy names with defines (Interface/!LegacyStructShims.h). Those are switched off here and
// stay off: in the bridge IDInfo, CvPopupInfo and CvCombatMemberEntry are the exe's structs, and the gamecore's are
// spelled OwnedID, PopupRequest and CombatMemberEntry.

#undef IDInfo
#undef CvPopupInfo
#undef CvCombatMemberEntry
// The same in both
#undef POPUP_PARAM_INT_ARRAY
#undef POPUP_PARAM_BOOL_ARRAY

#include "CvStructs.h"

namespace Legacy
{
	inline IDInfo idInfo(const OwnedID& id) { return IDInfo(id.eOwner, id.iID); }
	inline OwnedID ownedID(const IDInfo& id) { return OwnedID(id.eOwner, id.iID); }

	// The exe reads some of the gamecore's structs in place. TEMPORARY: casts between two unrelated structs with the same
	// layout.
	VP_STATIC_ASSERT(sizeof(IDInfo) == sizeof(OwnedID), IDInfo_differs);
	VP_STATIC_ASSERT(offsetof(IDInfo, eOwner) == offsetof(OwnedID, eOwner), IDInfo_differs);
	VP_STATIC_ASSERT(offsetof(IDInfo, iID) == offsetof(OwnedID, iID), IDInfo_differs);
	inline IDInfo* asIDInfo(OwnedID* p) { return reinterpret_cast<IDInfo*>(p); }
	inline OwnedID* asOwnedID(IDInfo* p) { return reinterpret_cast<OwnedID*>(p); }

#define LEGACY_SAME_OFFSET(member) \
	VP_STATIC_ASSERT(offsetof(CvCombatMemberEntry, member) == offsetof(CombatMemberEntry, member), CombatMemberEntry_differs)
	VP_STATIC_ASSERT(sizeof(CvCombatMemberEntry) == sizeof(CombatMemberEntry), CombatMemberEntry_differs);
	LEGACY_SAME_OFFSET(m_ePlayer);
	LEGACY_SAME_OFFSET(m_iID);
	LEGACY_SAME_OFFSET(m_bfFlags);
	LEGACY_SAME_OFFSET(m_iDamage);
	LEGACY_SAME_OFFSET(m_iFinalDamage);
	LEGACY_SAME_OFFSET(m_iMaxHitPoints);
	LEGACY_SAME_OFFSET(m_iX);
	LEGACY_SAME_OFFSET(m_iY);
	LEGACY_SAME_OFFSET(m_eCombatType);
	LEGACY_SAME_OFFSET(m_eEra);
	LEGACY_SAME_OFFSET(m_uiWeaponType);
	LEGACY_SAME_OFFSET(m_fWeaponOption);
#undef LEGACY_SAME_OFFSET
	inline const CvCombatMemberEntry* asLegacyEntry(const CombatMemberEntry* p)
	{
		return reinterpret_cast<const CvCombatMemberEntry*>(p);
	}
}

#endif
