#include "LegacyPCH.h"
#include <CvGameDatabase.h>
#include "LegacyDatabase.h"
#include "LegacyExe.h"
#include "LegacyInfoData.h"
#include "LegacyLocalization.h"

// ::Database: see LegacyDatabase.cpp

namespace
{
	typedef std::map<std::string, int> TypeMap;
	typedef std::map<unsigned int, int> HashMap;

	Legacy::InfoData s_infos;
	Legacy::Defines s_defines;
	std::map<std::string, std::string> s_defineTexts;
	TypeMap s_types;
	HashMap s_hashes;

	std::string toString(const char* text)
	{
		return text ? text : "";
	}

	std::string localize(const std::string& key)
	{
		ILocString* locString = legacyLookupLocString(key.c_str());
		const std::string text = toString(locString->toUTF8());
		locString->release();
		return text.empty() ? key : text; // a key without a text stands for itself
	}

	//! The current row of a table
	class Row
	{
	public:
		explicit Row(::Database::Results& results) : m_results(results) {}

		bool has(const char* column) const { return m_results.GetText(column) != NULL; }
		int number(const char* column) const { return m_results.GetInt(column); }
		float real(const char* column) const { return m_results.GetFloat(column); }
		bool flag(const char* column) const { return m_results.GetBool(column); }
		std::string text(const char* column) const { return toString(m_results.GetText(column)); }
		std::string localized(const char* column) const { return localize(text(column)); }
		//! The id of the row whose Type is in the column
		int typeId(const char* column) const { return Legacy::infoTypeForString(m_results.GetText(column)); }
		int soundscape(const char* column) const
		{
			const char* script = m_results.GetText(column);
			return script ? Legacy::exe()->GetAudioTagIndex(script, AUDIOTAG_SOUNDSCAPE) : -1;
		}

	private:
		::Database::Results& m_results;
	};

	//! A query with one parameter, asked again for every row of a table
	class Query
	{
	public:
		explicit Query(const char* sql) { legacyGameDatabase()->Execute(m_results, sql); }

		void start(const std::string& value)
		{
			m_results.Reset();
			m_results.Bind(1, value.c_str(), (int)value.size());
		}
		void start(int value)
		{
			m_results.Reset();
			m_results.Bind(1, value);
		}
		bool step() { return m_results.Step(); }
		int number(int column) { return m_results.GetInt(column); }
		float real(int column) { return m_results.GetFloat(column); }
		const char* text(int column) { return m_results.GetText(column); }

		//! All rows of the only column
		void list(const std::string& value, std::vector<std::string>& result)
		{
			for (start(value); step();)
				result.push_back(toString(text(0)));
		}
		//! The columns: an id, and optionally whether it counts
		void flags(const std::string& value, std::vector<bool>& result, bool hasFlag = false)
		{
			for (start(value); step();)
			{
				const int id = number(0);
				if (id < 0)
					continue;
				if (id >= (int)result.size())
					result.resize(id + 1, false);
				result[id] = !hasFlag || m_results.GetBool(1);
			}
		}

	private:
		::Database::Results m_results;
	};

	// The columns of each table besides those of BaseInfo
	void read(Legacy::BaseInfo&, const Row&) {}

	void read(Legacy::BuildInfo& info, const Row& row)
	{
		info.improvement = row.typeId("ImprovementType");
		info.route = row.typeId("RouteType");
	}

	void read(Legacy::BuildingInfo& info, const Row& row)
	{
		info.displayPosition = row.number("DisplayPosition");
		info.borderObstacle = row.flag("BorderObstacle");
		info.playerBorderObstacle = row.flag("PlayerBorderObstacle");
		info.artDefineTag = row.text("ArtDefineTag");
		info.artCulturalVariation = row.flag("ArtInfoCulturalVariation");
		info.artEraVariation = row.flag("ArtInfoEraVariation");
		info.artRandomVariation = row.flag("ArtInfoRandomVariation");
		info.wonderSplashAudio = row.text("WonderSplashAudio");
	}

	void read(Legacy::CivilizationInfo& info, const Row& row)
	{
		info.playable = row.flag("Playable");
		info.aiPlayable = row.flag("AIPlayable");
		info.shortDescription = row.localized("ShortDescription");
		info.defaultPlayerColor = row.typeId("DefaultPlayerColor");
		info.artStyleType = row.typeId("ArtStyleType");
		info.artStylePrefix = row.text("ArtStylePrefix");
		info.artStyleSuffix = row.text("ArtStyleSuffix");
		info.dawnOfManAudio = row.text("DawnOfManAudio");
		info.soundtrackKey = row.text("SoundtrackTag");
	}

