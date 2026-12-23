#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
#include "LegacyExe.h"
#include "LegacyServices.h"
#include "LegacyObjects.h"

using VpInterface::int32;
using VpInterface::uint8;

namespace
{
	//! A text of the interface (NULL allowed) as the exe's string
	inline CvString str(const char* text) { return CvString(text ? text : ""); }

	//! The legacy sync check call stacks: debug texts only, none are sent
	typedef std::vector<std::pair<std::string, std::string> > SyncCallStacks;

	//! The bytes of a sync check as the exe's stream (a copy: FMemoryStream wants a mutable buffer)
	struct SyncCheckStream
	{
		explicit SyncCheckStream(const ConstArray<uint8>& data) : stream(true)
		{
			if (data.count > 0)
				stream.WriteIt(data.count, data.data);
		}
		FMemoryStream stream;
	};

	struct LegacyNetwork : IEngineNetwork
	{
		// Connections and slots
		bool isHost() { return Legacy::exe()->IsHost(); }
		bool isPitbossHost() { return Legacy::exe()->IsPitbossHost(); }
		bool isPlayerConnected(int32 player) { return Legacy::exe()->IsPlayerConnected((PlayerTypes)player); }
		bool isPlayerKicked(int32 player) { return Legacy::exe()->IsPlayerKicked(player); }
		bool isPlayerHotJoining(int32 player) { return Legacy::exe()->IsPlayerHotJoining(player); }
		int32 getAssignedNetworkID(int32 player) { return Legacy::exe()->getAssignedNetworkID(player); }
		bool reseatConnectedPlayer(int32 player) { return Legacy::exe()->ReseatConnectedPlayer((PlayerTypes)player); }
		void openSlot(int32 player) { Legacy::exe()->openSlot((PlayerTypes)player); }
		void closeSlot(int32 player) { Legacy::exe()->closeSlot((PlayerTypes)player); }
		void netDisconnect() { Legacy::exe()->netDisconnect(); }
		void getPassword(int32 player) { Legacy::exe()->getPassword((PlayerTypes)player); }
		void beginSendBundle() { Legacy::exe()->BeginSendBundle(); }
		void endSendBundle() { Legacy::exe()->EndSendBundle(); }

		// Pregame and options
		void sendPlayerInfo(int32 activePlayer) { Legacy::exe()->sendPlayerInfo((PlayerTypes)activePlayer); }
		void sendPlayerOption(int32 playerOption, bool value) { Legacy::exe()->sendPlayerOption((PlayerOptionTypes)playerOption, value); }

		// Units
		void sendPushMission(int32 unitId, int32 mission, int32 data1, int32 data2, int32 flags, bool shift)
		{
			Legacy::exe()->sendPushMission(unitId, (MissionTypes)mission, data1, data2, flags, shift);
		}
		void sendSwapUnits(int32 unitId, int32 mission, int32 data1, int32 data2, int32 flags, bool shift)
		{
			Legacy::exe()->sendSwapUnits(unitId, (MissionTypes)mission, data1, data2, flags, shift);
		}
		void sendAutoMission(int32 unitId) { Legacy::exe()->sendAutoMission(unitId); }
		void sendDoCommand(int32 unitId, int32 command, int32 data1, int32 data2, bool alt)
		{
			Legacy::exe()->sendDoCommand(unitId, (CommandTypes)command, data1, data2, alt);
		}
		void sendRenameUnit(int32 unitId, const char* name) { Legacy::exe()->SendRenameUnit(unitId, str(name)); }
		void sendGiftUnit(int32 minor, int32 unitId) { Legacy::exe()->sendGiftUnit((PlayerTypes)minor, unitId); }
		void sendReturnCivilian(bool returnIt, int32 toPlayer, int32 unitId) { Legacy::exe()->sendReturnCivilian(returnIt, (PlayerTypes)toPlayer, unitId); }
		void sendBarbarianRansom(int32 optionChosen, int32 unitId) { Legacy::exe()->sendBarbarianRansom(optionChosen, unitId); }
		void sendAdvancedStartAction(int32 action, int32 player, int32 x, int32 y, int32 data, bool add)
		{
			Legacy::exe()->sendAdvancedStartAction((AdvancedStartActionTypes)action, (PlayerTypes)player, x, y, data, add);
		}

