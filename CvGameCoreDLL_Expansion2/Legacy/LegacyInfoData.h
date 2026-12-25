#pragma once
#ifndef INCLUDED_LEGACY_INFO_DATA
#define INCLUDED_LEGACY_INFO_DATA

// The static game data the exe asks for, straight from the game database: the info objects, the lookups by type name and
// the defines. See Interface/GameDataInfoContract.md.

#include "Legacy/CvDll/CvDllBuildInfo.h"
#include "Legacy/CvDll/CvDllBuildingInfo.h"
#include "Legacy/CvDll/CvDllCivilizationInfo.h"
#include "Legacy/CvDll/CvDllColorInfo.h"
#include "Legacy/CvDll/CvDllEraInfo.h"
#include "Legacy/CvDll/CvDllFeatureInfo.h"
#include "Legacy/CvDll/CvDllGameOptionInfo.h"
#include "Legacy/CvDll/CvDllGameSpeedInfo.h"
#include "Legacy/CvDll/CvDllHandicapInfo.h"
#include "Legacy/CvDll/CvDllImprovementInfo.h"
#include "Legacy/CvDll/CvDllInterfaceModeInfo.h"
#include "Legacy/CvDll/CvDllLeaderheadInfo.h"
#include "Legacy/CvDll/CvDllMinorCivInfo.h"
#include "Legacy/CvDll/CvDllMissionInfo.h"
#include "Legacy/CvDll/CvDllPlayerColorInfo.h"
#include "Legacy/CvDll/CvDllPlayerOptionInfo.h"
#include "Legacy/CvDll/CvDllPolicyInfo.h"
#include "Legacy/CvDll/CvDllPromotionInfo.h"
#include "Legacy/CvDll/CvDllResourceInfo.h"
#include "Legacy/CvDll/CvDllTechInfo.h"
#include "Legacy/CvDll/CvDllTerrainInfo.h"
#include "Legacy/CvDll/CvDllUnitInfo.h"
#include "Legacy/CvDll/CvDllUnitCombatClassInfo.h"
#include "Legacy/CvDll/CvDllVictoryInfo.h"

namespace Legacy
{
	//! The rows of a table by id. The objects are handed out to the exe as they are, without counting references: they
	//! stay where they are until the dll is unloaded. A reload of the database only gives them new contents.
	template<class Row> class InfoTable
	{
	public:
		InfoTable() : m_size(0) {}
		~InfoTable()
		{
			for (size_t i = 0; i < m_rows.size(); ++i)
				delete m_rows[i];
		}

		//! The highest id + 1, which is the number of rows: the ids have no gaps
		int size() const { return m_size; }
		//! NULL if there is no such row
		Row* get(int id) const { return id >= 0 && id < m_size && m_rows[id]->id >= 0 ? m_rows[id] : NULL; }
		//! The id, with a comparison that ignores the case or not; -1 if there is no such row
		int find(const char* type, bool ignoreCase = false) const
		{
			for (int i = 0; type != NULL && i < m_size; ++i)
			{
				const char* rowType = m_rows[i]->type.c_str();
				if (m_rows[i]->id >= 0 && (ignoreCase ? _stricmp(rowType, type) : strcmp(rowType, type)) == 0)
					return i;
			}
			return -1;
		}

		//! For cacheInfoData: no rows, then one after the other, by ascending id
		void clear() { m_size = 0; }
		Row& add(int id)
		{
			for (; m_size <= id; ++m_size)
			{
				if (m_size == (int)m_rows.size())
					m_rows.push_back(new Row());
				else
					*m_rows[m_size] = Row();
			}
			m_rows[id]->id = id;
			return *m_rows[id];
		}

	private:
		InfoTable(const InfoTable&);
		InfoTable& operator=(const InfoTable&);

		std::vector<Row*> m_rows; //!< can be more than m_size, from before a reload
		int m_size;
	};

	struct InfoData
	{
		InfoData() : numWorlds(0), numClimates(0), numSeaLevels(0) {}

