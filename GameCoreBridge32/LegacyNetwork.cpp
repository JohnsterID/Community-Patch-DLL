#include "LegacyPCH.h"
#include "LegacyExe.h"
#include "LegacyServices.h"
#include "LegacyObjects.h"
#include "LegacySyncArchive.h"

namespace
{
	//! A text of the interface (NULL allowed) as the exe's string
	inline CvString str(const char* text) { return CvString(text ? text : ""); }

	//! The legacy sync check call stacks: debug texts only, none are sent
	typedef std::vector<std::pair<std::string, std::string> > SyncCallStacks;

	//! The data of a sync check in the exe's stream
	struct SyncCheckStream
	{
		explicit SyncCheckStream(const ConstArray<vp_uint8>& data) : stream(true) { Legacy::writeSyncCheck(stream, data); }
		FMemoryStream stream;
	};

	struct LegacyNetwork : IEngineNetwork
	{
		// Connections and slots
		bool isHost() { return Legacy::exe()->IsHost(); }
		bool isPitbossHost() { return Legacy::exe()->IsPitbossHost(); }
		bool isPlayerConnected(vp_int32 player) { return Legacy::exe()->IsPlayerConnected((PlayerTypes)player); }
		bool isPlayerKicked(vp_int32 player) { return Legacy::exe()->IsPlayerKicked(player); }
		bool isPlayerHotJoining(vp_int32 player) { return Legacy::exe()->IsPlayerHotJoining(player); }
		vp_int32 getAssignedNetworkID(vp_int32 player) { return Legacy::exe()->getAssignedNetworkID(player); }
		bool reseatConnectedPlayer(vp_int32 player) { return Legacy::exe()->ReseatConnectedPlayer((PlayerTypes)player); }
		void openSlot(vp_int32 player) { Legacy::exe()->openSlot((PlayerTypes)player); }
		void closeSlot(vp_int32 player) { Legacy::exe()->closeSlot((PlayerTypes)player); }
		void netDisconnect() { Legacy::exe()->netDisconnect(); }
		void getPassword(vp_int32 player) { Legacy::exe()->getPassword((PlayerTypes)player); }
		void beginSendBundle() { Legacy::exe()->BeginSendBundle(); }
		void endSendBundle() { Legacy::exe()->EndSendBundle(); }

		// Pregame and options
		void sendPlayerInfo(vp_int32 activePlayer) { Legacy::exe()->sendPlayerInfo((PlayerTypes)activePlayer); }
		void sendPlayerOption(vp_int32 playerOption, bool value) { Legacy::exe()->sendPlayerOption((PlayerOptionTypes)playerOption, value); }

		// Units
		void sendPushMission(vp_int32 unitId, vp_int32 mission, vp_int32 data1, vp_int32 data2, vp_int32 flags, bool shift)
		{
			Legacy::exe()->sendPushMission(unitId, (MissionTypes)mission, data1, data2, flags, shift);
		}
		void sendSwapUnits(vp_int32 unitId, vp_int32 mission, vp_int32 data1, vp_int32 data2, vp_int32 flags, bool shift)
		{
			Legacy::exe()->sendSwapUnits(unitId, (MissionTypes)mission, data1, data2, flags, shift);
		}
		void sendAutoMission(vp_int32 unitId) { Legacy::exe()->sendAutoMission(unitId); }
		void sendDoCommand(vp_int32 unitId, vp_int32 command, vp_int32 data1, vp_int32 data2, bool alt)
		{
			Legacy::exe()->sendDoCommand(unitId, (CommandTypes)command, data1, data2, alt);
		}
		void sendRenameUnit(vp_int32 unitId, const char* name) { Legacy::exe()->SendRenameUnit(unitId, str(name)); }
		void sendGiftUnit(vp_int32 minor, vp_int32 unitId) { Legacy::exe()->sendGiftUnit((PlayerTypes)minor, unitId); }
		void sendReturnCivilian(bool returnIt, vp_int32 toPlayer, vp_int32 unitId) { Legacy::exe()->sendReturnCivilian(returnIt, (PlayerTypes)toPlayer, unitId); }
		void sendBarbarianRansom(vp_int32 optionChosen, vp_int32 unitId) { Legacy::exe()->sendBarbarianRansom(optionChosen, unitId); }
		void sendAdvancedStartAction(vp_int32 action, vp_int32 player, vp_int32 x, vp_int32 y, vp_int32 data, bool add)
		{
			Legacy::exe()->sendAdvancedStartAction((AdvancedStartActionTypes)action, (PlayerTypes)player, x, y, data, add);
		}

