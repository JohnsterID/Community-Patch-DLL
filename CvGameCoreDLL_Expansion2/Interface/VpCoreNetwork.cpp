#include "CvGameCoreDLLPCH.h"
#include "VpCoreImplementations.h"
#include "VpCoreNetwork.h"
#include "CvDiplomacyAI.h"
#include "CvDllNetMessageExt.h"
#include "CvGameCoreUtils.h"
#include "CvPlayer.h"
#include "CvTypes.h"

// INetworkResponses: applies the network commands.

using VpInterface::int32;
using VpInterface::uint32;

namespace
{
	//! Is there a game, and is this a player of it?
	bool canApply(PlayerTypes ePlayer)
	{
		return GC.getGame().isFinalInitialized() && ePlayer >= 0 && ePlayer < MAX_PLAYERS;
	}

	struct NetworkResponses : INetworkResponses
	{
		virtual void responsePlayerOption(int32 player, int32 playerOption, bool value);
		virtual void responsePushMission(int32 player, int32 unitId, int32 mission, int32 data1, int32 data2,
			int32 flags, bool shift);
		virtual void responseSwapUnits(int32 player, int32 unitId, int32 mission, int32 data1, int32 data2,
			int32 flags, bool shift);
		virtual void responseAutoMission(int32 player, int32 unitId);
		virtual void responseDoCommand(int32 player, int32 unitId, int32 command, int32 data1, int32 data2, bool alt);
		virtual void responseRenameUnit(int32 player, int32 unitId, const char* name);
		virtual void responseGiftUnit(int32 player, int32 minor, int32 unitId);
		virtual void responseReturnCivilian(int32 player, bool returnIt, int32 toPlayer, int32 unitId);
		virtual void responseBarbarianRansom(int32 player, int32 optionChosen, int32 unitId);
		virtual void responseDestroyUnit(int32 player, int32 unitId);
		virtual void responseAdvancedStartAction(int32 action, int32 player, int32 x, int32 y, int32 data, bool add);
		virtual void responsePushOrder(int32 player, int32 cityId, int32 order, int32 data, bool alt, bool shift,
			bool ctrl);
		virtual void responsePopOrder(int32 player, int32 cityId, int32 num);
		virtual void responseSwapOrder(int32 player, int32 cityId, int32 num);
		virtual void responsePurchase(int32 player, int32 cityId, int32 unitType, int32 buildingType,
			int32 projectType, int32 purchaseYield);
		virtual void responseDoTask(int32 player, int32 cityId, int32 task, int32 data1, int32 data2, bool option,
			bool alt, bool shift, bool ctrl);
		virtual void responseRenameCity(int32 player, int32 cityId, const char* name);
		virtual void responseCityBuyPlot(int32 player, int32 cityId, int32 x, int32 y);
		virtual void responseSellBuilding(int32 player, int32 cityId, int32 building);
		virtual void responseSetCityAIFocus(int32 player, int32 cityId, int32 focus);
		virtual void responseSetCityAvoidGrowth(int32 player, int32 cityId, bool avoidGrowth);
		virtual void responseUpdateCityCitizens(int32 player, int32 cityId);
		virtual void responseFaithPurchase(int32 player, int32 faithPurchaseType, int32 faithPurchaseIndex);
		virtual void responseLaunch(int32 player, int32 victory);
		virtual void responseResearch(int32 player, int32 tech, int32 discover, int32 playerToStealFrom, bool shift);
		virtual void responseUpdatePolicies(int32 player, bool notPolicyBranch, int32 id, bool value);
		virtual void responseChangeIdeology(int32 player);
		virtual void responseIdeologyChoice(int32 player, int32 branch);
		virtual void responseGreatPersonChoice(int32 player, int32 unit);
		virtual void responseMayaBonusChoice(int32 player, int32 unit);
		virtual void responseFaithGreatPersonChoice(int32 player, int32 unit);
		virtual void responseGoodyChoice(int32 player, int32 plotX, int32 plotY, int32 goody, int32 unitId);
		virtual void responseArchaeologyChoice(int32 player, int32 choice);
		virtual void responseExtendedGame(int32 player);
		virtual void responseFoundPantheon(int32 player, int32 belief);
		virtual void responseFoundReligion(int32 player, int32 religion, const char* name, int32 belief1,
			int32 belief2, int32 belief3, int32 belief4, int32 cityX, int32 cityY);
		virtual void responseEnhanceReligion(int32 player, int32 religion, const char* name, int32 belief1,
			int32 belief2, int32 cityX, int32 cityY);
		virtual void responseMoveSpy(int32 player, int32 spyIndex, int32 targetPlayer, int32 targetCity, bool asDiplomat);
		virtual void responseStageCoup(int32 spyPlayer, int32 spyIndex);
		virtual void responseSetSwappableGreatWork(int32 player, int32 workClass, int32 workIndex);
		virtual void responseSwapGreatWorks(int32 player1, int32 work1, int32 player2, int32 work2);
		virtual void responseMoveGreatWorks(int32 player, int32 city1, int32 buildingClass1, int32 workIndex1,
			int32 city2, int32 buildingClass2, int32 workIndex2);
		virtual void responseMinorPledgeProtection(int32 major, int32 minor, bool protect, bool pledgeNowBroken);
		virtual void responseMinorGiftGold(int32 player, int32 minor, int32 gold);
		virtual void responseMinorGiftTileImprovement(int32 major, int32 minor, int32 plotX, int32 plotY);
		virtual void responseMinorBullyGold(int32 bully, int32 minor, int32 gold);
		virtual void responseMinorBullyUnit(int32 bully, int32 minor, int32 unitType);
		virtual void responseMinorBuyout(int32 major, int32 minor);
		virtual void responseMinorNoUnitSpawning(int32 player, int32 minor, bool value);
		virtual void responseLiberatePlayer(int32 player, int32 liberatedPlayer, int32 cityId);
		virtual void responseLeagueVoteEnact(int32 league, int32 resolutionId, int32 voter, int32 numVotes, int32 choice);
		virtual void responseLeagueVoteRepeal(int32 league, int32 resolutionId, int32 voter, int32 numVotes,
			int32 choice);
		virtual void responseLeagueVoteAbstain(int32 league, int32 voter, int32 numVotes);
		virtual void responseLeagueProposeEnact(int32 league, int32 resolution, int32 proposer, int32 choice);
		virtual void responseLeagueProposeRepeal(int32 league, int32 resolutionId, int32 proposer);
		virtual void responseLeagueEditName(int32 league, int32 player, const char* name);
		virtual void responseFromUIDiploEvent(int32 player, int32 otherPlayer, int32 event, int32 arg1, int32 arg2);
		virtual void responseChangeWar(int32 player, int32 rivalTeam, bool war);
		virtual void responseIgnoreWarning(int32 player, int32 rivalTeam);
		virtual void responseDiploVote(int32 player, int32 votePlayer);
		virtual void responsePlayerDealFinalized(int32 fromPlayer, int32 toPlayer, int32 actBy, bool accepted);
		virtual void sendSyncChecks(int32 objects);
		virtual void getSyncRandomState(SyncRandomState* state) const;
		virtual void setSyncRandomState(const SyncRandomState* state);
		virtual bool checkSyncRandomState(const SyncRandomState* remoteState) const;
	};
}

