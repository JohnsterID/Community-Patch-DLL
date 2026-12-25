#pragma once
#ifndef INCLUDED_VP_ENGINE_NETWORK
#define INCLUDED_VP_ENGINE_NETWORK

// DRAFT for review.
//
// IEngineNetwork: connections and the commands a client sends for its local player. A command is not applied when it
// is sent: every client applies it when it arrives (INetworkResponses). Turn control (turn complete,
// AI processed, reminders) is in IEngineSession.
// Reached through IEngine::get*(), queried in oneTimeInit. Valid from then until the dll is unloaded; gamecore
// thread.
//
// Ids in commands (unitId, cityId, ...) are plain ids of the sending player's objects (!VPGameObjects.h). Coordinates
// in commands stay coordinates, like the ids: they are packet contents.
//
// Every command the gamecore applies has a send here, also those only the UI sends today (marked [UI]: its Lua calls
// the engine's Network table directly). With all of them here, the gamecore can offer that scripting table itself.

#include "!VPArray.h"
#include "!VPBasicTypes.h"
#include "!VPGameObjects.h"

struct IEngineNetwork {
	// Connections and slots
	virtual bool isHost() = 0;
	virtual bool isPitbossHost() = 0;
	virtual bool isPlayerConnected(VPInterface::int32 player) = 0;
	virtual bool isPlayerKicked(VPInterface::int32 player) = 0;
	virtual bool isPlayerHotJoining(VPInterface::int32 player) = 0;
	virtual VPInterface::int32 getAssignedNetworkID(VPInterface::int32 player) = 0;
	virtual bool reseatConnectedPlayer(VPInterface::int32 player) = 0;
	virtual void openSlot(VPInterface::int32 player) = 0;
	virtual void closeSlot(VPInterface::int32 player) = 0;
	virtual void netDisconnect() = 0;
	//! Asks the local user for the password of player (hotseat).
	virtual void getPassword(VPInterface::int32 player) = 0;

	//! Commands sent between begin and end go out as one bundle.
	virtual void beginSendBundle() = 0;
	virtual void endSendBundle() = 0;

	// Pregame and options
	virtual void sendPlayerInfo(VPInterface::int32 activePlayer) = 0;
	virtual void sendPlayerOption(VPInterface::int32 playerOption, bool value) = 0;

	// Units
	virtual void sendPushMission(VPInterface::int32 unitId, VPInterface::int32 mission, VPInterface::int32 data1,
		VPInterface::int32 data2, VPInterface::int32 flags, bool shift) = 0;
	virtual void sendSwapUnits(VPInterface::int32 unitId, VPInterface::int32 mission, VPInterface::int32 data1,
		VPInterface::int32 data2, VPInterface::int32 flags, bool shift) = 0;
	virtual void sendAutoMission(VPInterface::int32 unitId) = 0;
	virtual void sendDoCommand(VPInterface::int32 unitId, VPInterface::int32 command, VPInterface::int32 data1,
		VPInterface::int32 data2, bool alt) = 0;
	//! [UI] name: UTF-8.
	virtual void sendRenameUnit(VPInterface::int32 unitId, const char* name) = 0;
	//! [UI]
	virtual void sendGiftUnit(VPInterface::int32 minor, VPInterface::int32 unitId) = 0;
	//! [UI] Returns a captured civilian to toPlayer, or keeps it.
	virtual void sendReturnCivilian(bool returnIt, VPInterface::int32 toPlayer, VPInterface::int32 unitId) = 0;
	//! [UI]
	virtual void sendBarbarianRansom(VPInterface::int32 optionChosen, VPInterface::int32 unitId) = 0;
	//! [UI] action: AdvancedStartActionTypes.
	virtual void sendAdvancedStartAction(VPInterface::int32 action, VPInterface::int32 player, VPInterface::int32 x,
		VPInterface::int32 y, VPInterface::int32 data, bool add) = 0;

