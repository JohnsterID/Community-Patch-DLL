#pragma once
#ifndef INCLUDED_VP_ENGINE_WORLD_BUILDER
#define INCLUDED_VP_ENGINE_WORLD_BUILDER

// World Builder maps (.Civ5Map): the map and scenario data in a map file.
//
// WbMap mirrors the data and accessors of the legacy CvWorldBuilderMap (CvWorldBuilderMap.h), with the legacy names, so
// code written against the legacy class compiles against a class derived from WbMap. Names are not part of the binary
// interface; they can be changed later without breaking compiled binaries.
//
// The gamecore creates a map (a class derived from WbMap that implements its storage virtuals) and owns it. The engine
// fills it in IEngine::loadWbMap and reads it in IEngine::saveWbMap; those are the only calls that take a map.
//
// - WbMapData holds the fixed-size part as plain data. Its two blocks (the team relations, and everything from
//   m_aiCityStateInfluence to m_kVisibility) have the layout of the corresponding parts of the legacy class, element
//   types included, so an implementation on top of the legacy library can copy them as whole blocks.
// - The variable-size parts (units, unit names, cities, type groups, mod data, map name and description) live in
//   storage the gamecore owns. WbMap exposes them as read-only members (and getters for the strings); they change only
//   through the storage virtuals, which keep the members current.
//
// Differences from the legacy class:
// - std::bitset becomes WbBitset (same bits, same layout as VC9's std::bitset).
// - The element pools (WbElementPool) are a plain array, a free list head and a size, like the legacy allocator; a free
//   element holds the index of the next free one in its first 4 bytes.
// - Mod data values are decoded (WbModValue), not dwords and string IDs.
// - Out-of-range accessors return per-map dummy elements (the legacy class returns static ones) and do not assert.
// - The engine functions that the legacy class has as members (Load, Save, PreviewPlayableCivCount) are on IEngine.
//   The editing functions (Resize, ClearScenarioData, SwapPlayers, AddUnit, ...) are not part of the interface; the
//   gamecore implements those it uses.

#include <string.h> // memcpy, memcmp, memset, strcmp, strlen
#include "!VpBasicTypes.h"

//------------------------------------------------------------------------------
// Basic pieces
//------------------------------------------------------------------------------

//! A handle into an element pool: the index of the element, 0xFFFF for none (the legacy allocator's Handle).
struct WbHandle {
	VpInterface::uint16 m_wIndex;

	bool Valid() const { return m_wIndex != 0xFFFF; }
	static WbHandle InvalidHandle() { WbHandle h = { 0xFFFF }; return h; }

	bool operator==(const WbHandle rhs) const { return m_wIndex == rhs.m_wIndex; }
	bool operator!=(const WbHandle rhs) const { return m_wIndex != rhs.m_wIndex; }

	VpInterface::uint16 ToWord() const { return m_wIndex; }
	int ToInt() const { return m_wIndex; }
};

//! A fixed-size bit set with the layout of VC9's std::bitset<TBits> (TBits a multiple of 32).
template<VpInterface::uint32 TBits>
struct WbBitset {
	VpInterface::uint32 m_aWords[TBits / 32];

	bool operator[](size_t pos) const { return test(pos); }
	bool test(size_t pos) const { return pos < TBits && ((m_aWords[pos >> 5] >> (pos & 31)) & 1) != 0; }
	WbBitset& set(size_t pos, bool value = true) {
		if(pos < TBits) {
			if(value) m_aWords[pos >> 5] |= 1u << (pos & 31);
			else m_aWords[pos >> 5] &= ~(1u << (pos & 31));
		}
		return *this;
	}
	WbBitset& reset() { memset(m_aWords, 0, sizeof(m_aWords)); return *this; }
	static size_t size() { return TBits; }
};

//! One bit per pair of teams (the legacy FRelationshipBitset<MaxTeams, TSelfRelation>). TSelfRelation is what a team
//! has with itself.
template<bool TSelfRelation>
struct WbRelationshipBitset {
	static const VpInterface::uint32 ElementCount = 96;
	static const VpInterface::uint32 BitCount = ((ElementCount - 1) * ElementCount) / 2;
	static const VpInterface::uint32 ByteCount = BitCount / 8 + ((BitCount % 8) ? 1 : 0);

	VpInterface::uint8 m_Mem[ByteCount];

	bool Get(VpInterface::uint32 uiFirst, VpInterface::uint32 uiSecond) const {
		if(uiFirst == uiSecond) return TSelfRelation;
		const VpInterface::uint32 uiBit = GetBitIndex(uiFirst, uiSecond);
		return uiBit / 8 < ByteCount && (m_Mem[uiBit / 8] & (1 << (uiBit % 8))) != 0;
	}
	void Set(VpInterface::uint32 uiFirst, VpInterface::uint32 uiSecond, bool bValue) {
		if(uiFirst == uiSecond) return;
		const VpInterface::uint32 uiBit = GetBitIndex(uiFirst, uiSecond);
		if(uiBit / 8 >= ByteCount) return;
		if(bValue) m_Mem[uiBit / 8] |= (VpInterface::uint8)(1 << (uiBit % 8));
		else m_Mem[uiBit / 8] &= (VpInterface::uint8)~(1 << (uiBit % 8));
	}

	static VpInterface::uint32 GetBitIndex(VpInterface::uint32 uiFirst, VpInterface::uint32 uiSecond) {
		const VpInterface::uint32 uiHigh = uiFirst > uiSecond ? uiFirst : uiSecond;
		const VpInterface::uint32 uiLow = uiFirst > uiSecond ? uiSecond : uiFirst;
		return ((uiHigh - 1) * uiHigh) / 2 + uiLow;
	}
};