		// Cities
		void sendPushOrder(int32 cityId, int32 order, int32 data, bool alt, bool shift, bool ctrl)
		{
			Legacy::exe()->sendPushOrder(cityId, (OrderTypes)order, data, alt, shift, ctrl);
		}
		void sendPopOrder(int32 cityId, int32 num) { Legacy::exe()->sendPopOrder(cityId, num); }
		void sendSwapOrder(int32 cityId, int32 num) { Legacy::exe()->sendSwapOrder(cityId, num); }
		void sendPurchase(int32 cityId, int32 unitType, int32 buildingType, int32 projectType, int32 purchaseYield)
		{
			Legacy::exe()->sendPurchase(cityId, (UnitTypes)unitType, (BuildingTypes)buildingType, (ProjectTypes)projectType, purchaseYield);
		}
		void sendDoTask(int32 cityId, int32 task, int32 data1, int32 data2, bool option, bool alt, bool shift, bool ctrl)
		{
			Legacy::exe()->sendDoTask(cityId, (TaskTypes)task, data1, data2, option, alt, shift, ctrl);
		}
		void sendRenameCity(int32 cityId, const char* name) { Legacy::exe()->SendRenameCity(cityId, str(name)); }
		void sendCityBuyPlot(int32 cityId, int32 x, int32 y) { Legacy::exe()->sendCityBuyPlot(cityId, x, y); }
		void sendSellBuilding(int32 cityId, int32 building) { Legacy::exe()->SendSellBuilding(cityId, (BuildingTypes)building); }
		void sendSetCityAIFocus(int32 cityId, int32 focus) { Legacy::exe()->sendSetCityAIFocus(cityId, (CityAIFocusTypes)focus); }
		void sendSetCityAvoidGrowth(int32 cityId, bool avoidGrowth) { Legacy::exe()->sendSetCityAvoidGrowth(cityId, avoidGrowth); }
		void sendUpdateCityCitizens(int32 cityId) { Legacy::exe()->SendUpdateCityCitizens(cityId); }

		// Player
		void sendFaithPurchase(int32 player, int32 faithPurchaseType, int32 faithPurchaseIndex)
		{
			Legacy::exe()->SendFaithPurchase((PlayerTypes)player, (FaithPurchaseTypes)faithPurchaseType, faithPurchaseIndex);
		}
		void sendLaunch(int32 player, int32 victory) { Legacy::exe()->sendLaunch((PlayerTypes)player, (VictoryTypes)victory); }
		void sendResearch(int32 tech, int32 discover, int32 playerToStealFrom, bool shift)
		{
			Legacy::exe()->sendResearch((TechTypes)tech, discover, (PlayerTypes)playerToStealFrom, shift);
		}
		void sendUpdatePolicies(bool notPolicyBranch, int32 id, bool value) { Legacy::exe()->sendUpdatePolicies(notPolicyBranch, id, value); }
		void sendChangeIdeology() { Legacy::exe()->sendChangeIdeology(); }
		void sendGreatPersonChoice(int32 player, int32 unit) { Legacy::exe()->sendGreatPersonChoice((PlayerTypes)player, (UnitTypes)unit); }
		void sendMayaBonusChoice(int32 player, int32 unit) { Legacy::exe()->sendMayaBonusChoice((PlayerTypes)player, (UnitTypes)unit); }
		void sendFaithGreatPersonChoice(int32 player, int32 unit) { Legacy::exe()->sendFaithGreatPersonChoice((PlayerTypes)player, (UnitTypes)unit); }
		void sendGoodyChoice(int32 player, int32 plotX, int32 plotY, int32 goody, int32 unitId)
		{
			Legacy::exe()->sendGoodyChoice((PlayerTypes)player, plotX, plotY, (GoodyTypes)goody, unitId);
		}
		void sendExtendedGame() { Legacy::exe()->sendExtendedGame(); }

