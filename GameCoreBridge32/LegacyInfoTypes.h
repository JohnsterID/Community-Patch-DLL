#pragma once
#ifndef INCLUDED_LEGACY_INFO_TYPES
#define INCLUDED_LEGACY_INFO_TYPES

// What the exe can ask for about a row of the static game data. One struct per table; the CvDll*Info classes derive from
// them and from the exe's interfaces. Which columns, and how the values that are not plain columns come about, is in
// GameCoreInterface/GameDataInfoContract.md. LegacyInfoData.h has the tables.

#include <string>
#include <vector>

namespace Legacy
{
	struct BaseInfo
	{
		BaseInfo() : id(-1) {}
		int id;                  //!< -1: no such row
		std::string type;
		std::string description; //!< localized; "unknown" if the row has none
		std::string text;        //!< localized; the description if the row has no Text

		const char* getText() const { return text.empty() ? NULL : text.c_str(); }
	};

	struct BuildInfo : BaseInfo
	{
		int improvement;
		int route;
	};

	struct BuildingInfo : BaseInfo
	{
		int displayPosition;
		bool borderObstacle;
		bool playerBorderObstacle;
		std::string artDefineTag;
		bool artCulturalVariation;
		bool artEraVariation;
		bool artRandomVariation;
		std::string wonderSplashAudio;
	};

	struct CivilizationInfo : BaseInfo
	{
		bool playable;
		bool aiPlayable;
		std::string shortDescription; //!< localized
		int defaultPlayerColor;
		int artStyleType;
		std::string artStylePrefix;
		std::string artStyleSuffix;
		std::string dawnOfManAudio;
		std::string soundtrackKey;
		std::vector<std::string> cityNames; //!< text keys
		std::vector<int> buildings;         //!< by building class
		std::vector<bool> leaders;          //!< by leader
	};

	struct ColorInfo : BaseInfo
	{
		CvColorA color;
	};

	struct EraInfo : BaseInfo
	{
		std::string artPrefix;
		std::vector<std::string> newEraVOs;
	};

	struct FeatureInfo : BaseInfo
	{
		bool noCoast;
		bool noRiver;
		bool noAdjacent;
		bool requiresFlatlands;
		bool requiresRiver;
		bool naturalWonder;
		std::string artDefineTag;
		std::string effectTypeTag;
		int soundscape;             //!< id of the exe's audio script; -1: none
		std::vector<bool> terrains; //!< by terrain
	};

	//! GameOptions and PlayerOptions
	struct OptionInfo : BaseInfo
	{
		bool defaultValue;
	};

	struct GameSpeedInfo : BaseInfo
	{
		int barbPercent;
	};

	struct HandicapInfo : BaseInfo
	{
		int barbarianSpawnDelay;
	};

	struct ImprovementInfo : BaseInfo
	{
		bool water;
		bool destroyedWhenPillaged;
		bool goody;
		bool buildableOnResources;
		std::string artDefineTag;
		int soundscape;                       //!< id of the exe's audio script; -1: none
		std::vector<bool> validTerrains;      //!< by terrain
		std::vector<bool> resourceMakesValid; //!< by resource
	};

	struct InterfaceModeInfo : BaseInfo
	{
		int mission;
	};

	struct LeaderInfo : BaseInfo
	{
		std::string artDefineTag;
	};

	struct MinorCivInfo : BaseInfo
	{
		int defaultPlayerColor;
		int artStyleType;
		std::string artStylePrefix;
		std::string artStyleSuffix;
		std::vector<std::string> cityNames; //!< text keys
	};

	struct PlayerColorInfo : BaseInfo
	{
		int primaryColor;
		int secondaryColor;
	};

	struct ResourceInfo : BaseInfo
	{
		int resourceClass;
		int usage; //!< ResourceUsageTypes
		std::string iconString;
		std::string artDefineTag;
		std::string artDefineTagHeavy;
		std::string altArtDefineTag;
		std::string altArtDefineTagHeavy;
		std::vector<bool> terrains;        //!< by terrain
		std::vector<bool> features;        //!< by feature
		std::vector<bool> featureTerrains; //!< by terrain
	};

	struct TechInfo : BaseInfo
	{
		int era;
		std::string sound;
		std::string soundMP;
	};

	struct TerrainInfo : BaseInfo
	{
		bool water;
		std::string artDefineTag;
		std::string effectTypeTag;
		int soundscape; //!< id of the exe's audio script; -1: none
	};

	struct UnitInfo : BaseInfo
	{
		enum { NUM_MOVE_RATES = 12 };

		int combat;
		int domain;
		std::string artInfoTag;
		bool artCulturalVariation;
		bool artEraVariation;
		int flagIconOffset;
		UnitMoveRate moveRates[NUM_MOVE_RATES]; //!< how the unit is animated when it moves this many plots + 1
	};

	//! An entry of one of the lists above; false or defaultValue if index is out of range
	inline bool entry(const std::vector<bool>& list, int index)
	{
		return index >= 0 && index < (int)list.size() && list[index];
	}
	inline int entry(const std::vector<int>& list, int index, int defaultValue)
	{
		return index >= 0 && index < (int)list.size() ? list[index] : defaultValue;
	}
	inline const char* entry(const std::vector<std::string>& list, int index, const char* defaultValue)
	{
		return index >= 0 && index < (int)list.size() ? list[index].c_str() : defaultValue;
	}
}

#endif
