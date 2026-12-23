/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "CvWorldBuilderMapLoader.h"
#include "CvGameCoreUtils.h"
#include "CvMinorCivAI.h"
#include "CvDiplomacyAI.h"
#include "CvTypes.h"

#include "Interface/VpWorldBuilder.h"
#include "!VpScripting.h"

//! The file name without directory and extension, in UTF-8 (was FStringW::ExtractFileTitle + CopyToUTF8)
static std::string GetFileTitleUTF8(const wchar_t* wszFilename)
{
	std::wstring sTitle(wszFilename ? wszFilename : L"");
	const std::wstring::size_type uiSlash = sTitle.find_last_of(L"\\/:");
	if(uiSlash != std::wstring::npos)
		sTitle.erase(0, uiSlash + 1);
	const std::wstring::size_type uiDot = sTitle.find_last_of(L'.');
	if(uiDot != std::wstring::npos)
		sTitle.erase(uiDot);
	if(sTitle.empty())
		return std::string();

	const int iBytes = WideCharToMultiByte(CP_UTF8, 0, sTitle.c_str(), (int)sTitle.size(), NULL, 0, NULL, NULL);
	if(iBytes <= 0)
		return std::string();
	std::string sResult(iBytes, '\0');
	WideCharToMultiByte(CP_UTF8, 0, sTitle.c_str(), (int)sTitle.size(), &sResult[0], iBytes, NULL, NULL);
	return sResult;
}

// I know it looks weird to have these as static non-members.
// The reason it's set up this was is to avoid an h file dependency
// on VpWorldBuilderMap.
static VpWorldBuilderMap sg_kSave;
static CvWorldBuilderMapLoaderMapInfo sg_kMapInfo;
static VpWorldBuilderMapTypeDesc sg_kMapTypeDesc;
static uint sg_auiPlayerSlots[MAX_CIV_PLAYERS];

void InitTypeDesc()
{
	//static bool bFirst = true;
	//if( bFirst ) // Do this every time as mod data may have changed.
	{
		sg_kMapTypeDesc.m_kTerrainTypes.Clear();
		const int iTerrainTypeCount = GC.getNumTerrainInfos();
		for(int i = 0; i < iTerrainTypeCount; ++i)
		{
			const CvTerrainInfo* pkTerrainInfo = GC.getTerrainInfo((TerrainTypes)i);
			if(pkTerrainInfo != NULL)
			{
				sg_kMapTypeDesc.m_kTerrainTypes.Add( pkTerrainInfo->GetType() );
			}
			else
			{
				sg_kMapTypeDesc.m_kTerrainTypes.Add( NULL );
			}
		}

		sg_kMapTypeDesc.m_kFeatures.Clear();
		const int iFeatureCount = GC.getNumFeatureInfos();
		for(int i = 0; i < iFeatureCount; ++i)
		{
			const CvFeatureInfo* pkFeatureInfo = GC.getFeatureInfo((FeatureTypes)i);
			if(pkFeatureInfo != NULL)
			{
				sg_kMapTypeDesc.m_kFeatures.Add( pkFeatureInfo->GetType() );
				sg_kMapTypeDesc.m_kNaturalWonders.Add( pkFeatureInfo->GetType() );
			}
			else
			{
				sg_kMapTypeDesc.m_kFeatures.Add( NULL );
				sg_kMapTypeDesc.m_kNaturalWonders.Add( NULL );
			}
		}

		sg_kMapTypeDesc.m_kResources.Clear();
		const int iResourceCount = GC.getNumResourceInfos();
		for(int i = 0; i < iResourceCount; ++i)
		{
			const CvResourceInfo* pkResourceInfo = GC.getResourceInfo((ResourceTypes)i);
			if(pkResourceInfo != NULL)
			{
				sg_kMapTypeDesc.m_kResources.Add( pkResourceInfo->GetType() );
			}
			else
			{
				sg_kMapTypeDesc.m_kResources.Add( NULL );
			}
		}

		sg_kMapTypeDesc.m_kImprovements.Clear();
		const int iImprovementCount = GC.getNumImprovementInfos();
		for(int i = 0; i < iImprovementCount; ++i)
		{
			const CvImprovementEntry* pkImprovementInfo = GC.getImprovementInfo((ImprovementTypes)i);
			if(pkImprovementInfo != NULL)
			{
				sg_kMapTypeDesc.m_kImprovements.Add( pkImprovementInfo->GetType() );
			}
			else
			{
				sg_kMapTypeDesc.m_kImprovements.Add( NULL );
			}
		}

		sg_kMapTypeDesc.m_kUnits.Clear();
		const int iUnitCount = GC.getNumUnitInfos();
		for(int i = 0; i < iUnitCount; ++i)
		{
			const CvUnitEntry* pkUnitInfo = GC.getUnitInfo((UnitTypes)i);
			if(pkUnitInfo != NULL)
			{
				sg_kMapTypeDesc.m_kUnits.Add( pkUnitInfo->GetType() );
			}
			else
			{
				sg_kMapTypeDesc.m_kUnits.Add( NULL );
			}
		}

		sg_kMapTypeDesc.m_kTechs.Clear();
		const int iTechCount = GC.getNumTechInfos();
		for(int i = 0; i < iTechCount; ++i)
		{
			const CvTechEntry* pkTechInfo = GC.getTechInfo((TechTypes)i);
			if(pkTechInfo != NULL)
			{
				sg_kMapTypeDesc.m_kTechs.Add( pkTechInfo->GetType() );
			}
			else
			{
				sg_kMapTypeDesc.m_kTechs.Add( NULL );
			}
		}

		sg_kMapTypeDesc.m_kPolicies.Clear();
		const int iPolicyCount = GC.getNumPolicyInfos();
		for(int i = 0; i < iPolicyCount; ++i)
		{
			const CvPolicyEntry* pkPolicyInfo = GC.getPolicyInfo((PolicyTypes)i);
			if(pkPolicyInfo != NULL)
			{
				sg_kMapTypeDesc.m_kPolicies.Add( pkPolicyInfo->GetType() );
			}
			else
			{
				sg_kMapTypeDesc.m_kPolicies.Add( NULL );
			}
		}

		sg_kMapTypeDesc.m_kBuildingTypes.Clear();
		const int iBuildingCount = GC.getNumBuildingInfos();
		for(int i = 0; i < iBuildingCount; ++i)
		{
			const CvBuildingEntry* pkBuildingInfo = GC.getBuildingInfo((BuildingTypes)i);
			if(pkBuildingInfo != NULL)
			{
				sg_kMapTypeDesc.m_kBuildingTypes.Add( pkBuildingInfo->GetType() );
			}
			else
			{
				sg_kMapTypeDesc.m_kBuildingTypes.Add( NULL );
			}
		}

		sg_kMapTypeDesc.m_kUnitPromotions.Clear();
		const int iPromotionCount = GC.getNumPromotionInfos();
		for(int i = 0; i < iPromotionCount; ++i)
		{
			const CvPromotionEntry* pkPromotionInfo = GC.getPromotionInfo((PromotionTypes)i);
			if(pkPromotionInfo != NULL)
			{
				sg_kMapTypeDesc.m_kUnitPromotions.Add( pkPromotionInfo->GetType() );
			}
			else
			{
				sg_kMapTypeDesc.m_kUnitPromotions.Add( NULL );
			}
		}

		//bFirst = false;
	}
}

const CvWorldBuilderMapLoaderMapInfo& CvWorldBuilderMapLoader::GetCurrentMapInfo()
{
	return sg_kMapInfo;
}

bool CvWorldBuilderMapLoader::Preload(const wchar_t* wszFilename, bool bScenario)
{
	InitTypeDesc();

	// Re-initialize map info
	new(&sg_kMapInfo)CvWorldBuilderMapLoaderMapInfo();

	if(sg_kSave.Load(wszFilename, sg_kMapTypeDesc))
	{
		const uint uiPlotCount = sg_kSave.GetPlotCount();

		if(!bScenario)
		{
			// Clear out all of the scenario data (except improvements)
			sg_kSave.ClearScenarioData(true);

			// Remove all improvements that aren't goodies
			for(uint i = 0; i < uiPlotCount; ++i)
			{
				VpWorldBuilderMap::PlotScenarioData& kPlot = sg_kSave.GetPlotScenarioData(i);
				if(kPlot.m_byImprovement != VpWorldBuilderMap::PlotScenarioData::InvalidImprovement)
				{
					ImprovementTypes eType = (ImprovementTypes)kPlot.m_byImprovement;
					const CvImprovementEntry* pkImprovement = GC.getImprovementInfo(eType);
					if(pkImprovement == NULL || !pkImprovement->IsGoody())
						kPlot.m_byImprovement = VpWorldBuilderMap::PlotScenarioData::InvalidImprovement;
				}
			}
		}

		sg_kMapInfo.uiWidth = sg_kSave.GetWidth();
		sg_kMapInfo.uiHeight = sg_kSave.GetHeight();

		sg_kMapInfo.uiPlayers = sg_kSave.GetPlayerCount();
		sg_kMapInfo.uiCityStates = sg_kSave.GetCityStateCount();

		sg_kMapInfo.uiMajorCivStartingPositions = 0;
		sg_kMapInfo.uiMinorCivStartingPositions = 0;

		sg_kMapInfo.bWorldWrap = sg_kSave.GetFlag(VpWorldBuilderMap::FLAG_WORLD_WRAP);
		sg_kMapInfo.bRandomResources = sg_kSave.GetFlag(VpWorldBuilderMap::FLAG_RANDOM_RECOURCES);

		for(uint i = 0; i < uiPlotCount; ++i)
		{
			const VpWorldBuilderMap::PlotMapData& kPlotData = sg_kSave.GetPlotData(i);
			if(kPlotData.GetFlag(VpWorldBuilderMap::PlotMapData::START_POS_MAJOR))
				sg_kMapInfo.uiMajorCivStartingPositions++;
			else if(kPlotData.GetFlag(VpWorldBuilderMap::PlotMapData::START_POS_MINOR))
				sg_kMapInfo.uiMinorCivStartingPositions++;
		}

		const uint uiPlayerCount = sg_kSave.GetPlayerCount();
		if(uiPlayerCount > 0)
		{
			for(uint i = 0; i < uiPlayerCount; ++i)
			{
				const uint uiNew = sg_auiPlayerSlots[i];
				if(uiNew != i)
				{
					if(uiNew < uiPlayerCount)
					{
						sg_kSave.SwapPlayers(uiNew, i);

						for(uint j = i + 1; j < uiPlayerCount; ++j)
						{
							if(sg_auiPlayerSlots[j] == i)
							{
								sg_auiPlayerSlots[j] = uiNew;
								break;
							}
						}
					}
				}
			}
		}

		//ResetPlayerSlots();

		return true;
	}
	else
	{
		return false;
	}
}