void NetworkResponses::responsePlayerOption(int32 player, int32 playerOption, bool bValue)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const PlayerOptionTypes eOption = (PlayerOptionTypes)playerOption;

	if (!canApply(ePlayer))
		return;

	GET_PLAYER(ePlayer).setOption(eOption, bValue);
}

void NetworkResponses::responsePushMission(int32 player, int32 iUnitID, int32 mission, int32 iData1,
	int32 iData2, int32 iFlags, bool bShift)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const MissionTypes eMission = (MissionTypes)mission;

	if (!canApply(ePlayer))
		return;

	CvUnit::dispatchingNetMessage(true);

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvUnit* pkUnit = kPlayer.getUnit(iUnitID);

	if(pkUnit != NULL)
	{
		pkUnit->PushMission(eMission, iData1, iData2, iFlags, bShift, true);
	}

	CvUnit::dispatchingNetMessage(false);
}

void NetworkResponses::responseSwapUnits(int32 player, int32 iUnitID, int32 mission, int32 iData1, int32 iData2,
	int32 iFlags, bool bShift)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const MissionTypes eMission = (MissionTypes)mission;

	if (!canApply(ePlayer))
		return;

	CvUnit::dispatchingNetMessage(true);

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvUnit* pkUnit = kPlayer.getUnit(iUnitID);

	if(pkUnit != NULL)
	{
		// Get target plot
		CvMap& kMap = GC.getMap();
		CvPlot* pkTargetPlot = kMap.plot(iData1, iData2);

		if(pkTargetPlot != NULL)
		{
			CvPlot* pkOriginationPlot = pkUnit->plot();

			// Find unit to move out
			for(int iI = 0; iI < pkTargetPlot->getNumUnits(); iI++)
			{
				CvUnit* pkUnit2 = pkTargetPlot->getUnitByIndex(iI);

				if(pkUnit2 && pkUnit2->IsCombatUnit() && pkUnit->IsCombatUnit() && pkUnit->getDomainType()==pkUnit2->getDomainType())
				{
					// Start the swap
					pkUnit->PushMission(CvTypes::getMISSION_MOVE_TO(), iData1, iData2, CvUnit::MOVEFLAG_IGNORE_STACKING_SELF, bShift, true);

					// Move the other unit back out, again splitting if necessary
					pkUnit2->PushMission(CvTypes::getMISSION_MOVE_TO(), pkOriginationPlot->getX(), pkOriginationPlot->getY());
				}
			}
		}
	}
	CvUnit::dispatchingNetMessage(false);
}

void NetworkResponses::responseAutoMission(int32 player, int32 iUnitID)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvUnit* pkUnit = kPlayer.getUnit(iUnitID);
	if(pkUnit)
	{
		pkUnit->AutoMission();
	}
}

void NetworkResponses::responseDoCommand(int32 player, int32 iUnitID, int32 command, int32 iData1, int32 iData2,
	bool bAlt)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const CommandTypes eCommand = (CommandTypes)command;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvUnit* pkUnit = kPlayer.getUnit(iUnitID);

	if(pkUnit != NULL)
	{
		if(bAlt && GC.getCommandInfo(eCommand)->getAll())
		{
			const UnitTypes eUnitType = pkUnit->getUnitType();

			CvUnit* pkLoopUnit = NULL;
			int iLoop = 0;

			for(pkLoopUnit = kPlayer.firstUnit(&iLoop); pkLoopUnit != NULL; pkLoopUnit = kPlayer.nextUnit(&iLoop))
			{
				if(pkLoopUnit->getUnitType() == eUnitType)
				{
					pkLoopUnit->doCommand(eCommand, iData1, iData2);
				}
			}
		}
		else
		{
			pkUnit->doCommand(eCommand, iData1, iData2);
		}
	}
}

void NetworkResponses::responseRenameUnit(int32 player, int32 iUnitID, const char* szName)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvUnit* pkUnit = kPlayer.getUnit(iUnitID);
	if(pkUnit)
	{
		CvString strName = szName;
		pkUnit->setName(strName);
	}
}

void NetworkResponses::responseGiftUnit(int32 player, int32 minor, int32 iUnitID)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const PlayerTypes eMinor = (PlayerTypes)minor;

	if (!canApply(ePlayer))
		return;

	CvUnit* pkUnit = GET_PLAYER(ePlayer).getUnit(iUnitID);
	GET_PLAYER(eMinor).DoDistanceGift(ePlayer, pkUnit);
}

void NetworkResponses::responseReturnCivilian(int32 player, bool bReturn, int32 toPlayer, int32 iUnitID)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const PlayerTypes eToPlayer = (PlayerTypes)toPlayer;

	if (!canApply(ePlayer))
		return;

	GET_PLAYER(ePlayer).DoCivilianReturnLogic(bReturn, eToPlayer, iUnitID);
}

void NetworkResponses::responseBarbarianRansom(int32 player, int32 iOptionChosen, int32 iUnitID)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);

	// Pay ransom
	if (iOptionChosen == 0)
	{
		CvTreasury* pkTreasury = kPlayer.GetTreasury();
		int iTreasuryGold = pkTreasury->GetGold();
		int iNumGold = min(iTreasuryGold, /*100*/ GD_INT_GET(BARBARIAN_UNIT_GOLD_RANSOM));
		pkTreasury->ChangeGold(-iNumGold);
	}
	// Abandon Unit
	else if (iOptionChosen == 1)
	{
		CvUnit* pkUnit = kPlayer.getUnit(iUnitID);
		if (pkUnit)
			pkUnit->kill(true, BARBARIAN_PLAYER);
	}
}

void NetworkResponses::responseDestroyUnit(int32 player, int32 iUnitID)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvUnit* pkUnit = kPlayer.getUnit(iUnitID);

	if(pkUnit)
	{
		pkUnit->kill(true, ePlayer);
	}
}

void NetworkResponses::responseAdvancedStartAction(int32, int32, int32, int32, int32, bool)
{
	// Disabled
}

void NetworkResponses::responsePushOrder(int32 player, int32 iCityID, int32 order, int32 iData, bool bAlt,
	bool bShift, bool bCtrl)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const OrderTypes eOrder = (OrderTypes)order;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvCity* pkCity = kPlayer.getCity(iCityID);
	if(pkCity != NULL)
	{
		pkCity->pushOrder(eOrder, iData, -1, bAlt, bShift, bCtrl);
	}
}

void NetworkResponses::responsePopOrder(int32 player, int32 iCityID, int32 iNum)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvCity* pkCity = kPlayer.getCity(iCityID);
	if(pkCity != NULL)
	{
		pkCity->popOrder(iNum);
	}
}

void NetworkResponses::responseSwapOrder(int32 player, int32 iCityID, int32 iNum)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvCity* pkCity = kPlayer.getCity(iCityID);
	if(pkCity != NULL)
	{
		pkCity->swapOrder(iNum);
	}
}