	// Cities
	virtual void sendPushOrder(VPInterface::int32 cityId, VPInterface::int32 order, VPInterface::int32 data, bool alt,
		bool shift, bool ctrl) = 0;
	virtual void sendPopOrder(VPInterface::int32 cityId, VPInterface::int32 num) = 0;
	virtual void sendSwapOrder(VPInterface::int32 cityId, VPInterface::int32 num) = 0;
	virtual void sendPurchase(VPInterface::int32 cityId, VPInterface::int32 unitType, VPInterface::int32 buildingType,
		VPInterface::int32 projectType, VPInterface::int32 purchaseYield) = 0;
	virtual void sendDoTask(VPInterface::int32 cityId, VPInterface::int32 task, VPInterface::int32 data1,
		VPInterface::int32 data2, bool option, bool alt, bool shift, bool ctrl) = 0;
	//! [UI] name: UTF-8.
	virtual void sendRenameCity(VPInterface::int32 cityId, const char* name) = 0;
	//! [UI]
	virtual void sendCityBuyPlot(VPInterface::int32 cityId, VPInterface::int32 x, VPInterface::int32 y) = 0;
	//! [UI]
	virtual void sendSellBuilding(VPInterface::int32 cityId, VPInterface::int32 building) = 0;
	//! [UI] focus: CityAIFocusTypes.
	virtual void sendSetCityAIFocus(VPInterface::int32 cityId, VPInterface::int32 focus) = 0;
	//! [UI]
	virtual void sendSetCityAvoidGrowth(VPInterface::int32 cityId, bool avoidGrowth) = 0;
	//! [UI] Reassigns the city's citizens.
	virtual void sendUpdateCityCitizens(VPInterface::int32 cityId) = 0;

	// Player
	virtual void sendFaithPurchase(VPInterface::int32 player, VPInterface::int32 faithPurchaseType,
		VPInterface::int32 faithPurchaseIndex) = 0;
	virtual void sendLaunch(VPInterface::int32 player, VPInterface::int32 victory) = 0;
	//! [UI] discover > 0: a free tech is chosen (more remain if > 1); 0: sets the research. playerToStealFrom: -1.
	virtual void sendResearch(VPInterface::int32 tech, VPInterface::int32 discover,
		VPInterface::int32 playerToStealFrom, bool shift) = 0;
	//! [UI] notPolicyBranch: id is a policy (true) or a policy branch (false).
	virtual void sendUpdatePolicies(bool notPolicyBranch, VPInterface::int32 id, bool value) = 0;
	//! [UI]
	virtual void sendChangeIdeology() = 0;
	//! [UI] unit: the chosen great person (UnitTypes).
	virtual void sendGreatPersonChoice(VPInterface::int32 player, VPInterface::int32 unit) = 0;
	//! [UI]
	virtual void sendMayaBonusChoice(VPInterface::int32 player, VPInterface::int32 unit) = 0;
	//! [UI]
	virtual void sendFaithGreatPersonChoice(VPInterface::int32 player, VPInterface::int32 unit) = 0;
	//! [UI] goody: GoodyTypes.
	virtual void sendGoodyChoice(VPInterface::int32 player, VPInterface::int32 plotX, VPInterface::int32 plotY,
		VPInterface::int32 goody, VPInterface::int32 unitId) = 0;
	//! [UI] Keeps playing after a victory.
	virtual void sendExtendedGame() = 0;

	// Religion. name: UTF-8, the custom name or NULL. cityX, cityY: the holy city. Beliefs: -1 for none.
	//! [UI]
	virtual void sendFoundPantheon(VPInterface::int32 player, VPInterface::int32 belief) = 0;
	//! [UI]
	virtual void sendFoundReligion(VPInterface::int32 player, VPInterface::int32 religion, const char* name,
		VPInterface::int32 belief1, VPInterface::int32 belief2, VPInterface::int32 belief3,
		VPInterface::int32 belief4, VPInterface::int32 cityX, VPInterface::int32 cityY) = 0;
	//! [UI]
	virtual void sendEnhanceReligion(VPInterface::int32 player, VPInterface::int32 religion, const char* name,
		VPInterface::int32 belief1, VPInterface::int32 belief2, VPInterface::int32 cityX, VPInterface::int32 cityY) = 0;

	// Espionage
	//! [UI]
	virtual void sendMoveSpy(VPInterface::int32 player, VPInterface::int32 spyIndex, VPInterface::int32 targetPlayer,
		VPInterface::int32 targetCity, bool asDiplomat) = 0;
	//! [UI]
	virtual void sendStageCoup(VPInterface::int32 spyPlayer, VPInterface::int32 spyIndex) = 0;

	// Great works
	virtual void sendSetSwappableGreatWork(VPInterface::int32 player, VPInterface::int32 workClass,
		VPInterface::int32 workIndex) = 0;
	virtual void sendSwapGreatWorks(VPInterface::int32 player1, VPInterface::int32 work1, VPInterface::int32 player2,
		VPInterface::int32 work2) = 0;
	virtual void sendMoveGreatWorks(VPInterface::int32 player, VPInterface::int32 city1,
		VPInterface::int32 buildingClass1, VPInterface::int32 workIndex1, VPInterface::int32 city2,
		VPInterface::int32 buildingClass2, VPInterface::int32 workIndex2) = 0;

