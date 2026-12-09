#pragma once
#ifndef INCLUDED_VP_WORLD_BUILDER
#define INCLUDED_VP_WORLD_BUILDER

#include <list>
#include <string>
#include <vector>
#include "VpEngineWorldBuilder.h"

// The gamecore's World Builder map. Shaped like the part of the legacy API (CvWorldBuilderMap.h,
// CvWorldBuilderMapTypeDesc.h) that the loader uses, but with names of its own: the legacy object file still defines the
// legacy ones, and same-named classes would clash in the link. The map is a WbMap that owns its variable-size parts;
// loading and saving go through the engine.

//! The type names that type indices in a map refer to (legacy CvWorldBuilderMapTypeDesc). NULL entries are kept as
//! NULL (invalid types).
class VpWorldBuilderMapTypeDesc {
public:
	class TypeMap {
	public:
		void Clear() { m_asTypes.clear(); m_abNull.clear(); }
		uint Add(const char* szType) {
			m_asTypes.push_back(szType ? szType : "");
			m_abNull.push_back(szType == NULL);
			return (uint)m_asTypes.size() - 1;
		}
		uint Size() const { return (uint)m_asTypes.size(); }
		const char* Get(uint uiIndex) const { return uiIndex < Size() && !m_abNull[uiIndex] ? m_asTypes[uiIndex].c_str() : NULL; }

	private:
		std::vector<std::string> m_asTypes;
		std::vector<bool> m_abNull;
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

	//! Describes the type maps for the engine. The pointers stay valid while this object and aszStorage are unchanged.
	void GetDesc(WbTypeDesc& kDesc, std::vector<const char*>& aszStorage) const;
};

//! A string member that assigns from and reads as a C string (the legacy FString members of the map).
class WbMapString {
public:
	WbMapString& operator=(const char* sz) { m_s = sz ? sz : ""; return *this; }
	operator const char*() const { return m_s.c_str(); }
	const char* c_str() const { return m_s.c_str(); }

private:
	std::string m_s;
};

//! A World Builder map (legacy CvWorldBuilderMap). The fixed-size data and its accessors come from WbMapData.
class VpWorldBuilderMap : public WbMap {
public:
	VpWorldBuilderMap() {}
	~VpWorldBuilderMap() {}

	// Engine functions
	bool Load(const wchar_t* wszFilename, const VpWorldBuilderMapTypeDesc& kTypeDesc, bool bScenario = true);
	bool Save(const wchar_t* wszFilename, const VpWorldBuilderMapTypeDesc& kTypeDesc, bool bScenario = true) const;
	static uint PreviewPlayableCivCount(const wchar_t* wszFilename);

	// Editing, with the behavior of the legacy implementations
	//! Ignored unless both sizes are positive and the map fits MaxMapSize. Plot data is not touched.
	void Resize(uint uiWidth, uint uiHeight);
	//! Resets the plots' scenario data (optionally keeping improvements), the game description, units, unit names,
	//! cities, type groups, visibility and city state influence. Players, teams, relations and mod data stay.
	void ClearScenarioData(bool bPreserveImprovements = false);
	//! Swaps two major civs: their entries and city state influence, and the owners of plot culture, routes, cities
	//! and the units on plots.
	void SwapPlayers(byte byPlayer1, byte byPlayer2);

	WbMapString m_sMapName;
	WbMapString m_sMapDescription;

	// WbMap storage
	WbUnit* resizeUnits(VpInterface::uint32 count);
	WbUnitName* resizeUnitNames(VpInterface::uint32 count);
	WbCity* resizeCities(VpInterface::uint32 count);
	void setTypeGroup(VpInterface::int32 group, const char* buffer, VpInterface::uint32 size);
	void setModData(const WbModType* mapType, const WbModValue* mapFields,
	                const WbModType* plotType, const WbModValue* plotFields, VpInterface::uint32 plotCount);
	const char* getMapName() const { return m_sMapName.c_str(); }
	void setMapName(const char* name) { m_sMapName = name; }
	const char* getMapDescription() const { return m_sMapDescription.c_str(); }
	void setMapDescription(const char* description) { m_sMapDescription = description; }

private:
	//! Everything m_kModData points to.
	struct ModStorage {
		std::list<std::string> asStrings;
		std::list<std::vector<const char*> > aaszEnumMembers;
		std::vector<WbModField> akMapFields;
		std::vector<WbModField> akPlotFields;
		std::vector<WbModValue> akMapValues;
		std::vector<WbModValue> akPlotValues;

		const char* Store(const char* sz);
		void CopyType(const WbModType* pkFrom, std::vector<WbModField>& akTo);
		void CopyValues(const std::vector<WbModField>& akFields, const WbModValue* akFrom, uint uiEntries, std::vector<WbModValue>& akTo);
		void Swap(ModStorage& kOther);
	};

	std::vector<WbUnit> m_akUnits;
	std::vector<WbUnitName> m_akUnitNames;
	std::vector<WbCity> m_akCities;
	std::vector<char> m_aVictoryTypes;
	std::vector<char> m_aGameOptions;
	ModStorage m_kModStorage;
};

#endif