//! A plain bit set (the legacy CvWorldBuilderMap::SerializableBitset).
template<VpInterface::uint32 TBits>
struct WbSerializableBitset {
	static const VpInterface::uint32 ByteCount = TBits / 8 + ((TBits % 8) ? 1 : 0);

	VpInterface::uint8 m_Mem[ByteCount];

	void Reset() { memset(m_Mem, 0, sizeof(m_Mem)); }
	bool Get(VpInterface::uint32 uiBit) const { return uiBit / 8 < ByteCount && (m_Mem[uiBit / 8] & (1 << (uiBit % 8))) != 0; }
	void Set(VpInterface::uint32 uiBit, bool bValue) {
		if(uiBit / 8 >= ByteCount) return;
		if(bValue) m_Mem[uiBit / 8] |= (VpInterface::uint8)(1 << (uiBit % 8));
		else m_Mem[uiBit / 8] &= (VpInterface::uint8)~(1 << (uiBit % 8));
	}
};

//------------------------------------------------------------------------------
// Map elements. Reset() gives the values of the legacy default constructor.
//------------------------------------------------------------------------------

//! The map part of a plot (legacy CvWorldBuilderMap::PlotMapData).
struct WbPlotMapData {
	static const VpInterface::uint8 InvalidResource = 0xFF;
	static const VpInterface::uint8 InvalidFeature = 0xFF;
	static const VpInterface::uint8 InvalidNaturalWonder = 0xFF;

	enum PlotHeight {
		FLAT_TERRAIN = 0,
		HILLS        = 1,
		MOUNTAINS    = 2
	};

	enum PlotFlags {
		// Rivers
		W_OF_RIVER    = 0x01,
		NW_OF_RIVER   = 0x02,
		NE_OF_RIVER   = 0x04,
		RIVER_FLOW_S  = 0x08,
		RIVER_FLOW_NE = 0x10,
		RIVER_FLOW_NW = 0x20,
		// Starting positions
		START_POS_MAJOR = 0x40,
		START_POS_MINOR = 0x80
	};

	VpInterface::uint8 m_byTerrainType;
	VpInterface::uint8 m_byResourceType;
	VpInterface::uint8 m_byFeatureType;
	VpInterface::uint8 m_byFlags;
	VpInterface::uint8 m_byPlotHeight;
	VpInterface::uint8 m_byContinentType;
	VpInterface::uint8 m_byNaturalWonderType;
	VpInterface::uint8 m_byResourceAmount;

	void Reset() {
		m_byTerrainType = 0;
		m_byResourceType = InvalidResource;
		m_byFeatureType = InvalidFeature;
		m_byFlags = 0;
		m_byPlotHeight = FLAT_TERRAIN;
		m_byContinentType = 0;
		m_byNaturalWonderType = InvalidNaturalWonder;
		m_byResourceAmount = 0;
	}

	VpInterface::uint8 GetTerrainType() const { return m_byTerrainType; }
	void SetTerrainType(VpInterface::uint8 byType) { m_byTerrainType = byType; }
	VpInterface::uint8 GetContinentType() const { return m_byContinentType; }
	void SetContinentType(VpInterface::uint8 byType) { m_byContinentType = byType; }
	VpInterface::uint8 GetResourceType() const { return m_byResourceType; }
	void SetResourceType(VpInterface::uint8 byType) { m_byResourceType = byType; }
	VpInterface::uint8 GetResourceAmount() const { return m_byResourceAmount; }
	void SetResourceAmount(VpInterface::uint8 byAmount) { m_byResourceAmount = byAmount; }
	VpInterface::uint8 GetFeatureType() const { return m_byFeatureType; }
	void SetFeatureType(VpInterface::uint8 byType) { m_byFeatureType = byType; }
	VpInterface::uint8 GetNaturalWonderType() const { return m_byNaturalWonderType; }
	void SetNaturalWonderType(VpInterface::uint8 byType) { m_byNaturalWonderType = byType; }

	PlotHeight GetPlotHeight() const { return (PlotHeight)m_byPlotHeight; }
	void SetPlotHeight(PlotHeight eHeight) { m_byPlotHeight = (VpInterface::uint8)eHeight; }

	bool GetFlag(PlotFlags eFlag) const { return (m_byFlags & eFlag) != 0; }
	void SetFlag(PlotFlags eFlag) { m_byFlags |= eFlag; }
	void ClearFlag(PlotFlags eFlag) { m_byFlags &= ~eFlag; }
	void SetFlag(PlotFlags eFlag, bool bValue) { if(bValue) m_byFlags |= eFlag; else m_byFlags &= ~eFlag; }
	VpInterface::uint8 GetFlags() const { return m_byFlags; }
	void SetFlags(VpInterface::uint8 byFlags) { m_byFlags = byFlags; }
};

//! The scenario part of a plot (legacy CvWorldBuilderMap::PlotScenarioData).
struct WbPlotScenarioData {
	static const VpInterface::uint8 InvalidCulture = 0xFF;
	static const VpInterface::uint8 InvalidImprovement = 0xFF;
	static const VpInterface::uint8 InvalidRoute = 0xFF;

	WbHandle m_hCity;                      // into WbMap::m_kCities
	WbHandle m_hUnitStack;                 // into WbMap::m_kUnits: the first unit; WbUnit::m_hStackedUnit for the rest
	VpInterface::uint8 m_byCulture;
	VpInterface::uint8 m_byImprovement;
	VpInterface::uint8 m_byRoute;
	VpInterface::uint8 m_byRouteOwner;

