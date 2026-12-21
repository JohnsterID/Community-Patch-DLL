#pragma once
#ifndef INCLUDED_VP_ENGINE_NETWORK
#define INCLUDED_VP_ENGINE_NETWORK

// DRAFT for review.
//
// IEngineNetwork: connections and the commands a client sends for its local player. A command is not applied when it
// is sent: every client applies it when it arrives (the inbound net message handler). Turn control (turn complete,
// AI processed, reminders) is in IEngineSession.
// Reached through IEngine::get*(), queried in oneTimeInit. Valid from then until the dll is unloaded; gamecore
// thread.
//
// Ids in commands (unitId, cityId, ...) are plain ids of the sending player's objects (VpGameObjects.h). Coordinates in
// commands stay coordinates, like the ids: they are packet contents.
//
// Every command the gamecore applies has a send here, also those only the UI sends today (marked [UI]: its Lua calls
// the engine's Network table directly). With all of them here, the gamecore can offer that scripting table itself.

#include "VpArray.h"
#include "VpBasicTypes.h"
#include "VpGameObjects.h"

struct IEngineNetwork {
	// Connections and slots
	virtual bool isHost() = 0;
	virtual bool isPitbossHost() = 0;
	virtual bool isPlayerConnected(VpInterface::int32 player) = 0;
	virtual bool isPlayerKicked(VpInterface::int32 player) = 0;
	virtual bool isPlayerHotJoining(VpInterface::int32 player) = 0;
	virtual VpInterface::int32 getAssignedNetworkID(VpInterface::int32 player) = 0;
	virtual bool reseatConnectedPlayer(VpInterface::int32 player) = 0;
	virtual void openSlot(VpInterface::int32 player) = 0;
	virtual void closeSlot(VpInterface::int32 player) = 0;
	virtual void netDisconnect() = 0;
	//! Asks the local user for the password of player (hotseat).
	virtual void getPassword(VpInterface::int32 player) = 0;

	//! Commands sent between begin and end go out as one bundle.
	virtual void beginSendBundle() = 0;
	virtual void endSendBundle() = 0;

	// Pregame and options
	virtual void sendPlayerInfo(VpInterface::int32 activePlayer) = 0;
	virtual void sendPlayerOption(VpInterface::int32 playerOption, bool value) = 0;

	// Units
	virtual void sendPushMission(VpInterface::int32 unitId, VpInterface::int32 mission, VpInterface::int32 data1,
		VpInterface::int32 data2, VpInterface::int32 flags, bool shift) = 0;
	virtual void sendSwapUnits(VpInterface::int32 unitId, VpInterface::int32 mission, VpInterface::int32 data1,
		VpInterface::int32 data2, VpInterface::int32 flags, bool shift) = 0;
	virtual void sendAutoMission(VpInterface::int32 unitId) = 0;
	virtual void sendDoCommand(VpInterface::int32 unitId, VpInterface::int32 command, VpInterface::int32 data1,
		VpInterface::int32 data2, bool alt) = 0;
	//! [UI] name: UTF-8.
	virtual void sendRenameUnit(VpInterface::int32 unitId, const char* name) = 0;
	//! [UI]
	virtual void sendGiftUnit(VpInterface::int32 minor, VpInterface::int32 unitId) = 0;
	//! [UI] Returns a captured civilian to toPlayer, or keeps it.
	virtual void sendReturnCivilian(bool returnIt, VpInterface::int32 toPlayer, VpInterface::int32 unitId) = 0;
	//! [UI]
	virtual void sendBarbarianRansom(VpInterface::int32 optionChosen, VpInterface::int32 unitId) = 0;
	//! [UI] action: AdvancedStartActionTypes.
	virtual void sendAdvancedStartAction(VpInterface::int32 action, VpInterface::int32 player, VpInterface::int32 x,
		VpInterface::int32 y, VpInterface::int32 data, bool add) = 0;