	void read(Legacy::ColorInfo& info, const Row& row)
	{
		info.color = CvColorA(row.real("Red"), row.real("Green"), row.real("Blue"), row.real("Alpha"));
	}

	void read(Legacy::EraInfo& info, const Row& row)
	{
		info.artPrefix = row.text("ArtPrefix");
	}

	void read(Legacy::FeatureInfo& info, const Row& row)
	{
		info.noCoast = row.flag("NoCoast");
		info.noRiver = row.flag("NoRiver");
		info.noAdjacent = row.flag("NoAdjacent");
		info.requiresFlatlands = row.flag("RequiresFlatlands");
		info.requiresRiver = row.flag("RequiresRiver");
		info.naturalWonder = row.flag("NaturalWonder");
		info.artDefineTag = row.text("ArtDefineTag");
		info.effectTypeTag = row.text("EffectTypeTag");
		info.soundscape = row.soundscape("WorldSoundscapeAudioScript");
	}

	void read(Legacy::OptionInfo& info, const Row& row)
	{
		info.defaultValue = row.flag("Default");
	}

	void read(Legacy::GameSpeedInfo& info, const Row& row)
	{
		info.barbPercent = row.number("BarbPercent");
	}

	void read(Legacy::HandicapInfo& info, const Row& row)
	{
		info.barbarianSpawnDelay = row.number("BarbarianSpawnDelay") + row.number("BarbSpawnMod");
	}

	void read(Legacy::ImprovementInfo& info, const Row& row)
	{
		info.water = row.flag("Water");
		info.destroyedWhenPillaged = row.flag("DestroyedWhenPillaged");
		info.goody = row.flag("Goody");
		info.buildableOnResources = row.flag("BuildableOnResources");
		info.artDefineTag = row.text("ArtDefineTag");
		info.soundscape = row.soundscape("WorldSoundscapeAudioScript");
	}

	void read(Legacy::InterfaceModeInfo& info, const Row& row)
	{
		info.mission = row.typeId("Mission");
	}

	void read(Legacy::LeaderInfo& info, const Row& row)
	{
		info.artDefineTag = row.text("ArtDefineTag");
	}

	void read(Legacy::MinorCivInfo& info, const Row& row)
	{
		info.defaultPlayerColor = row.typeId("DefaultPlayerColor");
		info.artStyleType = row.typeId("ArtStyleType");
		info.artStylePrefix = row.text("ArtStylePrefix");
		info.artStyleSuffix = row.text("ArtStyleSuffix");
	}

	void read(Legacy::PlayerColorInfo& info, const Row&)
	{
		info.primaryColor = -1; // see cacheLinks
		info.secondaryColor = -1;
	}

	void read(Legacy::ResourceInfo& info, const Row& row)
	{
		info.resourceClass = row.typeId("ResourceClassType");
		info.usage = row.number("ResourceUsage");
		info.iconString = row.text("IconString");
		info.artDefineTag = row.text("ArtDefineTag");
		info.artDefineTagHeavy = row.text("ArtDefineTagHeavy");
		info.altArtDefineTag = row.text("AltArtDefineTag");
		info.altArtDefineTagHeavy = row.text("AltArtDefineTagHeavy");
	}

	void read(Legacy::TechInfo& info, const Row& row)
	{
		info.era = row.typeId("Era");
		info.sound = row.text("AudioIntro");
		info.soundMP = row.text("AudioIntroHeader");
	}

	void read(Legacy::TerrainInfo& info, const Row& row)
	{
		info.water = row.flag("Water");
		info.artDefineTag = row.text("ArtDefineTag");
		info.effectTypeTag = row.text("EffectTypeTag");
		info.soundscape = row.soundscape("WorldSoundscapeAudioScript");
	}

	void read(Legacy::UnitInfo& info, const Row& row)
	{
		info.combat = row.number("Combat");
		info.domain = row.typeId("Domain");
		info.artInfoTag = row.text("UnitArtInfo");
		info.artCulturalVariation = row.flag("UnitArtInfoCulturalVariation");
		info.artEraVariation = row.flag("UnitArtInfoEraVariation");
		info.flagIconOffset = row.number("UnitFlagIconOffset");
	}