void CvWorldBuilderMapLoader::SetupGameOptions()
{
	const int iGameOptionCount = GC.getNumGameOptionInfos();
	for(int i = 0; i < iGameOptionCount; ++i)
	{
		const GameOptionTypes eOption = (GameOptionTypes)i;
		const CvGameOptionInfo* pkOption = GC.getGameOptionInfo(eOption);
		if(pkOption != NULL)
		{
			const char* szOption = pkOption->GetType();
			const bool bEnabled = sg_kSave.m_kGameOptions.Contains(szOption);
			GC.getGame().setOption(szOption, bEnabled);
		}
	}

	const int iVictoryTypeCount = GC.getNumVictoryInfos();
	for(int i = 0; i < iVictoryTypeCount; ++i)
	{
		const VictoryTypes eVictoryType = (VictoryTypes)i;
		const CvVictoryInfo* pkVictoryType = GC.getVictoryInfo(eVictoryType);
		if(pkVictoryType != NULL)
		{
			const char* szVictoryType = pkVictoryType->GetType();
			const bool bValid = sg_kSave.m_kVictoryTypes.Contains(szVictoryType);
			GC.getGame().setVictoryValid(eVictoryType, bValid);
		}
	}

	CvPreGame::setMaxTurns(sg_kSave.GetMaxTurns());

	GC.getGame().setStartYear(sg_kSave.GetStartYear());
	CvPreGame::setGameSpeed(sg_kSave.GetDefaultGameSpeed());
}

void CvWorldBuilderMapLoader::SetupPlayers()
{
	const uint uiPlayerCount = std::min(sg_kSave.GetPlayerCount(), (byte)MAX_CIV_PLAYERS);
	for(uint i = 0; i < uiPlayerCount; ++i)
	{
		const PlayerTypes ePlayer = (PlayerTypes)i;
		const SlotStatus eStatus = CvPreGame::slotStatus(ePlayer);
		if(eStatus != SS_TAKEN && eStatus != SS_COMPUTER)
			CvPreGame::setSlotStatus(ePlayer, SS_COMPUTER);

		const VpWorldBuilderMap::Player& kPlayer = sg_kSave.GetPlayer(i);

		CivilizationTypes eCivType = NO_CIVILIZATION;
		for(int iCiv = 0; iCiv < GC.getNumCivilizationInfos(); ++iCiv)
		{
			CvCivilizationInfo* pkCivilization = GC.getCivilizationInfo((CivilizationTypes)iCiv);
			if(pkCivilization != NULL && strcmp(kPlayer.m_szCivType, pkCivilization->GetType()) == 0)
			{
				eCivType = (CivilizationTypes)iCiv;
				break;
			}
		}

		CvPreGame::setCivilization(ePlayer, eCivType);

		PlayerColorTypes eColorType = NO_PLAYERCOLOR;
		for(int iColor = 0; iColor < GC.GetNumPlayerColorInfos(); ++iColor)
		{
			CvPlayerColorInfo* pkColor = GC.GetPlayerColorInfo((PlayerColorTypes)iColor);
			if(pkColor != NULL && strcmp(kPlayer.m_szTeamColor, pkColor->GetType()) == 0)
			{
				eColorType = (PlayerColorTypes)iColor;
				break;
			}
		}

		CvPreGame::setPlayerColor(ePlayer, eColorType);

		if(eStatus != SS_TAKEN || !CvPreGame::overrideScenarioHandicap())
		{
			HandicapTypes eHandicap = NO_HANDICAP;
			for(int iHandicap = 0; iHandicap < GC.getNumHandicapInfos(); ++iHandicap)
			{
				CvHandicapInfo* pkHandicap = GC.getHandicapInfo((HandicapTypes)iHandicap);
				if(pkHandicap != NULL && strcmp(kPlayer.m_szHandicap, pkHandicap->GetType()) == 0)
				{
					eHandicap = (HandicapTypes)iHandicap;
					break;
				}
			}

			CvPreGame::setHandicap(ePlayer, eHandicap);
		}

		CvPreGame::setTeamType(ePlayer, (TeamTypes)kPlayer.m_byTeam);
		CvPreGame::setMinorCiv(ePlayer, false);

		if(strlen(kPlayer.m_szLeaderName) > 0)
			CvPreGame::setLeaderName(ePlayer, kPlayer.m_szLeaderName);

		if(strlen(kPlayer.m_szCivName) > 0)
		{
			CvPreGame::setCivilizationShortDescription(ePlayer, kPlayer.m_szCivName);
			CvPreGame::setCivilizationDescription(ePlayer, kPlayer.m_szCivName);
		}
	}

	// If this is a map with defined player slots then close any slots out of this defined range
	// that are being filled by computer players.  Hopefully there aren't any human players there.
	const uint uiPlayerSlotCount = sg_kMapInfo.uiMajorCivStartingPositions + sg_kMapInfo.uiPlayers;
	if(uiPlayerSlotCount > 0)
	{
		for(uint i = uiPlayerSlotCount; i < MAX_MAJOR_CIVS; ++i)
		{
			const PlayerTypes ePlayer = (PlayerTypes)i;
			const SlotStatus eStatus = CvPreGame::slotStatus(ePlayer);
			if(eStatus == SS_COMPUTER)
				CvPreGame::resetPlayer(ePlayer);	// Do a full reset, which will also close the slot.  A reset is better so that the player data does not get initialized later.
		}
	}

	const uint uiCityStateCount = std::min(sg_kSave.GetCityStateCount(), (byte)MAX_MINOR_CIVS);

	if(uiCityStateCount > 0)
		CvPreGame::setNumMinorCivs(uiCityStateCount);
	else if(sg_kMapInfo.uiMinorCivStartingPositions > 0)
		CvPreGame::setNumMinorCivs(sg_kMapInfo.uiMinorCivStartingPositions);
	else if(!CvPreGame::mapNoPlayers())
		CvPreGame::setNumMinorCivs(0);

	for(uint i = 0; i < uiCityStateCount; ++i)
	{
		const PlayerTypes ePlayer = (PlayerTypes)(i + MAX_MAJOR_CIVS);
		const VpWorldBuilderMap::Player& kPlayer = sg_kSave.GetCityState(i);

		MinorCivTypes eCivType = NO_MINORCIV;
		for(int iCiv = 0; iCiv < GC.getNumMinorCivInfos(); ++iCiv)
		{
			CvMinorCivInfo* pkCivilization = GC.getMinorCivInfo((MinorCivTypes)iCiv);
			if(pkCivilization != NULL && strcmp(kPlayer.m_szCivType, pkCivilization->GetType()) == 0)
			{
				eCivType = (MinorCivTypes)iCiv;
				break;
			}
		}

		CvPreGame::setMinorCivType(ePlayer, eCivType);

		PlayerColorTypes eColorType = NO_PLAYERCOLOR;
		for(int iColor = 0; iColor < GC.GetNumPlayerColorInfos(); ++iColor)
		{
			CvPlayerColorInfo* pkColor = GC.GetPlayerColorInfo((PlayerColorTypes)iColor);
			if(pkColor != NULL && strcmp(kPlayer.m_szTeamColor, pkColor->GetType()) == 0)
			{
				eColorType = (PlayerColorTypes)iColor;
				break;
			}
		}

		CvPreGame::setPlayerColor(ePlayer, eColorType);

		HandicapTypes eHandicap = NO_HANDICAP;
		for(int iHandicap = 0; iHandicap < GC.getNumHandicapInfos(); ++iHandicap)
		{
			CvHandicapInfo* pkHandicap = GC.getHandicapInfo((HandicapTypes)iHandicap);
			if(pkHandicap != NULL && strcmp(kPlayer.m_szHandicap, pkHandicap->GetType()) == 0)
			{
				eHandicap = (HandicapTypes)iHandicap;
				break;
			}
		}
 
		const TeamTypes eTeam = (TeamTypes)((kPlayer.m_byTeam - uiPlayerCount) + MAX_MAJOR_CIVS);

		CvPreGame::setHandicap(ePlayer, eHandicap);

		CvPreGame::setSlotStatus(ePlayer, SS_COMPUTER);
		CvPreGame::setTeamType(ePlayer, eTeam);
		CvPreGame::setMinorCiv(ePlayer, true);
	}
}

void SetPlayerInitialItems(CvPlayer& kGameplayPlayer, const VpWorldBuilderMap::Player& kSavedPlayer)
{
	CvTreasury* pkTreasury = kGameplayPlayer.GetTreasury();
	ASSERT(pkTreasury, "Unable to set gold amount.  Treasury Missing!");
	if(pkTreasury != NULL)
		pkTreasury->SetGold(kSavedPlayer.m_uiGold);

	kGameplayPlayer.setJONSCultureTimes100(kSavedPlayer.m_uiCulture * 100);

	const int iPolicyCount = GC.getNumPolicyInfos();
	for(int iPolicy = 0; iPolicy < iPolicyCount; ++iPolicy)
	{
		const PolicyTypes ePolicy = (PolicyTypes)iPolicy;
		if(kSavedPlayer.m_kPolicies[iPolicy])
		{
			// Check the policy branch
			CvPlayerPolicies* pkPlayerPolicies = kGameplayPlayer.GetPlayerPolicies();
			const CvPolicyEntry* pkPolicy = GC.getPolicyInfo(ePolicy);
			if(pkPolicy != NULL && pkPlayerPolicies != NULL)
			{
				PolicyBranchTypes ePolicyBranch = (PolicyBranchTypes)pkPolicy->GetPolicyBranchType();

				// NO_POLICY_BRANCH_TYPE means that this is probably a free policy.
				// We'll have to look through the policy branches to find a matching one.
				if(ePolicyBranch == NO_POLICY_BRANCH_TYPE)
				{
					const int iPolicyBranchCount = GC.getNumPolicyBranchInfos();
					for(int iPolicyBranch = 0; iPolicyBranch < iPolicyBranchCount; ++iPolicyBranch)
					{
						const PolicyBranchTypes eCurrentBranch = (PolicyBranchTypes)iPolicyBranch;
						const CvPolicyBranchEntry* pkBranch = GC.getPolicyBranchInfo(eCurrentBranch);
						if(pkBranch != NULL && pkBranch->GetFreePolicy() == ePolicy)
						{
							ePolicyBranch = eCurrentBranch;
							break;
						}
					}
				}

				// Unlock the policy branch if it hasn't been unlocked yet
				if(ePolicyBranch != NO_POLICY_BRANCH_TYPE &&
				        !pkPlayerPolicies->IsPolicyBranchUnlocked(ePolicyBranch))
				{
					// Restoring a preset branch is not an adoption, so skip the trait reward and Lua hook
					pkPlayerPolicies->SetPolicyBranchUnlocked(ePolicyBranch, true, false, false /*bApplyAdoptionEffects*/);

					// Also, unlock the free policy for the branch
					const CvPolicyBranchEntry* pkBranch = GC.getPolicyBranchInfo(ePolicyBranch);
					if(pkBranch != NULL)
					{
						PolicyTypes eFreePolicy = (PolicyTypes)pkBranch->GetFreePolicy();
						if(eFreePolicy != NO_POLICY)
							kGameplayPlayer.setHasPolicy(eFreePolicy, true);
					}
				}
			}

			// Finally, unlock the policy
			kGameplayPlayer.setHasPolicy(ePolicy, true);
		}
	}

	const TeamTypes eTeam = kGameplayPlayer.getTeam();
	if(eTeam != NO_TEAM)
	{
		CvTeam& kTeam = GET_TEAM(eTeam);

		int iStartingEra = 0;
		const int iEraCount = GC.getNumEraInfos();
		for(int iEra = 0; iEra < iEraCount; ++iEra)
		{
			const EraTypes eEra = (EraTypes)iEra;
			const CvEraInfo* pkEra = GC.getEraInfo(eEra);
			if(pkEra != NULL && strcmp(pkEra->GetType(), kSavedPlayer.m_szEra) == 0)
			{
				iStartingEra = iEra;
				break;
			}
		}

		if(iStartingEra > 0)
		{
			const int iTechCount = GC.getNumTechInfos();
			for(int iTech = 0; iTech < iTechCount; ++iTech)
			{
				const TechTypes eTech = (TechTypes)iTech;
				const CvTechEntry* pkTech = GC.getTechInfo(eTech);
				if(pkTech != NULL && pkTech->GetEra() < iStartingEra)
					kTeam.setHasTech(eTech, true, kGameplayPlayer.GetID(), false, false);
			}
		}
	}
}