void NetworkResponses::responsePurchase(int32 player, int32 iCityID, int32 unitType, int32 buildingType,
	int32 projectType, int32 ePurchaseYield)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const UnitTypes eUnitType = (UnitTypes)unitType;
	const BuildingTypes eBuildingType = (BuildingTypes)buildingType;
	const ProjectTypes eProjectType = (ProjectTypes)projectType;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvCity* pkCity = kPlayer.getCity(iCityID);
	if(pkCity && ePurchaseYield >= -1 && ePurchaseYield < NUM_YIELD_TYPES)
	{
		pkCity->PurchaseUnit(eUnitType, static_cast<YieldTypes>(ePurchaseYield));
		pkCity->PurchaseBuilding(eBuildingType, static_cast<YieldTypes>(ePurchaseYield));
		pkCity->PurchaseProject(eProjectType, static_cast<YieldTypes>(ePurchaseYield));
	}
}

void NetworkResponses::responseDoTask(int32 player, int32 iCityID, int32 task, int32 iData1, int32 iData2,
	bool bOption, bool bAlt, bool bShift, bool bCtrl)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const TaskTypes eTask = (TaskTypes)task;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvCity* pkCity = kPlayer.getCity(iCityID);

	if(pkCity != NULL)
	{
		pkCity->doTask(eTask, iData1, iData2, bOption, bAlt, bShift, bCtrl);
	}
}

void NetworkResponses::responseRenameCity(int32 player, int32 iCityID, const char* szName)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvCity* pkCity = kPlayer.getCity(iCityID);
	if(pkCity)
	{
		CvString strName = szName;
		pkCity->setName(strName);
	}
}

void NetworkResponses::responseCityBuyPlot(int32 player, int32 iCityID, int32 iX, int32 iY)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvCity* pkCity = kPlayer.getCity(iCityID);
	if(pkCity != NULL)
	{
		CvPlot* pkPlot = NULL;

		// (-1,-1) means pick a random plot to buy
		if(iX == -1 && iY == -1)
		{
			pkPlot = pkCity->GetNextBuyablePlot(false);
		}
		else
		{
			pkPlot = GC.getMap().plot(iX, iY);
		}

		if(pkPlot != NULL)
		{
			if(pkCity->CanBuyPlot(pkPlot->getX(), pkPlot->getY()))
			{
				pkCity->BuyPlot(pkPlot->getX(), pkPlot->getY());
				if(ePlayer == GC.getGame().getActivePlayer() && gUI->isCityScreenUp())
				{
					gUI->setDirty(CityScreen_DIRTY_BIT, true);
				}
			}
		}
	}
}

void NetworkResponses::responseSellBuilding(int32 player, int32 iCityID, int32 building)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const BuildingTypes eBuilding = (BuildingTypes)building;

	if (!canApply(ePlayer))
		return;

	CvCity* pCity = GET_PLAYER(ePlayer).getCity(iCityID);
	if (pCity)
	{
		pCity->GetCityBuildings()->DoSellBuilding(eBuilding);

		ScriptingEvents.CitySoldBuilding.Hook(ePlayer, iCityID, eBuilding);
	}
}

void NetworkResponses::responseSetCityAIFocus(int32 player, int32 iCityID, int32 focus)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const CityAIFocusTypes eFocus = (CityAIFocusTypes)focus;

	if (!canApply(ePlayer))
		return;

	CvCity* pCity = GET_PLAYER(ePlayer).getCity(iCityID);
	if(pCity != NULL)
	{
		CvCityCitizens* pkCitizens = pCity->GetCityCitizens();
		if(pkCitizens != NULL)
		{
			pkCitizens->SetFocusType(eFocus, true);
		}
	}
}

void NetworkResponses::responseSetCityAvoidGrowth(int32 player, int32 iCityID, bool bAvoidGrowth)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvCity* pCity = GET_PLAYER(ePlayer).getCity(iCityID);
	if(pCity != NULL)
	{
		CvCityCitizens* pkCitizens = pCity->GetCityCitizens();
		if(pkCitizens != NULL)
		{
			pkCitizens->SetForcedAvoidGrowth(bAvoidGrowth, true);
		}
	}
}

void NetworkResponses::responseUpdateCityCitizens(int32 player, int32 iCityID)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvCity* pCity = GET_PLAYER(ePlayer).getCity(iCityID);
	if(NULL != pCity && pCity->GetCityCitizens())
	{
		CvCityCitizens* pkCitizens = pCity->GetCityCitizens();
		if(pkCitizens != NULL)
		{
			pkCitizens->DoVerifyWorkingPlots();
			pkCitizens->DoReallocateCitizens(true,true);
		}
	}
}

void NetworkResponses::responseFaithPurchase(int32 player, int32 faithPurchaseType, int32 iFaithPurchaseIndex)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const FaithPurchaseTypes eFaithPurchaseType = (FaithPurchaseTypes)faithPurchaseType;

	if (!canApply(ePlayer))
		return;

	PRECONDITION(ePlayer != NO_PLAYER, "ePlayer invalid");
	PRECONDITION(eFaithPurchaseType > -1, "Faith Purchase Type invalid");
	PRECONDITION(iFaithPurchaseIndex > -1, "Faith Purchase Index invalid");

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	kPlayer.SetFaithPurchaseType(eFaithPurchaseType);
	kPlayer.SetFaithPurchaseIndex(iFaithPurchaseIndex);
}

void NetworkResponses::responseLaunch(int32 player, int32 victory)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const VictoryTypes eVictory = (VictoryTypes)victory;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvTeam& kTeam = GET_TEAM(kPlayer.getTeam());

	if(kTeam.canLaunch(eVictory))
	{
		kPlayer.launch(eVictory);
	}
}

void NetworkResponses::responseResearch(int32 player, int32 tech, int32 iDiscover, int32 playerToStealFrom,
	bool bShift)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const TechTypes eTech = (TechTypes)tech;
	const PlayerTypes ePlayerToStealFrom = (PlayerTypes)playerToStealFrom;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvTeam& kTeam = GET_TEAM(kPlayer.getTeam());

	// Free tech
	if(iDiscover > 0)
	{
		// Make sure we can research this tech for free
		if(kPlayer.GetPlayerTechs()->CanResearchForFree(eTech))
		{
			kTeam.setHasTech(eTech, true, ePlayer, true, true);

			if(iDiscover > 1)
			{
				if(ePlayer == GC.getGame().getActivePlayer())
				{
					kPlayer.chooseTech(iDiscover - 1);
				}
			}
			kPlayer.SetNumFreeTechs(max(0, iDiscover - 1));
		}
	}
	// Stealing tech
	else if(ePlayerToStealFrom != NO_PLAYER)
	{
		// make sure we can still take a tech
		ASSERT(kPlayer.GetEspionage()->m_aiNumTechsToStealList[ePlayerToStealFrom] > 0, "No techs to steal from player");
		ASSERT(!kPlayer.GetEspionage()->m_aaPlayerStealableTechList[ePlayerToStealFrom].empty(), "No techs to be stolen from this player");
		ASSERT(kPlayer.GetPlayerTechs()->CanResearch(eTech), "Player can't research this technology");
		ASSERT(GET_TEAM(GET_PLAYER(ePlayerToStealFrom).getTeam()).GetTeamTechs()->HasTech(eTech), "ePlayerToStealFrom does not have the requested tech");
		if (kPlayer.GetEspionage()->m_aiNumTechsToStealList[ePlayerToStealFrom] > 0)
		{
			kTeam.setHasTech(eTech, true, ePlayer, true, true);
			kPlayer.GetEspionage()->m_aiNumTechsToStealList[ePlayerToStealFrom]--;
		}
	}
	// Normal tech
	else
	{
		CvPlayerTechs* pPlayerTechs = kPlayer.GetPlayerTechs();
		CvTeamTechs* pTeamTechs = kTeam.GetTeamTechs();

		if(eTech == NO_TECH)
		{
			kPlayer.clearResearchQueue();
		}
		else if(pPlayerTechs->CanEverResearch(eTech))
		{
			if((pTeamTechs->HasTech(eTech) || pPlayerTechs->IsResearchingTech(eTech)) && !bShift)
			{
				kPlayer.clearResearchQueue();
			}

			kPlayer.pushResearch(eTech, !bShift);
		}
	}
}