	template<class Info> void cacheTable(Legacy::InfoTable<Info>& table, const char* name)
	{
		table.clear();
		::Database::Results results;
		if (!legacyGameDatabase()->SelectWhere(results, name, "ID > -1 ORDER BY ID"))
		{
			ASSERT(false, "Cannot read a table for the exe");
			return;
		}
		const Row row(results);
		while (results.Step())
		{
			Info& info = table.add(row.number("ID"));
			info.type = row.text("Type");
			info.description = row.has("Description") ? row.localized("Description") : "unknown";
			info.text = row.text("Text").empty() ? info.description : row.localized("Text");
			read(info, row);
		}
	}

	int rowCount(const char* table)
	{
		return legacyGameDatabase()->Count(table);
	}

	//! What comes from other tables
	void cacheLinks()
	{
		{
			std::vector<int> defaultBuildings(rowCount("BuildingClasses"), -1);
			::Database::Results results;
			legacyGameDatabase()->Execute(results, "SELECT BuildingClasses.ID, Buildings.ID FROM BuildingClasses "
				"INNER JOIN Buildings ON Buildings.Type = DefaultBuilding");
			while (results.Step())
			{
				const int buildingClass = results.GetInt(0);
				if (buildingClass >= 0 && buildingClass < (int)defaultBuildings.size())
					defaultBuildings[buildingClass] = results.GetInt(1);
			}

			Query cityNames("SELECT CityName FROM Civilization_CityNames WHERE CivilizationType = ?");
			Query leaders("SELECT Leaders.ID FROM Civilization_Leaders "
				"INNER JOIN Leaders ON LeaderheadType = Leaders.Type WHERE CivilizationType = ?");
			Query overrides("SELECT BuildingClasses.ID, coalesce(Buildings.ID, -1) FROM Civilization_BuildingClassOverrides "
				"INNER JOIN BuildingClasses ON BuildingClassType = BuildingClasses.Type "
				"LEFT OUTER JOIN Buildings ON BuildingType = Buildings.Type WHERE CivilizationType = ?");
			for (int i = 0; i < s_infos.civilizations.size(); ++i)
			{
				Legacy::CivilizationInfo* info = s_infos.civilizations.get(i);
				if (info == NULL)
					continue;
				cityNames.list(info->type, info->cityNames);
				leaders.flags(info->type, info->leaders);
				info->buildings = defaultBuildings;
				for (overrides.start(info->type); overrides.step();)
				{
					const int buildingClass = overrides.number(0);
					if (buildingClass >= 0 && buildingClass < (int)info->buildings.size())
						info->buildings[buildingClass] = overrides.number(1);
				}
			}
		}
		{
			Query cityNames("SELECT CityName FROM MinorCivilization_CityNames WHERE MinorCivType = ?");
			for (int i = 0; i < s_infos.minorCivs.size(); ++i)
			{
				Legacy::MinorCivInfo* info = s_infos.minorCivs.get(i);
				if (info == NULL)
					continue;
				cityNames.list(info->type, info->cityNames);
			}
		}
		{
			Query newEraVOs("SELECT VOScript FROM Era_NewEraVOs WHERE EraType = ?");
			for (int i = 0; i < s_infos.eras.size(); ++i)
			{
				Legacy::EraInfo* info = s_infos.eras.get(i);
				if (info == NULL)
					continue;
				newEraVOs.list(info->type, info->newEraVOs);
			}
		}
		{
			Query terrains("SELECT Terrains.ID FROM Feature_TerrainBooleans "
				"INNER JOIN Terrains ON TerrainType = Terrains.Type WHERE FeatureType = ?");
			for (int i = 0; i < s_infos.features.size(); ++i)
			{
				Legacy::FeatureInfo* info = s_infos.features.get(i);
				if (info == NULL)
					continue;
				terrains.flags(info->type, info->terrains);
			}
		}
		{
			Query terrains("SELECT Terrains.ID FROM Improvement_ValidTerrains "
				"INNER JOIN Terrains ON TerrainType = Terrains.Type WHERE ImprovementType = ?");
			Query resources("SELECT Resources.ID, ResourceMakesValid FROM Improvement_ResourceTypes "
				"INNER JOIN Resources ON ResourceType = Resources.Type WHERE ImprovementType = ?");
			for (int i = 0; i < s_infos.improvements.size(); ++i)
			{
				Legacy::ImprovementInfo* info = s_infos.improvements.get(i);
				if (info == NULL)
					continue;
				terrains.flags(info->type, info->validTerrains);
				resources.flags(info->type, info->resourceMakesValid, true);
			}
		}
		{
			Query terrains("SELECT Terrains.ID FROM Resource_TerrainBooleans "
				"INNER JOIN Terrains ON TerrainType = Terrains.Type WHERE ResourceType = ?");
			Query features("SELECT Features.ID FROM Resource_FeatureBooleans "
				"INNER JOIN Features ON FeatureType = Features.Type WHERE ResourceType = ?");
			Query featureTerrains("SELECT Terrains.ID FROM Resource_FeatureTerrainBooleans "
				"INNER JOIN Terrains ON TerrainType = Terrains.Type WHERE ResourceType = ?");
			for (int i = 0; i < s_infos.resources.size(); ++i)
			{
				Legacy::ResourceInfo* info = s_infos.resources.get(i);
				if (info == NULL)
					continue;
				terrains.flags(info->type, info->terrains);
				features.flags(info->type, info->features);
				featureTerrains.flags(info->type, info->featureTerrains);
			}
		}
		{
			// Both or none, and none without a TextColor either
			Query colors("SELECT PrimaryColors.ID, SecondaryColors.ID FROM PlayerColors "
				"INNER JOIN Colors AS PrimaryColors ON PlayerColors.PrimaryColor = PrimaryColors.Type "
				"INNER JOIN Colors AS SecondaryColors ON PlayerColors.SecondaryColor = SecondaryColors.Type "
				"INNER JOIN Colors AS TextColors ON PlayerColors.TextColor = TextColors.Type WHERE PlayerColors.ID = ?");
			for (int i = 0; i < s_infos.playerColors.size(); ++i)
			{
				Legacy::PlayerColorInfo* info = s_infos.playerColors.get(i);
				if (info == NULL)
					continue;
				colors.start(i);
				if (colors.step())
				{
					info->primaryColor = colors.number(0);
					info->secondaryColor = colors.number(1);
				}
			}
		}
		{
			Query rates("SELECT NumHexes, TotalTime, EaseIn, EaseOut, IndividualOffset, RowOffset, CurveRoll, "
				"PathSubdivision FROM Units INNER JOIN MovementRates ON MovementRates.Type = Units.MoveRate WHERE Units.ID = ?");
			for (int i = 0; i < s_infos.units.size(); ++i)
			{
				Legacy::UnitInfo* info = s_infos.units.get(i);
				if (info == NULL)
					continue;
				for (rates.start(i); rates.step();)
				{
					const int index = rates.number(0) - 1;
					if (index < 0 || index >= Legacy::UnitInfo::NUM_MOVE_RATES)
						continue;
					UnitMoveRate& rate = info->moveRates[index];
					rate.m_fTotalMoveRate = rates.real(1);
					rate.m_fEaseIn = rates.real(2);
					rate.m_fEaseOut = rates.real(3);
					rate.m_fIndividualOffset = rates.real(4);
					rate.m_fRowOffset = rates.real(5);
					rate.m_fCurveRoll = rates.real(6);
					rate.m_iPathSubdivision = rates.number(7);
				}
			}
		}
		{
			s_infos.notificationTypes.clear();
			::Database::Results results("ID, NotificationType");
			legacyGameDatabase()->SelectWhere(results, "Notifications", "ID > -1 ORDER BY ID");
			while (results.Step())
			{
				s_infos.notificationTypes.resize(results.GetInt(0) + 1);
				s_infos.notificationTypes.back() = toString(results.GetText(1));
			}
		}
	}

