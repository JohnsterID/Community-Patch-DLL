/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "LegacyPCH.h"
#include "CvDllContext.h"

#include "CvDllGame.h"
#include "CvDllGameAsynch.h"
#include "CvDllMap.h"
#include "CvDllTeam.h"
#include "CvExe.h"
#include "CvDllNetInitInfo.h"
#include "CvDllNetLoadGameInfo.h"
#include "CvDllNetMessageHandler.h"
#include "CvDllNetworkSyncronization.h"
#include "CvDllPathFinderUpdate.h"
#include "CvDllPlot.h"
#include "CvDllPreGame.h"
#include "CvDllRandom.h"
#include "CvDllScriptSystemUtility.h"
#include "CvDllWorldBuilderMapLoader.h"
#include "LegacyDatabase.h"
#include "LegacyExe.h"
#include "LegacyServices.h"
#include "CvDllDatabaseUtility.h"
#include "LegacyCore.h"
#include "LegacyInfoData.h"
#include "LegacyLogging.h"
#include "LegacyObjects.h"
#include "LegacyRandom.h"
#include "VpCoreCity.h"

CvDllGameContext* CvDllGameContext::s_pSingleton = NULL;
HANDLE CvDllGameContext::s_hHeap = INVALID_HANDLE_VALUE;

// The gamecore has its game and map objects from Init to Uninit. Outside of that the exe gets NULL for them.
static bool s_bGameExists = false;

// TEMPORARY, until the two dlls are separate: IGamecore has no counterpart yet (VpInterfaceGlobals.cpp).
void uninitGamecore();

//------------------------------------------------------------------------------
// Constructor
CvDllGameContext::CvDllGameContext() :
	m_uiRngCounter(0),
	m_uiNetInitInfoCounter(0),
	m_uiNetLoadGameInfoCounter(0)
{
	m_pNetworkSyncronizer = new CvDllNetworkSyncronization();
	m_pNetMessageHandler = new CvDllNetMessageHandler();
	m_pScriptSystemUtility = new CvDllScriptSystemUtility();
	m_pWorldBuilderMapLoader = new CvDllWorldBuilderMapLoader();
}
//------------------------------------------------------------------------------
CvDllGameContext::~CvDllGameContext()
{
	delete m_pNetworkSyncronizer;
	delete m_pNetMessageHandler;
	delete m_pScriptSystemUtility;
	delete m_pWorldBuilderMapLoader;

	for(std::vector<std::pair<uint, Legacy::Random*> >::iterator it = m_RandomNumberGenerators.begin();
	        it != m_RandomNumberGenerators.end(); ++it)
	{
		delete(*it).second;
		it->second = NULL;
	}
	m_RandomNumberGenerators.clear();

	for(std::vector<std::pair<uint, CvDllNetInitInfo*> >::iterator it = m_NetInitInfos.begin();
	        it != m_NetInitInfos.end(); ++it)
	{
		delete(*it).second;
		it->second = NULL;
	}
	m_NetInitInfos.clear();


	for(std::vector<std::pair<uint, CvDllNetLoadGameInfo*> >::iterator it = m_NetLoadGameInfos.begin();
	        it != m_NetLoadGameInfos.end(); ++it)
	{
		delete(*it).second;
		it->second = NULL;
	}
	m_NetLoadGameInfos.clear();
}
//------------------------------------------------------------------------------
void* CvDllGameContext::QueryInterface(GUID guidInterface)
{
	if(	guidInterface == ICvUnknown::GetInterfaceId() ||
        guidInterface == ICvGameContext1::GetInterfaceId() ||
		guidInterface == ICvGameContext2::GetInterfaceId() ||
		guidInterface == ICvGameContext3::GetInterfaceId())
	{
		return this;
	}

	return NULL;
}

//	---------------------------------------------------------------------------
GUID CvDllGameContext::GetDLLGUID()
{
	return CIV5_XP2_DLL_GUID;
}

//	---------------------------------------------------------------------------
const char* CvDllGameContext::GetDLLVersion()
{
	return CIV5_XP2_DLL_VERSION;
}