void NetworkResponses::responseUpdatePolicies(int32 player, bool bNOTPolicyBranch, int32 iPolicyID, bool bValue)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);

	// Policy Update
	if(bNOTPolicyBranch)
	{
		const PolicyTypes ePolicy = static_cast<PolicyTypes>(iPolicyID);
		if(bValue)
		{
			kPlayer.doAdoptPolicy(ePolicy);
		}
		else
		{
			kPlayer.setHasPolicy(ePolicy, bValue);

			kPlayer.CalculateNetHappiness();
		}
	}
	// Policy Branch Update
	else
	{
		const PolicyBranchTypes eBranch = static_cast<PolicyBranchTypes>(iPolicyID);
		CvPlayerPolicies* pPlayerPolicies = kPlayer.GetPlayerPolicies();

		// If Branch was blocked by another branch, then unblock this one - this may be the only thing this NetMessage does
		if(pPlayerPolicies->IsPolicyBranchBlocked(eBranch))
		{
			// Can't switch to a Branch that's still locked. DoUnlockPolicyBranch below will handle this for us
			if(pPlayerPolicies->IsPolicyBranchUnlocked(eBranch))
			{
				//pPlayerPolicies->ChangePolicyBranchBlockedCount(eBranch, -1);
				pPlayerPolicies->DoSwitchToPolicyBranch(eBranch);
			}
		}

		// Unlock the branch if it hasn't been already
		if(!pPlayerPolicies->IsPolicyBranchUnlocked(eBranch))
		{
			pPlayerPolicies->DoUnlockPolicyBranch(eBranch);
		}
	}
}

void NetworkResponses::responseChangeIdeology(int32 player)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	PRECONDITION(ePlayer != NO_PLAYER, "ePlayer invalid");

	// is this player alive
	CvPlayer &kPlayer = GET_PLAYER(ePlayer);
	if (kPlayer.isAlive())
	{
		PolicyBranchTypes ePreferredIdeology = kPlayer.GetCulture()->GetPublicOpinionPreferredIdeology();
		kPlayer.SetAnarchyNumTurns(/*2 in CP, 3 in VP*/ GD_INT_GET(SWITCH_POLICY_BRANCHES_ANARCHY_TURNS));
		kPlayer.GetPlayerPolicies()->DoSwitchIdeologies(ePreferredIdeology);
	}
}

void NetworkResponses::responseIdeologyChoice(int32 player, int32 branch)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const PolicyBranchTypes eChoice = (PolicyBranchTypes)branch;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	kPlayer.GetPlayerPolicies()->SetPolicyBranchUnlocked(eChoice, true, false);
}

void NetworkResponses::responseGreatPersonChoice(int32 player, int32 unit)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const UnitTypes eGreatPersonUnit = (UnitTypes)unit;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvCity* pCity = kPlayer.GetGreatPersonSpawnCity(eGreatPersonUnit);
	if(pCity)
	{
		pCity->GetCityCitizens()->DoSpawnGreatPerson(eGreatPersonUnit, true, false, MOD_GLOBAL_TRULY_FREE_GP);
	}
	kPlayer.ChangeNumFreeGreatPeople(-1);
}

void NetworkResponses::responseMayaBonusChoice(int32 player, int32 unit)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const UnitTypes eGreatPersonUnit = (UnitTypes)unit;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvCity* pCity = kPlayer.GetGreatPersonSpawnCity(eGreatPersonUnit);
	if(pCity)
	{
		pCity->GetCityCitizens()->DoSpawnGreatPerson(eGreatPersonUnit, true, false, MOD_GLOBAL_TRULY_FREE_GP);
	}
	kPlayer.ChangeNumMayaBoosts(-1);
	kPlayer.GetPlayerTraits()->SetUnitBaktun(eGreatPersonUnit);
}

void NetworkResponses::responseFaithGreatPersonChoice(int32 player, int32 unit)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const UnitTypes eGreatPersonUnit = (UnitTypes)unit;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvCity* pCity = kPlayer.GetGreatPersonSpawnCity(eGreatPersonUnit);
	if(pCity)
	{
		pCity->GetCityCitizens()->DoSpawnGreatPerson(eGreatPersonUnit, true, true, false);
	}
	kPlayer.ChangeNumFaithGreatPeople(-1);
}

void NetworkResponses::responseGoodyChoice(int32 player, int32 iPlotX, int32 iPlotY, int32 goody, int32 iUnitID)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const GoodyTypes eGoody = (GoodyTypes)goody;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvPlot* pPlot = GC.getMap().plot(iPlotX, iPlotY);
	CvUnit* pUnit = kPlayer.getUnit(iUnitID);
	kPlayer.receiveGoody(pPlot, eGoody, pUnit);
}

void NetworkResponses::responseArchaeologyChoice(int32 player, int32 choice)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const ArchaeologyChoiceType eChoice = (ArchaeologyChoiceType)choice;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	kPlayer.GetCulture()->DoArchaeologyChoice(eChoice);
}

void NetworkResponses::responseExtendedGame(int32 player)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	GET_PLAYER(ePlayer).makeExtendedGame();
}

void NetworkResponses::responseFoundPantheon(int32 player, int32 belief)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const BeliefTypes eBelief = (BeliefTypes)belief;

	if (!canApply(ePlayer))
		return;

	CvGame& kGame(GC.getGame());
	CvGameReligions* pkGameReligions(kGame.GetGameReligions());
	CvBeliefXMLEntries* pkBeliefs = GC.GetGameBeliefs();
	CvBeliefEntry* pEntry = pkBeliefs->GetEntry((int)eBelief);

	// Pantheon belief, or adding one through Reformation?
	if (pEntry && ePlayer != NO_PLAYER)
	{
		if (pEntry->IsPantheonBelief())
		{
			CvGameReligions::FOUNDING_RESULT eResult = pkGameReligions->CanCreatePantheon(ePlayer, true);
			if(eResult == CvGameReligions::FOUNDING_OK)
			{
				if(pkGameReligions->IsPantheonBeliefAvailable(eBelief, ePlayer))
				{
					pkGameReligions->FoundPantheon(ePlayer, eBelief);
				}
				else
				{
					CvGameReligions::NotifyPlayer(ePlayer, CvGameReligions::FOUNDING_BELIEF_IN_USE);
				}
			}
			else
			{
				CvGameReligions::NotifyPlayer(ePlayer, eResult);
			}
		}
		else if (pEntry->IsReformationBelief())
		{
			CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
			if (!pkGameReligions->HasAddedReformationBelief(ePlayer) && kPlayer.GetReligions()->OwnsReligion())
			{
				ReligionTypes eReligion = kPlayer.GetReligions()->GetOwnedReligion();
				pkGameReligions->AddReformationBelief(ePlayer, eReligion, eBelief);
			}
		}
	}
}