void SetTeamInitialItems(CvTeam& kGameplayTeam, const VpWorldBuilderMap::Team& kSavedTeam)
{
	const int iTechCount = GC.getNumTechInfos();
	for(int iTech = 0; iTech < iTechCount; ++iTech)
	{
		const TechTypes eTech = (TechTypes)iTech;
		if(kSavedTeam.m_kTechs[iTech])
			kGameplayTeam.setHasTech(eTech, true, NO_PLAYER, false, false);
	}
}

void CvWorldBuilderMapLoader::SetInitialItems(bool bFirstCall)
{
	const uint uiTeamCount = std::min(sg_kSave.GetTeamCount(), (byte)MAX_TEAMS);
	for(uint i = 0; i < uiTeamCount; ++i)
	{
		const TeamTypes eTeam = (TeamTypes)i;
		SetTeamInitialItems(GET_TEAM(eTeam), sg_kSave.GetTeam(i));
	}

	const uint uiPlayerCount = std::min(sg_kSave.GetPlayerCount(), (byte)MAX_CIV_PLAYERS);
	for(uint i = 0; i < uiPlayerCount; ++i)
	{
		const PlayerTypes ePlayer = (PlayerTypes)i;
		CvPlayer& kPlayer = GET_PLAYER(ePlayer);
		SetPlayerInitialItems(kPlayer, sg_kSave.GetPlayer(i));

		if(!bFirstCall)
		{
			// Assign all citizens
			CvCity* pLoopCity = NULL;
			int iLoop = 0;
			for(pLoopCity = kPlayer.firstCity(&iLoop); pLoopCity != NULL; pLoopCity = kPlayer.nextCity(&iLoop))
			{
				pLoopCity->GetCityCitizens()->DoTurn();
			}

			// Update player data
			kPlayer.GetCityConnections()->Update();
			kPlayer.GetTreasury()->DoUpdateCityConnectionGold();
			kPlayer.GetTreasury()->DoGold();
			kPlayer.CalculateNetHappiness();
		}
	}

	const uint uiCityStateCount = std::min(sg_kSave.GetCityStateCount(), (byte)MAX_MINOR_CIVS);
	for(uint i = 0; i < uiCityStateCount; ++i)
	{
		const PlayerTypes ePlayer = (PlayerTypes)(i + MAX_MAJOR_CIVS);
		SetPlayerInitialItems(GET_PLAYER(ePlayer), sg_kSave.GetCityState(i));
	}
}

PlayerTypes GetPlayerType(byte byCulture)
{
	if(byCulture < VpWorldBuilderMap::MaxPlayers)
	{
		if(byCulture < MAX_MAJOR_CIVS)
			return (PlayerTypes)byCulture;
		else
			return NO_PLAYER; // Player out of range
	}
	else if(byCulture < VpWorldBuilderMap::MaxPlayers + VpWorldBuilderMap::MaxCityStates)
	{
		const uint uiCityState = byCulture - VpWorldBuilderMap::MaxPlayers;
		if(uiCityState < MAX_MINOR_CIVS)
			return (PlayerTypes)(uiCityState + MAX_MAJOR_CIVS);
		else
			return NO_PLAYER; // City State out of range
	}
	else if(byCulture == VpWorldBuilderMap::MaxPlayers + VpWorldBuilderMap::MaxCityStates)
	{
		return BARBARIAN_PLAYER;
	}
	else
	{
		return NO_PLAYER; // Completely invalid culture type
	}
}

void SetupCity(const VpWorldBuilderMap::City& kSavedCity, int iPlotX, int iPlotY)
{
	const PlayerTypes ePlayer = GetPlayerType(kSavedCity.m_byOwner);
	if(ePlayer != NO_PLAYER)
	{
		CvPlayer& kPlayer = GET_PLAYER(ePlayer);
		CvCity* pkGameplayCity = kPlayer.initCity(iPlotX, iPlotY);
		if(pkGameplayCity != NULL)
		{
			pkGameplayCity->setName(kSavedCity.m_szName);
			pkGameplayCity->setPopulation(kSavedCity.m_wPopulation);

			if(kSavedCity.GetFlag(VpWorldBuilderMap::City::CITY_PUPPET_STATE))
			{
				pkGameplayCity->SetOccupied(true);
				pkGameplayCity->SetPuppet(true);
			}
			else if(kSavedCity.GetFlag(VpWorldBuilderMap::City::CITY_OCCUPIED))
			{
				pkGameplayCity->SetOccupied(true);
			}

			if(kSavedCity.m_uiHealth != VpWorldBuilderMap::City::MaxHealth)
			{
				const int iMaxHitPoints = pkGameplayCity->GetMaxHitPoints();

				// TODO: Oh no!  It's floating point math!  This may be an issue for multi-player.
				const float fHitPoints = kSavedCity.GetHealthAsFloat() * (float)iMaxHitPoints;

				// Don't allow the city to be killed by a precision error
				int iHitPoints = (int)fHitPoints;
				if(iHitPoints == 0 && kSavedCity.m_uiHealth != 0)
					iHitPoints = 1;

				pkGameplayCity->setDamage(iMaxHitPoints - iHitPoints);
			}

			CvCityBuildings* pkCityBuildings = pkGameplayCity->GetCityBuildings();
			if(pkCityBuildings != NULL)
			{
				const int iBuildingTypeCount = GC.getNumBuildingInfos();
				for(int iBuilding = 0; iBuilding < iBuildingTypeCount; ++iBuilding)
				{
					const BuildingTypes eBuildingType = (BuildingTypes)iBuilding;
					if(kSavedCity.m_kBuildings[iBuilding])
						pkCityBuildings->SetNumRealBuilding(eBuildingType, 1);
				}
			}
			kPlayer.DoUpdateNextPolicyCost();
		}
	}
}

void SetupUnit(const VpWorldBuilderMap::Unit& kSavedUnit, int iPlotX, int iPlotY)
{
	const PlayerTypes ePlayer = GetPlayerType(kSavedUnit.m_byOwner);
	UnitTypes eUnitType = (UnitTypes)kSavedUnit.m_byUnitType;
	// Test to see if m_byUnitType is still a byte, if so, if it is 255, then it is really -1 and we must reflect this in the eUnitType
	// The World Builder map format should be changed so the serialization of the unit type is an int.  We are already close to
	// maxing out the byte range as it stands now.
	if (sizeof(kSavedUnit.m_byUnitType) == 1 && kSavedUnit.m_byUnitType == 255)
	{
		eUnitType = NO_UNIT;
	}

	UnitAITypes eAIType = NO_UNITAI;
	const CvUnitEntry* pkUnitType = GC.getUnitInfo(eUnitType);
	ASSERT(pkUnitType); // We should probably be concerned if this unit type isn't valid
	if(pkUnitType != NULL)
		eAIType = pkUnitType->GetDefaultUnitAIType();
	else
		return;	// The unit type is invalid, we really can't go any further.

	DirectionTypes eFacing = NO_DIRECTION;
	switch(kSavedUnit.m_byDirection)
	{
	case VpWorldBuilderMap::Unit::DIRECTION_EAST:
		eFacing = DIRECTION_EAST;
		break;

	case VpWorldBuilderMap::Unit::DIRECTION_NORTHEAST:
		eFacing = DIRECTION_NORTHEAST;
		break;

	case VpWorldBuilderMap::Unit::DIRECTION_NORTHWEST:
		eFacing = DIRECTION_NORTHWEST;
		break;

	case VpWorldBuilderMap::Unit::DIRECTION_SOUTHEAST:
		eFacing = DIRECTION_SOUTHEAST;
		break;

	case VpWorldBuilderMap::Unit::DIRECTION_SOUTHWEST:
		eFacing = DIRECTION_SOUTHWEST;
		break;

	case VpWorldBuilderMap::Unit::DIRECTION_WEST:
		eFacing = DIRECTION_WEST;
		break;

	default:
		eFacing = (DirectionTypes)GC.getGame().getJonRandNum(NUM_DIRECTION_TYPES, "Picking Random Unit Direction");
	}

	if(ePlayer != NO_PLAYER)
	{
		CvPlayer& kPlayer = GET_PLAYER(ePlayer);
		CvUnit* pkGameplayUnit = kPlayer.initUnit(eUnitType, iPlotX, iPlotY, eAIType);
		if(pkGameplayUnit != NULL)
		{
			pkGameplayUnit->setFacingDirection(eFacing);

			if(kSavedUnit.GetFlag(VpWorldBuilderMap::Unit::UNIT_FORTIFIED))
			{
				if(pkGameplayUnit->canFortify(pkGameplayUnit->plot()))
					gDLL->sendPushMission(pkGameplayUnit->GetID(), CvTypes::getMISSION_FORTIFY(), 0, 0, 0, false);
				else
					gDLL->sendPushMission(pkGameplayUnit->GetID(), CvTypes::getMISSION_SLEEP(), 0, 0, 0, false);
			}

			if(kSavedUnit.GetFlag(VpWorldBuilderMap::Unit::UNIT_EMBARKED))
			{
				const PromotionTypes ePromotionEmbarkation = kPlayer.GetEmbarkationPromotion();
				pkGameplayUnit->setHasPromotion(ePromotionEmbarkation, true);
				pkGameplayUnit->setEmbarked(true);
				pkGameplayUnit->restoreFullMoves();
			}

			if(kSavedUnit.m_uiHealth != VpWorldBuilderMap::Unit::MaxHealth)
			{
				const int iMaxHitPoints = pkGameplayUnit->GetMaxHitPoints();

				// TODO: Oh no!  It's floating point math!  This may be an issue for multi-player.
				const float fHitPoints = kSavedUnit.GetHealthAsFloat() * (float)iMaxHitPoints;

				// Don't allow the unit to be killed by a precision error
				int iHitPoints = (int)fHitPoints;
				if(iHitPoints == 0 && kSavedUnit.m_uiHealth != 0)
					iHitPoints = 1;

				pkGameplayUnit->setDamage(iMaxHitPoints - iHitPoints);
			}

			pkGameplayUnit->setExperienceTimes100(((int)kSavedUnit.m_uiExperience) * 100);

			const int iPromotionTypeCount = GC.getNumPromotionInfos();
			for(int iPromotion = 0; iPromotion < iPromotionTypeCount; ++iPromotion)
			{
				const PromotionTypes ePromotionType = (PromotionTypes)iPromotion;
				if(kSavedUnit.m_kPromotions[iPromotion])
					pkGameplayUnit->setHasPromotion(ePromotionType, true);
			}

			if(kSavedUnit.m_hCustomName.Valid())
			{
				VpWorldBuilderMap::UnitName* pkUnitName = sg_kSave.m_kUnitNames[kSavedUnit.m_hCustomName];
				if(pkUnitName != NULL)
				{
					pkGameplayUnit->setName(pkUnitName->m_szText);
				}
			}
		}
	}
}

