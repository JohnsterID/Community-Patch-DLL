/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllContext.h"

#include "CvDllBuildingInfo.h"
#include "CvDllGame.h"
#include "CvDllGameAsynch.h"
#include "CvDllImprovementInfo.h"
#include "CvDllMap.h"
#include "CvDllTeam.h"
#include "Legacy/Exe/CvExe.h"
#include "CvDllBuildInfo.h"
#include "CvDllCivilizationInfo.h"
#include "CvDllColorInfo.h"
#include "CvDllEraInfo.h"
#include "CvDllFeatureInfo.h"
#include "CvDllGameOptionInfo.h"
#include "CvDllGameSpeedInfo.h"
#include "CvDllHandicapInfo.h"
#include "CvDllInterfaceModeInfo.h"
#include "CvDllLeaderheadInfo.h"
#include "CvDllMinorCivInfo.h"
#include "CvDllMissionInfo.h"
#include "CvDllNetInitInfo.h"
#include "CvDllNetLoadGameInfo.h"
#include "CvDllNetMessageHandler.h"
#include "CvDllNetworkSyncronization.h"
#include "CvDllPathFinderUpdate.h"
#include "CvDllPlayerColorInfo.h"
#include "CvDllPlayerOptionInfo.h"
#include "CvDllPlot.h"
#include "CvDllPolicyInfo.h"
#include "CvDllPreGame.h"
#include "CvDllPromotionInfo.h"
#include "CvDllRandom.h"
#include "CvDllResourceInfo.h"
#include "CvDllScriptSystemUtility.h"
#include "CvDllTechInfo.h"
#include "CvDllTerrainInfo.h"
#include "CvDllUnitInfo.h"
#include "CvDllUnitCombatClassInfo.h"
#include "CvDllVictoryInfo.h"
#include "CvDllWorldBuilderMapLoader.h"
#include "Legacy/LegacyDatabase.h"
#include "Legacy/LegacyExe.h"
#include "Legacy/LegacyServices.h"
#include "CvDllDatabaseUtility.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyLogging.h"
#include "Legacy/LegacyObjects.h"
#include "Legacy/LegacyRandom.h"
#include "VpCoreCity.h"