	//! Every table with an ID and a Type. Type is unique across all of them by convention.
	//! The exe's hash of a type name: CRC-32 without the final inversion, as FirePlace's FStringHash.
	uint hashType(const char* type)
	{
		uint uiCrc = 0xFFFFFFFFu;
		for (; *type != '\0'; ++type)
		{
			uiCrc ^= (unsigned char)*type;
			for (int i = 0; i < 8; ++i)
				uiCrc = (uiCrc >> 1) ^ ((uiCrc & 1) ? 0xEDB88320u : 0);
		}
		return uiCrc;
	}

	void cacheTypes()
	{
		s_types.clear();
		s_hashes.clear();
		::Database::Results tables("name");
		if (!legacyGameDatabase()->SelectAt(tables, "sqlite_master", "type", "table"))
			return;
		while (tables.Step())
		{
			::Database::Results rows;
			if (!legacyGameDatabase()->SelectAll(rows, tables.GetText(0)))
				continue;
			int idColumn = -1;
			int typeColumn = -1;
			while (rows.Step())
			{
				if (idColumn < 0)
				{
					if (!rows.HasColumn("ID") || !rows.HasColumn("Type"))
						break;
					idColumn = rows.ColumnPosition("ID");
					typeColumn = rows.ColumnPosition("Type");
				}
				const char* type = rows.GetText(typeColumn);
				if (type == NULL)
					continue;
				const int id = rows.GetInt(idColumn);
				s_types[type] = id;
				s_hashes[hashType(type)] = id;
			}
		}
	}