const CvCity* GetCity(const PlayerTypes ePlayer, const CvPlot* pkPlot)
{
	if(pkPlot != NULL)
	{
		const CvCity* pkCity = pkPlot->getPlotCity();
		if(pkCity != NULL && pkCity->getOwner() == ePlayer)
			return pkCity;
	}

	return NULL;
}

const CvCity* FindClosestCity(const PlayerTypes ePlayer, const CvPlot& kPlot)
{
	{
		const CvCity* pkPlotCity = GetCity(ePlayer, &kPlot);
		if(pkPlotCity != NULL)
			return pkPlotCity;
	}

	const CvMap& kMap = GC.getMap();

	const int iPlotX = kPlot.getX();
	const int iPlotY = kPlot.getY();

	const int iMapHeight = kMap.getGridHeight();
	const int iMapWidth  = kMap.getGridWidth();

	const bool bWorldWrap = kMap.isWrapX();

	// Do a search radiating from the search plot
	for(int iDist = 1; iDist < iMapHeight || iDist < iMapWidth; ++iDist)
	{
		// Center Row
		if(iPlotX - iDist >= 0)
		{
			const CvPlot* pkTestPlot = kMap.plot(iPlotX - iDist, iPlotY);
			const CvCity* pkCity = GetCity(ePlayer, pkTestPlot);
			if(pkCity)
				return pkCity;
		}
		else if(bWorldWrap)
		{
			int iX = iPlotX - iDist;
			while(iX < 0)
				iX += iMapWidth;

			const CvPlot* pkTestPlot = kMap.plot(iX, iPlotY);
			const CvCity* pkCity = GetCity(ePlayer, pkTestPlot);
			if(pkCity)
				return pkCity;
		}

		if(iPlotX + iDist < iMapWidth)
		{
			const CvPlot* pkTestPlot = kMap.plot(iPlotX + iDist, iPlotY);
			const CvCity* pkCity = GetCity(ePlayer, pkTestPlot);
			if(pkCity)
				return pkCity;
		}
		else if(bWorldWrap)
		{
			int iX = iPlotX + iDist;
			while(iX >= iMapWidth)
				iX -= iMapWidth;

			const CvPlot* pkTestPlot = kMap.plot(iX, iPlotY);
			const CvCity* pkCity = GetCity(ePlayer, pkTestPlot);
			if(pkCity)
				return pkCity;
		}

		// Top and Bottom Rows
		const int iRowOffset = (iPlotY % 2 == 0)? 0 : 1;
		for(int iRow = 1; iRow < iDist; ++iRow)
		{
			const int iRowWidth = (iDist * 2) - (iRow - 1);

			{
				// Left-most plot in the current row
				int iX = iPlotX - (iRowWidth / 2);
				if(iRow % 2 == 1)
					iX += iRowOffset;

				if(iX < 0)
				{
					if(bWorldWrap)
						do
						{
							iX += iMapWidth;
						}
						while(iX < 0);
				}

				if(iX >= 0)
				{
					if(iPlotY - iRow >= 0)
					{
						const CvPlot* pkTestPlot = kMap.plot(iX, iPlotY - iRow);
						const CvCity* pkCity = GetCity(ePlayer, pkTestPlot);
						if(pkCity)
							return pkCity;
					}

					if(iPlotY + iRow < iMapHeight)
					{
						const CvPlot* pkTestPlot = kMap.plot(iX, iPlotY + iRow);
						const CvCity* pkCity = GetCity(ePlayer, pkTestPlot);
						if(pkCity)
							return pkCity;
					}
				}
			}

			{
				// Right-most plot in the current row
				int iX = iPlotX + (iRowWidth / 2) - 1;
				if(iRow % 2 == 1)
					iX += iRowOffset;

				if(iX >= iMapWidth)
				{
					if(bWorldWrap)
						do
						{
							iX -= iMapWidth;
						}
						while(iX >= iMapWidth);
				}

				if(iX < iMapWidth)
				{
					if(iPlotY - iRow >= 0)
					{
						const CvPlot* pkTestPlot = kMap.plot(iX, iPlotY - iRow);
						const CvCity* pkCity = GetCity(ePlayer, pkTestPlot);
						if(pkCity)
							return pkCity;
					}

					if(iPlotY + iRow < iMapHeight)
					{
						const CvPlot* pkTestPlot = kMap.plot(iX, iPlotY + iRow);
						const CvCity* pkCity = GetCity(ePlayer, pkTestPlot);
						if(pkCity)
							return pkCity;
					}
				}
			}
		}

		// Top-most and Bottom-most rows
		{
			const int iRowWidth = iDist + 1;
			for(int iPlot = 0; iPlot < iRowWidth; ++iPlot)
			{
				int iX = iPlotX + iPlot - (iRowWidth / 2);
				if(iDist % 2 == 1)
					iX += iRowOffset;

				if(iX < 0)
				{
					if(!bWorldWrap)
						continue;

					do
					{
						iX += iMapWidth;
					}
					while(iX < 0);
				}
				else if(iX >= iMapWidth)
				{
					if(!bWorldWrap)
						continue;

					do
					{
						iX -= iMapWidth;
					}
					while(iX >= iMapWidth);
				}

				if(iPlotY - iDist >= 0)
				{
					const CvPlot* pkTestPlot = kMap.plot(iX, iPlotY - iDist);
					const CvCity* pkCity = GetCity(ePlayer, pkTestPlot);
					if(pkCity)
						return pkCity;
				}

				if(iPlotY + iDist < iMapHeight)
				{
					const CvPlot* pkTestPlot = kMap.plot(iX, iPlotY + iDist);
					const CvCity* pkCity = GetCity(ePlayer, pkTestPlot);
					if(pkCity)
						return pkCity;
				}
			}
		}
	}

	return NULL;
}