	// Cities
	virtual void sendPushOrder(VpInterface::int32 cityId, VpInterface::int32 order, VpInterface::int32 data, bool alt,
		bool shift, bool ctrl) = 0;
	virtual void sendPopOrder(VpInterface::int32 cityId, VpInterface::int32 num) = 0;
	virtual void sendSwapOrder(VpInterface::int32 cityId, VpInterface::int32 num) = 0;
	virtual void sendPurchase(VpInterface::int32 cityId, VpInterface::int32 unitType, VpInterface::int32 buildingType,
		VpInterface::int32 projectType, VpInterface::int32 purchaseYield) = 0;
	virtual void sendDoTask(VpInterface::int32 cityId, VpInterface::int32 task, VpInterface::int32 data1,
		VpInterface::int32 data2, bool option, bool alt, bool shift, bool ctrl) = 0;
	//! [UI] name: UTF-8.
	virtual void sendRenameCity(VpInterface::int32 cityId, const char* name) = 0;
	//! [UI]
	virtual void sendCityBuyPlot(VpInterface::int32 cityId, VpInterface::int32 x, VpInterface::int32 y) = 0;
	//! [UI]
	virtual void sendSellBuilding(VpInterface::int32 cityId, VpInterface::int32 building) = 0;
	//! [UI] focus: CityAIFocusTypes.
	virtual void sendSetCityAIFocus(VpInterface::int32 cityId, VpInterface::int32 focus) = 0;
	//! [UI]
	virtual void sendSetCityAvoidGrowth(VpInterface::int32 cityId, bool avoidGrowth) = 0;
	//! [UI] Reassigns the city's citizens.
	virtual void sendUpdateCityCitizens(VpInterface::int32 cityId) = 0;

	// Player
	virtual void sendFaithPurchase(VpInterface::int32 player, VpInterface::int32 faithPurchaseType,
		VpInterface::int32 faithPurchaseIndex) = 0;
	virtual void sendLaunch(VpInterface::int32 player, VpInterface::int32 victory) = 0;
	//! [UI] discover > 0: a free tech is chosen (more remain if > 1); 0: sets the research. playerToStealFrom: -1.
	virtual void sendResearch(VpInterface::int32 tech, VpInterface::int32 discover,
		VpInterface::int32 playerToStealFrom, bool shift) = 0;
	//! [UI] notPolicyBranch: id is a policy (true) or a policy branch (false).
	virtual void sendUpdatePolicies(bool notPolicyBranch, VpInterface::int32 id, bool value) = 0;
	//! [UI]
	virtual void sendChangeIdeology() = 0;
	//! [UI] unit: the chosen great person (UnitTypes).
	virtual void sendGreatPersonChoice(VpInterface::int32 player, VpInterface::int32 unit) = 0;
	//! [UI]
	virtual void sendMayaBonusChoice(VpInterface::int32 player, VpInterface::int32 unit) = 0;
	//! [UI]
	virtual void sendFaithGreatPersonChoice(VpInterface::int32 player, VpInterface::int32 unit) = 0;
	//! [UI] goody: GoodyTypes.
	virtual void sendGoodyChoice(VpInterface::int32 player, VpInterface::int32 plotX, VpInterface::int32 plotY,
		VpInterface::int32 goody, VpInterface::int32 unitId) = 0;
	//! [UI] Keeps playing after a victory.
	virtual void sendExtendedGame() = 0;

	// Religion. name: UTF-8, the custom name or NULL. cityX, cityY: the holy city. Beliefs: -1 for none.
	//! [UI]
	virtual void sendFoundPantheon(VpInterface::int32 player, VpInterface::int32 belief) = 0;
	//! [UI]
	virtual void sendFoundReligion(VpInterface::int32 player, VpInterface::int32 religion, const char* name,
		VpInterface::int32 belief1, VpInterface::int32 belief2, VpInterface::int32 belief3,
		VpInterface::int32 belief4, VpInterface::int32 cityX, VpInterface::int32 cityY) = 0;
	//! [UI]
	virtual void sendEnhanceReligion(VpInterface::int32 player, VpInterface::int32 religion, const char* name,
		VpInterface::int32 belief1, VpInterface::int32 belief2, VpInterface::int32 cityX, VpInterface::int32 cityY) = 0;

	// Espionage
	//! [UI]
	virtual void sendMoveSpy(VpInterface::int32 player, VpInterface::int32 spyIndex, VpInterface::int32 targetPlayer,
		VpInterface::int32 targetCity, bool asDiplomat) = 0;
	//! [UI]
	virtual void sendStageCoup(VpInterface::int32 spyPlayer, VpInterface::int32 spyIndex) = 0;

	// Great works
	virtual void sendSetSwappableGreatWork(VpInterface::int32 player, VpInterface::int32 workClass,
		VpInterface::int32 workIndex) = 0;
	virtual void sendSwapGreatWorks(VpInterface::int32 player1, VpInterface::int32 work1, VpInterface::int32 player2,
		VpInterface::int32 work2) = 0;
	virtual void sendMoveGreatWorks(VpInterface::int32 player, VpInterface::int32 city1,
		VpInterface::int32 buildingClass1, VpInterface::int32 workIndex1, VpInterface::int32 city2,
		VpInterface::int32 buildingClass2, VpInterface::int32 workIndex2) = 0;