		// Religion
		void sendFoundPantheon(int32 player, int32 belief) { Legacy::exe()->SendFoundPantheon((PlayerTypes)player, (BeliefTypes)belief); }
		void sendFoundReligion(int32 player, int32 religion, const char* name, int32 belief1, int32 belief2, int32 belief3,
			int32 belief4, int32 cityX, int32 cityY)
		{
			Legacy::exe()->SendFoundReligion((PlayerTypes)player, (ReligionTypes)religion, name, (BeliefTypes)belief1,
				(BeliefTypes)belief2, (BeliefTypes)belief3, (BeliefTypes)belief4, cityX, cityY);
		}
		void sendEnhanceReligion(int32 player, int32 religion, const char* name, int32 belief1, int32 belief2, int32 cityX,
			int32 cityY)
		{
			Legacy::exe()->SendEnhanceReligion((PlayerTypes)player, (ReligionTypes)religion, name, (BeliefTypes)belief1,
				(BeliefTypes)belief2, cityX, cityY);
		}

		// Espionage
		void sendMoveSpy(int32 player, int32 spyIndex, int32 targetPlayer, int32 targetCity, bool asDiplomat)
		{
			Legacy::exe()->SendMoveSpy((PlayerTypes)player, spyIndex, targetPlayer, targetCity, asDiplomat);
		}
		void sendStageCoup(int32 spyPlayer, int32 spyIndex) { Legacy::exe()->SendStageCoup((PlayerTypes)spyPlayer, spyIndex); }

		// Great works
		void sendSetSwappableGreatWork(int32 player, int32 workClass, int32 workIndex)
		{
			Legacy::exe()->sendSetSwappableGreatWork((PlayerTypes)player, workClass, workIndex);
		}
		void sendSwapGreatWorks(int32 player1, int32 work1, int32 player2, int32 work2)
		{
			Legacy::exe()->sendSwapGreatWorks((PlayerTypes)player1, work1, (PlayerTypes)player2, work2);
		}
		void sendMoveGreatWorks(int32 player, int32 city1, int32 buildingClass1, int32 workIndex1, int32 city2,
			int32 buildingClass2, int32 workIndex2)
		{
			Legacy::exe()->sendMoveGreatWorks((PlayerTypes)player, city1, buildingClass1, workIndex1, city2, buildingClass2, workIndex2);
		}

		// City-states
		void sendMinorPledgeProtection(int32 major, int32 minor, bool protect, bool pledgeNowBroken)
		{
			Legacy::exe()->sendMinorPledgeProtection((PlayerTypes)major, (PlayerTypes)minor, protect, pledgeNowBroken);
		}
		void sendMinorGiftGold(int32 minor, int32 gold) { Legacy::exe()->sendMinorGiftGold((PlayerTypes)minor, gold); }
		void sendMinorGiftTileImprovement(int32 major, int32 minor, int32 plotX, int32 plotY)
		{
			Legacy::exe()->sendMinorGiftTileImprovement((PlayerTypes)major, (PlayerTypes)minor, plotX, plotY);
		}
		void sendMinorBullyGold(int32 bully, int32 minor, int32 gold) { Legacy::exe()->sendMinorBullyGold((PlayerTypes)bully, (PlayerTypes)minor, gold); }
		void sendMinorBullyUnit(int32 bully, int32 minor, int32 unitType)
		{
			Legacy::exe()->sendMinorBullyUnit((PlayerTypes)bully, (PlayerTypes)minor, (UnitTypes)unitType);
		}
		void sendMinorBuyout(int32 major, int32 minor) { Legacy::exe()->sendMinorBuyout((PlayerTypes)major, (PlayerTypes)minor); }
		void sendMinorNoUnitSpawning(int32 minor, bool value) { Legacy::exe()->SendMinorNoUnitSpawning((PlayerTypes)minor, value); }
		void sendLiberatePlayer(int32 liberatedPlayer, int32 cityId) { Legacy::exe()->SendLiberateMinor((PlayerTypes)liberatedPlayer, cityId); }