	void Reset() {
		m_hCity = WbHandle::InvalidHandle();
		m_hUnitStack = WbHandle::InvalidHandle();
		m_byCulture = InvalidCulture;
		m_byImprovement = InvalidImprovement;
		m_byRoute = InvalidRoute;
		m_byRouteOwner = 0xFF;
	}
};

//! A custom unit name (legacy CvWorldBuilderMap::UnitName).
struct WbUnitName {
	typedef WbHandle Handle;
	static const VpInterface::uint32 MaxLength = 64;

	char m_szText[MaxLength];

	void Reset() { m_szText[0] = 0; }
};

//! A unit (legacy CvWorldBuilderMap::Unit).
struct WbUnit {
	typedef WbHandle Handle;
	typedef VpInterface::uint32 UnitType;
	static const VpInterface::uint32 InvalidUnitType = 0xFFFFFFFF;
	static const VpInterface::uint32 MaxPromotionTypes = 512;
	typedef WbBitset<MaxPromotionTypes> PromotionBitset;
	static const VpInterface::uint32 MaxHealth = 100000;

	enum DirectionTypes {
		DIRECTION_RANDOM,
		DIRECTION_NORTHEAST,
		DIRECTION_EAST,
		DIRECTION_SOUTHEAST,
		DIRECTION_SOUTHWEST,
		DIRECTION_WEST,
		DIRECTION_NORTHWEST
	};

	enum Flags {
		UNIT_FORTIFIED  = 0x01,
		UNIT_EMBARKED   = 0x02,
		UNIT_GARRISONED = 0x04
	};

	Handle m_hStackedUnit;                 // the next unit on the same plot
	WbUnitName::Handle m_hCustomName;      // into WbMap::m_kUnitNames
	VpInterface::uint32 m_uiExperience;
	VpInterface::uint32 m_uiHealth;        // 0 .. MaxHealth
	UnitType m_byUnitType;                 // a uint32 despite the name (legacy)
	VpInterface::uint8 m_byOwner;
	VpInterface::uint8 m_byDirection;      // DirectionTypes
	VpInterface::uint8 m_byFlags;          // Flags
	VpInterface::uint8 m_byPadding;
	PromotionBitset m_kPromotions;

	void Reset() {
		m_hStackedUnit = WbHandle::InvalidHandle();
		m_hCustomName = WbHandle::InvalidHandle();
		m_uiExperience = 0;
		m_uiHealth = MaxHealth;
		m_byUnitType = InvalidUnitType;
		m_byOwner = 0xFF;
		m_byDirection = DIRECTION_RANDOM;
		m_byFlags = 0;
		m_byPadding = 0;
		m_kPromotions.reset();
	}

	// Remember floating point error if you choose to use these
	void SetHealthAsFloat(const float fHealth) { m_uiHealth = (VpInterface::uint32)(fHealth * MaxHealth); }
	float GetHealthAsFloat() const { return (float)m_uiHealth / (float)MaxHealth; }

	bool GetFlag(Flags eFlag) const { return (m_byFlags & eFlag) != 0; }
	void SetFlag(Flags eFlag) { m_byFlags |= eFlag; }
	void ClearFlag(Flags eFlag) { m_byFlags &= ~eFlag; }
	void SetFlag(Flags eFlag, bool bValue) { if(bValue) m_byFlags |= eFlag; else m_byFlags &= ~eFlag; }
};

//! A city (legacy CvWorldBuilderMap::City).
struct WbCity {
	typedef WbHandle Handle;
	static const VpInterface::uint32 MaxBuildingTypes = 512;
	typedef WbBitset<MaxBuildingTypes> BuildingBitset;
	static const VpInterface::uint32 MaxNameLength = 64;
	static const VpInterface::uint32 MaxHealth = 100000;

	enum Flags {
		CITY_LOCALIZED_NAME = 0x01,
		CITY_PUPPET_STATE   = 0x02,
		CITY_OCCUPIED       = 0x04
	};

	char m_szName[MaxNameLength];
	VpInterface::uint8 m_byOwner;
	VpInterface::uint8 m_byFlags;          // Flags
	VpInterface::uint16 m_wPopulation;
	VpInterface::uint32 m_uiHealth;        // 0 .. MaxHealth
	BuildingBitset m_kBuildings;

	void Reset() {
		m_szName[0] = 0;
		m_byOwner = 0xFF;
		m_byFlags = 0;
		m_wPopulation = 1;
		m_uiHealth = MaxHealth;
		m_kBuildings.reset();
	}

	// Remember floating point error if you choose to use these
	void SetHealthAsFloat(const float fHealth) { m_uiHealth = (VpInterface::uint32)(fHealth * MaxHealth); }
	float GetHealthAsFloat() const { return (float)m_uiHealth / (float)MaxHealth; }

	bool GetFlag(Flags eFlag) const { return (m_byFlags & eFlag) != 0; }
	void SetFlag(Flags eFlag) { m_byFlags |= eFlag; }
	void ClearFlag(Flags eFlag) { m_byFlags &= ~eFlag; }
	void SetFlag(Flags eFlag, bool bValue) { if(bValue) m_byFlags |= eFlag; else m_byFlags &= ~eFlag; }
};

//! A team (legacy CvWorldBuilderMap::Team).
struct WbTeam {
	static const VpInterface::uint32 MaxTechs = 256;
	typedef WbBitset<MaxTechs> TechBitset;