bool CvWorldBuilderMapLoader::InitMap()
{
	CvMap& kMap = GC.getMap();

	ASSERT(
	    sg_kSave.GetWidth() == kMap.getGridWidth() &&
	    sg_kSave.GetHeight() == kMap.getGridHeight(),
	    "Save wrong size");

	OutputDebugStringA("Setting up players...\n");

	const uint uiPlayerCount = std::min(sg_kSave.GetPlayerCount(), (byte)MAX_CIV_PLAYERS);
	for(uint i = 0; i < uiPlayerCount; ++i)
	{
		const PlayerTypes ePlayer = (PlayerTypes)i;
		CvPlayer& kGameplayPlayer = GET_PLAYER(ePlayer);
		const VpWorldBuilderMap::Player& kSavedPlayer = sg_kSave.GetPlayer(i);

		if(kSavedPlayer.m_uiStartX < sg_kSave.GetWidth() &&
		        kSavedPlayer.m_uiStartY < sg_kSave.GetHeight())
		{
			CvPlot* pkStartingPlot = kMap.plot(kSavedPlayer.m_uiStartX, kSavedPlayer.m_uiStartY);
			kGameplayPlayer.setStartingPlot(pkStartingPlot);
		}
	}

	const uint uiCityStateCount = std::min(sg_kSave.GetCityStateCount(), (byte)MAX_MINOR_CIVS);
	for(uint i = 0; i < uiCityStateCount; ++i)
	{
		const PlayerTypes ePlayer = (PlayerTypes)(i + MAX_MAJOR_CIVS);
		CvPlayer& kGameplayPlayer = GET_PLAYER(ePlayer);
		const VpWorldBuilderMap::Player& kSavedPlayer = sg_kSave.GetCityState(i);

		if(kSavedPlayer.m_uiStartX < sg_kSave.GetWidth() &&
		        kSavedPlayer.m_uiStartY < sg_kSave.GetHeight())
		{
			CvPlot* pkStartingPlot = kMap.plot(kSavedPlayer.m_uiStartX, kSavedPlayer.m_uiStartY);
			kGameplayPlayer.setStartingPlot(pkStartingPlot);
		}
	}

	const uint uiTeamCount = std::min(sg_kSave.GetTeamCount(), (byte)MAX_TEAMS);

	// HACK: Call SetInitialItems early.  It has to be called later too :_(
	// This is because of what is essentially a circular dependency.  Techs
	// need to be initialized before units are created (for the embarkation
	// promotion among other things).  However, units must be created before
	// CvGame sets up the initial player state otherwise a scenario player may
	// be given starting units they don't need and shouldn't have.  Unfortunately
	// this also does stuff like reset starting techs.  Therefore SetInitialItems
	// must be called AGAIN to put the player state back to where it should be.
	// This second call is done from CvInitMgr::GameCoreNew.  You may be tempted to
	// remove this hack but be very careful if you do and test thoroughly with scenario saves.
	SetInitialItems(true);

	vector<CvPlayer*> kMajorCivs;
	vector<CvPlayer*> kMinorCivs;
	for(uint i = 0; i < MAX_CIV_PLAYERS; ++i)
	{
		PlayerTypes ePlayer = PlayerTypes(i);
		CvPlayer& kPlayer = GET_PLAYER(ePlayer);
		if(kPlayer.isAlive() && kPlayer.getStartingPlot() == NULL)
		{
			if(kPlayer.isMinorCiv())
				kMinorCivs.push_back(&kPlayer);
			else
				kMajorCivs.push_back(&kPlayer);
		}
	}

	uint uiMajorCivsPlaced = 0;
	uint uiMinorCivsPlaced = 0;

	OutputDebugStringA("Setting up map...\n");
	uint uiPlotCount = sg_kSave.GetWidth() * sg_kSave.GetHeight();
	for(uint i = 0; i < uiPlotCount; ++i)
	{
		const VpWorldBuilderMap::PlotMapData& kPlotData = sg_kSave.GetPlotData(i);
		CvPlot* pkPlot = kMap.plotByIndex(i);
		ASSERT(pkPlot, "Missing CvPlot for this location");
		if(pkPlot == NULL)
			continue;

		pkPlot->setTerrainType((TerrainTypes)kPlotData.GetTerrainType(), false, false);

		VpWorldBuilderMap::PlotMapData::PlotHeight ePlotHeight = kPlotData.GetPlotHeight();
		if(ePlotHeight != VpWorldBuilderMap::PlotMapData::FLAT_TERRAIN)
		{
			if(ePlotHeight == VpWorldBuilderMap::PlotMapData::HILLS)
				pkPlot->setPlotType(PLOT_HILLS);
			else
				pkPlot->setPlotType(PLOT_MOUNTAIN);
		}

		if(kPlotData.GetResourceType() != VpWorldBuilderMap::PlotMapData::InvalidResource)
		{
			int iResourceAmount = kPlotData.GetResourceAmount();
			if(iResourceAmount <= 0)
				iResourceAmount = 1;

			pkPlot->setResourceType((ResourceTypes)kPlotData.GetResourceType(), iResourceAmount, true);
		}

		if(kPlotData.GetFeatureType() != VpWorldBuilderMap::PlotMapData::InvalidFeature)
			pkPlot->setFeatureType((FeatureTypes)kPlotData.GetFeatureType());

		if(kPlotData.GetFlag(VpWorldBuilderMap::PlotMapData::START_POS_MAJOR))
		{
			if(uiMajorCivsPlaced < kMajorCivs.size())
			{
				kMajorCivs[uiMajorCivsPlaced]->setStartingPlot(pkPlot);
				uiMajorCivsPlaced++;
			}
		}
		else if(kPlotData.GetFlag(VpWorldBuilderMap::PlotMapData::START_POS_MINOR))
		{
			if(uiMinorCivsPlaced < kMinorCivs.size())
			{
				kMinorCivs[uiMinorCivsPlaced]->setStartingPlot(pkPlot);
				uiMinorCivsPlaced++;
			}
		}

		pkPlot->SetContinentType(kPlotData.GetContinentType());
	}

	// Rivers rely on both adjacent plots to be initialized, so these need a second loop
	for(uint i = 0; i < uiPlotCount; ++i)
	{
		const VpWorldBuilderMap::PlotMapData& kPlotData = sg_kSave.GetPlotData(i);
		CvPlot* pkPlot = kMap.plotByIndex(i);

		if(kPlotData.GetFlag(VpWorldBuilderMap::PlotMapData::W_OF_RIVER))
		{
			if(kPlotData.GetFlag(VpWorldBuilderMap::PlotMapData::RIVER_FLOW_S))
				pkPlot->setWOfRiver(true, FLOWDIRECTION_SOUTH);
			else
				pkPlot->setWOfRiver(true, FLOWDIRECTION_NORTH);
		}

		if(kPlotData.GetFlag(VpWorldBuilderMap::PlotMapData::NW_OF_RIVER))
		{
			if(kPlotData.GetFlag(VpWorldBuilderMap::PlotMapData::RIVER_FLOW_NE))
				pkPlot->setNWOfRiver(true, FLOWDIRECTION_NORTHEAST);
			else
				pkPlot->setNWOfRiver(true, FLOWDIRECTION_SOUTHWEST);
		}

		if(kPlotData.GetFlag(VpWorldBuilderMap::PlotMapData::NE_OF_RIVER))
		{
			if(kPlotData.GetFlag(VpWorldBuilderMap::PlotMapData::RIVER_FLOW_NW))
				pkPlot->setNEOfRiver(true, FLOWDIRECTION_NORTHWEST);
			else
				pkPlot->setNEOfRiver(true, FLOWDIRECTION_SOUTHEAST);
		}
	}

	OutputDebugStringA("Calculating Areas...\n");

	kMap.recalculateAreas();
	kMap.updateAdjacency();

	OutputDebugStringA("Adding Scenario Elements...\n");

	// Init Diplomacy
	for(uint uiTeam1 = 0; uiTeam1 < uiTeamCount; ++uiTeam1)
	{
		for(uint uiTeam2 = uiTeam1 + 1; uiTeam2 < uiTeamCount; ++uiTeam2)
		{
			const TeamTypes eTeam1 = (TeamTypes)uiTeam1;
			const TeamTypes eTeam2 = (TeamTypes)uiTeam2;
			CvTeam& kTeam1 = GET_TEAM(eTeam1);
			CvTeam& kTeam2 = GET_TEAM(eTeam2);

			if(sg_kSave.m_kTeamsInContact.Get(uiTeam1, uiTeam2))
			{
				if (!kTeam1.isHasMet(kTeam2.GetID()))
				{
					kTeam1.meet(eTeam2, true);
					if (!kTeam1.isMinorCiv() && kTeam2.isMinorCiv())
					{
						PRECONDITION(kTeam1.getLeaderID() != NO_PLAYER && kTeam2.getLeaderID() != NO_PLAYER);
						GET_PLAYER(kTeam2.getLeaderID()).GetMinorCivAI()->DoFirstContactWithMajor(kTeam1.getLeaderID(), true);
					}
				}
			}

			if(sg_kSave.m_kTeamsAtWar.Get(uiTeam1, uiTeam2))
			{
				kTeam1.setAtWar(eTeam2, true, true);
				kTeam2.setAtWar(eTeam1, true, true);
			}

			if(sg_kSave.m_kTeamsAtPermanentWarOrPeace.Get(uiTeam1, uiTeam2))
			{
				kTeam1.setPermanentWarPeace(eTeam2, true);
				kTeam2.setPermanentWarPeace(eTeam1, true);
			}

			if(sg_kSave.m_kTeamsSharingOpenBorders.Get(uiTeam1, uiTeam2))
			{
				kTeam1.SetAllowsOpenBordersToTeam(eTeam2, true);
				kTeam2.SetAllowsOpenBordersToTeam(eTeam1, true);
			}

			if(sg_kSave.m_kTeamsSharingDefensivePacts.Get(uiTeam1, uiTeam2))
			{
				kTeam1.SetHasDefensivePact(eTeam2, true);
				kTeam2.SetHasDefensivePact(eTeam1, true);
			}
		}
	}

	// Init City State Relationships
	for(uint uiCityState = 0; uiCityState < uiCityStateCount; ++uiCityState)
	{
		const PlayerTypes eCityStatePlayer = GetPlayerType((byte)(uiCityState + VpWorldBuilderMap::MaxPlayers));
		if(eCityStatePlayer != NO_PLAYER)
		{
			CvPlayer& kCityState = GET_PLAYER(eCityStatePlayer);
			CvMinorCivAI* pkAI = kCityState.GetMinorCivAI();
			ASSERT(pkAI, "Cannot set minor civ influence.  Missing CvMinorCivAI.");
			if(pkAI != NULL)
			{
				for(uint uiMajorCiv = 0; uiMajorCiv < uiPlayerCount; ++uiMajorCiv)
				{
					const PlayerTypes eMajorCivPlayer = GetPlayerType((byte)uiMajorCiv);
					if(eMajorCivPlayer != NO_PLAYER)
					{
						pkAI->SetFriendshipWithMajor(eMajorCivPlayer, sg_kSave.m_aiCityStateInfluence[uiMajorCiv][uiCityState]);
					}
				}
			}
		}
	}

	// Scenario elements must come after areas have been calculated
	for(uint i = 0; i < uiPlotCount; ++i)
	{
		const VpWorldBuilderMap::PlotScenarioData& kPlotData = sg_kSave.GetPlotScenarioData(i);
		CvPlot* pkPlot = kMap.plotByIndex(i);
		ASSERT(pkPlot, "Missing CvPlot for this location");
		if(pkPlot == NULL)
			continue;

		const int iPlotX = pkPlot->getX();
		const int iPlotY = pkPlot->getY();

		const byte byNaturalWonder = sg_kSave.GetPlotData(i).GetNaturalWonderType();
		if(byNaturalWonder != VpWorldBuilderMap::PlotMapData::InvalidNaturalWonder)
			pkPlot->setFeatureType((FeatureTypes)byNaturalWonder);

		if(kPlotData.m_byImprovement != VpWorldBuilderMap::PlotScenarioData::InvalidImprovement)
			pkPlot->setImprovementType((ImprovementTypes)kPlotData.m_byImprovement);

		if(kPlotData.m_byRoute != VpWorldBuilderMap::PlotScenarioData::InvalidImprovement)
		{
			RouteTypes eRoute;
			if(kPlotData.m_byRoute == 0)
				eRoute = ROUTE_ROAD;
			else
				eRoute = ROUTE_RAILROAD;

			pkPlot->setRouteType(eRoute);
		}

		const VpWorldBuilderMap::City* pkCity = sg_kSave.m_kCities[kPlotData.m_hCity];
		if(pkCity != NULL)
		{
			SetupCity(*pkCity, iPlotX, iPlotY);
		}

		// Note - All calls to SetupUnit for this plot must come after SetupCity for this plot.
		// This is because of garrisoned units that need the city to be there first.
		for(const VpWorldBuilderMap::Unit* pkUnit = sg_kSave.m_kUnits[kPlotData.m_hUnitStack];
		        pkUnit != NULL;
		        pkUnit = sg_kSave.m_kUnits[pkUnit->m_hStackedUnit])
		{
			SetupUnit(*pkUnit, iPlotX, iPlotY);
		}

		for(uint uiTeam = 0; uiTeam < uiTeamCount; ++uiTeam)
		{
			if(sg_kSave.GetVisibility(iPlotX, iPlotY, uiTeam))
				pkPlot->setRevealed((TeamTypes)uiTeam, true);
		}
	}

	// Set culture.  This must come after all cities have been added.
	for(uint i = 0; i < uiPlotCount; ++i)
	{
		const VpWorldBuilderMap::PlotScenarioData& kPlotData = sg_kSave.GetPlotScenarioData(i);
		CvPlot* pkPlot = kMap.plotByIndex(i);
		ASSERT(pkPlot, "Missing CvPlot for this location");
		if(pkPlot == NULL)
			continue;

		const PlayerTypes eOwner = GetPlayerType(kPlotData.m_byCulture);
		if(eOwner != NO_PLAYER)
		{
			int iCityID = 0;
			const CvCity* pkCity = FindClosestCity(eOwner, *pkPlot);
			if(pkCity)
				iCityID = pkCity->GetID();
			pkPlot->setOwner(eOwner, iCityID);
		}
	}

	OutputDebugStringA("Map Load Success!\n");

	return true;
}