		// World Congress
		void sendLeagueVoteEnact(int32 league, int32 resolutionId, int32 voter, int32 numVotes, int32 choice)
		{
			Legacy::exe()->SendLeagueVoteEnact((LeagueTypes)league, resolutionId, (PlayerTypes)voter, numVotes, choice);
		}
		void sendLeagueVoteRepeal(int32 league, int32 resolutionId, int32 voter, int32 numVotes, int32 choice)
		{
			Legacy::exe()->SendLeagueVoteRepeal((LeagueTypes)league, resolutionId, (PlayerTypes)voter, numVotes, choice);
		}
		void sendLeagueVoteAbstain(int32 league, int32 voter, int32 numVotes)
		{
			Legacy::exe()->SendLeagueVoteAbstain((LeagueTypes)league, (PlayerTypes)voter, numVotes);
		}
		void sendLeagueProposeEnact(int32 league, int32 resolution, int32 proposer, int32 choice)
		{
			Legacy::exe()->SendLeagueProposeEnact((LeagueTypes)league, (ResolutionTypes)resolution, (PlayerTypes)proposer, choice);
		}
		void sendLeagueProposeRepeal(int32 league, int32 resolutionId, int32 proposer)
		{
			Legacy::exe()->SendLeagueProposeRepeal((LeagueTypes)league, resolutionId, (PlayerTypes)proposer);
		}
		void sendLeagueEditName(int32 league, int32 player, const char* name)
		{
			Legacy::exe()->SendLeagueEditName((LeagueTypes)league, (PlayerTypes)player, name ? name : "");
		}

		// Diplomacy
		void sendFromUIDiploEvent(int32 otherPlayer, int32 event, int32 arg1, int32 arg2)
		{
			Legacy::exe()->sendFromUIDiploEvent((PlayerTypes)otherPlayer, (FromUIDiploEventTypes)event, arg1, arg2);
		}
		void sendChangeWar(int32 rivalTeam, bool war) { Legacy::exe()->sendChangeWar((TeamTypes)rivalTeam, war); }
		void sendIgnoreWarning(int32 rivalTeam) { Legacy::exe()->sendIgnoreWarning((TeamTypes)rivalTeam); }
		void sendDiploVote(int32 votePlayer) { Legacy::exe()->SendDiploVote((PlayerTypes)votePlayer); }
		void sendNetDealAccepted(int32 fromPlayer, int32 toPlayer, DealHandle deal, int32 dealValueToMe,
			int32 valueImOffering, int32 valueTheyreOffering)
		{
			CvInterfacePtr<ICvDeal1> pDeal = Legacy::wrap(deal);
			Legacy::exe()->sendNetDealAccepted((PlayerTypes)fromPlayer, (PlayerTypes)toPlayer, pDeal.get(), dealValueToMe,
				valueImOffering, valueTheyreOffering);
		}
		void sendNetDemandAccepted(int32 fromPlayer, int32 toPlayer, DealHandle deal)
		{
			CvInterfacePtr<ICvDeal1> pDeal = Legacy::wrap(deal);
			Legacy::exe()->sendNetDemandAccepted((PlayerTypes)fromPlayer, (PlayerTypes)toPlayer, pDeal.get());
		}

		// Sync checks. The exe reads the bytes as an FAutoArchive delta, so they must be one (see the interface).
		void sendUnitSyncCheck(int32 player, int32 unitId, const ConstArray<uint8>& data)
		{
			SyncCheckStream s(data);
			Legacy::exe()->sendUnitSyncCheck((PlayerTypes)player, unitId, s.stream, SyncCallStacks());
		}
		void sendCitySyncCheck(int32 player, int32 cityId, const ConstArray<uint8>& data)
		{
			SyncCheckStream s(data);
			Legacy::exe()->sendCitySyncCheck((PlayerTypes)player, cityId, s.stream, SyncCallStacks());
		}
		void sendPlotSyncCheck(int32 player, int32 x, int32 y, const ConstArray<uint8>& data)
		{
			SyncCheckStream s(data);
			Legacy::exe()->sendPlotSyncCheck((PlayerTypes)player, (short)x, (short)y, s.stream, SyncCallStacks());
		}
		void sendPlayerSyncCheck(int32 player, const ConstArray<uint8>& data)
		{
			SyncCheckStream s(data);
			Legacy::exe()->sendPlayerSyncCheck((PlayerTypes)player, s.stream, SyncCallStacks());
		}

		// Chat
		void sendChat(const char* text, int32 chatTarget, int32 toPlayer)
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