	char m_szName[32];
	TechBitset m_kTechs;

	void Reset() {
		m_szName[0] = 0;
		m_kTechs.reset();
	}
};

//! A major civ or a city state (legacy CvWorldBuilderMap::Player).
struct WbPlayer {
	static const VpInterface::uint32 MaxPolicies = 256;
	static const VpInterface::uint8 InvalidTeam = 0xFF;
	typedef WbBitset<MaxPolicies> PolicyBitset;

	PolicyBitset m_kPolicies;

	char m_szLeaderName[64];
	char m_szCivName[64];
	char m_szCivType[64];
	char m_szTeamColor[64];
	char m_szEra[64];
	char m_szHandicap[64];

	VpInterface::uint32 m_uiCulture;
	VpInterface::uint32 m_uiGold;
	VpInterface::uint32 m_uiStartX, m_uiStartY;

	VpInterface::uint8 m_byTeam;
	bool m_bPlayable;
	VpInterface::uint8 m_abyPadding[2];

	void Reset() {
		m_kPolicies.reset();
		m_szLeaderName[0] = 0;
		m_szCivName[0] = 0;
		m_szCivType[0] = 0;
		m_szTeamColor[0] = 0;
		m_szEra[0] = 0;
		m_szHandicap[0] = 0;
		m_uiCulture = 0;
		m_uiGold = 0;
		m_uiStartX = 0xFFFFFFFF;
		m_uiStartY = 0xFFFFFFFF;
		m_byTeam = InvalidTeam;
		m_bPlayable = true;
		m_abyPadding[0] = m_abyPadding[1] = 0;
	}
};

//! An element pool (the legacy CvWorldBuilderMapElementAllocator): m_uiSize elements, of which those on the free list
//! (m_iFreeList, then the int in the first 4 bytes of each free element; -1 ends it) are unused.
template<class T>
struct WbElementPool {
	T* m_aData;
	VpInterface::int32 m_iFreeList;
	VpInterface::uint32 m_uiSize;

	//! The element of a handle; NULL if the handle is out of range. A free element is returned too (as in the legacy
	//! allocator); handles in a map never refer to one.
	T* operator[](WbHandle h) { return h.m_wIndex < m_uiSize ? &m_aData[h.m_wIndex] : 0; }
	const T* operator[](WbHandle h) const { return h.m_wIndex < m_uiSize ? &m_aData[h.m_wIndex] : 0; }
};

//! A group of type names (legacy CvWorldBuilderMapTypeGroup). The buffer holds one entry per name: a length byte, the
//! name and its terminating NUL.
struct WbTypeGroup {
	const char* m_szBuffer;
	VpInterface::uint32 m_uiBufferSize;

	bool Contains(const char* szType) const {
		if(szType == 0 || *szType == 0 || m_szBuffer == 0) return false;
		VpInterface::uint32 uiPos = 0;
		while(uiPos < m_uiBufferSize) {
			if(strcmp(m_szBuffer + uiPos + 1, szType) == 0) return true;
			// The legacy code reads the length byte as signed; a step that does not advance ends the search here
			const int iStep = 2 + (signed char)m_szBuffer[uiPos];
			if(iStep <= 0) break;
			uiPos += (VpInterface::uint32)iStep;
		}
		return false;
	}

	VpInterface::uint32 GetSerializedSize() const { return m_uiBufferSize; }
};

//! Which type group of a map (for WbMap::setTypeGroup).
enum WbTypeGroupId {
	WB_TYPE_GROUP_VICTORY_TYPES,
	WB_TYPE_GROUP_GAME_OPTIONS
};

//------------------------------------------------------------------------------
// Mod data (legacy CvWorldBuilderMapModData): typed fields that mods store per map and per plot. Read-only here.
//------------------------------------------------------------------------------

//! One field value. Which member is valid follows from the field's type: iValue for bool (0/1) and enum (the member
//! index), fValue for float, szValue for string (never NULL).
union WbModValue {
	VpInterface::int32 iValue;
	float fValue;
	const char* szValue;
};

//! The members of an enum field (legacy ModEnum).
struct WbModEnum {
	const char* const* m_aszMembers;
	VpInterface::uint32 m_uiMemberCount;

	VpInterface::uint32 GetMemberCount() const { return m_uiMemberCount; }
	//! NULL if out of range.
	const char* GetMember(VpInterface::uint32 uiMember) const { return uiMember < m_uiMemberCount ? m_aszMembers[uiMember] : 0; }
};

struct WbModField {
	const char* m_szName;
	VpInterface::int32 m_eType;            // WbModType::FieldType
	WbModValue m_kDefault;
	WbModEnum m_kEnum;                     // TYPE_ENUM only
};

//! The fields of the map's or the plots' mod data (legacy ModType).
struct WbModType {
	enum FieldType {
		TYPE_INVALID = -1,
		TYPE_BOOL = 0,
		TYPE_FLOAT,
		TYPE_STRING,
		TYPE_ENUM
	};

	const WbModField* m_akFields;
	VpInterface::uint32 m_uiFieldCount;

	VpInterface::uint32 GetFieldCount() const { return m_uiFieldCount; }
	const char* GetFieldName(VpInterface::uint32 uiField) const { return uiField < m_uiFieldCount ? m_akFields[uiField].m_szName : 0; }
	FieldType GetFieldType(VpInterface::uint32 uiField) const { return uiField < m_uiFieldCount ? (FieldType)m_akFields[uiField].m_eType : TYPE_INVALID; }

