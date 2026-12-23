#pragma once
#ifndef INCLUDED_LEGACY_STRUCT_SHIMS
#define INCLUDED_LEGACY_STRUCT_SHIMS

// TEMPORARY (interface migration): the gamecore's own versions of structs from the legacy CvStructs.h, which it no longer
// includes. The defines keep the legacy names working, so the gamecore's code stays unchanged. The bridge uses the
// originals: Legacy/LegacyStructs.h switches the defines off, includes CvStructs.h and checks that the layouts match
// where it casts between the two.

//! A unit or city, by its owner and id. Same layout as the legacy IDInfo: the exe walks the unit lists of the plots.
struct OwnedID
{
	OwnedID(PlayerTypes eOwner=NO_PLAYER, int iID=-1) : eOwner(eOwner), iID(iID) {}
	PlayerTypes eOwner;
	int iID;

	bool operator== (const OwnedID& info) const
	{
		return (eOwner == info.eOwner && iID == info.iID);
	}

	bool operator !=(const OwnedID& other) const
	{
		return (eOwner != other.eOwner || iID != other.iID);
	}

	void reset()
	{
		eOwner = NO_PLAYER;
		iID = -1;
	}

	bool isInvalid() const
	{
		return eOwner == NO_PLAYER && iID == -1;
	}
};

FDataStream& operator<<(FDataStream& saveTo, const OwnedID& readFrom);
FDataStream& operator>>(FDataStream& loadFrom, OwnedID& writeTo);

//! A popup to show. Holds its text, unlike the interface's PopupInfo, which LegacyUserInterfaceShim::AddPopup turns it
//! into.
struct PopupRequest
{
public:
	PopupRequest(ButtonPopupTypes buttonPopupType = BUTTONPOPUP_TEXT, int data1 = -1, int data2 = -1, int data3 = -1, int flags = 0, bool option1 = false, bool option2 = false)
		: iData1(data1)
		, iData2(data2)
		, iData3(data3)
		, iFlags(flags)
		, bOption1(option1)
		, bOption2(option2)
		, eButtonPopupType(buttonPopupType)
	{
		//Nothing
		szText[0] = 0;
	}
	
	int iData1;
	int iData2;
	int iData3;
	int iFlags;
	bool bOption1;
	bool bOption2;
	ButtonPopupTypes eButtonPopupType;
	char szText[512];
};

#define POPUP_PARAM_INT_ARRAY(x)	sizeof(x)/sizeof(int), &x[0]
#define POPUP_PARAM_BOOL_ARRAY(x)	sizeof(x)/sizeof(bool), &x[0]

//! A single member in combat. Same layout as the legacy CvCombatMemberEntry: the exe reads the entries of a combat.
struct CombatMemberEntry {
	PlayerTypes		m_ePlayer;
	int				m_iID;
	uint16			m_bfFlags;

	enum INFO_FLAGS
	{
		INFO_FLAG_IS_CITY	= (1 << 0)
	};
public:

	enum MEMBER_TYPE
	{
		MEMBER_UNIT,
		MEMBER_CITY
	};

	int16			m_iDamage;		// Amount of damage for this combat
	int16			m_iFinalDamage;	// Amount of unit damage in total (damage this combat + previous damage)
	int16			m_iMaxHitPoints;
	int16			m_iX;			// Plot X
	int16			m_iY;			// Plot X
	UnitCombatTypes	m_eCombatType;
	EraTypes		m_eEra;			// Era type for the unit/city

	uint32			m_uiWeaponType;		// Used for cities
	float			m_fWeaponOption;	// Used for cities

	PlayerTypes GetPlayer() const { return m_ePlayer; }
	void		SetPlayer(PlayerTypes ePlayer) { m_ePlayer = ePlayer; }

	bool		IsValid() const { return m_ePlayer != NO_PLAYER && m_iID != -1; }
	int			GetID() const { return m_iID; }
	void		SetID(int iID, MEMBER_TYPE eType) 
	{ 
		m_iID = iID; 
		if (eType == MEMBER_UNIT)
			m_bfFlags &= ~(uint)INFO_FLAG_IS_CITY; 
		else
			m_bfFlags |= (uint)INFO_FLAG_IS_CITY; 
	}

	bool		IsUnit() const { return IsValid() && (m_bfFlags & (uint)INFO_FLAG_IS_CITY) == 0; }
	int			GetUnitID() const { if (IsUnit()) return m_iID; else return -1; }
	void		SetUnitID(int iID) { m_iID = iID; m_bfFlags &= ~(uint)INFO_FLAG_IS_CITY; }

	bool		IsCity() const { return IsValid() && (m_bfFlags & (uint)INFO_FLAG_IS_CITY) != 0; }
	int			GetCityID() const { if (IsCity()) return m_iID; else return -1; }
	void		SetCityID(int iID) { m_iID = iID; m_bfFlags |= (uint)INFO_FLAG_IS_CITY; }

	bool		IsType(MEMBER_TYPE eType) const 
	{ 
		if (IsValid())
		{
			if ((m_bfFlags & (uint)INFO_FLAG_IS_CITY) != 0)
				return eType == MEMBER_CITY;
			else
				return eType == MEMBER_UNIT;
		}

		return false;
	}
	int			GetDamage() const { return (int)m_iDamage; }
	void		SetDamage(int iDamage) { m_iDamage = (int16)iDamage; }

	int			GetFinalDamage() const { return (int)m_iFinalDamage; }
	void		SetFinalDamage(int iFinalDamage) { m_iFinalDamage = (int16)iFinalDamage; }

	int			GetMaxHitPoints() const { return (int)m_iMaxHitPoints; }
	void		SetMaxHitPoints(int iMaxHitPoints) { m_iMaxHitPoints = (int16)iMaxHitPoints; }

	UnitCombatTypes GetCombatType() const { return m_eCombatType; }
	void		SetCombatType(UnitCombatTypes eCombatType) { m_eCombatType = eCombatType; }

	EraTypes	GetEra() const { return m_eEra; }
	void		SetEra(EraTypes eEra) { m_eEra = eEra; }

	int			GetX() const { return m_iX; }
	int			GetY() const { return m_iY; }
	void		SetPlot(int32 iX, int32 iY) { m_iX = (int16)iX; m_iY = (int16)iY; }

	uint32		GetWeaponType() const { return m_uiWeaponType; }
	void		SetWeaponType(uint32 uiWeaponType) { m_uiWeaponType = uiWeaponType; }

	float		GetWeaponOption() const { return m_fWeaponOption; }
	void		SetWeaponOption(float fWeaponOption) { m_fWeaponOption = fWeaponOption; }

	CombatMemberEntry() 
		: m_ePlayer(NO_PLAYER)
		, m_iID(-1)
		, m_bfFlags(0)
		, m_iDamage(0)
		, m_iFinalDamage(0)
		, m_iMaxHitPoints(0)
		, m_iX(0)
		, m_iY(0)
		, m_eCombatType(NO_UNITCOMBAT)
		, m_eEra(NO_ERA)
		, m_uiWeaponType(0)
		, m_fWeaponOption(0.f)
	{}
};

#define IDInfo OwnedID
#define CvPopupInfo PopupRequest
#define CvCombatMemberEntry CombatMemberEntry

#endif
