/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#pragma once

#ifndef CVGAMECORESTRUCTS_H
#define CVGAMECORESTRUCTS_H

struct GameTurnInfo
{
	int iMonthIncrement;
	int iNumGameTurnsPerIncrement;
};

struct OrderData
{
	OrderData()
		: eOrderType(NO_ORDER)
		, iData1(0)
		, iData2(0)
		, bSave(false)
		, bRush(false)
	{
	}

	OrderTypes eOrderType;
	int iData1;
	int iData2;
	bool bSave;
	bool bRush;
};

//FDataStream & operator<<(FDataStream &, const OrderData &);
//FDataStream & operator>>(FDataStream &, OrderData &);

struct MissionData
{
	MissionData()
		: eMissionType(NO_MISSION)
		, iData1(0)
		, iData2(0)
		, iFlags(0)
		, iPushTurn(0)
	{
	}

	MissionTypes eMissionType;
	int iData1;
	int iData2;
	int iFlags;
	int iPushTurn;
};

//FDataStream & operator<<(FDataStream &, const MissionData &);
//FDataStream & operator>>(FDataStream &, MissionData &);

struct VoteSelectionSubData
{
	VoteSelectionSubData()
		: eVote(NO_VOTE)
		, ePlayer(NO_PLAYER)
		, iCityId(-1)
		, eOtherPlayer(NO_PLAYER)
		, strText("")
	{
	}

	template<typename VoteSelectionSubDataT, typename Visitor>
	static void Serialize(VoteSelectionSubDataT& voteSelectionSubData, Visitor& visitor);

	VoteTypes eVote;
	PlayerTypes ePlayer;
	int iCityId;
	PlayerTypes eOtherPlayer;
	CvString strText;
};

FDataStream& operator<<(FDataStream&, const VoteSelectionSubData&);
FDataStream& operator>>(FDataStream&, VoteSelectionSubData&);

struct VoteSelectionData
{
	VoteSelectionData()
		: iId(0)
		, eVoteSource(NO_VOTESOURCE)
		, aVoteOptions()
	{
	}

	int iId;
	VoteSourceTypes eVoteSource;
	std::vector<VoteSelectionSubData> aVoteOptions;

	int  GetID() const;
	void SetID(int iID);
	template<typename VoteSelectionDataT, typename Visitor>
	static void Serialize(VoteSelectionDataT& voteSelectionData, Visitor& visitor);
	void read(FDataStream& kStream);
	void write(FDataStream& kStream) const;
};

FDataStream& operator<<(FDataStream&, const VoteSelectionData&);
FDataStream& operator>>(FDataStream&, VoteSelectionData&);

struct VoteTriggeredData
{
	VoteTriggeredData()
		: iId(0)
		, eVoteSource(NO_VOTESOURCE)
		, kVoteOption()
	{
	}

	int iId;
	VoteSourceTypes eVoteSource;
	VoteSelectionSubData kVoteOption;

	int  GetID() const;
	void SetID(int iID);
	template<typename VoteTriggeredDataT, typename Visitor>
	static void Serialize(VoteTriggeredDataT& voteTriggeredData, Visitor& visitor);
	void read(FDataStream& kStream);
	void write(FDataStream& kStream) const;
};

FDataStream& operator<<(FDataStream&, const VoteTriggeredData&);
FDataStream& operator>>(FDataStream&, VoteTriggeredData&);

struct PlotExtraYield
{
	PlotExtraYield()
		: m_iX(-1)
		, m_iY(-1)
		, m_aeExtraYield()
	{
	}

	int m_iX;
	int m_iY;
	std::vector<int> m_aeExtraYield;
};
FDataStream& operator<<(FDataStream&, const PlotExtraYield&);
FDataStream& operator>>(FDataStream&, PlotExtraYield&);

struct PlotExtraCost
{
	PlotExtraCost()
		: m_iX(-1)
		, m_iY(-1)
		, m_iCost(0)
	{
	}

	int m_iX;
	int m_iY;
	int m_iCost;
};
FDataStream& operator<<(FDataStream&, const PlotExtraCost&);
FDataStream& operator>>(FDataStream&, PlotExtraCost&);

struct BuildingYieldChange
{
	BuildingYieldChange()
		: eBuildingClass(NO_BUILDINGCLASS)
		, eYield(NO_YIELD)
		, iChange(0)
	{
	}

	BuildingClassTypes eBuildingClass;
	YieldTypes eYield;
	int iChange;
};

FDataStream& operator<<(FDataStream&, const BuildingYieldChange&);
FDataStream& operator>>(FDataStream&, BuildingYieldChange&);

struct BuildingGreatWork
{
	BuildingGreatWork()
		: eBuildingClass(NO_BUILDINGCLASS)
		, iSlot(-1)
		, iGreatWorkIndex(-1)
	{
	}

	BuildingClassTypes eBuildingClass;
	int iSlot;
	int iGreatWorkIndex;
};