	bool GetFieldDefaultAsBool(VpInterface::uint32 uiField) const { return uiField < m_uiFieldCount && m_akFields[uiField].m_kDefault.iValue != 0; }
	int GetFieldDefaultAsInt(VpInterface::uint32 uiField) const { return uiField < m_uiFieldCount ? m_akFields[uiField].m_kDefault.iValue : 0; }
	float GetFieldDefaultAsFloat(VpInterface::uint32 uiField) const { return uiField < m_uiFieldCount ? m_akFields[uiField].m_kDefault.fValue : 0.0f; }
	const char* GetFieldDefaultAsString(VpInterface::uint32 uiField) const {
		return GetFieldType(uiField) == TYPE_STRING ? m_akFields[uiField].m_kDefault.szValue : "";
	}

	//! NULL unless the field is an enum.
	const WbModEnum* GetFieldEnumType(VpInterface::uint32 uiField) const {
		return GetFieldType(uiField) == TYPE_ENUM ? &m_akFields[uiField].m_kEnum : 0;
	}
};

//! The values of one map or plot entry (legacy ModDataEntry). Values of an entry that does not exist read as 0 / "".
struct WbModDataEntry {
	const WbModType* m_pkModType;
	const WbModValue* m_akFields;          // m_pkModType->m_uiFieldCount values, or NULL

	bool GetFieldAsBool(VpInterface::uint32 uiField) const { return HasField(uiField) && m_akFields[uiField].iValue != 0; }
	int GetFieldAsInt(VpInterface::uint32 uiField) const { return HasField(uiField) ? m_akFields[uiField].iValue : 0; }
	float GetFieldAsFloat(VpInterface::uint32 uiField) const { return HasField(uiField) ? m_akFields[uiField].fValue : 0.0f; }
	const char* GetFieldAsString(VpInterface::uint32 uiField) const {
		return HasField(uiField) && m_pkModType->GetFieldType(uiField) == WbModType::TYPE_STRING ? m_akFields[uiField].szValue : "";
	}

	bool IsFieldDefaultValue(VpInterface::uint32 uiField) const {
		if(!HasField(uiField)) return true;
		const WbModValue& kValue = m_akFields[uiField];
		const WbModValue& kDefault = m_pkModType->m_akFields[uiField].m_kDefault;
		switch(m_pkModType->GetFieldType(uiField)) {
		case WbModType::TYPE_FLOAT:
			return memcmp(&kValue.fValue, &kDefault.fValue, sizeof(float)) == 0;
		case WbModType::TYPE_STRING:
			return strcmp(kValue.szValue, kDefault.szValue) == 0;
		default:
			return kValue.iValue == kDefault.iValue;
		}
	}

	bool HasField(VpInterface::uint32 uiField) const { return m_akFields != 0 && uiField < m_pkModType->m_uiFieldCount; }
};

//! The mod data of a map (legacy CvWorldBuilderMapModData).
struct WbModData {
	WbModType m_kMapModData;
	WbModType m_kPlotModData;
	const WbModValue* m_akMapFields;       // m_kMapModData.m_uiFieldCount values
	const WbModValue* m_akPlotFields;      // m_kPlotModData.m_uiFieldCount values per plot, plot by plot
	VpInterface::uint32 m_uiPlotCount;     // the number of plot entries

	WbModDataEntry GetMapDataEntry() const {
		WbModDataEntry kEntry = { &m_kMapModData, m_akMapFields };
		return kEntry;
	}
	WbModDataEntry GetPlotDataEntry(VpInterface::uint32 uiPlot) const {
		WbModDataEntry kEntry = { &m_kPlotModData, uiPlot < m_uiPlotCount && m_akPlotFields ? m_akPlotFields + uiPlot * m_kPlotModData.m_uiFieldCount : 0 };
		return kEntry;
	}
};

//------------------------------------------------------------------------------
// Type descriptions (legacy CvWorldBuilderMapTypeDesc): the type names that type indices in a map refer to. Supplied
// by the gamecore for load and save, which translate between the file's types and these. NULL and empty names are
// invalid types. The strings need to stay valid only during the call.
//------------------------------------------------------------------------------
struct WbTypeDesc {
	struct TypeMap {
		const char* const* m_aszTypes;
		VpInterface::uint32 m_uiCount;
	};

	TypeMap m_kTerrainTypes;
	TypeMap m_kFeatures;
	TypeMap m_kNaturalWonders;
	TypeMap m_kResources;
	TypeMap m_kImprovements;
	TypeMap m_kUnits;
	TypeMap m_kBuildingTypes;
	TypeMap m_kTechs;
	TypeMap m_kPolicies;
	TypeMap m_kUnitPromotions;
};

//------------------------------------------------------------------------------
// The map
//------------------------------------------------------------------------------

//! The fixed-size part of a map: plain data.
struct WbMapData {
	static const VpInterface::uint32 FileVersion = 12;
	static const VpInterface::uint32 MaxMapSize = 32768;
	static const VpInterface::uint32 MaxPlayers = 32;
	static const VpInterface::uint32 MaxCityStates = 64;
	static const VpInterface::uint32 MaxTeams = MaxPlayers + MaxCityStates;
	static const VpInterface::uint32 BarbarianPlayer = MaxPlayers + MaxCityStates;

	typedef WbPlotMapData PlotMapData;
	typedef WbPlotScenarioData PlotScenarioData;
	typedef WbUnitName UnitName;
	typedef WbUnit Unit;
	typedef WbCity City;
	typedef WbTeam Team;
	typedef WbPlayer Player;