void NetworkResponses::responseFoundReligion(int32 player, int32 religion, const char* szCustomName,
	int32 belief1, int32 belief2, int32 belief3, int32 belief4, int32 iCityX, int32 iCityY)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const ReligionTypes eReligion = (ReligionTypes)religion;
	const BeliefTypes eBelief1 = (BeliefTypes)belief1;
	const BeliefTypes eBelief2 = (BeliefTypes)belief2;
	const BeliefTypes eBelief3 = (BeliefTypes)belief3;
	const BeliefTypes eBelief4 = (BeliefTypes)belief4;

	if (!canApply(ePlayer))
		return;

	CvGame& kGame(GC.getGame());
	CvGameReligions* pkGameReligions(kGame.GetGameReligions());

	CvCity* pkCity = GC.getMap().plot(iCityX, iCityY)->getPlotCity();
	if(pkCity && ePlayer != NO_PLAYER)
	{
		CvGameReligions::FOUNDING_RESULT eResult = pkGameReligions->CanFoundReligion(ePlayer, eReligion, szCustomName, eBelief1, eBelief2, eBelief3, eBelief4, pkCity);
		if(eResult == CvGameReligions::FOUNDING_OK)
			pkGameReligions->FoundReligion(ePlayer, eReligion, szCustomName, eBelief1, eBelief2, eBelief3, eBelief4, pkCity);
		else
		{
			CvGameReligions::NotifyPlayer(ePlayer, eResult);
			// We don't want them to lose the opportunity to found the religion, and the Great Prophet is already gone so just repost the notification
			// If someone beat them to the last religion, well... tough luck.
			CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
			if(kPlayer.isHuman(ISHUMAN_AI_RELIGION_CHOICE) && eResult != CvGameReligions::FOUNDING_NO_RELIGIONS_AVAILABLE)
			{
				CvNotifications* pNotifications = kPlayer.GetNotifications();
				if(pNotifications)
				{
					CvString strBuffer = GetLocalizedText("TXT_KEY_NOTIFICATION_FOUND_RELIGION");
					CvString strSummary = GetLocalizedText("TXT_KEY_NOTIFICATION_SUMMARY_FOUND_RELIGION");
					pNotifications->Add(NOTIFICATION_FOUND_RELIGION, strBuffer, strSummary, iCityX, iCityY, eReligion, pkCity->GetID());
				}
				kPlayer.GetReligions()->SetFoundingReligionCityID(pkCity->GetID());
			}
		}
	}
}

void NetworkResponses::responseEnhanceReligion(int32 player, int32 religion, const char* szCustomName,
	int32 belief1, int32 belief2, int32 iCityX, int32 iCityY)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const ReligionTypes eReligion = (ReligionTypes)religion;
	const BeliefTypes eBelief1 = (BeliefTypes)belief1;
	const BeliefTypes eBelief2 = (BeliefTypes)belief2;

	if (!canApply(ePlayer))
		return;

	CvGame& kGame(GC.getGame());
	CvGameReligions* pkGameReligions(kGame.GetGameReligions());

	CvGameReligions::FOUNDING_RESULT eResult = pkGameReligions->CanEnhanceReligion(ePlayer, eReligion, eBelief1, eBelief2);
	if(eResult == CvGameReligions::FOUNDING_OK)
		pkGameReligions->EnhanceReligion(ePlayer, eReligion, eBelief1, eBelief2);
	else
	{
		CvGameReligions::NotifyPlayer(ePlayer, eResult);
		// We don't want them to lose the opportunity to enhance the religion, and the Great Prophet is already gone so just repost the notification
		CvCity* pkCity = GC.getMap().plot(iCityX, iCityY)->getPlotCity();
		CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
		if(kPlayer.isHuman(ISHUMAN_AI_RELIGION_CHOICE) && eResult != CvGameReligions::FOUNDING_NO_RELIGIONS_AVAILABLE && pkCity)
		{
			CvNotifications* pNotifications = kPlayer.GetNotifications();
			if(pNotifications)
			{
				CvString strBuffer = GetLocalizedText("TXT_KEY_NOTIFICATION_ENHANCE_RELIGION");
				CvString strSummary = GetLocalizedText("TXT_KEY_NOTIFICATION_SUMMARY_ENHANCE_RELIGION");
				pNotifications->Add(NOTIFICATION_ENHANCE_RELIGION, strBuffer, strSummary, iCityX, iCityY, eReligion, pkCity->GetID());
			}
			kPlayer.GetReligions()->SetFoundingReligionCityID(pkCity->GetID());
		}
	}
}

void NetworkResponses::responseMoveSpy(int32 player, int32 iSpyIndex, int32 iTargetPlayer, int32 iTargetCity,
	bool bAsDiplomat)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvPlayerEspionage* pPlayerEspionage = kPlayer.GetEspionage();

	if(pPlayerEspionage)
	{
		if(iTargetCity == -1)
		{
			pPlayerEspionage->ExtractSpyFromCity(iSpyIndex);
			gUI->setDirty(EspionageScreen_DIRTY_BIT, true);
		}
		else
		{
			ASSERT(iTargetPlayer != -1, "iTargetPlayer is -1");
			if(iTargetPlayer != -1)
			{
				PlayerTypes eTargetPlayer = (PlayerTypes)iTargetPlayer;
				CvCity* pCity = GET_PLAYER(eTargetPlayer).getCity(iTargetCity);
				ASSERT(pCity, "pCity is null");
				if(pCity)
				{
					pPlayerEspionage->MoveSpyTo(pCity, iSpyIndex, bAsDiplomat);
					gUI->setDirty(EspionageScreen_DIRTY_BIT, true);
				}
			}
		}
	}
}

void NetworkResponses::responseStageCoup(int32 spyPlayer, int32 iSpyIndex)
{
	const PlayerTypes eSpyPlayer = (PlayerTypes)spyPlayer;

	if (!canApply(eSpyPlayer))
		return;

	PRECONDITION(eSpyPlayer != NO_PLAYER, "eSpyPlayer invalid");
	ASSERT(iSpyIndex >= 0, "iSpyIndex invalid");

	CvPlayerAI& kPlayer = GET_PLAYER(eSpyPlayer);
	CvPlayerEspionage* pPlayerEspionage = kPlayer.GetEspionage();

	ASSERT(pPlayerEspionage, "pPlayerEspionage is null");
	if(pPlayerEspionage)
	{
		pPlayerEspionage->AttemptCoup(iSpyIndex);
	}
}

void NetworkResponses::responseSetSwappableGreatWork(int32 player, int32 iWorkClass, int32 iWorkIndex)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;
	
	// is this player alive
	if (GET_PLAYER(ePlayer).isAlive())
	{
		GET_PLAYER(ePlayer).GetCulture()->SetSwappableGreatWork((GreatWorkClass)iWorkClass, iWorkIndex);
	}
}