		// Cities
		void sendPushOrder(vp_int32 cityId, vp_int32 order, vp_int32 data, bool alt, bool shift, bool ctrl)
		{
			Legacy::exe()->sendPushOrder(cityId, (OrderTypes)order, data, alt, shift, ctrl);
		}
		void sendPopOrder(vp_int32 cityId, vp_int32 num) { Legacy::exe()->sendPopOrder(cityId, num); }
		void sendSwapOrder(vp_int32 cityId, vp_int32 num) { Legacy::exe()->sendSwapOrder(cityId, num); }
		void sendPurchase(vp_int32 cityId, vp_int32 unitType, vp_int32 buildingType, vp_int32 projectType, vp_int32 purchaseYield)
		{
			Legacy::exe()->sendPurchase(cityId, (UnitTypes)unitType, (BuildingTypes)buildingType, (ProjectTypes)projectType, purchaseYield);
		}
		void sendDoTask(vp_int32 cityId, vp_int32 task, vp_int32 data1, vp_int32 data2, bool option, bool alt, bool shift, bool ctrl)
		{
			Legacy::exe()->sendDoTask(cityId, (TaskTypes)task, data1, data2, option, alt, shift, ctrl);
		}
		void sendRenameCity(vp_int32 cityId, const char* name) { Legacy::exe()->SendRenameCity(cityId, str(name)); }
		void sendCityBuyPlot(vp_int32 cityId, vp_int32 x, vp_int32 y) { Legacy::exe()->sendCityBuyPlot(cityId, x, y); }
		void sendSellBuilding(vp_int32 cityId, vp_int32 building) { Legacy::exe()->SendSellBuilding(cityId, (BuildingTypes)building); }
		void sendSetCityAIFocus(vp_int32 cityId, vp_int32 focus) { Legacy::exe()->sendSetCityAIFocus(cityId, (CityAIFocusTypes)focus); }
		void sendSetCityAvoidGrowth(vp_int32 cityId, bool avoidGrowth) { Legacy::exe()->sendSetCityAvoidGrowth(cityId, avoidGrowth); }
		void sendUpdateCityCitizens(vp_int32 cityId) { Legacy::exe()->SendUpdateCityCitizens(cityId); }

		// Player
		void sendFaithPurchase(vp_int32 player, vp_int32 faithPurchaseType, vp_int32 faithPurchaseIndex)
		{
			Legacy::exe()->SendFaithPurchase((PlayerTypes)player, (FaithPurchaseTypes)faithPurchaseType, faithPurchaseIndex);
		}
		void sendLaunch(vp_int32 player, vp_int32 victory) { Legacy::exe()->sendLaunch((PlayerTypes)player, (VictoryTypes)victory); }
		void sendResearch(vp_int32 tech, vp_int32 discover, vp_int32 playerToStealFrom, bool shift)
		{
			Legacy::exe()->sendResearch((TechTypes)tech, discover, (PlayerTypes)playerToStealFrom, shift);
		}
		void sendUpdatePolicies(bool notPolicyBranch, vp_int32 id, bool value) { Legacy::exe()->sendUpdatePolicies(notPolicyBranch, id, value); }
		void sendChangeIdeology() { Legacy::exe()->sendChangeIdeology(); }
		void sendGreatPersonChoice(vp_int32 player, vp_int32 unit) { Legacy::exe()->sendGreatPersonChoice((PlayerTypes)player, (UnitTypes)unit); }
		void sendMayaBonusChoice(vp_int32 player, vp_int32 unit) { Legacy::exe()->sendMayaBonusChoice((PlayerTypes)player, (UnitTypes)unit); }
		void sendFaithGreatPersonChoice(vp_int32 player, vp_int32 unit) { Legacy::exe()->sendFaithGreatPersonChoice((PlayerTypes)player, (UnitTypes)unit); }
		void sendGoodyChoice(vp_int32 player, vp_int32 plotX, vp_int32 plotY, vp_int32 goody, vp_int32 unitId)
		{
			Legacy::exe()->sendGoodyChoice((PlayerTypes)player, plotX, plotY, (GoodyTypes)goody, unitId);
		}
		void sendExtendedGame() { Legacy::exe()->sendExtendedGame(); }

