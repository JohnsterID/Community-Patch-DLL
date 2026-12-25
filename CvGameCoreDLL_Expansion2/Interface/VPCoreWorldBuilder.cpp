#include "CvGameCoreDLLPCH.h"
#include "VPCoreImplementations.h"
#include "VPCoreWorldBuilder.h"
#include "CvWorldBuilderMapLoader.h"
#include "CvMapGenerator.h"

using VPInterface::int32;
using VPInterface::uint32;

namespace
{
	struct WorldBuilderMapsImplementation : IWorldBuilderMaps
	{
		virtual bool getMapPreview(const char* mapFile, WorldBuilderMapPreview* preview)
		{
			if (!CvWorldBuilderMapLoader::GetMapPreview(mapFile, m_preview))
				return false;
			preview->name = m_preview.szName;
			preview->description = m_preview.szDescription;
			preview->startEra = m_preview.szStartEra;
			preview->victoryTypes = m_preview.aszVictoryTypes.empty() ? ConstArray<const char*>::empty()
				: ConstArray<const char*>::make(&m_preview.aszVictoryTypes[0], (uint32)m_preview.aszVictoryTypes.size());
			preview->mapSize = m_preview.eMapSize;
			preview->playerCount = m_preview.iPlayerCount;
			preview->cityStateCount = m_preview.iCityStateCount;
			preview->maxTurns = m_preview.iMaxTurns;
			preview->defaultSpeed = m_preview.eDefaultSpeed;
			preview->reserved = 0;
			return true;
		}
		virtual int32 getMapPlayers(const char* mapFile, const Array<WorldBuilderMapPlayer>& players)
		{
			std::vector<CvWorldBuilderMapPlayer> aPlayers;
			if (!CvWorldBuilderMapLoader::GetMapPlayers(mapFile, aPlayers))
				return -1;
			for (size_t i = 0; i < aPlayers.size() && i < players.count; ++i)
			{
				players.data[i].civilization = aPlayers[i].eCivType;
				players.data[i].defaultHandicap = aPlayers[i].eDefaultHandicap;
				players.data[i].playable = aPlayers[i].bPlayable ? 1 : 0;
			}
			return (int32)aPlayers.size();
		}

		virtual bool preload(const wchar_t* filename, bool scenario)
		{
			return CvWorldBuilderMapLoader::Preload(filename, scenario);
		}
		virtual void setupGameOptions() { CvWorldBuilderMapLoader::SetupGameOptions(); }
		virtual void setupPlayers() { CvWorldBuilderMapLoader::SetupPlayers(); }

		virtual void getCurrentMapInfo(WorldBuilderMapInfo* info) const
		{
			const CvWorldBuilderMapInfo& kInfo = CvWorldBuilderMapLoader::GetCurrentMapInfo();
			info->width = kInfo.uiWidth;
			info->height = kInfo.uiHeight;
			info->players = kInfo.uiPlayers;
			info->cityStates = kInfo.uiCityStates;
			info->majorCivStartingPositions = kInfo.uiMajorCivStartingPositions;
			info->minorCivStartingPositions = kInfo.uiMinorCivStartingPositions;
			info->worldSize = CvWorldBuilderMapLoader::GetCurrentWorldSizeType();
			info->wrapX = kInfo.bWorldWrap;
			info->randomResources = kInfo.bRandomResources;
			info->reserved[0] = info->reserved[1] = 0;
		}
		virtual int32 getMapPlayerCount() const { return CvWorldBuilderMapLoader::GetMapPlayerCount(); }
		virtual int32 getMapPlayerSlot(uint32 mapPlayer) const
		{
			return CvWorldBuilderMapLoader::GetMapPlayerSlot(mapPlayer);
		}
		virtual void mapPlayerToSlot(uint32 mapPlayer, int32 player)
		{
			CvWorldBuilderMapLoader::MapPlayerToSlot(mapPlayer, (PlayerTypes)player);
		}
		virtual void resetPlayerSlots() { CvWorldBuilderMapLoader::ResetPlayerSlots(); }

		virtual void clearResources() { CvWorldBuilderMapLoader::ClearResources(); }
		virtual void clearGoodies() { CvWorldBuilderMapLoader::ClearGoodies(); }
		virtual bool initMap() { return CvWorldBuilderMapLoader::InitMap(); }
		virtual void generateRandomMap(const char* mapScript)
		{
			CvMapGenerator kGenerator(mapScript);
			kGenerator.GenerateRandomMap();
		}
		virtual void scatterResources(IRemoteLuaState* scripts) { CvWorldBuilderMapLoader::ScatterResources(*scripts); }
		virtual void scatterGoodies(IRemoteLuaState* scripts) { CvWorldBuilderMapLoader::ScatterGoodies(*scripts); }
		virtual bool save(const wchar_t* filename, const char* mapName)
		{
			return CvWorldBuilderMapLoader::Save(filename, mapName);
		}

	private:
		CvWorldBuilderMapPreview m_preview; //!< keeps the array of the last preview
	};
}

static WorldBuilderMapsImplementation s_worldBuilderMaps;
IWorldBuilderMaps* getWorldBuilderMapsImplementation()
{
	return &s_worldBuilderMaps;
}