	enum MapFlags {
		FLAG_WORLD_WRAP       = 0x01,
		FLAG_RANDOM_RECOURCES = 0x02, // sic (legacy name)
		FLAG_RANDOM_GOODIES   = 0x04,
		FLAG_OLD_GOODIE_RULES = 0x08, // backwards compatibility; don't set normally
		FLAG_TRANSFERABLE     = 0x10  // the map may be transferred over the network
	};

	struct MapDescription {
		VpInterface::uint32 uiWidth;
		VpInterface::uint32 uiHeight;
	};

	struct GameDescription {
		char szDefaultSpeed[64];
		VpInterface::uint32 uiStartingTurn;
		VpInterface::uint32 uiMaxTurns;
		VpInterface::uint32 uiTargetScore;
		VpInterface::int32 iStartYear;
		VpInterface::uint8 byPlayerCount;
		VpInterface::uint8 byCityStateCount;
		VpInterface::uint8 byTeamCount;
		VpInterface::uint8 byPadding;
	};

	// Block 1: the team relations
	WbRelationshipBitset<true>  m_kTeamsInContact;
	WbRelationshipBitset<false> m_kTeamsAtWar;
	WbRelationshipBitset<true>  m_kTeamsAtPermanentWarOrPeace;
	WbRelationshipBitset<true>  m_kTeamsSharingOpenBorders;
	WbRelationshipBitset<true>  m_kTeamsSharingDefensivePacts;
	VpInterface::uint8 m_abyPadding[2];

	// Block 2: m_aiCityStateInfluence to m_kVisibility
	VpInterface::int32 m_aiCityStateInfluence[MaxPlayers][MaxCityStates];
	VpInterface::uint32 m_uiFlags;         // MapFlags
	MapDescription m_kMapDesc;
	GameDescription m_kGameDesc;
	PlotMapData m_akMapData[MaxMapSize];
	PlotScenarioData m_akScenarioData[MaxMapSize];
	Player m_akPlayers[MaxPlayers];
	Player m_akCityStates[MaxCityStates];
	Team m_akTeams[MaxTeams];
	char m_szWorldType[64];
	WbSerializableBitset<MaxMapSize * MaxTeams> m_kVisibility; // plot + team * width * height

	// What out-of-range accessors return
	PlotMapData m_kErrorPlotMapData;
	PlotScenarioData m_kErrorPlotScenarioData;
	Player m_kErrorPlayer;
	Team m_kErrorTeam;

	//! The values of the legacy default constructor: an empty 0 x 0 map that wraps and may be transferred.
	void Reset() {
		memset(m_kTeamsInContact.m_Mem, 0, sizeof(m_kTeamsInContact.m_Mem));
		memset(m_kTeamsAtWar.m_Mem, 0, sizeof(m_kTeamsAtWar.m_Mem));
		memset(m_kTeamsAtPermanentWarOrPeace.m_Mem, 0, sizeof(m_kTeamsAtPermanentWarOrPeace.m_Mem));
		memset(m_kTeamsSharingOpenBorders.m_Mem, 0, sizeof(m_kTeamsSharingOpenBorders.m_Mem));
		memset(m_kTeamsSharingDefensivePacts.m_Mem, 0, sizeof(m_kTeamsSharingDefensivePacts.m_Mem));
		m_abyPadding[0] = m_abyPadding[1] = 0;
		memset(m_aiCityStateInfluence, 0, sizeof(m_aiCityStateInfluence));
		m_uiFlags = FLAG_WORLD_WRAP | FLAG_TRANSFERABLE;
		m_kMapDesc.uiWidth = 0;
		m_kMapDesc.uiHeight = 0;
		memset(&m_kGameDesc, 0, sizeof(m_kGameDesc));
		m_kGameDesc.iStartYear = -4000;
		for(VpInterface::uint32 i = 0; i < MaxMapSize; ++i) {
			m_akMapData[i].Reset();
			m_akScenarioData[i].Reset();
		}
		for(VpInterface::uint32 i = 0; i < MaxPlayers; ++i) m_akPlayers[i].Reset();
		for(VpInterface::uint32 i = 0; i < MaxCityStates; ++i) m_akCityStates[i].Reset();
		for(VpInterface::uint32 i = 0; i < MaxTeams; ++i) m_akTeams[i].Reset();
		memset(m_szWorldType, 0, sizeof(m_szWorldType));
		m_kVisibility.Reset();
		m_kErrorPlotMapData.Reset();
		m_kErrorPlotScenarioData.Reset();
		m_kErrorPlayer.Reset();
		m_kErrorTeam.Reset();
	}

	// Size
	VpInterface::uint32 GetWidth() const { return m_kMapDesc.uiWidth; }
	VpInterface::uint32 GetHeight() const { return m_kMapDesc.uiHeight; }
	VpInterface::uint32 GetPlotCount() const { return m_kMapDesc.uiWidth * m_kMapDesc.uiHeight; }
	VpInterface::uint32 GetPlotIndex(VpInterface::uint32 uiX, VpInterface::uint32 uiY) const { return uiX + uiY * m_kMapDesc.uiWidth; }