void NetworkResponses::responseSwapGreatWorks(int32 player1, int32 iWorkIndex1, int32 player2, int32 iWorkIndex2)
{
	const PlayerTypes ePlayer1 = (PlayerTypes)player1;
	const PlayerTypes ePlayer2 = (PlayerTypes)player2;

	if (!canApply(ePlayer1) || !canApply(ePlayer2))
		return;
	GC.getGame().GetGameCulture()->SwapGreatWorks(ePlayer1, iWorkIndex1, ePlayer2, iWorkIndex2);
}

void NetworkResponses::responseMoveGreatWorks(int32 player, int32 iCity1, int32 iBuildingClass1,
	int32 iWorkIndex1, int32 iCity2, int32 iBuildingClass2, int32 iWorkIndex2)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!GC.getGame().isFinalInitialized())
		return;

	// hijacks message for MP events since it has a few args and is sent to everyone
	// also handles DoMinorBullyAnnex, DoMinorBuyout
	if (NetMessageExt::Process::ResponseMoveGreatWorks(ePlayer, iCity1, iBuildingClass1, iWorkIndex1, iCity2, iBuildingClass2, iWorkIndex2))
		return;

	if (!canApply(ePlayer))
		return;

	GC.getGame().GetGameCulture()->MoveGreatWorks(ePlayer, iCity1, iBuildingClass1, iWorkIndex1, iCity2, iBuildingClass2, iWorkIndex2);
}

void NetworkResponses::responseMinorPledgeProtection(int32 major, int32 minor, bool bValue, bool bPledgeNowBroken)
{
	const PlayerTypes ePlayer = (PlayerTypes)major;
	const PlayerTypes eMinor = (PlayerTypes)minor;

	if (!canApply(ePlayer))
		return;

	GET_PLAYER(eMinor).GetMinorCivAI()->DoChangeProtectionFromMajor(ePlayer, bValue, bPledgeNowBroken, true);
}

void NetworkResponses::responseMinorGiftGold(int32 player, int32 minor, int32 iGold)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const PlayerTypes eMinor = (PlayerTypes)minor;

	if (!canApply(ePlayer))
		return;

	// Enough Gold?
	if(GET_PLAYER(ePlayer).GetTreasury()->GetGold() >= iGold)
	{
		GET_PLAYER(eMinor).GetMinorCivAI()->DoGoldGiftFromMajor(ePlayer, iGold);
	}
}

void NetworkResponses::responseMinorGiftTileImprovement(int32 major, int32 minor, int32 iPlotX, int32 iPlotY)
{
	const PlayerTypes eMajor = (PlayerTypes)major;
	const PlayerTypes eMinor = (PlayerTypes)minor;

	if (!canApply(eMajor) || !canApply(eMinor))
		return;

	GET_PLAYER(eMinor).GetMinorCivAI()->DoTileImprovementGiftFromMajor(eMajor, iPlotX, iPlotY);
}

void NetworkResponses::responseMinorBullyGold(int32 bully, int32 minor, int32 iGold)
{
	const PlayerTypes ePlayer = (PlayerTypes)bully;
	const PlayerTypes eMinor = (PlayerTypes)minor;

	if (!canApply(ePlayer))
		return;

	GET_PLAYER(eMinor).GetMinorCivAI()->DoMajorBullyGold(ePlayer, iGold);
}

void NetworkResponses::responseMinorBullyUnit(int32 bully, int32 minor, int32 unitType)
{
	const PlayerTypes ePlayer = (PlayerTypes)bully;
	const PlayerTypes eMinor = (PlayerTypes)minor;
	const UnitTypes eUnitType = (UnitTypes)unitType;

	if (!canApply(ePlayer))
		return;

	GET_PLAYER(eMinor).GetMinorCivAI()->DoMajorBullyUnit(ePlayer, eUnitType);
}

void NetworkResponses::responseMinorBuyout(int32 major, int32 minor)
{
	const PlayerTypes eMajor = (PlayerTypes)major;
	const PlayerTypes eMinor = (PlayerTypes)minor;

	if (!canApply(eMajor) || !canApply(eMinor))
		return;

	GET_PLAYER(eMinor).GetMinorCivAI()->DoBuyout(eMajor);
}

void NetworkResponses::responseMinorNoUnitSpawning(int32 player, int32 minor, bool bValue)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const PlayerTypes eMinor = (PlayerTypes)minor;

	if (!canApply(ePlayer) || !canApply(eMinor))
		return;

	GET_PLAYER(eMinor).GetMinorCivAI()->SetUnitSpawningDisabled(ePlayer, bValue);
}

void NetworkResponses::responseLiberatePlayer(int32 player, int32 liberatedPlayer, int32 iCityID)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const PlayerTypes eLiberatedPlayer = (PlayerTypes)liberatedPlayer;

	if (!canApply(ePlayer))
		return;

	// Check for Sphere of Influence removal
	if (MOD_BALANCE_VP && GET_PLAYER(eLiberatedPlayer).isMinorCiv() && GET_TEAM(GET_PLAYER(eLiberatedPlayer).getTeam()).GetKilledByTeam() == GET_PLAYER(ePlayer).getTeam())
	{
		GET_PLAYER(ePlayer).DoLiberatePlayer(eLiberatedPlayer, iCityID, false, true);
		return;
	}

	GET_PLAYER(ePlayer).DoLiberatePlayer(eLiberatedPlayer, iCityID, false, false);
}

void NetworkResponses::responseLeagueVoteEnact(int32 league, int32 iResolutionID, int32 voter, int32 iNumVotes,
	int32 iChoice)
{
	const LeagueTypes eLeague = (LeagueTypes)league;
	const PlayerTypes eVoter = (PlayerTypes)voter;

	if (!canApply(eVoter) || eLeague == NO_LEAGUE)
		return;

	PRECONDITION(eLeague != NO_LEAGUE, "eLeague invalid");
	PRECONDITION(eVoter != NO_PLAYER, "eVoter invalid");

	CvLeague* pLeague = GC.getGame().GetGameLeagues()->GetLeague(eLeague);
	ASSERT(pLeague->CanVote(eVoter), "eVoter not allowed to vote.");
	pLeague->DoVoteEnact(iResolutionID, eVoter, iNumVotes, iChoice);
}

void NetworkResponses::responseLeagueVoteRepeal(int32 league, int32 iResolutionID, int32 voter, int32 iNumVotes,
	int32 iChoice)
{
	const LeagueTypes eLeague = (LeagueTypes)league;
	const PlayerTypes eVoter = (PlayerTypes)voter;

	if (!canApply(eVoter) || eLeague == NO_LEAGUE)
		return;

	PRECONDITION(eLeague != NO_LEAGUE, "eLeague invalid");
	PRECONDITION(eVoter != NO_PLAYER, "eVoter invalid");

	CvLeague* pLeague = GC.getGame().GetGameLeagues()->GetLeague(eLeague);
	ASSERT(pLeague->CanVote(eVoter), "eVoter not allowed to vote.");
	pLeague->DoVoteRepeal(iResolutionID, eVoter, iNumVotes, iChoice);
}