FDataStream& operator<<(FDataStream&, const BuildingGreatWork&);
FDataStream& operator>>(FDataStream&, BuildingGreatWork&);

// PITBOSS related structures
//struct PBGameSetupData
//{
//	PBGameSetupData();
//
//	int iSize;
//	int iClimate;
//	int iSeaLevel;
//	int iSpeed;
//	int iEra;
//
//	int iMaxTurns;
//	int iCityElimination;
//	int iTurnTime;
//
//	int iNumCustomMapOptions;
//	int * aiCustomMapOptions;
//	int getCustomMapOption(int iOption) {return aiCustomMapOptions[iOption];}
//
//	int iNumVictories;
//	bool * abVictories;
//	bool getVictory(int iVictory) {return abVictories[iVictory];}
//
//	std::string szMapName;
//	std::string getMapName() {return szMapName;}
//
//	std::vector<bool> abOptions;
//	bool getOptionAt(int iOption) {return abOptions[iOption];}
//
//	std::vector<bool> abMPOptions;
//	bool getMPOptionAt(int iOption) {return abMPOptions[iOption];}
//};
//
//struct PBPlayerSetupData
//{
//	PBPlayerSetupData() :
//	iWho(0)
//	, iCiv(0)
//	, iLeader(0)
//	, iTeam(0)
//	, iDifficulty(0)
//	{
//	}
//
//	int iWho;
//	int iCiv;
//	int iLeader;
//	int iTeam;
//	int iDifficulty;
//
//	std::string szStatusText;
//	std::string getStatusText() {return szStatusText;}
//};
//
//struct PBPlayerAdminData
//{
//	PBPlayerAdminData() :
//	szName("")
//	, szPing("")
//	, szScore("")
//	, bHuman(false)
//	, bClaimed(false)
//	, bTurnActive(false)
//	{
//	}
//
//	std::string szName;
//	std::string getName() {return szName;}
//	std::string szPing;
//	std::string getPing() {return szPing;}
//	std::string szScore;
//	std::string getScore() {return szScore;}
//	bool bHuman;
//	bool bClaimed;
//	bool bTurnActive;
//};

class CvUnit;
class CvPlot;
class CvCity;

void checkBattleUnitType(BattleUnitTypes unitType);