	// Plots
	const PlotMapData& GetPlotData(VpInterface::uint32 uiX, VpInterface::uint32 uiY) const { return IsValidPlot(uiX, uiY) ? m_akMapData[uiX + uiY * m_kMapDesc.uiWidth] : m_kErrorPlotMapData; }
	PlotMapData& GetPlotData(VpInterface::uint32 uiX, VpInterface::uint32 uiY) { return IsValidPlot(uiX, uiY) ? m_akMapData[uiX + uiY * m_kMapDesc.uiWidth] : m_kErrorPlotMapData; }
	const PlotMapData& GetPlotData(VpInterface::uint32 uiIndex) const { return IsValidPlot(uiIndex) ? m_akMapData[uiIndex] : m_kErrorPlotMapData; }
	PlotMapData& GetPlotData(VpInterface::uint32 uiIndex) { return IsValidPlot(uiIndex) ? m_akMapData[uiIndex] : m_kErrorPlotMapData; }

	const PlotScenarioData& GetPlotScenarioData(VpInterface::uint32 uiX, VpInterface::uint32 uiY) const { return IsValidPlot(uiX, uiY) ? m_akScenarioData[uiX + uiY * m_kMapDesc.uiWidth] : m_kErrorPlotScenarioData; }
	PlotScenarioData& GetPlotScenarioData(VpInterface::uint32 uiX, VpInterface::uint32 uiY) { return IsValidPlot(uiX, uiY) ? m_akScenarioData[uiX + uiY * m_kMapDesc.uiWidth] : m_kErrorPlotScenarioData; }
	const PlotScenarioData& GetPlotScenarioData(VpInterface::uint32 uiIndex) const { return IsValidPlot(uiIndex) ? m_akScenarioData[uiIndex] : m_kErrorPlotScenarioData; }
	PlotScenarioData& GetPlotScenarioData(VpInterface::uint32 uiIndex) { return IsValidPlot(uiIndex) ? m_akScenarioData[uiIndex] : m_kErrorPlotScenarioData; }

	// Players, city states and teams
	VpInterface::uint8 GetPlayerCount() const { return m_kGameDesc.byPlayerCount; }
	void SetPlayerCount(VpInterface::uint8 byCount) { if(byCount < MaxPlayers) m_kGameDesc.byPlayerCount = byCount; }
	VpInterface::uint8 GetCityStateCount() const { return m_kGameDesc.byCityStateCount; }
	void SetCityStateCount(VpInterface::uint8 byCount) { if(byCount < MaxCityStates) m_kGameDesc.byCityStateCount = byCount; }
	VpInterface::uint8 GetTeamCount() const { return m_kGameDesc.byTeamCount; }
	void SetTeamCount(VpInterface::uint8 byCount) { if(byCount < MaxTeams) m_kGameDesc.byTeamCount = byCount; }

	Player& GetPlayer(VpInterface::uint8 byPlayer) { return byPlayer < m_kGameDesc.byPlayerCount && byPlayer < MaxPlayers ? m_akPlayers[byPlayer] : m_kErrorPlayer; }
	const Player& GetPlayer(VpInterface::uint8 byPlayer) const { return byPlayer < m_kGameDesc.byPlayerCount && byPlayer < MaxPlayers ? m_akPlayers[byPlayer] : m_kErrorPlayer; }
	Player& GetCityState(VpInterface::uint8 byPlayer) { return byPlayer < m_kGameDesc.byCityStateCount && byPlayer < MaxCityStates ? m_akCityStates[byPlayer] : m_kErrorPlayer; }
	const Player& GetCityState(VpInterface::uint8 byPlayer) const { return byPlayer < m_kGameDesc.byCityStateCount && byPlayer < MaxCityStates ? m_akCityStates[byPlayer] : m_kErrorPlayer; }
	Team& GetTeam(VpInterface::uint8 byTeam) { return byTeam < m_kGameDesc.byTeamCount && byTeam < MaxTeams ? m_akTeams[byTeam] : m_kErrorTeam; }
	const Team& GetTeam(VpInterface::uint8 byTeam) const { return byTeam < m_kGameDesc.byTeamCount && byTeam < MaxTeams ? m_akTeams[byTeam] : m_kErrorTeam; }

	// Visibility
	bool GetVisibility(VpInterface::uint32 uiX, VpInterface::uint32 uiY, VpInterface::uint32 uiTeam) const {
		return m_kVisibility.Get(uiX + uiY * m_kMapDesc.uiWidth + uiTeam * GetPlotCount());
	}
	void SetVisibility(VpInterface::uint32 uiX, VpInterface::uint32 uiY, VpInterface::uint32 uiTeam, bool bVisible) {
		m_kVisibility.Set(uiX + uiY * m_kMapDesc.uiWidth + uiTeam * GetPlotCount(), bVisible);
	}

	// Game description
	//! Ignored if NULL, empty or too long (legacy behavior).
	void SetDefaultGameSpeed(const char* szSpeedType) {
		if(szSpeedType && *szSpeedType && strlen(szSpeedType) < sizeof(m_kGameDesc.szDefaultSpeed))
			memcpy(m_kGameDesc.szDefaultSpeed, szSpeedType, strlen(szSpeedType) + 1);
	}
	const char* GetDefaultGameSpeed() const { return m_kGameDesc.szDefaultSpeed; }

	//! Cleared if NULL, empty or too long (legacy behavior).
	void SetWorldType(const char* szWorldType) {
		if(szWorldType && *szWorldType && strlen(szWorldType) < sizeof(m_szWorldType))
			memcpy(m_szWorldType, szWorldType, strlen(szWorldType) + 1);
		else
			memset(m_szWorldType, 0, sizeof(m_szWorldType));
	}
	const char* GetWorldType() const { return m_szWorldType; }