bool CvWorldBuilderMapLoader::Load(const wchar_t* wszFilename)
{
	InitTypeDesc();

	return sg_kSave.Load(wszFilename, sg_kMapTypeDesc) && InitMap();
}

bool CvWorldBuilderMapLoader::Save(const wchar_t* wszFilename, const char* szMapName)
{
	InitTypeDesc();

	CvMap& kMap = GC.getMap();
	sg_kSave.Resize(kMap.getGridWidth(), kMap.getGridHeight());

	// The tool used to load the map file expects a file in proper scenario binary format
	if (!MOD_LOG_MAP_STATE)
	{
		sg_kSave.ClearScenarioData();
	}

	// Set map name
	if(szMapName == NULL)
	{
		sg_kSave.m_sMapName = GetFileTitleUTF8(wszFilename).c_str();
	}
	else
	{
		sg_kSave.m_sMapName = szMapName;
	}

	sg_kSave.m_sMapDescription = "";

	sg_kSave.m_uiFlags = 0;
	sg_kSave.SetFlag(VpWorldBuilderMap::FLAG_WORLD_WRAP, kMap.isWrapX());

	sg_kSave.SetWorldType(kMap.getWorldInfo().GetType());

	uint uiPlotCount = sg_kSave.GetWidth() * sg_kSave.GetHeight();
	for(uint i = 0; i < uiPlotCount; ++i)
	{
		VpWorldBuilderMap::PlotMapData& kPlotData = sg_kSave.GetPlotData(i);
		CvPlot* pkPlot = kMap.plotByIndex(i);
		ASSERT(pkPlot, "Missing CvPlot for this location");
		if(pkPlot == NULL)
			continue;

		kPlotData.SetTerrainType((byte)pkPlot->getTerrainType());

		PlotTypes ePlotType = pkPlot->getPlotType();
		if(ePlotType == PLOT_HILLS)
			kPlotData.SetPlotHeight(VpWorldBuilderMap::PlotMapData::HILLS);
		else if(ePlotType == PLOT_MOUNTAIN)
			kPlotData.SetPlotHeight(VpWorldBuilderMap::PlotMapData::MOUNTAINS);
		else
			kPlotData.SetPlotHeight(VpWorldBuilderMap::
			                        PlotMapData::FLAT_TERRAIN);

		ResourceTypes eResourceType = pkPlot->getResourceType();
		if(eResourceType == NO_RESOURCE)
		{
			kPlotData.SetResourceType(VpWorldBuilderMap::PlotMapData::InvalidResource);
		}
		else
		{
			kPlotData.SetResourceType((byte)eResourceType);
			kPlotData.SetResourceAmount((byte)pkPlot->getNumResource());
		}

		FeatureTypes eFeatureType = pkPlot->getFeatureType();
		if(eFeatureType == NO_FEATURE)
		{
			kPlotData.SetFeatureType(VpWorldBuilderMap::PlotMapData::InvalidFeature);
			kPlotData.SetNaturalWonderType(VpWorldBuilderMap::PlotMapData::InvalidNaturalWonder);
		}
		else
		{
			CvFeatureInfo* pkFeatureInfo = GC.getFeatureInfo(eFeatureType);
			if(pkFeatureInfo != NULL && pkFeatureInfo->IsNaturalWonder(true))
			{
				kPlotData.SetFeatureType(VpWorldBuilderMap::PlotMapData::InvalidFeature);
				kPlotData.SetNaturalWonderType((byte)eFeatureType);
			}
			else
			{
				kPlotData.SetFeatureType((byte)eFeatureType);
				kPlotData.SetNaturalWonderType(VpWorldBuilderMap::PlotMapData::InvalidNaturalWonder);
			}
		}

		if(pkPlot->isWOfRiver())
		{
			kPlotData.SetFlag(VpWorldBuilderMap::PlotMapData::W_OF_RIVER);
			if(pkPlot->getRiverEFlowDirection() == FLOWDIRECTION_SOUTH)
				kPlotData.SetFlag(VpWorldBuilderMap::PlotMapData::RIVER_FLOW_S);
			else
				kPlotData.ClearFlag(VpWorldBuilderMap::PlotMapData::RIVER_FLOW_S);
		}
		else
		{
			kPlotData.ClearFlag(VpWorldBuilderMap::PlotMapData::W_OF_RIVER);
		}

		if(pkPlot->isNWOfRiver())
		{
			kPlotData.SetFlag(VpWorldBuilderMap::PlotMapData::NW_OF_RIVER);
			if(pkPlot->getRiverSEFlowDirection() == FLOWDIRECTION_NORTHEAST)
				kPlotData.SetFlag(VpWorldBuilderMap::PlotMapData::RIVER_FLOW_NE);
			else
				kPlotData.ClearFlag(VpWorldBuilderMap::PlotMapData::RIVER_FLOW_NE);
		}
		else
		{
			kPlotData.ClearFlag(VpWorldBuilderMap::PlotMapData::NW_OF_RIVER);
		}

		if(pkPlot->isNEOfRiver())
		{
			kPlotData.SetFlag(VpWorldBuilderMap::PlotMapData::NE_OF_RIVER);
			if(pkPlot->getRiverSWFlowDirection() == FLOWDIRECTION_NORTHWEST)
				kPlotData.SetFlag(VpWorldBuilderMap::PlotMapData::RIVER_FLOW_NW);
			else
				kPlotData.ClearFlag(VpWorldBuilderMap::PlotMapData::RIVER_FLOW_NW);
		}
		else
		{
			kPlotData.ClearFlag(VpWorldBuilderMap::PlotMapData::NE_OF_RIVER);
		}

		kPlotData.SetContinentType(pkPlot->GetContinentType());
	}

	return sg_kSave.Save(wszFilename, sg_kMapTypeDesc, MOD_LOG_MAP_STATE);
}

// Script access for the post-load utilities. They run in a Lua state the caller provides (IRemoteLuaState); data goes
// to the scripts through functions set as globals for the duration of one command.
namespace
{
	//! Runs function, a global of the script file that was just run. false (with the script's error in the log) if it
	//! is missing or fails.
	bool CallScriptEntryPoint(IRemoteLuaState& kLua, const char* szFunction, const char* szFile)
	{
		char szCommand[512];
		sprintf_s(szCommand, sizeof(szCommand),
			"if type(%s) ~= 'function' then error('Failed to find \"%s\" in %s') end\n%s()",
			szFunction, szFunction, szFile, szFunction);
		return kLua.runCommand(szCommand);
	}

	//! A mod data value as a script value. szEnumMember: the member name of an enum value; NULL (no member) gives nil.
	ScriptValue ModValue(ScriptCall* call, WbModType::FieldType eType, bool bValue, float fValue, const char* szValue, const char* szEnumMember)
	{
		switch(eType)
		{
		case WbModType::TYPE_BOOL:
			return ScriptValue::boolean(bValue);
		case WbModType::TYPE_FLOAT:
			return ScriptValue::number(fValue);
		case WbModType::TYPE_STRING:
			return call->string(szValue);
		case WbModType::TYPE_ENUM:
			return szEnumMember ? call->string(szEnumMember) : ScriptValue::nil();
		default:
			UNREACHABLE(); // This would typically indicate corruption so termination seems reasonable.
		}
	}

	//! The member name of an enum field's value, or NULL
	const char* EnumMember(const WbModType& kType, uint uiField, int iValue)
	{
		const WbModEnum* pkEnum = kType.GetFieldEnumType(uiField);
		return pkEnum != NULL ? pkEnum->GetMember((uint)iValue) : NULL;
	}

	//! The plot fields' names: the columns of VpWbMapModPlotColumn's tables (they must outlive its calls).
	std::vector<const char*> s_aszPlotFields;

	//! VpWbMapModInfo() -> width, height, whether there are plot fields
	int lWbMapModInfo(ScriptCall* call)
	{
		call->pushInteger(sg_kSave.GetWidth());
		call->pushInteger(sg_kSave.GetHeight());
		call->pushBoolean(!s_aszPlotFields.empty());
		return 3;
	}

	//! VpWbMapModGlobals() -> the map's mod data as a record (field name -> value), nil if the map has none
	int lWbMapModGlobals(ScriptCall* call)
	{
		WbModType& kGlobalsDataType = sg_kSave.m_kModData.m_kMapModData;
		const uint uiGlobalsCount = kGlobalsDataType.GetFieldCount();
		if(uiGlobalsCount == 0)
		{
			call->pushValue(ScriptValue::nil());
			return 1;
		}

		WbModDataEntry kEntry = sg_kSave.m_kModData.GetMapDataEntry();
		ScriptCall::Record kGlobals = call->pushCreateRecord(uiGlobalsCount);
		for(uint uiField = 0; uiField < uiGlobalsCount; ++uiField)
		{
			const WbModType::FieldType eType = kGlobalsDataType.GetFieldType(uiField);
			// The enum type is taken from the plot data, as it always was
			const char* szMember = "";
			if(eType == WbModType::TYPE_ENUM)
			{
				const char* szFound = EnumMember(sg_kSave.m_kModData.m_kPlotModData, uiField, kEntry.GetFieldAsInt(uiField));
				if(szFound != NULL)
					szMember = szFound;
			}
			kGlobals.setField(kGlobalsDataType.GetFieldName(uiField), ModValue(call, eType,
				eType == WbModType::TYPE_BOOL && kEntry.GetFieldAsBool(uiField),
				eType == WbModType::TYPE_FLOAT ? kEntry.GetFieldAsFloat(uiField) : 0.0f,
				eType == WbModType::TYPE_STRING ? kEntry.GetFieldAsString(uiField) : NULL,
				szMember));
		}
		return 1;
	}