		InfoTable<CvDllBuildInfo> builds;
		InfoTable<CvDllBuildingInfo> buildings;
		InfoTable<CvDllCivilizationInfo> civilizations;
		InfoTable<CvDllColorInfo> colors;
		InfoTable<CvDllEraInfo> eras;
		InfoTable<CvDllFeatureInfo> features;
		InfoTable<CvDllGameOptionInfo> gameOptions;
		InfoTable<CvDllGameSpeedInfo> gameSpeeds;
		InfoTable<CvDllHandicapInfo> handicaps;
		InfoTable<CvDllImprovementInfo> improvements;
		InfoTable<CvDllInterfaceModeInfo> interfaceModes;
		InfoTable<CvDllLeaderHeadInfo> leaders;
		InfoTable<CvDllMinorCivInfo> minorCivs;
		InfoTable<CvDllMissionInfo> missions;
		InfoTable<CvDllPlayerColorInfo> playerColors;
		InfoTable<CvDllPlayerOptionInfo> playerOptions;
		InfoTable<CvDllPolicyInfo> policies;
		InfoTable<CvDllPromotionInfo> promotions;
		InfoTable<CvDllResourceInfo> resources;
		InfoTable<CvDllTechInfo> techs;
		InfoTable<CvDllTerrainInfo> terrains;
		InfoTable<CvDllUnitCombatClassInfo> unitCombatClasses;
		InfoTable<CvDllUnitInfo> units;
		InfoTable<CvDllVictoryInfo> victories;
		// The exe only wants to know how many there are
		int numWorlds;
		int numClimates;
		int numSeaLevels;
		std::vector<std::string> notificationTypes; //!< NotificationType of Notifications by id
	};

// Name in the table Defines, and the value as long as nothing is loaded or if the table has no such row
#define LEGACY_INT_DEFINES(X) \
	X(MOVE_DENOMINATOR, 60) \
	X(MAX_CITY_HIT_POINTS, 200) \
	X(RUINS_IMPROVEMENT, 0) \
	X(SHALLOW_WATER_TERRAIN, 5) \
	X(DEFICIT_UNIT_DISBANDING_THRESHOLD, -5) \
	X(LAST_UNIT_ART_ERA, 4) \
	X(LAST_EMBARK_ART_ERA, 4) \
	X(HEAVY_RESOURCE_THRESHOLD, 3) \
	X(STANDARD_HANDICAP, 1) \
	X(STANDARD_GAMESPEED, 2) \
	X(LAST_BRIDGE_ART_ERA, 5) \
	X(BARBARIAN_CIVILIZATION, 19) \
	X(MINOR_CIVILIZATION, 18) \
	X(BARBARIAN_HANDICAP, 1) \
	X(BARBARIAN_LEADER, 3) \
	X(MINOR_CIV_HANDICAP, 3) \
	X(WALLS_BUILDINGCLASS, -1) \
	X(AI_HANDICAP, 8)

#define LEGACY_FLOAT_DEFINES(X) \
	X(CITY_ZOOM_OFFSET, 20.0f) \
	X(CITY_ZOOM_LEVEL_1, 500.0f) \
	X(CITY_ZOOM_LEVEL_2, 700.0f) \
	X(CITY_ZOOM_LEVEL_3, 800.0f)

	struct Defines
	{
		Defines();
#define X(name, value) int name;
		LEGACY_INT_DEFINES(X)
#undef X
#define X(name, value) float name;
		LEGACY_FLOAT_DEFINES(X)
#undef X
	};

	//! Reads all of it from the game database. Right after IGamecore::cacheGameData, which gives the ids their final
	//! values; no other thread may ask meanwhile.
	void cacheInfoData();

	//! Empty before the first cacheInfoData
	const InfoData& infoData();
	const Defines& defines();
	//! Any row of Defines as text; NULL if there is none
	const char* defineText(const char* name);

	//! The id of the row with this Type, in whichever table it is; -1 if there is none
	int infoTypeForString(const char* type);
	//! The same by FStringHash(Type)
	int infoTypeForHash(unsigned int hash);
}

#endif