		// Religion
		void sendFoundPantheon(vp_int32 player, vp_int32 belief) { Legacy::exe()->SendFoundPantheon((PlayerTypes)player, (BeliefTypes)belief); }
		void sendFoundReligion(vp_int32 player, vp_int32 religion, const char* name, vp_int32 belief1, vp_int32 belief2, vp_int32 belief3,
			vp_int32 belief4, vp_int32 cityX, vp_int32 cityY)
		{
			Legacy::exe()->SendFoundReligion((PlayerTypes)player, (ReligionTypes)religion, name, (BeliefTypes)belief1,
				(BeliefTypes)belief2, (BeliefTypes)belief3, (BeliefTypes)belief4, cityX, cityY);
		}
		void sendEnhanceReligion(vp_int32 player, vp_int32 religion, const char* name, vp_int32 belief1, vp_int32 belief2, vp_int32 cityX,
			vp_int32 cityY)
		{
			Legacy::exe()->SendEnhanceReligion((PlayerTypes)player, (ReligionTypes)religion, name, (BeliefTypes)belief1,
				(BeliefTypes)belief2, cityX, cityY);
		}

		// Espionage
		void sendMoveSpy(vp_int32 player, vp_int32 spyIndex, vp_int32 targetPlayer, vp_int32 targetCity, bool asDiplomat)
		{
			Legacy::exe()->SendMoveSpy((PlayerTypes)player, spyIndex, targetPlayer, targetCity, asDiplomat);
		}
		void sendStageCoup(vp_int32 spyPlayer, vp_int32 spyIndex) { Legacy::exe()->SendStageCoup((PlayerTypes)spyPlayer, spyIndex); }

		// Great works
		void sendSetSwappableGreatWork(vp_int32 player, vp_int32 workClass, vp_int32 workIndex)
		{
			Legacy::exe()->sendSetSwappableGreatWork((PlayerTypes)player, workClass, workIndex);
		}
		void sendSwapGreatWorks(vp_int32 player1, vp_int32 work1, vp_int32 player2, vp_int32 work2)
		{
			Legacy::exe()->sendSwapGreatWorks((PlayerTypes)player1, work1, (PlayerTypes)player2, work2);
		}
		void sendMoveGreatWorks(vp_int32 player, vp_int32 city1, vp_int32 buildingClass1, vp_int32 workIndex1, vp_int32 city2,
			vp_int32 buildingClass2, vp_int32 workIndex2)
		{
			Legacy::exe()->sendMoveGreatWorks((PlayerTypes)player, city1, buildingClass1, workIndex1, city2, buildingClass2, workIndex2);
		}

		// City-states
		void sendMinorPledgeProtection(vp_int32 major, vp_int32 minor, bool protect, bool pledgeNowBroken)
		{
			Legacy::exe()->sendMinorPledgeProtection((PlayerTypes)major, (PlayerTypes)minor, protect, pledgeNowBroken);
		}
		void sendMinorGiftGold(vp_int32 minor, vp_int32 gold) { Legacy::exe()->sendMinorGiftGold((PlayerTypes)minor, gold); }
		void sendMinorGiftTileImprovement(vp_int32 major, vp_int32 minor, vp_int32 plotX, vp_int32 plotY)
		{
			Legacy::exe()->sendMinorGiftTileImprovement((PlayerTypes)major, (PlayerTypes)minor, plotX, plotY);
		}
		void sendMinorBullyGold(vp_int32 bully, vp_int32 minor, vp_int32 gold) { Legacy::exe()->sendMinorBullyGold((PlayerTypes)bully, (PlayerTypes)minor, gold); }
		void sendMinorBullyUnit(vp_int32 bully, vp_int32 minor, vp_int32 unitType)
		{
			Legacy::exe()->sendMinorBullyUnit((PlayerTypes)bully, (PlayerTypes)minor, (UnitTypes)unitType);
		}
		void sendMinorBuyout(vp_int32 major, vp_int32 minor) { Legacy::exe()->sendMinorBuyout((PlayerTypes)major, (PlayerTypes)minor); }
		void sendMinorNoUnitSpawning(vp_int32 minor, bool value) { Legacy::exe()->SendMinorNoUnitSpawning((PlayerTypes)minor, value); }
		void sendLiberatePlayer(vp_int32 liberatedPlayer, vp_int32 cityId) { Legacy::exe()->SendLiberateMinor((PlayerTypes)liberatedPlayer, cityId); }