	void cacheDefines()
	{
		s_defines = Legacy::Defines();
		s_defineTexts.clear();
		::Database::Results results("Name, Value");
		legacyGameDatabase()->SelectAll(results, "Defines");
		while (results.Step())
			s_defineTexts[toString(results.GetText(0))] = toString(results.GetText(1));

		Query value("SELECT Value FROM Defines WHERE Name = ?");
#define X(name, defaultValue) value.start(#name); if (value.step()) s_defines.name = value.number(0);
		LEGACY_INT_DEFINES(X)
#undef X
#define X(name, defaultValue) value.start(#name); if (value.step()) s_defines.name = value.real(0);
		LEGACY_FLOAT_DEFINES(X)
#undef X
	}
}

namespace Legacy
{
	Defines::Defines()
	{
#define X(name, value) this->name = value;
		LEGACY_INT_DEFINES(X)
		LEGACY_FLOAT_DEFINES(X)
#undef X
	}

	void cacheInfoData()
	{
		cacheTypes(); // first: the tables refer to each other by type
		cacheDefines();

		cacheTable(s_infos.builds, "Builds");
		cacheTable(s_infos.buildings, "Buildings");
		cacheTable(s_infos.civilizations, "Civilizations");
		cacheTable(s_infos.colors, "Colors");
		cacheTable(s_infos.eras, "Eras");
		cacheTable(s_infos.features, "Features");
		cacheTable(s_infos.gameOptions, "GameOptions");
		cacheTable(s_infos.gameSpeeds, "GameSpeeds");
		cacheTable(s_infos.handicaps, "HandicapInfos");
		cacheTable(s_infos.improvements, "Improvements");
		cacheTable(s_infos.interfaceModes, "InterfaceModes");
		cacheTable(s_infos.leaders, "Leaders");
		cacheTable(s_infos.minorCivs, "MinorCivilizations");
		cacheTable(s_infos.missions, "Missions");
		cacheTable(s_infos.playerColors, "PlayerColors");
		cacheTable(s_infos.playerOptions, "PlayerOptions");
		cacheTable(s_infos.policies, "Policies");
		cacheTable(s_infos.promotions, "UnitPromotions");
		cacheTable(s_infos.resources, "Resources");
		cacheTable(s_infos.techs, "Technologies");
		cacheTable(s_infos.terrains, "Terrains");
		cacheTable(s_infos.unitCombatClasses, "UnitCombatInfos");
		cacheTable(s_infos.units, "Units");
		cacheTable(s_infos.victories, "Victories");
		s_infos.numWorlds = rowCount("Worlds");
		s_infos.numClimates = rowCount("Climates");
		s_infos.numSeaLevels = rowCount("SeaLevels");
		cacheLinks();
	}

	const InfoData& infoData() { return s_infos; }

	const Defines& defines() { return s_defines; }

	const char* defineText(const char* name)
	{
		const std::map<std::string, std::string>::const_iterator it = s_defineTexts.find(toString(name));
		return it != s_defineTexts.end() ? it->second.c_str() : NULL;
	}

	int infoTypeForString(const char* type)
	{
		if (type == NULL)
			return -1;
		const TypeMap::const_iterator it = s_types.find(type);
		return it != s_types.end() ? it->second : -1;
	}

	int infoTypeForHash(unsigned int hash)
	{
		const HashMap::const_iterator it = s_hashes.find(hash);
		return it != s_hashes.end() ? it->second : -1;
	}
}