	void SetStartYear(int iYear) { m_kGameDesc.iStartYear = iYear; }
	int GetStartYear() const { return m_kGameDesc.iStartYear; }
	void SetMaxTurns(VpInterface::uint32 uiMaxTurns) { m_kGameDesc.uiMaxTurns = uiMaxTurns; }
	VpInterface::uint32 GetMaxTurns() const { return m_kGameDesc.uiMaxTurns; }

	// Flags
	bool GetFlag(MapFlags eFlag) const { return (m_uiFlags & eFlag) != 0; }
	void SetFlag(MapFlags eFlag) { m_uiFlags |= eFlag; }
	void ClearFlag(MapFlags eFlag) { m_uiFlags &= ~eFlag; }
	void SetFlag(MapFlags eFlag, bool bValue) { if(bValue) m_uiFlags |= eFlag; else m_uiFlags &= ~eFlag; }

	bool IsValidPlot(VpInterface::uint32 uiX, VpInterface::uint32 uiY) const { return uiX < m_kMapDesc.uiWidth && uiY < m_kMapDesc.uiHeight; }
	bool IsValidPlot(VpInterface::uint32 uiIndex) const { return uiIndex < m_kMapDesc.uiWidth * m_kMapDesc.uiHeight && uiIndex < MaxMapSize; }
};

//! A map: the fixed-size data plus the variable-size parts in gamecore-owned storage. The gamecore derives from it and
//! implements the storage virtuals. Not copyable.
struct WbMap : WbMapData {
	//--------------------------------------------------------------------------
	// Storage (implemented by the gamecore). Each call keeps the members below current; pointers handed out earlier for
	// the same part become invalid. Everything passed in is copied.
	//--------------------------------------------------------------------------
	//! Sets the number of elements of a pool and returns its array (NULL for 0). Elements up to the old count are kept,
	//! new ones are zero-filled. The free list (m_iFreeList) is left to the caller.
	virtual WbUnit* resizeUnits(VpInterface::uint32 count) = 0;
	virtual WbUnitName* resizeUnitNames(VpInterface::uint32 count) = 0;
	virtual WbCity* resizeCities(VpInterface::uint32 count) = 0;
	//! Replaces a type group (group: WbTypeGroupId) with a copy of a buffer in the WbTypeGroup format.
	virtual void setTypeGroup(VpInterface::int32 group, const char* buffer, VpInterface::uint32 size) = 0;
	//! Replaces the mod data: the field descriptions of the map and the plots, the map's values and plotCount entries
	//! of plot values.
	virtual void setModData(const WbModType* mapType, const WbModValue* mapFields,
	                        const WbModType* plotType, const WbModValue* plotFields, VpInterface::uint32 plotCount) = 0;
	//! The map name and description (UTF-8). Never NULL. Valid until changed.
	virtual const char* getMapName() const = 0;
	virtual void setMapName(const char* name) = 0;
	virtual const char* getMapDescription() const = 0;
	virtual void setMapDescription(const char* description) = 0;

	//--------------------------------------------------------------------------
	// Variable-size parts (read-only outside the storage virtuals)
	//--------------------------------------------------------------------------
	WbElementPool<WbUnit> m_kUnits;
	WbElementPool<WbUnitName> m_kUnitNames;
	WbElementPool<WbCity> m_kCities;
	WbModData m_kModData;
	WbTypeGroup m_kVictoryTypes;
	WbTypeGroup m_kGameOptions;

protected:
	//! An empty map, as the legacy default constructor makes it.
	WbMap() {
		Reset();
		m_kUnits.m_aData = 0; m_kUnits.m_iFreeList = -1; m_kUnits.m_uiSize = 0;
		m_kUnitNames.m_aData = 0; m_kUnitNames.m_iFreeList = -1; m_kUnitNames.m_uiSize = 0;
		m_kCities.m_aData = 0; m_kCities.m_iFreeList = -1; m_kCities.m_uiSize = 0;
		memset(&m_kModData, 0, sizeof(m_kModData));
		m_kVictoryTypes.m_szBuffer = 0; m_kVictoryTypes.m_uiBufferSize = 0;
		m_kGameOptions.m_szBuffer = 0; m_kGameOptions.m_uiBufferSize = 0;
	}
	~WbMap() {}

private:
	WbMap(const WbMap&);
	WbMap& operator=(const WbMap&);
};

//------------------------------------------------------------------------------
// Layout checks
//------------------------------------------------------------------------------
VP_ASSERT_SIZE(WbHandle, 2, 2);
VP_ASSERT_SIZE(WbPlotMapData, 8, 8);
VP_ASSERT_SIZE(WbPlotScenarioData, 8, 8);
VP_ASSERT_SIZE(WbUnitName, 64, 64);
VP_ASSERT_SIZE(WbUnit, 84, 84);
VP_ASSERT_SIZE(WbCity, 136, 136);
VP_ASSERT_SIZE(WbTeam, 64, 64);
VP_ASSERT_SIZE(WbPlayer, 436, 436);
VP_ASSERT_SIZE(WbModValue, 4, 8);
VP_ASSERT_SIZE(WbModEnum, 8, 16);
VP_ASSERT_SIZE(WbModField, 20, 40);
VP_ASSERT_SIZE(WbModType, 8, 16);
VP_ASSERT_SIZE(WbModData, 28, 56);
VP_ASSERT_SIZE(WbTypeGroup, 8, 16);
VP_ASSERT_SIZE(WbTypeDesc, 80, 160);
VP_ASSERT_SIZE(WbMapData, 977224, 977224);
VP_ASSERT_SIZE(WbMap, 977308, 977368);

#endif