	//! VpWbMapModPlotColumn(x) -> the mod data of the plots (x, 0..height-1) as a table, one row per plot
	int lWbMapModPlotColumn(ScriptCall* call)
	{
		WbModType& kPlotDataType = sg_kSave.m_kModData.m_kPlotModData;
		const uint uiFieldCount = s_aszPlotFields.size();
		const uint uiMapWidth = sg_kSave.GetWidth();
		const uint uiMapHeight = sg_kSave.GetHeight();
		const int iX = (int)call->argInteger(0);
		if(uiFieldCount == 0 || iX < 0 || (uint)iX >= uiMapWidth)
		{
			call->pushValue(ScriptValue::nil());
			return 1;
		}

		ScriptValue& kTable = call->push();
		call->newTable(kTable, &s_aszPlotFields[0], uiFieldCount, uiMapHeight);
		for(uint y = 0; y < uiMapHeight; ++y)
		{
			ScriptValue* pCells = call->addRow(kTable);
			WbModDataEntry kPlot = sg_kSave.m_kModData.GetPlotDataEntry(iX + y * uiMapWidth);
			for(uint uiField = 0; uiField < uiFieldCount; ++uiField)
			{
				const WbModType::FieldType eType = kPlotDataType.GetFieldType(uiField);
				if(kPlot.IsFieldDefaultValue(uiField))
				{
					const char* szMember = "";
					if(eType == WbModType::TYPE_ENUM)
					{
						const char* szFound = EnumMember(kPlotDataType, uiField, kPlotDataType.GetFieldDefaultAsInt(uiField));
						if(szFound != NULL)
							szMember = szFound;
					}
					pCells[uiField] = ModValue(call, eType,
						eType == WbModType::TYPE_BOOL && kPlotDataType.GetFieldDefaultAsBool(uiField),
						eType == WbModType::TYPE_FLOAT ? kPlotDataType.GetFieldDefaultAsFloat(uiField) : 0.0f,
						eType == WbModType::TYPE_STRING ? kPlotDataType.GetFieldDefaultAsString(uiField) : NULL,
						szMember);
				}
				else
				{
					pCells[uiField] = ModValue(call, eType,
						eType == WbModType::TYPE_BOOL && kPlot.GetFieldAsBool(uiField),
						eType == WbModType::TYPE_FLOAT ? kPlot.GetFieldAsFloat(uiField) : 0.0f,
						eType == WbModType::TYPE_STRING ? kPlot.GetFieldAsString(uiField) : NULL,
						eType == WbModType::TYPE_ENUM ? EnumMember(kPlotDataType, uiField, kPlot.GetFieldAsInt(uiField)) : NULL);
				}
			}
		}
		return 1;
	}
}

bool CvWorldBuilderMapLoader::LoadModData(IRemoteLuaState& kLua)
{
	WbModType& kPlotDataType = sg_kSave.m_kModData.m_kPlotModData;
	s_aszPlotFields.clear();
	for(uint uiField = 0; uiField < kPlotDataType.GetFieldCount(); ++uiField)
		s_aszPlotFields.push_back(kPlotDataType.GetFieldName(uiField));

	kLua.setGlobalFunction("VpWbMapModInfo", &lWbMapModInfo);
	kLua.setGlobalFunction("VpWbMapModGlobals", &lWbMapModGlobals);
	kLua.setGlobalFunction("VpWbMapModPlotColumn", &lWbMapModPlotColumn);

	// MapModData.Plots[x][y] (both from 0) is a table of the plot's fields
	const bool bLoaded = kLua.runCommand(
		"if type(MapModData) ~= 'table' then error('Unable to find mod data table') end\n"
		"local width, height, hasPlots = VpWbMapModInfo()\n"
		"rawset(MapModData, 'Globals', VpWbMapModGlobals())\n"
		"local plots = nil\n"
		"if hasPlots then\n"
		"	plots = {}\n"
		"	for x = 0, width - 1 do\n"
		"		local rows, column = VpWbMapModPlotColumn(x), {}\n"
		"		for y = 0, height - 1 do column[y] = rows[y + 1] end\n"
		"		plots[x] = column\n"
		"	end\n"
		"end\n"
		"rawset(MapModData, 'Plots', plots)");
	ASSERT(bLoaded, "Unable to load the map's mod data");

	kLua.runCommand("VpWbMapModInfo, VpWbMapModGlobals, VpWbMapModPlotColumn = nil, nil, nil");
	s_aszPlotFields.clear();
	return bLoaded;
}



bool CvWorldBuilderMapLoader::RunPostProcessScript(IRemoteLuaState& kLua)
{
	WbModType& kGlobalsDataType = sg_kSave.m_kModData.m_kMapModData;
	const uint uiGlobalsCount = kGlobalsDataType.GetFieldCount();
	if(uiGlobalsCount > 0)
	{
		WbModDataEntry kEntry = sg_kSave.m_kModData.GetMapDataEntry();
		for(uint uiField = 0; uiField < uiGlobalsCount; ++uiField)
		{
			const char* szFieldName = kGlobalsDataType.GetFieldName(uiField);
			if(szFieldName != NULL && strcmp(szFieldName, "PostProcessMapScript") == 0)
			{
				if(kGlobalsDataType.GetFieldType(uiField) == WbModType::TYPE_STRING)
				{
					const char* szLua = kEntry.GetFieldAsString(uiField);
					if(szLua == NULL || strlen(szLua) == 0)
					{
						szLua = kGlobalsDataType.GetFieldDefaultAsString(uiField);
					}

					//1040 == _MAX_PATH * 4
					char szMapScriptPath[1040] = {0};
					const bool bResult = gDLL->GetEvaluatedMapScriptPath(szLua, szMapScriptPath, 1040);
					if(!bResult)
					{
						ASSERT(0, "Failed to find \"PostProcessMap\" in Post Process Map Script.");
					}

					const bool bLoadedMapGenerator = kLua.runScript(szMapScriptPath);
					ASSERT(bLoadedMapGenerator, "Failed to load Post Process Map Script.");
					if(bLoadedMapGenerator)
					{
						const bool bRan = CallScriptEntryPoint(kLua, "PostProcessMap", "the Post Process Map Script");
						ASSERT(bRan, "\"PostProcessMap\" in Post Process Map Script failed.");
					}
				}
			}
		}
	}

	return true;
}

void CvWorldBuilderMapLoader::ValidateTerrain()
{
	CvMap& kMap = GC.getMap();

	TerrainTypes eValidTerrain = NO_TERRAIN;
	const int iNumTerrainTypes = GC.getNumTerrainInfos();
	for(int i = 0; i < iNumTerrainTypes; ++i)
	{
		const TerrainTypes eTerrain = (TerrainTypes)i;
		const CvTerrainInfo* pkTerrain = GC.getTerrainInfo(eTerrain);
		if(pkTerrain != NULL)
		{
			eValidTerrain = eTerrain;
			break;
		}
	}

	PRECONDITION(eValidTerrain != NO_TERRAIN, "Could not find ANY valid terrain types!");

	const int iPlotCount = kMap.getGridWidth() * kMap.getGridHeight();
	for(int i = 0; i < iPlotCount; ++i)
	{
		CvPlot* pkPlot = kMap.plotByIndex(i);
		if(pkPlot != NULL)
		{
			const TerrainTypes eTerrainType = pkPlot->getTerrainType();
			if(eTerrainType < 0 || eTerrainType >= iNumTerrainTypes)
			{
				pkPlot->setTerrainType(eValidTerrain);
			}
			else
			{
				const CvTerrainInfo* pkTerrain = GC.getTerrainInfo(eTerrainType);
				if(pkTerrain == NULL)
					pkPlot->setTerrainType(eValidTerrain);
			}
		}
	}
}

void CvWorldBuilderMapLoader::ValidateCoast()
{
	//FTimer kTimer;
	//kTimer.Start();

	CvMap& kMap = GC.getMap();
	const int iMapWidth = kMap.getGridWidth();
	const int iMapHeight = kMap.getGridHeight();
	const int iNumTerrainTypes = GC.getNumTerrainInfos();
	const TerrainTypes eCoast = (TerrainTypes)GD_INT_GET(SHALLOW_WATER_TERRAIN);

	for(int y = 0; y < iMapHeight; ++y)
		for(int x = 0; x < iMapWidth; ++x)
		{
			CvPlot* pkPlot = kMap.plot(x, y);
			if(pkPlot != NULL)
			{
				const TerrainTypes eTerrainType = pkPlot->getTerrainType();
				if(eTerrainType >= 0 && eTerrainType < iNumTerrainTypes && eTerrainType != eCoast)
				{
					const CvTerrainInfo* pkTerrain = GC.getTerrainInfo(eTerrainType);
					if(pkTerrain != NULL && pkTerrain->isWater() && pkPlot->isAdjacentToLand(false))
					{
						pkPlot->setTerrainType(eCoast);
					}
				}
			}
		}

	//kTimer.Stop();
	//FStringFixedBuffer(sMsg, 64);
	//sMsg.Format("CvWorldBuilderMapLoader::ValidateCoast() took %fs\n", kTimer.m_fTimer);
	//OutputDebugString(sMsg);
}

void CvWorldBuilderMapLoader::ClearResources()
{
	const uint uiPlotCount = sg_kSave.GetPlotCount();
	for(uint i = 0; i < uiPlotCount; ++i)
	{
		VpWorldBuilderMap::PlotMapData& kPlot = sg_kSave.GetPlotData(i);
		kPlot.SetResourceType(VpWorldBuilderMap::PlotMapData::InvalidResource);
	}
}

void CvWorldBuilderMapLoader::ClearGoodies()
{
	const uint uiPlotCount = sg_kSave.GetPlotCount();
	for(uint i = 0; i < uiPlotCount; ++i)
	{
		VpWorldBuilderMap::PlotScenarioData& kPlot = sg_kSave.GetPlotScenarioData(i);
		if(kPlot.m_byImprovement != VpWorldBuilderMap::PlotScenarioData::InvalidImprovement)
		{
			ImprovementTypes eType = (ImprovementTypes)kPlot.m_byImprovement;
			const CvImprovementEntry* pkImprovement = GC.getImprovementInfo(eType);
			if(pkImprovement == NULL || pkImprovement->IsGoody())
				kPlot.m_byImprovement = VpWorldBuilderMap::PlotScenarioData::InvalidImprovement;
		}
	}
}

WorldSizeTypes CvWorldBuilderMapLoader::GetCurrentWorldSizeType()
{
	return GetWorldSizeType(sg_kSave);
}

WorldSizeTypes CvWorldBuilderMapLoader::GetWorldSizeType(const VpWorldBuilderMap& kMap)
{
	WorldSizeTypes eWorldSize = NO_WORLDSIZE;
	const char* szWorldType = kMap.GetWorldType();
	if(szWorldType != NULL)
	{
		Database::Results kWorldSize;
		DB.Execute(kWorldSize, "Select ID from Worlds where Type = ? LIMIT 1");

		kWorldSize.Bind(1, szWorldType);
		if(kWorldSize.Step())
		{
			eWorldSize = (WorldSizeTypes)kWorldSize.GetInt(0);
		}
	}

	if(eWorldSize == NO_WORLDSIZE)
	{
		const int iArea = (int)(kMap.GetWidth() * kMap.GetHeight());
		int iSmallestAreaDifference = 64000; // Arbitrarily large at start

		Database::Results kWorldSizes;
		DB.SelectAll(kWorldSizes, "Worlds");
		while(kWorldSizes.Step())
		{
			CvWorldInfo kInfo;
			kInfo.CacheResult(kWorldSizes);

			int iSizeTypeArea = kInfo.getGridWidth() * kInfo.getGridHeight();
			int iAreaDifference = abs(iArea - iSizeTypeArea);
			if(iAreaDifference < iSmallestAreaDifference)
			{
				iSmallestAreaDifference = iAreaDifference;
				eWorldSize = (WorldSizeTypes)kInfo.GetID();
			}
		}
	}

	return eWorldSize;
}