CvDllGameContext* CvDllGameContext::s_pSingleton = NULL;
HANDLE CvDllGameContext::s_hHeap = INVALID_HANDLE_VALUE;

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
	s_pSingleton = FNEW(CvDllGameContext(), c_eCiv5GameplayDLL, 0);
}
//------------------------------------------------------------------------------
void CvDllGameContext::DestroySingleton()
{
	// Call this first, in case the logging sub-system needs the memory we are about to free
	CUSTOMLOG("Shutdown");

	SAFE_DELETE(s_pSingleton);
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
	if(GC.getGamePointer())
		return new CvDllGame();
	return NULL;
}
//------------------------------------------------------------------------------
ICvGameAsynch1* CvDllGameContext::GetGameAsynch()
{
	if(GC.getGamePointer())
		return new CvDllGameAsynch();
	return NULL;
}
//------------------------------------------------------------------------------
ICvMap1* CvDllGameContext::GetMap()
{
	if(GC.getMapPointer())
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
//------------------------------------------------------------------------------
int CvDllGameContext::GetInfoTypeForString(const char* szType, bool hideAssert) const
{
	return GC.getInfoTypeForString(szType, hideAssert);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetInfoTypeForHash(uint uiHash, bool hideAssert) const
{
	return GC.getInfoTypeForHash(uiHash, hideAssert);
}
//------------------------------------------------------------------------------
CivilizationTypes CvDllGameContext::GetCivilizationInfoIndex(const char* pszType)
{
	return GC.getCivilizationInfoIndex(pszType);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumPlayableCivilizationInfos()
{
	return GC.getNumPlayableCivilizationInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumAIPlayableCivilizationInfos()
{
	return GC.getNumAIPlayableCivilizationInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumPlayableMinorCivs()
{
	return GC.GetNumPlayableMinorCivs();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumBuildInfos()
{
	return GC.getNumBuildInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumBuildingInfos()
{
	return GC.getNumBuildingInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumCivilizationInfos()
{
	return GC.getNumCivilizationInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumClimateInfos()
{
	return GC.getNumClimateInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumColorInfos()
{
	return GC.GetNumColorInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumEraInfos()
{
	return GC.getNumEraInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumFeatureInfos()
{
	return GC.getNumFeatureInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumGameOptionInfos()
{
	return GC.getNumGameOptionInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumGameSpeedInfos()
{
	return GC.getNumGameSpeedInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumHandicapInfos()
{
	return GC.getNumHandicapInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumImprovementInfos()
{
	return GC.getNumImprovementInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumLeaderHeadInfos()
{
	return GC.getNumLeaderHeadInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumMinorCivInfos()
{
	return GC.getNumMinorCivInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumPlayerColorInfos()
{
	return GC.GetNumPlayerColorInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumPolicyInfos()
{
	return GC.getNumPolicyInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumPromotionInfos()
{
	return GC.getNumPromotionInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumResourceInfos()
{
	return GC.getNumResourceInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumSeaLevelInfos()
{
	return GC.getNumSeaLevelInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumTechInfos()
{
	return GC.getNumTechInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumTerrainInfos()
{
	return GC.getNumTerrainInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumUnitCombatClassInfos()
{
	return GC.getNumUnitCombatClassInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumUnitInfos()
{
	return GC.getNumUnitInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumVictoryInfos()
{
	return GC.getNumVictoryInfos();
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNumWorldInfos()
{
	return GC.getNumWorldInfos();
}
//------------------------------------------------------------------------------
ICvBuildInfo1* CvDllGameContext::GetBuildInfo(BuildTypes eBuildNum)
{
	CvBuildInfo* pkInfo = GC.getBuildInfo(eBuildNum);
	return (NULL != pkInfo)? new CvDllBuildInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvBuildingInfo1* CvDllGameContext::GetBuildingInfo(BuildingTypes eBuilding)
{
	CvBuildingEntry* pkEntry = GC.getBuildingInfo(eBuilding);
	return (NULL != pkEntry)? new CvDllBuildingInfo(pkEntry) : NULL;
}
//------------------------------------------------------------------------------
ICvCivilizationInfo1* CvDllGameContext::GetCivilizationInfo(CivilizationTypes eCivilizationNum)
{
	CvCivilizationInfo* pkInfo = GC.getCivilizationInfo(eCivilizationNum);
	return (NULL != pkInfo)? new CvDllCivilizationInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvColorInfo1* CvDllGameContext::GetColorInfo(ColorTypes e)
{
	CvColorInfo* pkInfo = GC.GetColorInfo(e);
	return (NULL != pkInfo)? new CvDllColorInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvEraInfo1* CvDllGameContext::GetEraInfo(EraTypes eEraNum)
{
	CvEraInfo* pkInfo = GC.getEraInfo(eEraNum);
	return (NULL != pkInfo)? new CvDllEraInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvFeatureInfo1* CvDllGameContext::GetFeatureInfo(FeatureTypes eFeatureNum)
{
	CvFeatureInfo* pkInfo = GC.getFeatureInfo(eFeatureNum);
	return (NULL != pkInfo)? new CvDllFeatureInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvGameOptionInfo1* CvDllGameContext::GetGameOptionInfo(GameOptionTypes eGameOptionNum)
{
	CvGameOptionInfo* pkInfo = GC.getGameOptionInfo(eGameOptionNum);
	return (NULL != pkInfo)? new CvDllGameOptionInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvGameSpeedInfo1* CvDllGameContext::GetGameSpeedInfo(GameSpeedTypes eGameSpeedNum)
{
	CvGameSpeedInfo* pkInfo = GC.getGameSpeedInfo(eGameSpeedNum);
	return (NULL != pkInfo)? new CvDllGameSpeedInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvHandicapInfo1* CvDllGameContext::GetHandicapInfo(HandicapTypes eHandicapNum)
{
	CvHandicapInfo* pkInfo = GC.getHandicapInfo(eHandicapNum);
	return (NULL != pkInfo)? new CvDllHandicapInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvInterfaceModeInfo1* CvDllGameContext::GetInterfaceModeInfo(InterfaceModeTypes e)
{
	CvInterfaceModeInfo* pkInfo = GC.getInterfaceModeInfo(e);
	return (NULL != pkInfo)? new CvDllInterfaceModeInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvImprovementInfo1* CvDllGameContext::GetImprovementInfo(ImprovementTypes eImprovement)
{
	CvImprovementEntry* pkEntry = GC.getImprovementInfo(eImprovement);
	return (NULL != pkEntry)? new CvDllImprovementInfo(pkEntry) : NULL;
}
//------------------------------------------------------------------------------
ICvLeaderHeadInfo1* CvDllGameContext::GetLeaderHeadInfo(LeaderHeadTypes eLeaderHeadNum)
{
	CvLeaderHeadInfo* pkInfo = GC.getLeaderHeadInfo(eLeaderHeadNum);
	return (NULL != pkInfo)? new CvDllLeaderHeadInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvMinorCivInfo1* CvDllGameContext::GetMinorCivInfo(MinorCivTypes eMinorCiv)
{
	CvMinorCivInfo* pkInfo = GC.getMinorCivInfo(eMinorCiv);
	return (NULL != pkInfo)? new CvDllMinorCivInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvMissionInfo1* CvDllGameContext::GetMissionInfo(MissionTypes eMission)
{
	CvMissionInfo* pkInfo = GC.getMissionInfo(eMission);
	return (NULL != pkInfo)? new CvDllMissionInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvPlayerColorInfo1* CvDllGameContext::GetPlayerColorInfo(PlayerColorTypes e)
{
	CvPlayerColorInfo* pkInfo = GC.GetPlayerColorInfo(e);
	return (NULL != pkInfo)? new CvDllPlayerColorInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvPlayerOptionInfo1* CvDllGameContext::GetPlayerOptionInfo(PlayerOptionTypes ePlayerOptionNum)
{
	CvPlayerOptionInfo* pkInfo = GC.getPlayerOptionInfo(ePlayerOptionNum);
	return (NULL != pkInfo)? new CvDllPlayerOptionInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvPolicyInfo1* CvDllGameContext::GetPolicyInfo(PolicyTypes ePolicy)
{
	CvPolicyEntry* pkInfo = GC.getPolicyInfo(ePolicy);
	return (NULL != pkInfo)? new CvDllPolicyInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvPromotionInfo1* CvDllGameContext::GetPromotionInfo(PromotionTypes ePromotion)
{
	CvPromotionEntry* pkInfo = GC.getPromotionInfo(ePromotion);
	return (NULL != pkInfo)? new CvDllPromotionInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvResourceInfo1* CvDllGameContext::GetResourceInfo(ResourceTypes eResourceNum)
{
	CvResourceInfo* pkInfo = GC.getResourceInfo(eResourceNum);
	return (NULL != pkInfo)? new CvDllResourceInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvTechInfo1* CvDllGameContext::GetTechInfo(TechTypes eTech)
{
	CvTechEntry* pkEntry = GC.getTechInfo(eTech);
	return (NULL != pkEntry)? new CvDllTechInfo(pkEntry) : NULL;
}
//------------------------------------------------------------------------------
ICvTerrainInfo1* CvDllGameContext::GetTerrainInfo(TerrainTypes eTerrainNum)
{
	CvTerrainInfo* pkInfo = GC.getTerrainInfo(eTerrainNum);
	return (NULL != pkInfo)? new CvDllTerrainInfo(pkInfo) : NULL;
}
//------------------------------------------------------------------------------
ICvUnitInfo1* CvDllGameContext::GetUnitInfo(UnitTypes eUnit)
{
	CvUnitEntry* pkEntry = GC.getUnitInfo(eUnit);
	return (NULL != pkEntry)? new CvDllUnitInfo(pkEntry) : NULL;
}
//------------------------------------------------------------------------------
ICvUnitCombatClassInfo1* CvDllGameContext::GetUnitCombatClassInfo(UnitCombatTypes eUnitCombat)
{
	CvBaseInfo* pkEntry = GC.getUnitCombatClassInfo(eUnitCombat);
	return (NULL != pkEntry)? new CvDllUnitCombatClassInfo(pkEntry) : NULL;
}
//------------------------------------------------------------------------------
ICvVictoryInfo1* CvDllGameContext::GetVictoryInfo(VictoryTypes eVictoryType)
{
	CvVictoryInfo* pkEntry = GC.getVictoryInfo(eVictoryType);
	return (NULL != pkEntry)? new CvDllVictoryInfo(pkEntry) : NULL;
}
//------------------------------------------------------------------------------
bool CvDllGameContext::GetDefineSTRING(char* szBuffer, size_t lenBuffer, const char* szName, bool bReportErrors)
{
	if(szBuffer != NULL && lenBuffer > 0)
	{
		CvString strDefine;
		if (gGlobals.getDatabaseValue(szName, strDefine, bReportErrors))
		{
			strcpy_s(szBuffer, lenBuffer, strDefine);
			return true;
		}
	}

	return false;
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetMOVE_DENOMINATOR() const
{
	return /*60*/ GD_INT_GET(MOVE_DENOMINATOR);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetMAX_CITY_HIT_POINTS() const
{
	return /*200 in CP, 250 in VP*/ GD_INT_GET(MAX_CITY_HIT_POINTS);
}
//------------------------------------------------------------------------------
float CvDllGameContext::GetCITY_ZOOM_OFFSET() const
{
	return /*20.0f*/ GD_FLOAT_GET(CITY_ZOOM_OFFSET);
}
//------------------------------------------------------------------------------
float CvDllGameContext::GetCITY_ZOOM_LEVEL_1() const
{
	return /*500.0f*/ GD_FLOAT_GET(CITY_ZOOM_LEVEL_1);
}
//------------------------------------------------------------------------------
float CvDllGameContext::GetCITY_ZOOM_LEVEL_2() const
{
	return /*700.0f*/ GD_FLOAT_GET(CITY_ZOOM_LEVEL_2);
}
//------------------------------------------------------------------------------
float CvDllGameContext::GetCITY_ZOOM_LEVEL_3() const
{
	return /*800.0f*/ GD_FLOAT_GET(CITY_ZOOM_LEVEL_3);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetRUINS_IMPROVEMENT() const
{
	return GD_INT_GET(RUINS_IMPROVEMENT);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetSHALLOW_WATER_TERRAIN() const
{
	return GD_INT_GET(SHALLOW_WATER_TERRAIN);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetDEFICIT_UNIT_DISBANDING_THRESHOLD() const
{
	return /*-5*/ GD_INT_GET(DEFICIT_UNIT_DISBANDING_THRESHOLD);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetLAST_UNIT_ART_ERA() const
{
	return GD_INT_GET(LAST_UNIT_ART_ERA);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetLAST_EMBARK_ART_ERA() const
{
	return GD_INT_GET(LAST_EMBARK_ART_ERA);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetHEAVY_RESOURCE_THRESHOLD() const
{
	return /*3 in CP, 2 in VP*/ GD_INT_GET(HEAVY_RESOURCE_THRESHOLD);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetSTANDARD_HANDICAP() const
{
	return GD_INT_GET(STANDARD_HANDICAP);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetSTANDARD_GAMESPEED() const
{
	return GD_INT_GET(STANDARD_GAMESPEED);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetLAST_BRIDGE_ART_ERA() const
{
	return GD_INT_GET(LAST_BRIDGE_ART_ERA);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetBARBARIAN_CIVILIZATION() const
{
	return GD_INT_GET(BARBARIAN_CIVILIZATION);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetMINOR_CIVILIZATION() const
{
	return GD_INT_GET(MINOR_CIVILIZATION);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetBARBARIAN_HANDICAP() const
{
	return GD_INT_GET(BARBARIAN_HANDICAP);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetBARBARIAN_LEADER() const
{
	return GD_INT_GET(BARBARIAN_LEADER);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetMINOR_CIV_HANDICAP() const
{
	return GD_INT_GET(MINOR_CIV_HANDICAP);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetWALLS_BUILDINGCLASS() const
{
	return GD_INT_GET(WALLS_BUILDINGCLASS);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetAI_HANDICAP() const
{
	return GD_INT_GET(AI_HANDICAP);
}
//------------------------------------------------------------------------------
int CvDllGameContext::GetNUM_CITY_PLOTS() const
{
	int iNumCityPlots = AVG_CITY_PLOTS;
	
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
}
//------------------------------------------------------------------------------
void CvDllGameContext::Uninit()
{
	GC.uninit(); // TODO: no counterpart in IGamecore yet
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
	CvNotificationXMLEntries* pkEntries = GC.GetNotificationEntries();
	if(pkEntries != NULL)
	{
		CvNotificationEntry* pkEntry = pkEntries->GetEntry(NotificationID);
		if(pkEntry != NULL)
			return pkEntry->GetType();
	}

	return NULL;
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
//------------------------------------------------------------------------------
int* CvDllGameContext::GetPlotDirectionX()
{
	return GC.getPlotDirectionX();
}
//------------------------------------------------------------------------------
int* CvDllGameContext::GetPlotDirectionY()
{
	return GC.getPlotDirectionY();
}
//------------------------------------------------------------------------------
int* CvDllGameContext::GetCityPlotX()
{
	return GC.getCityPlotX();
}
//------------------------------------------------------------------------------
int* CvDllGameContext::GetCityPlotY()
{
	return GC.getCityPlotY();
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
		uiCount = min(uiCount, (uint)Legacy::game()->getReachablePlots(unit, bAttack, Array<VpInterface::int32>::make(&aiPlots[0], uiCount)));
	}
	for (uint i = 0; i < uiCount; ++i)
		gUI->addHexToUIRange(aiPlots[i]);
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
		uiCount = min(uiCount, (uint)Legacy::game()->getPathPreview(unit, iPlot, Array<PathPreviewStep>::make(&aSteps[0], uiCount)));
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