	// City-states
	virtual void sendMinorPledgeProtection(VPInterface::int32 major, VPInterface::int32 minor, bool protect,
		bool pledgeNowBroken) = 0;
	virtual void sendMinorGiftGold(VPInterface::int32 minor, VPInterface::int32 gold) = 0;
	virtual void sendMinorGiftTileImprovement(VPInterface::int32 major, VPInterface::int32 minor,
		VPInterface::int32 plotX, VPInterface::int32 plotY) = 0;
	virtual void sendMinorBullyGold(VPInterface::int32 bully, VPInterface::int32 minor, VPInterface::int32 gold) = 0;
	virtual void sendMinorBullyUnit(VPInterface::int32 bully, VPInterface::int32 minor, VPInterface::int32 unitType) = 0;
	virtual void sendMinorBuyout(VPInterface::int32 major, VPInterface::int32 minor) = 0;
	//! [UI]
	virtual void sendMinorNoUnitSpawning(VPInterface::int32 minor, bool value) = 0;
	//! [UI] Liberates the city for liberatedPlayer (legacy SendLiberateMinor, but any player).
	virtual void sendLiberatePlayer(VPInterface::int32 liberatedPlayer, VPInterface::int32 cityId) = 0;

	// World Congress. league: LeagueTypes. choice: the resolution's choice.
	//! [UI]
	virtual void sendLeagueVoteEnact(VPInterface::int32 league, VPInterface::int32 resolutionId,
		VPInterface::int32 voter, VPInterface::int32 numVotes, VPInterface::int32 choice) = 0;
	//! [UI]
	virtual void sendLeagueVoteRepeal(VPInterface::int32 league, VPInterface::int32 resolutionId,
		VPInterface::int32 voter, VPInterface::int32 numVotes, VPInterface::int32 choice) = 0;
	//! [UI]
	virtual void sendLeagueVoteAbstain(VPInterface::int32 league, VPInterface::int32 voter,
		VPInterface::int32 numVotes) = 0;
	//! [UI] resolution: ResolutionTypes.
	virtual void sendLeagueProposeEnact(VPInterface::int32 league, VPInterface::int32 resolution,
		VPInterface::int32 proposer, VPInterface::int32 choice) = 0;
	//! [UI]
	virtual void sendLeagueProposeRepeal(VPInterface::int32 league, VPInterface::int32 resolutionId,
		VPInterface::int32 proposer) = 0;
	//! [UI] name: UTF-8.
	virtual void sendLeagueEditName(VPInterface::int32 league, VPInterface::int32 player, const char* name) = 0;

	// Diplomacy. The deal must exist for the duration of the call; the engine sends a copy of it.
	virtual void sendFromUIDiploEvent(VPInterface::int32 otherPlayer, VPInterface::int32 event,
		VPInterface::int32 arg1, VPInterface::int32 arg2) = 0;
	//! [UI]
	virtual void sendChangeWar(VPInterface::int32 rivalTeam, bool war) = 0;
	//! [UI] Declares war on rivalTeam despite the warning (e.g. a city-state ally).
	virtual void sendIgnoreWarning(VPInterface::int32 rivalTeam) = 0;
	//! [UI] The diplomatic victory vote (no World Congress).
	virtual void sendDiploVote(VPInterface::int32 votePlayer) = 0;
	virtual void sendNetDealAccepted(VPInterface::int32 fromPlayer, VPInterface::int32 toPlayer, DealHandle deal,
		VPInterface::int32 dealValueToMe, VPInterface::int32 valueImOffering,
		VPInterface::int32 valueTheyreOffering) = 0;
	virtual void sendNetDemandAccepted(VPInterface::int32 fromPlayer, VPInterface::int32 toPlayer,
		DealHandle deal) = 0;

	// Sync checks (network multiplayer). The sender's state of one object, sent on the same ordered stream as the
	// commands. Every other client passes data unchanged to the ISyncArchive of its own copy of the object.
	// The random number generator check of the legacy engine has no send: the engine sends it on its own.
	virtual void sendUnitSyncCheck(VPInterface::int32 player, VPInterface::int32 unitId,
		const ConstArray<VPInterface::uint8>& data) = 0;
	virtual void sendCitySyncCheck(VPInterface::int32 player, VPInterface::int32 cityId,
		const ConstArray<VPInterface::uint8>& data) = 0;
	virtual void sendPlotSyncCheck(VPInterface::int32 player, VPInterface::int32 x, VPInterface::int32 y,
		const ConstArray<VPInterface::uint8>& data) = 0;
	virtual void sendPlayerSyncCheck(VPInterface::int32 player, const ConstArray<VPInterface::uint8>& data) = 0;

	// Chat. text: UTF-8. chatTarget: ChatTargetTypes.
	virtual void sendChat(const char* text, VPInterface::int32 chatTarget, VPInterface::int32 toPlayer) = 0;
};

#endif