void NetworkResponses::responseLeagueVoteAbstain(int32 league, int32 voter, int32 iNumVotes)
{
	const LeagueTypes eLeague = (LeagueTypes)league;
	const PlayerTypes eVoter = (PlayerTypes)voter;

	if (!canApply(eVoter) || eLeague == NO_LEAGUE)
		return;

	PRECONDITION(eLeague != NO_LEAGUE, "eLeague invalid");
	PRECONDITION(eVoter != NO_PLAYER, "eVoter invalid");

	CvLeague* pLeague = GC.getGame().GetGameLeagues()->GetLeague(eLeague);
	ASSERT(pLeague->CanVote(eVoter), "eVoter not allowed to vote.");
	pLeague->DoVoteAbstain(eVoter, iNumVotes);
}

void NetworkResponses::responseLeagueProposeEnact(int32 league, int32 resolution, int32 proposer, int32 iChoice)
{
	const LeagueTypes eLeague = (LeagueTypes)league;
	const ResolutionTypes eResolution = (ResolutionTypes)resolution;
	const PlayerTypes eProposer = (PlayerTypes)proposer;

	if (!canApply(eProposer) || eLeague == NO_LEAGUE)
		return;

	PRECONDITION(eLeague != NO_LEAGUE, "eLeague invalid");
	PRECONDITION(eResolution != NO_RESOLUTION, "eResolution invalid");
	PRECONDITION(eProposer != NO_PLAYER, "eProposer invalid");

	CvLeague* pLeague = GC.getGame().GetGameLeagues()->GetLeague(eLeague);
	ASSERT(pLeague->CanProposeEnact(eResolution, eProposer, iChoice), "eProposer not allowed to enact Resolution.");
	pLeague->DoProposeEnact(eResolution, eProposer, iChoice);
}

void NetworkResponses::responseLeagueProposeRepeal(int32 league, int32 iResolutionID, int32 proposer)
{
	const LeagueTypes eLeague = (LeagueTypes)league;
	const PlayerTypes eProposer = (PlayerTypes)proposer;

	if (!canApply(eProposer) || eLeague == NO_LEAGUE)
		return;

	PRECONDITION(eLeague != NO_LEAGUE, "eLeague invalid");
	PRECONDITION(eProposer != NO_PLAYER, "eProposer invalid");

	CvLeague* pLeague = GC.getGame().GetGameLeagues()->GetLeague(eLeague);
	ASSERT(pLeague->CanProposeRepeal(iResolutionID, eProposer), "eProposer not allowed to repeal Resolution.");
	pLeague->DoProposeRepeal(iResolutionID, eProposer);
}

void NetworkResponses::responseLeagueEditName(int32 league, int32 player, const char* szCustomName)
{
	const LeagueTypes eLeague = (LeagueTypes)league;
	const PlayerTypes ePlayer = (PlayerTypes)player;

	if (!canApply(ePlayer))
		return;

	CvLeague* pLeague = GC.getGame().GetGameLeagues()->GetLeague(eLeague);
	pLeague->DoChangeCustomName(ePlayer, szCustomName);
}

void NetworkResponses::responseFromUIDiploEvent(int32 player, int32 otherPlayer, int32 event, int32 iArg1,
	int32 iArg2)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const PlayerTypes eOtherPlayer = (PlayerTypes)otherPlayer;
	const FromUIDiploEventTypes eEvent = (FromUIDiploEventTypes)event;

	if (!canApply(ePlayer))
		return;

	GET_PLAYER(eOtherPlayer).GetDiplomacyAI()->DoFromUIDiploEvent(ePlayer, eEvent, iArg1, iArg2);
}

void NetworkResponses::responseChangeWar(int32 player, int32 rivalTeam, bool bWar)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const TeamTypes eRivalTeam = (TeamTypes)rivalTeam;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvTeam& kTeam = GET_TEAM(kPlayer.getTeam());

	ASSERT(kPlayer.getTeam() != eRivalTeam);

	if(bWar)
	{
		kTeam.declareWar(eRivalTeam, false, ePlayer);
	}
	else
	{
		kTeam.makePeace(eRivalTeam, true, false, ePlayer);
	}
}

void NetworkResponses::responseIgnoreWarning(int32 player, int32 rivalTeam)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const TeamTypes eRivalTeam = (TeamTypes)rivalTeam;

	if (!canApply(ePlayer))
		return;

	CvPlayerAI& kPlayer = GET_PLAYER(ePlayer);
	CvTeam& kTeam = GET_TEAM(kPlayer.getTeam());
	ASSERT(kPlayer.getTeam() != eRivalTeam);
	
	kTeam.PushIgnoreWarning(eRivalTeam);
}

void NetworkResponses::responseDiploVote(int32 player, int32 votePlayer)
{
	const PlayerTypes ePlayer = (PlayerTypes)player;
	const PlayerTypes eVotePlayer = (PlayerTypes)votePlayer;

	if (!canApply(ePlayer))
		return;

	TeamTypes eVotingTeam = GET_PLAYER(ePlayer).getTeam();
	TeamTypes eVote = GET_PLAYER(eVotePlayer).getTeam();

	GC.getGame().SetVoteCast(eVotingTeam, eVote);
}