void CvWorldBuilderMapLoader::ResetPlayerSlots()
{
	for(uint i = 0; i < MAX_CIV_PLAYERS; ++i)
		sg_auiPlayerSlots[i] = i;
}

void CvWorldBuilderMapLoader::MapPlayerToSlot(uint uiPlayer, PlayerTypes ePlayerSlot)
{
	if(uiPlayer < MAX_CIV_PLAYERS && ePlayerSlot >= 0 && ePlayerSlot < MAX_CIV_PLAYERS)
	{
		const uint uiCurrent = sg_auiPlayerSlots[ePlayerSlot];
		if(uiCurrent != uiPlayer)
		{
			PlayerTypes eOldSlot = NO_PLAYER;
			for(uint i = 0; i < MAX_CIV_PLAYERS; ++i)
			{
				if(sg_auiPlayerSlots[i] == uiPlayer)
				{
					eOldSlot = (PlayerTypes)i;
					break;
				}
			}

			sg_auiPlayerSlots[ePlayerSlot] = uiPlayer;

			PRECONDITION(eOldSlot != NO_PLAYER, "Player list has holes in it!");
			if(eOldSlot != NO_PLAYER)
				sg_auiPlayerSlots[eOldSlot] = uiCurrent;
		}
	}
}

PlayerTypes CvWorldBuilderMapLoader::GetMapPlayerSlot(uint uiPlayer)
{
	for(int i = 0; i < MAX_CIV_PLAYERS; ++i)
	{
		if(sg_auiPlayerSlots[i] == uiPlayer)
			return static_cast<PlayerTypes>(i);
	}

	return NO_PLAYER;
}

int CvWorldBuilderMapLoader::GetMapPlayerCount()
{
	return MAX_CIV_PLAYERS;
}

uint CvWorldBuilderMapLoader::PreviewPlayableCivCount(const wchar_t* wszFilename)
{
	return VpWorldBuilderMap::PreviewPlayableCivCount(wszFilename);
}

static VpWorldBuilderMap sg_kTempMap;
static wchar_t sg_wszTempMapName[MAX_PATH] = {0};

bool CheckTempMap(const wchar_t* wszFilename)
{
	ASSERT(wszFilename);

	if(wszFilename && *wszFilename)
	{
		return wcscmp(wszFilename, sg_wszTempMapName) == 0;
	}

	return false;
}

void TempMapLoaded(const wchar_t* wszFilename)
{
	wcscpy_s(sg_wszTempMapName, MAX_PATH, wszFilename);
}

//! Loads a map file into the preview slot, unless it is there already
static bool LoadTempMap(const char* szUTF8MapFile)
{
	wchar_t wszMapFile[MAX_PATH] = {0};
	MultiByteToWideChar(CP_UTF8, 0, szUTF8MapFile ? szUTF8MapFile : "", -1, wszMapFile, MAX_PATH);

	if(CheckTempMap(wszMapFile) || sg_kTempMap.Load(wszMapFile, sg_kMapTypeDesc))
	{
		TempMapLoaded(wszMapFile);
		return true;
	}
	return false;
}

bool CvWorldBuilderMapLoader::GetMapPreview(const char* szUTF8MapFile, CvWorldBuilderMapPreview& kPreview)
{
	if(!LoadTempMap(szUTF8MapFile))
		return false;

	WorldSizeTypes eWorldSize = GetWorldSizeType(sg_kTempMap);

	const char* szDefaultSpeed = sg_kTempMap.GetDefaultGameSpeed();
	GameSpeedTypes eDefaultSpeed = (GameSpeedTypes)GD_INT_GET(STANDARD_GAMESPEED);
	const int iSpeedCount = GC.getNumGameSpeedInfos();
	for(int i = 0; i < iSpeedCount; ++i)
	{
		const GameSpeedTypes eSpeed = (GameSpeedTypes)i;
		const CvGameSpeedInfo* pkSpeed = GC.getGameSpeedInfo(eSpeed);
		if(pkSpeed != NULL && strcmp(pkSpeed->GetType(), szDefaultSpeed) == 0)
		{
			eDefaultSpeed = eSpeed;
			break;
		}
	}

	const char* szStartEra = "";
	for(int i = 0; i < sg_kTempMap.GetPlayerCount(); ++i)
	{
		const VpWorldBuilderMap::Player& kPlayer = sg_kTempMap.GetPlayer(i);
		if(kPlayer.m_bPlayable)
		{
			bool bFound = false;
			for(int iEra = 0; iEra < GC.getNumEraInfos(); ++iEra)
			{
				CvEraInfo* pkEraInfo = GC.getEraInfo((EraTypes)iEra);
				if(pkEraInfo != NULL && strcmp(pkEraInfo->GetType(), kPlayer.m_szEra) == 0)
				{
					szStartEra = pkEraInfo->GetText();
					bFound = true;
					break;
				}
			}

			if(bFound)
				break;
		}
	}

	kPreview.eMapSize = eWorldSize;
	kPreview.szName = sg_kTempMap.getMapName();
	kPreview.szDescription = sg_kTempMap.getMapDescription();
	kPreview.iPlayerCount = sg_kTempMap.GetPlayerCount();
	kPreview.iCityStateCount = sg_kTempMap.GetCityStateCount();
	kPreview.iMaxTurns = sg_kTempMap.GetMaxTurns();
	kPreview.szStartEra = szStartEra;
	kPreview.eDefaultSpeed = eDefaultSpeed;

	const int iVictoryTypes = GC.getNumVictoryInfos();
	kPreview.aszVictoryTypes.clear();
	kPreview.aszVictoryTypes.reserve(iVictoryTypes);
	for(int i = 0; i < iVictoryTypes; ++i)
	{
		const CvVictoryInfo* pkInfo = GC.getVictoryInfo((VictoryTypes)i);
		kPreview.aszVictoryTypes.push_back(pkInfo != NULL ? pkInfo->GetType() : "");
	}
	return true;
}

bool CvWorldBuilderMapLoader::GetMapPlayers(const char* szUTF8MapFile, std::vector<CvWorldBuilderMapPlayer>& aPlayers)
{
	aPlayers.clear();
	if(!LoadTempMap(szUTF8MapFile))
		return false;

	const uint uiPlayerCount = sg_kTempMap.GetPlayerCount();
	const int iCivCount = GC.getNumCivilizationInfos();
	const int iHandicapCount = GC.getNumHandicapInfos();

	aPlayers.reserve(uiPlayerCount);
	for(uint uiPlayer = 0; uiPlayer < uiPlayerCount; ++uiPlayer)
	{
		const VpWorldBuilderMap::Player& kPlayer = sg_kTempMap.GetPlayer(uiPlayer);

		CivilizationTypes eCivType = NO_CIVILIZATION;
		for(int iCiv = 0; iCiv < iCivCount; ++iCiv)
		{
			const CivilizationTypes eCurrentCiv = (CivilizationTypes)iCiv;
			const CvCivilizationInfo* pkCiv = GC.getCivilizationInfo(eCurrentCiv);
			if(pkCiv != NULL && strcmp(pkCiv->GetType(), kPlayer.m_szCivType) == 0)
			{
				eCivType = eCurrentCiv;
				break;
			}
		}

		HandicapTypes eHandicapType = (HandicapTypes)GD_INT_GET(STANDARD_HANDICAP);
		for(int iHandicap = 0; iHandicap < iHandicapCount; ++iHandicap)
		{
			const HandicapTypes eCurrentHandicap = (HandicapTypes)iHandicap;
			const CvHandicapInfo* pkHandicap = GC.getHandicapInfo(eCurrentHandicap);
			if(pkHandicap != NULL && strcmp(pkHandicap->GetType(), kPlayer.m_szHandicap) == 0)
			{
				eHandicapType = eCurrentHandicap;
				break;
			}
		}

		CvWorldBuilderMapPlayer kEntry;
		kEntry.eCivType = eCivType;
		kEntry.bPlayable = kPlayer.m_bPlayable;
		kEntry.eDefaultHandicap = eHandicapType;
		aPlayers.push_back(kEntry);
	}
	return true;
}

void CvWorldBuilderMapLoader::AddRandomItems(IRemoteLuaState& kLua)
{
	const bool bRandomGoodies =
	    sg_kSave.GetFlag(VpWorldBuilderMap::FLAG_RANDOM_GOODIES) ||
	    (sg_kSave.GetFlag(VpWorldBuilderMap::FLAG_OLD_GOODIE_RULES) && !CvPreGame::loadWBScenario());

	const bool bRandomResources = sg_kSave.GetFlag(VpWorldBuilderMap::FLAG_RANDOM_RECOURCES);

	if(bRandomResources || bRandomGoodies)
	{
		const char* szLuaFile = "WorldBuilderRandomItems.lua";
		const bool bLoadedMapGenerator = kLua.runScript(szLuaFile);
		ASSERT(bLoadedMapGenerator, "Failed to load %s", szLuaFile);
		if(bLoadedMapGenerator)
		{
			if(bRandomGoodies)
			{
				const bool bRan = CallScriptEntryPoint(kLua, "AddGoodies", szLuaFile);
				ASSERT(bRan, "\"AddGoodies\" in %s failed", szLuaFile);
			}

			if(bRandomResources)
			{
				const bool bRan = CallScriptEntryPoint(kLua, "AddResourcesForWorldBuilderMap", szLuaFile);
				ASSERT(bRan, "\"AddResourcesForWorldBuilderMap\" in %s failed", szLuaFile);
			}
		}
	}
}

void CvWorldBuilderMapLoader::ScatterResources(IRemoteLuaState& kLua)
{
	const bool bLoadedMapGenerator = kLua.runScript("WorldBuilderRandomItems.lua");
	ASSERT(bLoadedMapGenerator, "Failed to load WorldBuilderRandomItems.lua");
	if(bLoadedMapGenerator)
	{
		const bool bRan = CallScriptEntryPoint(kLua, "AddResourcesForWorldBuilderMap", "WorldBuilderRandomItems.lua");
		ASSERT(bRan, "\"AddResourcesForWorldBuilderMap\" in WorldBuilderRandomItems.lua failed");
	}
}

void CvWorldBuilderMapLoader::ScatterGoodies(IRemoteLuaState& kLua)
{
	const bool bLoadedMapGenerator = kLua.runScript("WorldBuilderRandomItems.lua");
	ASSERT(bLoadedMapGenerator, "Failed to load WorldBuilderRandomItems.lua");
	if(bLoadedMapGenerator)
	{
		const bool bRan = CallScriptEntryPoint(kLua, "AddGoodies", "WorldBuilderRandomItems.lua");
		ASSERT(bRan, "\"AddGoodies\" in WorldBuilderRandomItems.lua failed");
	}
}