		// World Congress
		void sendLeagueVoteEnact(vp_int32 league, vp_int32 resolutionId, vp_int32 voter, vp_int32 numVotes, vp_int32 choice)
		{
			Legacy::exe()->SendLeagueVoteEnact((LeagueTypes)league, resolutionId, (PlayerTypes)voter, numVotes, choice);
		}
		void sendLeagueVoteRepeal(vp_int32 league, vp_int32 resolutionId, vp_int32 voter, vp_int32 numVotes, vp_int32 choice)
		{
			Legacy::exe()->SendLeagueVoteRepeal((LeagueTypes)league, resolutionId, (PlayerTypes)voter, numVotes, choice);
		}
		void sendLeagueVoteAbstain(vp_int32 league, vp_int32 voter, vp_int32 numVotes)
		{
			Legacy::exe()->SendLeagueVoteAbstain((LeagueTypes)league, (PlayerTypes)voter, numVotes);
		}
		void sendLeagueProposeEnact(vp_int32 league, vp_int32 resolution, vp_int32 proposer, vp_int32 choice)
		{
			Legacy::exe()->SendLeagueProposeEnact((LeagueTypes)league, (ResolutionTypes)resolution, (PlayerTypes)proposer, choice);
		}
		void sendLeagueProposeRepeal(vp_int32 league, vp_int32 resolutionId, vp_int32 proposer)
		{
			Legacy::exe()->SendLeagueProposeRepeal((LeagueTypes)league, resolutionId, (PlayerTypes)proposer);
		}
		void sendLeagueEditName(vp_int32 league, vp_int32 player, const char* name)
		{
			Legacy::exe()->SendLeagueEditName((LeagueTypes)league, (PlayerTypes)player, name ? name : "");
		}

		// Diplomacy
		void sendFromUIDiploEvent(vp_int32 otherPlayer, vp_int32 event, vp_int32 arg1, vp_int32 arg2)
		{
			Legacy::exe()->sendFromUIDiploEvent((PlayerTypes)otherPlayer, (FromUIDiploEventTypes)event, arg1, arg2);
		}
		void sendChangeWar(vp_int32 rivalTeam, bool war) { Legacy::exe()->sendChangeWar((TeamTypes)rivalTeam, war); }
		void sendIgnoreWarning(vp_int32 rivalTeam) { Legacy::exe()->sendIgnoreWarning((TeamTypes)rivalTeam); }
		void sendDiploVote(vp_int32 votePlayer) { Legacy::exe()->SendDiploVote((PlayerTypes)votePlayer); }
		void sendNetDealAccepted(vp_int32 fromPlayer, vp_int32 toPlayer, DealHandle deal, vp_int32 dealValueToMe,
			vp_int32 valueImOffering, vp_int32 valueTheyreOffering)
		{
			CvInterfacePtr<ICvDeal1> pDeal = Legacy::wrap(deal);
			Legacy::exe()->sendNetDealAccepted((PlayerTypes)fromPlayer, (PlayerTypes)toPlayer, pDeal.get(), dealValueToMe,
				valueImOffering, valueTheyreOffering);
		}
		void sendNetDemandAccepted(vp_int32 fromPlayer, vp_int32 toPlayer, DealHandle deal)
		{
			CvInterfacePtr<ICvDeal1> pDeal = Legacy::wrap(deal);
			Legacy::exe()->sendNetDemandAccepted((PlayerTypes)fromPlayer, (PlayerTypes)toPlayer, pDeal.get());
		}

		// Sync checks
		void sendUnitSyncCheck(vp_int32 player, vp_int32 unitId, const ConstArray<vp_uint8>& data)
		{
			SyncCheckStream s(data);
			Legacy::exe()->sendUnitSyncCheck((PlayerTypes)player, unitId, s.stream, SyncCallStacks());
		}
		void sendCitySyncCheck(vp_int32 player, vp_int32 cityId, const ConstArray<vp_uint8>& data)
		{
			SyncCheckStream s(data);
			Legacy::exe()->sendCitySyncCheck((PlayerTypes)player, cityId, s.stream, SyncCallStacks());
		}
		void sendPlotSyncCheck(vp_int32 player, vp_int32 x, vp_int32 y, const ConstArray<vp_uint8>& data)
		{
			SyncCheckStream s(data);
			Legacy::exe()->sendPlotSyncCheck((PlayerTypes)player, (short)x, (short)y, s.stream, SyncCallStacks());
		}
		void sendPlayerSyncCheck(vp_int32 player, const ConstArray<vp_uint8>& data)
		{
			SyncCheckStream s(data);
			Legacy::exe()->sendPlayerSyncCheck((PlayerTypes)player, s.stream, SyncCallStacks());
		}

		// Chat
		void sendChat(const char* text, vp_int32 chatTarget, vp_int32 toPlayer)
		{
			Legacy::exe()->sendChat(str(text), (ChatTargetTypes)chatTarget, (PlayerTypes)toPlayer);
		}
	};
}

IEngineNetwork* legacyNetwork()
{
	static LegacyNetwork s_network; // function-local: constructed on the first query, also during static init
	return &s_network;
}