void NetworkResponses::responsePlayerDealFinalized(int32 fromPlayer, int32 toPlayer, int32 actBy, bool bAccepted)
{
	const PlayerTypes eFromPlayer = (PlayerTypes)fromPlayer;
	const PlayerTypes eToPlayer = (PlayerTypes)toPlayer;
	const PlayerTypes eActBy = (PlayerTypes)actBy;

	if (!canApply(eFromPlayer) || !canApply(eToPlayer))
		return;

	CvGame& game = GC.getGame();
	bool bIsMP = (GC.getGame().isReallyNetworkMultiPlayer() && MOD_ACTIVE_DIPLOMACY);

	// is the deal valid?
	if ((bIsMP && !game.GetGameDeals().FinalizeMPDealLatest(eFromPlayer, eToPlayer, bAccepted, true)) ||
		(!bIsMP && !game.GetGameDeals().FinalizeDeal(eFromPlayer, eToPlayer, bAccepted)))
	{
		Localization::String strMessage;
		Localization::String strSummary = Localization::Lookup("TXT_KEY_DEAL_EXPIRED");

		CvPlayerAI& kToPlayer = GET_PLAYER(eToPlayer);
		CvPlayerAI& kFromPlayer = GET_PLAYER(eFromPlayer);

		strMessage = Localization::Lookup("TXT_KEY_DEAL_EXPIRED_FROM_YOU");
		strMessage << kToPlayer.getNickName();
		kFromPlayer.GetNotifications()->Add(NOTIFICATION_PLAYER_DEAL_RESOLVED, strMessage.toUTF8(), strSummary.toUTF8(), eToPlayer, -1, -1);

		strMessage = Localization::Lookup("TXT_KEY_DEAL_EXPIRED_FROM_THEM");
		strMessage << kFromPlayer.getNickName();
		kToPlayer.GetNotifications()->Add(NOTIFICATION_PLAYER_DEAL_RESOLVED, strMessage.toUTF8(), strSummary.toUTF8(), eFromPlayer, -1, -1);
	}
	else
	{
		CvPlayerAI& kToPlayer = GET_PLAYER(eToPlayer);
		CvPlayerAI& kFromPlayer = GET_PLAYER(eFromPlayer);
		if (bAccepted)
		{
			Localization::String strSummary = Localization::Lookup("TXT_KEY_DEAL_ACCEPTED");
			Localization::String strMessage = Localization::Lookup("TXT_KEY_DEAL_ACCEPTED_BY_THEM");
			strMessage << kToPlayer.getNickName();
			kFromPlayer.GetNotifications()->Add(NOTIFICATION_PLAYER_DEAL_RESOLVED, strMessage.toUTF8(), strSummary.toUTF8(), eToPlayer, -1, -1);

			strSummary = Localization::Lookup("TXT_KEY_DEAL_ACCEPTED");
			strMessage = Localization::Lookup("TXT_KEY_DEAL_ACCEPTED_BY_YOU");
			strMessage << kFromPlayer.getNickName();
			kToPlayer.GetNotifications()->Add(NOTIFICATION_PLAYER_DEAL_RESOLVED, strMessage.toUTF8(), strSummary.toUTF8(), eFromPlayer, -1, -1);
		}
		else
		{
			if (eActBy == eFromPlayer)
			{
				Localization::String strSummary = Localization::Lookup("TXT_KEY_DEAL_WITHDRAWN");
				Localization::String strMessage = Localization::Lookup("TXT_KEY_DEAL_WITHDRAWN_BY_YOU");
				strMessage << kToPlayer.getNickName();
				kFromPlayer.GetNotifications()->Add(NOTIFICATION_PLAYER_DEAL_RESOLVED, strMessage.toUTF8(), strSummary.toUTF8(), eToPlayer, -1, -1);

				strSummary = Localization::Lookup("TXT_KEY_DEAL_WITHDRAWN");
				strMessage = Localization::Lookup("TXT_KEY_DEAL_WITHDRAWN_BY_THEM");
				strMessage << kFromPlayer.getNickName();
				kToPlayer.GetNotifications()->Add(NOTIFICATION_PLAYER_DEAL_RESOLVED, strMessage.toUTF8(), strSummary.toUTF8(), eFromPlayer, -1, -1);
			}
			else
			{
				Localization::String strSummary = Localization::Lookup("TXT_KEY_DEAL_REJECTED");
				Localization::String strMessage = Localization::Lookup("TXT_KEY_DEAL_REJECTED_BY_THEM");
				strMessage << kToPlayer.getNickName();
				kFromPlayer.GetNotifications()->Add(NOTIFICATION_PLAYER_DEAL_RESOLVED, strMessage.toUTF8(), strSummary.toUTF8(), eToPlayer, -1, -1);

				strSummary = Localization::Lookup("TXT_KEY_DEAL_REJECTED");
				strMessage = Localization::Lookup("TXT_KEY_DEAL_REJECTED_BY_YOU");
				strMessage << kFromPlayer.getNickName();
				kToPlayer.GetNotifications()->Add(NOTIFICATION_PLAYER_DEAL_RESOLVED, strMessage.toUTF8(), strSummary.toUTF8(), eFromPlayer, -1, -1);
			}
		}
	}
}

void NetworkResponses::sendSyncChecks(int32 objects)
{
	const SyncObjectTypes eObjects = (SyncObjectTypes)objects;
	CvGame& kGame = GC.getGame();
	if (!kGame.isNetworkMultiPlayer())
		return;

	const PlayerTypes eActivePlayer = kGame.getActivePlayer();
	std::vector<uint8> data;

	if (eObjects == SYNC_OBJECT_PLOTS)
	{
		CvMap& kMap = GC.getMap();
		for (int i = 0; i < kMap.numPlots(); ++i)
		{
			CvPlot* pPlot = kMap.plotByIndexUnchecked(i);
			if (pPlot->getSyncArchive().collectChanges(data))
				gNetwork->sendPlotSyncCheck(eActivePlayer, pPlot->getX(), pPlot->getY(), ConstArray<uint8>::make(&data[0], static_cast<uint32>(data.size())));
		}
		return;
	}

	if (eObjects == SYNC_OBJECT_PLAYERS && GC.getMap().IsVisibilityHashesDirty())
		GC.getMap().RecomputeVisibilityHashes();

	for (int iI = 0; iI < MAX_PLAYERS; ++iI)
	{
		const PlayerTypes ePlayer = static_cast<PlayerTypes>(iI);
		CvPlayer& kPlayer = GET_PLAYER(ePlayer);
		// The host is responsible for the AI players
		if (ePlayer != eActivePlayer && (!gNetwork->isHost() || kPlayer.isHuman() || !kPlayer.isAlive()))
			continue;

		int iLoop = 0;
		switch (eObjects)
		{
		case SYNC_OBJECT_PLAYERS:
			if (kPlayer.getSyncArchive().collectChanges(data))
				gNetwork->sendPlayerSyncCheck(ePlayer, ConstArray<uint8>::make(&data[0], static_cast<uint32>(data.size())));
			break;
		case SYNC_OBJECT_CITIES:
			for (CvCity* pCity = kPlayer.firstCity(&iLoop); pCity != NULL; pCity = kPlayer.nextCity(&iLoop))
			{
				if (pCity->getSyncArchive().collectChanges(data))
					gNetwork->sendCitySyncCheck(ePlayer, pCity->GetID(), ConstArray<uint8>::make(&data[0], static_cast<uint32>(data.size())));
			}
			break;
		case SYNC_OBJECT_UNITS:
			for (CvUnit* pUnit = kPlayer.firstUnit(&iLoop); pUnit != NULL; pUnit = kPlayer.nextUnit(&iLoop))
			{
				if (pUnit->getSyncArchive().collectChanges(data))
					gNetwork->sendUnitSyncCheck(ePlayer, pUnit->GetID(), ConstArray<uint8>::make(&data[0], static_cast<uint32>(data.size())));
			}
			break;
		default:
			ASSERT(false, "sendSyncChecks: unknown kind of object");
			return;
		}
	}
}

void NetworkResponses::getSyncRandomState(SyncRandomState* state) const
{
	const CvRandom& kRandom = GC.getGame().getJonRand();
	state->seed = kRandom.getSeed();
	state->callCount = kRandom.getCallCount();
	state->resetCount = kRandom.getResetCount();
}

void NetworkResponses::setSyncRandomState(const SyncRandomState* state)
{
	GC.getGame().getJonRand().setState(state->seed, state->callCount, state->resetCount);
}

bool NetworkResponses::checkSyncRandomState(const SyncRandomState* remoteState) const
{
	SyncRandomState local;
	getSyncRandomState(&local);
	if (local.seed == remoteState->seed)
		return true;

	Log("net_message_debug.log", LOG_LEVEL_DEBUG | LOG_TIMESTAMP, "Game Random Number Generators are out of sync : local.seed=%I64d, remote.seed=%I64d"
		"\n\tlocal.callCount=%d, remote.callCount=%d\n\tlocal.resetCount=%d, remote.resetCount=%d\n",
		local.seed, remoteState->seed, local.callCount, remoteState->callCount, local.resetCount, remoteState->resetCount);
	return false;
}

static NetworkResponses s_networkResponses;
INetworkResponses* getNetworkResponsesImplementation()
{
	return &s_networkResponses;
}