//------------------------------------------------------------------------------
void CvDllGameContext::Destroy()
{
	//Do nothing, it's a singleton controlled by the DLL.
}
//------------------------------------------------------------------------------
void CvDllGameContext::InitializeSingleton()
{
	if(s_pSingleton == NULL)
	{
		ASSERT(s_hHeap == INVALID_HANDLE_VALUE);
		s_hHeap = HeapCreate(0, 0, 0);

		//
		// Enable the low-fragmentation heap (LFH). Starting with Windows Vista,
		// the LFH is enabled by default but this call does not cause an error.
		//
		ULONG HeapInformation = 2;	//Low Fragmentation Heap
		HeapSetInformation(s_hHeap,
		                   HeapCompatibilityInformation,
		                   &HeapInformation,
		                   sizeof(HeapInformation));

	}
	s_pSingleton = new CvDllGameContext();
}
//------------------------------------------------------------------------------
void CvDllGameContext::DestroySingleton()
{
	// Call this first, in case the logging sub-system needs the memory we are about to free
	CUSTOMLOG("Shutdown");

	delete s_pSingleton;
	s_pSingleton = NULL;
	HeapDestroy(s_hHeap);
	s_hHeap = INVALID_HANDLE_VALUE;
}
//------------------------------------------------------------------------------
CvDllGameContext* CvDllGameContext::GetSingleton()
{
	return s_pSingleton;
}
//------------------------------------------------------------------------------
HANDLE CvDllGameContext::GetHeap()
{
	return s_hHeap;
}
//------------------------------------------------------------------------------
HANDLE CvDllGameContext::Debug_GetHeap() const
{
	return s_hHeap;
}
//------------------------------------------------------------------------------
void* CvDllGameContext::Allocate(size_t bytes)
{
	return HeapAlloc(s_hHeap, 0, bytes);
}
//------------------------------------------------------------------------------
void CvDllGameContext::Free(void* p)
{
	HeapFree(s_hHeap, 0, p);
}
//------------------------------------------------------------------------------
ICvNetworkSyncronization1* CvDllGameContext::GetNetworkSyncronizer()
{
	return m_pNetworkSyncronizer;
}
//------------------------------------------------------------------------------
ICvNetMessageHandler1* CvDllGameContext::GetNetMessageHandler()
{
	return (ICvNetMessageHandler1*)m_pNetMessageHandler->QueryInterface(ICvNetMessageHandler1::GetInterfaceId());
}
//------------------------------------------------------------------------------
ICvWorldBuilderMapLoader1* CvDllGameContext::GetWorldBuilderMapLoader()
{
	return m_pWorldBuilderMapLoader;
}
//------------------------------------------------------------------------------
ICvPreGame1* CvDllGameContext::GetPreGame()
{
	return new CvDllPreGame();
}
//------------------------------------------------------------------------------
ICvGame1* CvDllGameContext::GetGame()
{
	if(s_bGameExists)
		return new CvDllGame();
	return NULL;
}
//------------------------------------------------------------------------------
ICvGameAsynch1* CvDllGameContext::GetGameAsynch()
{
	if(s_bGameExists)
		return new CvDllGameAsynch();
	return NULL;
}
//------------------------------------------------------------------------------
ICvMap1* CvDllGameContext::GetMap()
{
	if(s_bGameExists)
		return new CvDllMap();
	return NULL;
}
//------------------------------------------------------------------------------
ICvTeam1* CvDllGameContext::GetTeam(TeamTypes eTeam)
{
	if(eTeam < MAX_TEAMS)
	{
		return new CvDllTeam(eTeam);
	}

	return NULL;
}
namespace
{
	int countCivilizations(bool Legacy::CivilizationInfo::* flag)
	{
		int iCount = 0;
		for (int i = 0; i < Legacy::infoData().civilizations.size(); ++i)
		{
			const Legacy::CivilizationInfo* pInfo = Legacy::infoData().civilizations.get(i);
			if (pInfo != NULL && pInfo->*flag)
				++iCount;
		}
		return iCount;
	}
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetInfoTypeForString(const char* szType, bool hideAssert) const
{
	const int iType = Legacy::infoTypeForString(szType);
	ASSERT(iType != -1 || hideAssert || (szType != NULL && (*szType == 0 || strcmp(szType, "NONE") == 0)),
		"Info type not found");
	return iType;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetInfoTypeForHash(uint uiHash, bool hideAssert) const
{
	const int iType = Legacy::infoTypeForHash(uiHash);
	ASSERT(iType != -1 || hideAssert || uiHash == 0, "Info type hash not found");
	return iType;
}
//------------------------------------------------------------------------------
CivilizationTypes CvDllGameContext::GetCivilizationInfoIndex(const char* pszType)
{
	return (CivilizationTypes)Legacy::infoData().civilizations.find(pszType);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumPlayableCivilizationInfos()
{
	return countCivilizations(&Legacy::CivilizationInfo::playable);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumAIPlayableCivilizationInfos()
{
	return countCivilizations(&Legacy::CivilizationInfo::aiPlayable);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumPlayableMinorCivs()
{
	return Legacy::infoData().minorCivs.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumBuildInfos()
{
	return Legacy::infoData().builds.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumBuildingInfos()
{
	return Legacy::infoData().buildings.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumCivilizationInfos()
{
	return Legacy::infoData().civilizations.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumClimateInfos()
{
	return Legacy::infoData().numClimates;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumColorInfos()
{
	return Legacy::infoData().colors.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumEraInfos()
{
	return Legacy::infoData().eras.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumFeatureInfos()
{
	return Legacy::infoData().features.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumGameOptionInfos()
{
	return Legacy::infoData().gameOptions.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumGameSpeedInfos()
{
	return Legacy::infoData().gameSpeeds.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumHandicapInfos()
{
	return Legacy::infoData().handicaps.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumImprovementInfos()
{
	return Legacy::infoData().improvements.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumLeaderHeadInfos()
{
	return Legacy::infoData().leaders.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumMinorCivInfos()
{
	return Legacy::infoData().minorCivs.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumPlayerColorInfos()
{
	return Legacy::infoData().playerColors.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumPolicyInfos()
{
	return Legacy::infoData().policies.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumPromotionInfos()
{
	return Legacy::infoData().promotions.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumResourceInfos()
{
	return Legacy::infoData().resources.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumSeaLevelInfos()
{
	return Legacy::infoData().numSeaLevels;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumTechInfos()
{
	return Legacy::infoData().techs.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumTerrainInfos()
{
	return Legacy::infoData().terrains.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumUnitCombatClassInfos()
{
	return Legacy::infoData().unitCombatClasses.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumUnitInfos()
{
	return Legacy::infoData().units.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumVictoryInfos()
{
	return Legacy::infoData().victories.size();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumWorldInfos()
{
	return Legacy::infoData().numWorlds;
}
//------------------------------------------------------------------------------
ICvBuildInfo1* CvDllGameContext::GetBuildInfo(BuildTypes eBuildNum)
{
	return Legacy::infoData().builds.get(eBuildNum);
}
//------------------------------------------------------------------------------
ICvBuildingInfo1* CvDllGameContext::GetBuildingInfo(BuildingTypes eBuilding)
{
	return Legacy::infoData().buildings.get(eBuilding);
}
//------------------------------------------------------------------------------
ICvCivilizationInfo1* CvDllGameContext::GetCivilizationInfo(CivilizationTypes eCivilizationNum)
{
	return Legacy::infoData().civilizations.get(eCivilizationNum);
}
//------------------------------------------------------------------------------
ICvColorInfo1* CvDllGameContext::GetColorInfo(ColorTypes e)
{
	return Legacy::infoData().colors.get(e);
}
//------------------------------------------------------------------------------
ICvEraInfo1* CvDllGameContext::GetEraInfo(EraTypes eEraNum)
{
	return Legacy::infoData().eras.get(eEraNum);
}
//------------------------------------------------------------------------------
ICvFeatureInfo1* CvDllGameContext::GetFeatureInfo(FeatureTypes eFeatureNum)
{
	return Legacy::infoData().features.get(eFeatureNum);
}
//------------------------------------------------------------------------------
ICvGameOptionInfo1* CvDllGameContext::GetGameOptionInfo(GameOptionTypes eGameOptionNum)
{
	return Legacy::infoData().gameOptions.get(eGameOptionNum);
}
//------------------------------------------------------------------------------
ICvGameSpeedInfo1* CvDllGameContext::GetGameSpeedInfo(GameSpeedTypes eGameSpeedNum)
{
	return Legacy::infoData().gameSpeeds.get(eGameSpeedNum);
}
//------------------------------------------------------------------------------
ICvHandicapInfo1* CvDllGameContext::GetHandicapInfo(HandicapTypes eHandicapNum)
{
	return Legacy::infoData().handicaps.get(eHandicapNum);
}
//------------------------------------------------------------------------------
ICvInterfaceModeInfo1* CvDllGameContext::GetInterfaceModeInfo(InterfaceModeTypes e)
{
	return Legacy::infoData().interfaceModes.get(e);
}
//------------------------------------------------------------------------------
ICvImprovementInfo1* CvDllGameContext::GetImprovementInfo(ImprovementTypes eImprovement)
{
	return Legacy::infoData().improvements.get(eImprovement);
}
//------------------------------------------------------------------------------
ICvLeaderHeadInfo1* CvDllGameContext::GetLeaderHeadInfo(LeaderHeadTypes eLeaderHeadNum)
{
	return Legacy::infoData().leaders.get(eLeaderHeadNum);
}
//------------------------------------------------------------------------------
ICvMinorCivInfo1* CvDllGameContext::GetMinorCivInfo(MinorCivTypes eMinorCiv)
{
	return Legacy::infoData().minorCivs.get(eMinorCiv);
}
//------------------------------------------------------------------------------
ICvMissionInfo1* CvDllGameContext::GetMissionInfo(MissionTypes eMission)
{
	return Legacy::infoData().missions.get(eMission);
}
//------------------------------------------------------------------------------
ICvPlayerColorInfo1* CvDllGameContext::GetPlayerColorInfo(PlayerColorTypes e)
{
	return Legacy::infoData().playerColors.get(e);
}
//------------------------------------------------------------------------------
ICvPlayerOptionInfo1* CvDllGameContext::GetPlayerOptionInfo(PlayerOptionTypes ePlayerOptionNum)
{
	return Legacy::infoData().playerOptions.get(ePlayerOptionNum);
}
//------------------------------------------------------------------------------
ICvPolicyInfo1* CvDllGameContext::GetPolicyInfo(PolicyTypes ePolicy)
{
	return Legacy::infoData().policies.get(ePolicy);
}
//------------------------------------------------------------------------------
ICvPromotionInfo1* CvDllGameContext::GetPromotionInfo(PromotionTypes ePromotion)
{
	return Legacy::infoData().promotions.get(ePromotion);
}
//------------------------------------------------------------------------------
ICvResourceInfo1* CvDllGameContext::GetResourceInfo(ResourceTypes eResourceNum)
{
	return Legacy::infoData().resources.get(eResourceNum);
}
//------------------------------------------------------------------------------
ICvTechInfo1* CvDllGameContext::GetTechInfo(TechTypes eTech)
{
	return Legacy::infoData().techs.get(eTech);
}
//------------------------------------------------------------------------------
ICvTerrainInfo1* CvDllGameContext::GetTerrainInfo(TerrainTypes eTerrainNum)
{
	return Legacy::infoData().terrains.get(eTerrainNum);
}
//------------------------------------------------------------------------------
ICvUnitInfo1* CvDllGameContext::GetUnitInfo(UnitTypes eUnit)
{
	return Legacy::infoData().units.get(eUnit);
}
//------------------------------------------------------------------------------
ICvUnitCombatClassInfo1* CvDllGameContext::GetUnitCombatClassInfo(UnitCombatTypes eUnitCombat)
{
	return Legacy::infoData().unitCombatClasses.get(eUnitCombat);
}
//------------------------------------------------------------------------------
ICvVictoryInfo1* CvDllGameContext::GetVictoryInfo(VictoryTypes eVictoryType)
{
	return Legacy::infoData().victories.get(eVictoryType);
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetDefineSTRING(char* szBuffer, size_t lenBuffer, const char* szName, bool bReportErrors)
{
	if(szBuffer != NULL && lenBuffer > 0)
	{
		const char* szDefine = Legacy::defineText(szName);
		ASSERT(szDefine != NULL || !bReportErrors, "Define not found");
		if (szDefine != NULL)
		{
			strcpy_s(szBuffer, lenBuffer, szDefine);
			return true;
		}
	}

	return false;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetMOVE_DENOMINATOR() const
{
	return /*60*/ Legacy::defines().MOVE_DENOMINATOR;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetMAX_CITY_HIT_POINTS() const
{
	return /*200 in CP, 250 in VP*/ Legacy::defines().MAX_CITY_HIT_POINTS;
}
//------------------------------------------------------------------------------
float CvDllGameContext::GetCITY_ZOOM_OFFSET() const
{
	return /*20.0f*/ Legacy::defines().CITY_ZOOM_OFFSET;
}
//------------------------------------------------------------------------------
float CvDllGameContext::GetCITY_ZOOM_LEVEL_1() const
{
	return /*500.0f*/ Legacy::defines().CITY_ZOOM_LEVEL_1;
}
//------------------------------------------------------------------------------
float CvDllGameContext::GetCITY_ZOOM_LEVEL_2() const
{
	return /*700.0f*/ Legacy::defines().CITY_ZOOM_LEVEL_2;
}
//------------------------------------------------------------------------------
float CvDllGameContext::GetCITY_ZOOM_LEVEL_3() const
{
	return /*800.0f*/ Legacy::defines().CITY_ZOOM_LEVEL_3;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetRUINS_IMPROVEMENT() const
{
	return Legacy::defines().RUINS_IMPROVEMENT;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetSHALLOW_WATER_TERRAIN() const
{
	return Legacy::defines().SHALLOW_WATER_TERRAIN;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetDEFICIT_UNIT_DISBANDING_THRESHOLD() const
{
	return /*-5*/ Legacy::defines().DEFICIT_UNIT_DISBANDING_THRESHOLD;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetLAST_UNIT_ART_ERA() const
{
	return Legacy::defines().LAST_UNIT_ART_ERA;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetLAST_EMBARK_ART_ERA() const
{
	return Legacy::defines().LAST_EMBARK_ART_ERA;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetHEAVY_RESOURCE_THRESHOLD() const
{
	return /*3 in CP, 2 in VP*/ Legacy::defines().HEAVY_RESOURCE_THRESHOLD;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetSTANDARD_HANDICAP() const
{
	return Legacy::defines().STANDARD_HANDICAP;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetSTANDARD_GAMESPEED() const
{
	return Legacy::defines().STANDARD_GAMESPEED;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetLAST_BRIDGE_ART_ERA() const
{
	return Legacy::defines().LAST_BRIDGE_ART_ERA;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetBARBARIAN_CIVILIZATION() const
{
	return Legacy::defines().BARBARIAN_CIVILIZATION;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetMINOR_CIVILIZATION() const
{
	return Legacy::defines().MINOR_CIVILIZATION;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetBARBARIAN_HANDICAP() const
{
	return Legacy::defines().BARBARIAN_HANDICAP;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetBARBARIAN_LEADER() const
{
	return Legacy::defines().BARBARIAN_LEADER;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetMINOR_CIV_HANDICAP() const
{
	return Legacy::defines().MINOR_CIV_HANDICAP;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetWALLS_BUILDINGCLASS() const
{
	return Legacy::defines().WALLS_BUILDINGCLASS;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetAI_HANDICAP() const
{
	return Legacy::defines().AI_HANDICAP;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNUM_CITY_PLOTS() const
{
	int iNumCityPlots = 37; // three rings
	
	CityHandle city;
	legacyUserInterface()->getHeadSelectedCity(&city);
	if (const ICity* pCity = Legacy::game()->resolveCity(city)) {
		iNumCityPlots = pCity->getNumWorkablePlots();
	}

	return iNumCityPlots;
}
//------------------------------------------------------------------------------
const char** CvDllGameContext::GetHexDebugLayerNames()
{
	// The exe expects a list that ends with NULL and stays. The names never change.
	static std::vector<const char*> s_aszNames;
	if (s_aszNames.empty())
	{
		const uint uiCount = Legacy::game()->getNumHexDebugLayers();
		for (uint i = 0; i < uiCount; ++i)
			s_aszNames.push_back(Legacy::game()->getHexDebugLayerName(i));
		s_aszNames.push_back(NULL);
	}
	return &s_aszNames[0];
}
//------------------------------------------------------------------------------
float CvDllGameContext::GetHexDebugLayerScale(const char* szLayerName)
{
	return Legacy::game()->getHexDebugLayerScale(szLayerName);
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetHexDebugLayerString(ICvPlot1* pPlot, const char* szLayerName, PlayerTypes ePlayer, char* szBuffer, unsigned int uiBufferLength)
{
	if (pPlot == NULL)
		return false;
	Legacy::gameUnsafe()->getHexDebugLayerString(szLayerName, Legacy::unwrapPlot(pPlot), ePlayer,
		Array<char>::make(szBuffer, uiBufferLength));
	return true;
}
//------------------------------------------------------------------------------
void CvDllGameContext::Init()
{
	// The exe has handed over its interface (SetDLLIFace) and the game database (SetGameDatabase) by now, so the engine
	// is ready. Once per load of the dll: the exe unloads it after Uninit.
	Legacy::exe()->InitGlobals();	// some globals need to be allocated outside the dll
	getGamecore()->oneTimeInit(legacyEngine());
	s_bGameExists = true;
}
//------------------------------------------------------------------------------
void CvDllGameContext::Uninit()
{
	uninitGamecore();
	s_bGameExists = false;
	if (Legacy::exe() != NULL)
		Legacy::exe()->UninitGlobals();	// free globals allocated outside the dll
}
//------------------------------------------------------------------------------
ICvScriptSystemUtility1* CvDllGameContext::GetScriptSystemUtility()
{
	return m_pScriptSystemUtility;
}
//------------------------------------------------------------------------------
const char* CvDllGameContext::GetNotificationType(int NotificationID) const
{
	return Legacy::entry(Legacy::infoData().notificationTypes, NotificationID, NULL);
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetLogging()
{
	return getGamecore()->getSettings()->logging;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetLogging(bool bEnable)
{
	getGamecore()->getSettings()->logging = bEnable;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetRandLogging()
{
	return getGamecore()->getSettings()->randLogging;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetRandLogging(int iRandLoggingFlags)
{
	getGamecore()->getSettings()->randLogging = iRandLoggingFlags;
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetAILogging()
{
	return getGamecore()->getSettings()->aiLogging;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetAILogging(bool bEnable)
{
	getGamecore()->getSettings()->aiLogging = bEnable;
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetAIPerfLogging()
{
	return getGamecore()->getSettings()->aiPerfLogging;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetAIPerfLogging(bool bEnable)
{
	getGamecore()->getSettings()->aiPerfLogging = bEnable;
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetBuilderAILogging()
{
	return getGamecore()->getSettings()->builderAILogging;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetBuilderAILogging(bool bEnable)
{
	getGamecore()->getSettings()->builderAILogging = bEnable;
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetPlayerAndCityAILogSplit()
{
	return getGamecore()->getSettings()->playerAndCityAILogSplit;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetPlayerAndCityAILogSplit(bool bEnable)
{
	getGamecore()->getSettings()->playerAndCityAILogSplit = bEnable;
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetTutorialLogging()
{
	return getGamecore()->getSettings()->tutorialLogging;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetTutorialLogging(bool bEnable)
{
	getGamecore()->getSettings()->tutorialLogging = bEnable;
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetTutorialDebugging()
{
	return getGamecore()->getSettings()->tutorialDebugging;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetTutorialDebugging(bool bEnable)
{
	getGamecore()->getSettings()->tutorialDebugging = bEnable;
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetAllowRClickMovementWhileScrolling()
{
	return getGamecore()->getSettings()->allowRClickMovementWhileScrolling;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetAllowRClickMovementWhileScrolling(bool bAllow)
{
	getGamecore()->getSettings()->allowRClickMovementWhileScrolling = bAllow;
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetPostTurnAutosaves()
{
	return getGamecore()->getSettings()->postTurnAutosaves;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetPostTurnAutosaves(bool bEnable)
{
	getGamecore()->getSettings()->postTurnAutosaves = bEnable;
}
//------------------------------------------------------------------------------
ICvDLLDatabaseUtility1* CvDllGameContext::GetDatabaseLoadUtility()
{
	static ICvDLLDatabaseUtility1* s_pDatabaseUtility = new CvDllDatabaseUtility();
	//By using query interface, we implicitly increment the reference count and avoid
	//a new allocation.
	return s_pDatabaseUtility->QueryInterface<ICvDLLDatabaseUtility1>();
}
// Geometry of the hexes, in hex space (x to the east, y to the northeast). Not const, because the exe's functions are not.
namespace
{
	// By DirectionTypes, and two more entries that the exe expects
	int s_aiPlotDirectionX[NUM_DIRECTION_TYPES + 2] = { 0, 1, 1, 0, -1, -1, 0, 0 };
	int s_aiPlotDirectionY[NUM_DIRECTION_TYPES + 2] = { 1, 0, -1, -1, 0, 1, 0, 0 };

	//! The plots around a city ring by ring, each from the northeast clockwise. The gamecore numbers them the same way.
	struct CityPlots
	{
		enum { NUM_RINGS = 5, NUM_PLOTS = 1 + 3 * NUM_RINGS * (NUM_RINGS + 1) };

		CityPlots()
		{
			x[0] = y[0] = 0;
			int iPlot = 1;
			for (int iRing = 1; iRing <= NUM_RINGS; ++iRing)
			{
				int iX = 0;
				int iY = iRing;
				for (int iSide = 0; iSide < NUM_DIRECTION_TYPES; ++iSide)
				{
					const int iDirection = (iSide + DIRECTION_SOUTHEAST) % NUM_DIRECTION_TYPES;
					for (int i = 0; i < iRing; ++i, ++iPlot)
					{
						x[iPlot] = iX;
						y[iPlot] = iY;
						iX += s_aiPlotDirectionX[iDirection];
						iY += s_aiPlotDirectionY[iDirection];
					}
				}
			}
		}

		int x[NUM_PLOTS];
		int y[NUM_PLOTS];
	} s_cityPlots;
}
//------------------------------------------------------------------------------
int* CvDllGameContext::GetPlotDirectionX()
{
	return s_aiPlotDirectionX;
}
//------------------------------------------------------------------------------
int* CvDllGameContext::GetPlotDirectionY()
{
	return s_aiPlotDirectionY;
}
//------------------------------------------------------------------------------
int* CvDllGameContext::GetCityPlotX()
{
	return s_cityPlots.x;
}
//------------------------------------------------------------------------------
int* CvDllGameContext::GetCityPlotY()
{
	return s_cityPlots.y;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetGameDatabase(LegacyDatabaseConnection* pGameDatabase)
{
	// The gamecore asks for it in oneTimeInit (IEngine::getGameDatabase)
	legacySetGameDatabase(pGameDatabase);
}
//------------------------------------------------------------------------------
bool CvDllGameContext::SetDLLIFace(ICvEngineUtility1* pDll)
{
	//Since we're using QueryInterface to allocate a new instance, we need to explicitly clean up the old reference.
	ICvEngineUtility4* pOldDll = Legacy::exe();
	if(pOldDll != NULL)
	{
		pOldDll->Destroy();
	}

	ICvEngineUtility4* pDllInterface = (pDll != NULL)? pDll->QueryInterface<ICvEngineUtility4>() : NULL;
	Legacy::setExe(pDllInterface);	//GameCore will claim ownership.

	return pDllInterface != NULL;
}
//------------------------------------------------------------------------------
bool CvDllGameContext::IsGraphicsInitialized() const
{
	return getGamecore()->getSettings()->graphicsInitialized;
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetGraphicsInitialized(bool bVal)
{
	getGamecore()->getSettings()->graphicsInitialized = bVal;

	// The engine sets this on the main thread while a game loads, after it
	// has built the map's terrain and before play starts
	if (bVal)
	{
		Exe::TryCompactTerrain();
	}
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetOutOfSyncDebuggingEnabled(bool isEnabled)
{
	getGamecore()->getSettings()->outOfSyncDebugging = isEnabled;
}
//------------------------------------------------------------------------------
bool CvDllGameContext::RandomNumberGeneratorSyncCheck(PlayerTypes ePlayer, ICvRandom1* pRandom, bool bIsHost)
{
	const SyncRandomState kState = static_cast<CvDllRandom*>(pRandom)->GetState();
	return Legacy::networkResponses()->checkSyncRandomState(&kState);
}
//------------------------------------------------------------------------------
unsigned int CvDllGameContext::CreateRandomNumberGenerator()
{
	uint index = m_uiRngCounter++;
	std::pair<uint, Legacy::Random*> entry(index, new Legacy::Random(CvString::format("GenericRng%02d",index).c_str()));

	m_RandomNumberGenerators.push_back(entry);
	return index;
}
//------------------------------------------------------------------------------
ICvRandom1* CvDllGameContext::GetRandomNumberGenerator(unsigned int index)
{
	for(std::vector<std::pair<uint, Legacy::Random*> >::iterator it = m_RandomNumberGenerators.begin();
	        it != m_RandomNumberGenerators.end(); ++it)
	{
		if((*it).first == index)
			return new CvDllRandom((*it).second);
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllGameContext::DestroyRandomNumberGenerator(unsigned int index)
{
	std::vector<std::pair<uint, Legacy::Random*> >::iterator it;
	for(it = m_RandomNumberGenerators.begin();
	        it != m_RandomNumberGenerators.end(); ++it)
	{
		if((*it).first == index)
			break;
	}

	if(it != m_RandomNumberGenerators.end())
	{
		delete(*it).second;
		m_RandomNumberGenerators.erase(it);
	}
}
//------------------------------------------------------------------------------
unsigned int CvDllGameContext::CreateNetInitInfo()
{
	uint index = m_uiNetInitInfoCounter++;
	std::pair<uint, CvDllNetInitInfo*> entry(index, new CvDllNetInitInfo());

	m_NetInitInfos.push_back(entry);
	return index;
}
//------------------------------------------------------------------------------
ICvNetInitInfo1* CvDllGameContext::GetNetInitInfo(unsigned int index)
{
	for(std::vector<std::pair<uint, CvDllNetInitInfo*> >::iterator it = m_NetInitInfos.begin();
	        it != m_NetInitInfos.end(); ++it)
	{
		if((*it).first == index)
		{
			(*it).second->IncrementReference();
			return (*it).second;
		}
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllGameContext::DestroyNetInitInfo(unsigned int index)
{
	std::vector<std::pair<uint, CvDllNetInitInfo*> >::iterator it;
	for(it = m_NetInitInfos.begin();
	        it != m_NetInitInfos.end(); ++it)
	{
		if((*it).first == index)
			break;
	}

	if(it != m_NetInitInfos.end())
	{
		delete(*it).second;
		m_NetInitInfos.erase(it);
	}
}
//------------------------------------------------------------------------------
unsigned int CvDllGameContext::CreateNetLoadGameInfo()
{
	uint index = m_uiNetLoadGameInfoCounter++;
	std::pair<uint, CvDllNetLoadGameInfo*> entry(index, new CvDllNetLoadGameInfo());

	m_NetLoadGameInfos.push_back(entry);
	return index;
}
//------------------------------------------------------------------------------
ICvNetLoadGameInfo1* CvDllGameContext::GetNetLoadGameInfo(unsigned int index)
{
	for(std::vector<std::pair<uint, CvDllNetLoadGameInfo*> >::iterator it = m_NetLoadGameInfos.begin();
	        it != m_NetLoadGameInfos.end(); ++it)
	{
		if((*it).first == index)
		{
			(*it).second->IncrementReference();
			return (*it).second;
		}
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllGameContext::DestroyNetLoadGameInfo(unsigned int index)
{
	std::vector<std::pair<uint, CvDllNetLoadGameInfo*> >::iterator it;
	for(it = m_NetLoadGameInfos.begin();
	        it != m_NetLoadGameInfos.end(); ++it)
	{
		if((*it).first == index)
			break;
	}

	if(it != m_NetLoadGameInfos.end())
	{
		delete(*it).second;
		m_NetLoadGameInfos.erase(it);
	}
}
//------------------------------------------------------------------------------
static void showReachablePlots(ICvUnit1* pUnit, bool bAttack)
{
	const UnitHandle unit = Legacy::unwrap(pUnit);
	std::vector<VpInterface::int32> aiPlots(256);
	uint uiCount = Legacy::game()->getReachablePlots(unit, bAttack, Array<VpInterface::int32>::make(&aiPlots[0], aiPlots.size()));
	if (uiCount > aiPlots.size())
	{
		aiPlots.resize(uiCount);
		uiCount = std::min(uiCount, (uint)Legacy::game()->getReachablePlots(unit, bAttack, Array<VpInterface::int32>::make(&aiPlots[0], uiCount)));
	}
	for (uint i = 0; i < uiCount; ++i)
		legacyUserInterface()->addHexToUIRange(aiPlots[i]);
}
//------------------------------------------------------------------------------
void CvDllGameContext::TEMPOnHexUnitChanged(ICvUnit1* pUnit)
{
	showReachablePlots(pUnit, false);
}

//------------------------------------------------------------------------------
void CvDllGameContext::TEMPOnHexUnitChangedAttack(ICvUnit1* pUnit)
{
	showReachablePlots(pUnit, true);
}

//------------------------------------------------------------------------------
ICvEnumerator* CvDllGameContext::TEMPCalculatePathFinderUpdates(ICvUnit1* pHeadSelectedUnit, int iMouseMapX, int iMouseMapY)
{
	const UnitHandle unit = Legacy::unwrap(pHeadSelectedUnit);
	const int iPlot = Legacy::map()->getPlotIndex(iMouseMapX, iMouseMapY);
	// One path at a time: usually the first call has room for all of it
	std::vector<PathPreviewStep> aSteps(64);
	uint uiCount = Legacy::game()->getPathPreview(unit, iPlot, Array<PathPreviewStep>::make(&aSteps[0], aSteps.size()));
	if (uiCount == 0)
		return NULL;
	if (uiCount > aSteps.size())
	{
		aSteps.resize(uiCount);
		uiCount = std::min(uiCount, (uint)Legacy::game()->getPathPreview(unit, iPlot, Array<PathPreviewStep>::make(&aSteps[0], uiCount)));
	}

	const int iGridWidth = Legacy::map()->getGridWidth();
	std::vector<CvDllPathFinderUpdateListData> aUpdates(uiCount);
	for (uint i = 0; i < uiCount; i++)
	{
		aUpdates[i].iX = aSteps[i].plot % iGridWidth;
		aUpdates[i].iY = aSteps[i].plot / iGridWidth;
		aUpdates[i].iTurnNumber = aSteps[i].turnNumber;
	}
	return new CvDllPathFinderUpdateList(aUpdates);
}
//------------------------------------------------------------------------------
void CvDllGameContext::ResetPathFinder()
{
	// -- not necessary anymore
	//GC.GetInterfacePathFinder().ForceReset();
}
//------------------------------------------------------------------------------
void CvDllGameContext::SetEngineUserInterface(ICvUserInterface2* pUI)
{
	Legacy::setExeUI(pUI);
}
//------------------------------------------------------------------------------