	// City-states
	virtual void sendMinorPledgeProtection(VpInterface::int32 major, VpInterface::int32 minor, bool protect,
		bool pledgeNowBroken) = 0;
	virtual void sendMinorGiftGold(VpInterface::int32 minor, VpInterface::int32 gold) = 0;
	virtual void sendMinorGiftTileImprovement(VpInterface::int32 major, VpInterface::int32 minor,
		VpInterface::int32 plotX, VpInterface::int32 plotY) = 0;
	virtual void sendMinorBullyGold(VpInterface::int32 bully, VpInterface::int32 minor, VpInterface::int32 gold) = 0;
	virtual void sendMinorBullyUnit(VpInterface::int32 bully, VpInterface::int32 minor, VpInterface::int32 unitType) = 0;
	virtual void sendMinorBuyout(VpInterface::int32 major, VpInterface::int32 minor) = 0;
	//! [UI]
	virtual void sendMinorNoUnitSpawning(VpInterface::int32 minor, bool value) = 0;
	//! [UI] Liberates the city for liberatedPlayer (legacy SendLiberateMinor, but any player).
	virtual void sendLiberatePlayer(VpInterface::int32 liberatedPlayer, VpInterface::int32 cityId) = 0;

	// World Congress. league: LeagueTypes. choice: the resolution's choice.
	//! [UI]
	virtual void sendLeagueVoteEnact(VpInterface::int32 league, VpInterface::int32 resolutionId,
		VpInterface::int32 voter, VpInterface::int32 numVotes, VpInterface::int32 choice) = 0;
	//! [UI]
	virtual void sendLeagueVoteRepeal(VpInterface::int32 league, VpInterface::int32 resolutionId,
		VpInterface::int32 voter, VpInterface::int32 numVotes, VpInterface::int32 choice) = 0;
	//! [UI]
	virtual void sendLeagueVoteAbstain(VpInterface::int32 league, VpInterface::int32 voter,
		VpInterface::int32 numVotes) = 0;
	//! [UI] resolution: ResolutionTypes.
	virtual void sendLeagueProposeEnact(VpInterface::int32 league, VpInterface::int32 resolution,
		VpInterface::int32 proposer, VpInterface::int32 choice) = 0;
	//! [UI]
	virtual void sendLeagueProposeRepeal(VpInterface::int32 league, VpInterface::int32 resolutionId,
		VpInterface::int32 proposer) = 0;
	//! [UI] name: UTF-8.
	virtual void sendLeagueEditName(VpInterface::int32 league, VpInterface::int32 player, const char* name) = 0;

	// Diplomacy. The deal must exist for the duration of the call; the engine sends a copy of it.
	virtual void sendFromUIDiploEvent(VpInterface::int32 otherPlayer, VpInterface::int32 event,
		VpInterface::int32 arg1, VpInterface::int32 arg2) = 0;
	//! [UI]
	virtual void sendChangeWar(VpInterface::int32 rivalTeam, bool war) = 0;
	//! [UI] Declares war on rivalTeam despite the warning (e.g. a city-state ally).
	virtual void sendIgnoreWarning(VpInterface::int32 rivalTeam) = 0;
	//! [UI] The diplomatic victory vote (no World Congress).
	virtual void sendDiploVote(VpInterface::int32 votePlayer) = 0;
	virtual void sendNetDealAccepted(VpInterface::int32 fromPlayer, VpInterface::int32 toPlayer, DealHandle deal,
		VpInterface::int32 dealValueToMe, VpInterface::int32 valueImOffering,
		VpInterface::int32 valueTheyreOffering) = 0;
	virtual void sendNetDemandAccepted(VpInterface::int32 fromPlayer, VpInterface::int32 toPlayer,
		DealHandle deal) = 0;

	// Sync checks (network multiplayer). The sender's state of one object, sent on the same ordered stream as the
	// commands; every other client compares it with its own copy, reports a mismatch and takes the sender's values.
	// data: the changed members, in the gamecore's sync format (the legacy engine reads it as an FAutoArchive delta).
	// The random number generator check of the legacy engine has no send: the engine sends it on its own.
	virtual void sendUnitSyncCheck(VpInterface::int32 player, VpInterface::int32 unitId,
		const ConstArray<VpInterface::uint8>& data) = 0;
	virtual void sendCitySyncCheck(VpInterface::int32 player, VpInterface::int32 cityId,
		const ConstArray<VpInterface::uint8>& data) = 0;
	virtual void sendPlotSyncCheck(VpInterface::int32 player, VpInterface::int32 x, VpInterface::int32 y,
		const ConstArray<VpInterface::uint8>& data) = 0;
	virtual void sendPlayerSyncCheck(VpInterface::int32 player, const ConstArray<VpInterface::uint8>& data) = 0;

	// Chat. text: UTF-8. chatTarget: ChatTargetTypes.
	virtual void sendChat(const char* text, VpInterface::int32 chatTarget, VpInterface::int32 toPlayer) = 0;
};

#endif