//! A single member in combat.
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

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  CLASS:      CvCombatInfo
//!  \brief		Information necessary for combat.
//!             If you add any data members to this class, make sure to update
//!             the copy constructor.
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvCombatInfo
{
public:
	CvCombatInfo();
	CvCombatInfo& operator=(const CvCombatInfo&);

	CvUnit* getUnit(BattleUnitTypes unitType) const;
	void setUnit(BattleUnitTypes unitType, CvUnit* unit);

	CvCity* getCity(BattleUnitTypes unitType) const;
	void setCity(BattleUnitTypes unitType, CvCity* pkCity);

	const CombatMemberEntry* getCombatMember(BattleUnitTypes unitType) const;

	CvPlot* getPlot() const;
	void setPlot(CvPlot* plot);

	bool getAttackerAdvances() const;
	void setAttackerAdvances(bool bAdvance);

	bool getAttackerIsStronger() const;
	void setAttackerIsStronger(bool bStronger);

	bool getDefenderRetaliates() const;
	void setDefenderRetaliates(bool bDefenderRetaliates);

	bool getAttackIsRanged() const;
	void setAttackIsRanged(bool bRanged);

	bool getAttackIsBombingMission() const;
	void setAttackIsBombingMission(bool bBombingMission);

	bool getAttackIsAirSweep() const;
	void setAttackIsAirSweep(bool bAirSweep);

	bool getDefenderCaptured() const;
	void setDefenderCaptured(bool bDefenderCaptured);

	bool getAttackIsNuclear() const;
	int getAttackNuclearLevel() const;
	void setAttackNuclearLevel(int iNuclearDamageLevel);

	int getDamageInflicted(BattleUnitTypes unitType) const;
	void setDamageInflicted(BattleUnitTypes unitType, int iDamage);

	int getFinalDamage(BattleUnitTypes unitType) const;
	void setFinalDamage(BattleUnitTypes unitType, int iFinalDamage);

	int getExperience(BattleUnitTypes unitType) const;
	void setExperience(BattleUnitTypes unitType, int iExperience);

	int getMaxExperienceAllowed(BattleUnitTypes unitType) const;
	void setMaxExperienceAllowed(BattleUnitTypes unitType, int iMaxExperience);

	bool getInBorders(BattleUnitTypes unitType) const;
	void setInBorders(BattleUnitTypes unitType, bool bInBorders);

	bool getHasMoved(BattleUnitTypes unitType) const;

	void setHasMoved(BattleUnitTypes unitType, bool bHasMoved);

	bool getUpdateGlobal(BattleUnitTypes unitType) const;
	void setUpdateGlobal(BattleUnitTypes unitType, bool bUpdateGlobal);

	bool getVisualizeCombat() const;
	void setVisualizeCombat(bool bVisualize);

	bool getAttackerAdvancedVisualization() const;
	void setAttackerAdvancedVisualization(bool bAdvance);

	CombatMemberEntry* getDamageMembers();
	const CombatMemberEntry* getDamageMembers() const;
	int getDamageMemberCount() const;
	static int getMaxDamageMemberCount() ;
	void setDamageMemberCount(int iDamageMemberCount);

	// Nuclear attacks: units and cities in the blast past the getMaxDamageMemberCount() that the engine is shown. They take damage like the others.
	const std::vector<CombatMemberEntry>& getExtraDamageMembers() const;
	void setExtraDamageMembers(const std::vector<CombatMemberEntry>& vExtraDamageMembers);

protected:
	CvUnit* 	m_pUnits[BATTLE_UNIT_COUNT];					//!< The units involved
	CvCity* 	m_pCities[BATTLE_UNIT_COUNT];					//!< The cities involved

	CvPlot* 	m_pTargetPlot;									//!< The plot that the attacker is attacking
	bool		m_bAttackerAdvances;							//!< Should the attacker advance?
	bool		m_bAttackerIsStronger;							//!< Attacker has higher CS than defender after all modifiers
	bool		m_bAttackIsRanged;								//!< Attack is ranged
	bool		m_bAttackIsBombingMission;						//!< Attack is a bombing mission by an airplane
	bool		m_bAttackIsAirSweep;							//!< Attack is a bombing mission by an airplane
	bool		m_bDefenderRetaliates;							//!< Defender does not retaliate (usually set with ranged attacks)
	bool		m_bDefenderCaptured;							//!< The defender is captured, not killed.

	int			m_iNuclearDamageLevel;							//!< If > 0, the attack is a nuclear attack of the specified damage level

	int			m_iFinalDamage[BATTLE_UNIT_COUNT];				//!< The units final damage value
	int			m_iDamageInflicted[BATTLE_UNIT_COUNT];			//!< How much damage this unit inflicts on the opponent

	int			m_iExperienceChange[BATTLE_UNIT_COUNT];			//!< How much experience does this unit get from battle
	int			m_iMaxExperienceAllowed[BATTLE_UNIT_COUNT];		//!< Maximum experience this unit is allowed
	bool		m_bInBorders[BATTLE_UNIT_COUNT];				//!< Was this unit within its civilization borders
	bool		m_bHasMoved[BATTLE_UNIT_COUNT];					//!< Did the unit move before the fight
	bool		m_bUpdateGlobal[BATTLE_UNIT_COUNT];				//!< Should we update the global information

	bool		m_bVisualize;									//!< The combat should be visualized

	bool		m_bAttackedAdvancedVis;							//!< If true, the attacker has already advanced its visualization of the unit (happened during combat sim).

	CombatMemberEntry	m_kCombatMembers[BATTLE_UNIT_COUNT];
	// Units/cities damaged in the attack.  0 for most attacks that have just the normal defenders.  Primarily used with area attacks such as the various nuclear attacks.
	// If this is non-zero, the damage members will include the primary defenders so don't apply the damage twice!
	int			m_iDamageMemberCount;
	CombatMemberEntry	m_kDamageMembers[MAX_DAMAGE_MEMBER_COUNT];
	std::vector<CombatMemberEntry> m_vExtraDamageMembers;
};

//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  CLASS:      CvMissionDefinition
//!  \brief		Base mission definition struct
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvMissionDefinition
{
public:
	CvMissionDefinition();

	MissionTypes getMissionType() const;
	void setMissionType(MissionTypes missionType);

	float getMissionTime() const;
	void setMissionTime(float time);

	CvUnit* getUnit(BattleUnitTypes unitType) const;
	void setUnit(BattleUnitTypes unitType, CvUnit* unit);

	const CvPlot* getPlot() const;
	void setPlot(const CvPlot* plot);

	const CvPlot* getSecondaryPlot() const;
	void setSecondaryPlot(const CvPlot* plot);

protected:
	MissionTypes		m_eMissionType;					//!< The type of event
	CvUnit*				m_aUnits[BATTLE_UNIT_COUNT];	//!< The units involved
	float				m_fMissionTime;					//!< The amount of time that the event will take
	const CvPlot*		m_pPlot;						//!< The plot associated with the event
	const CvPlot*		m_pSecondaryPlot;				//!< The other plot (rarely) associated with the event
};


//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//  CLASS:      CvAirMissionDefinition
//!  \brief		A definition passed to CvAirMissionManager to start an air mission
//++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
class CvAirMissionDefinition : public CvMissionDefinition
{
public:
	CvAirMissionDefinition();
	CvAirMissionDefinition(const CvAirMissionDefinition& kCopy);

	int getDamage(BattleUnitTypes unitType) const;
	void setDamage(BattleUnitTypes unitType, int damage);
	bool isDead(BattleUnitTypes unitType) const;

private:
	int	m_aDamage[BATTLE_UNIT_COUNT];		//!< The ending damage of the units
};

#endif	// CVGAMECORESTRUCTS_H
