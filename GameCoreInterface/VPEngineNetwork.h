#pragma once
#ifndef INCLUDED_VP_ENGINE_NETWORK
#define INCLUDED_VP_ENGINE_NETWORK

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

#include "!VPBasicTypes.h"
#include "!VPGameObjects.h"

struct IEngineNetwork {
	// Connections and slots
	virtual bool isHost() = 0;
	virtual bool isPitbossHost() = 0;
	virtual bool isPlayerConnected(vp_int32 player) = 0;
	virtual bool isPlayerKicked(vp_int32 player) = 0;
	virtual bool isPlayerHotJoining(vp_int32 player) = 0;
	virtual vp_int32 getAssignedNetworkID(vp_int32 player) = 0;
	virtual bool reseatConnectedPlayer(vp_int32 player) = 0;
	virtual void openSlot(vp_int32 player) = 0;
	virtual void closeSlot(vp_int32 player) = 0;
	virtual void netDisconnect() = 0;
	//! Asks the local user for the password of player (hotseat).
	virtual void getPassword(vp_int32 player) = 0;

	//! Commands sent between begin and end go out as one bundle.
	virtual void beginSendBundle() = 0;
	virtual void endSendBundle() = 0;

	// Pregame and options
	virtual void sendPlayerInfo(vp_int32 activePlayer) = 0;
	virtual void sendPlayerOption(vp_int32 playerOption, bool value) = 0;

	// Units
	virtual void sendPushMission(vp_int32 unitId, vp_int32 mission, vp_int32 data1,
		vp_int32 data2, vp_int32 flags, bool shift) = 0;
	virtual void sendSwapUnits(vp_int32 unitId, vp_int32 mission, vp_int32 data1,
		vp_int32 data2, vp_int32 flags, bool shift) = 0;
	virtual void sendAutoMission(vp_int32 unitId) = 0;
	virtual void sendDoCommand(vp_int32 unitId, vp_int32 command, vp_int32 data1,
		vp_int32 data2, bool alt) = 0;
	//! [UI] name: UTF-8.
	virtual void sendRenameUnit(vp_int32 unitId, const char* name) = 0;
	//! [UI]
	virtual void sendGiftUnit(vp_int32 minor, vp_int32 unitId) = 0;
	//! [UI] Returns a captured civilian to toPlayer, or keeps it.
	virtual void sendReturnCivilian(bool returnIt, vp_int32 toPlayer, vp_int32 unitId) = 0;
	//! [UI]
	virtual void sendBarbarianRansom(vp_int32 optionChosen, vp_int32 unitId) = 0;
	//! [UI] action: AdvancedStartActionTypes.
	virtual void sendAdvancedStartAction(vp_int32 action, vp_int32 player, vp_int32 x,
		vp_int32 y, vp_int32 data, bool add) = 0;

	// Cities
	virtual void sendPushOrder(vp_int32 cityId, vp_int32 order, vp_int32 data, bool alt,
		bool shift, bool ctrl) = 0;
	virtual void sendPopOrder(vp_int32 cityId, vp_int32 num) = 0;
	virtual void sendSwapOrder(vp_int32 cityId, vp_int32 num) = 0;
	virtual void sendPurchase(vp_int32 cityId, vp_int32 unitType, vp_int32 buildingType,
		vp_int32 projectType, vp_int32 purchaseYield) = 0;
	virtual void sendDoTask(vp_int32 cityId, vp_int32 task, vp_int32 data1,
		vp_int32 data2, bool option, bool alt, bool shift, bool ctrl) = 0;
	//! [UI] name: UTF-8.
	virtual void sendRenameCity(vp_int32 cityId, const char* name) = 0;
	//! [UI]
	virtual void sendCityBuyPlot(vp_int32 cityId, vp_int32 x, vp_int32 y) = 0;
	//! [UI]
	virtual void sendSellBuilding(vp_int32 cityId, vp_int32 building) = 0;
	//! [UI] focus: CityAIFocusTypes.
	virtual void sendSetCityAIFocus(vp_int32 cityId, vp_int32 focus) = 0;
	//! [UI]
	virtual void sendSetCityAvoidGrowth(vp_int32 cityId, bool avoidGrowth) = 0;
	//! [UI] Reassigns the city's citizens.
	virtual void sendUpdateCityCitizens(vp_int32 cityId) = 0;

	// Player
	virtual void sendFaithPurchase(vp_int32 player, vp_int32 faithPurchaseType,
		vp_int32 faithPurchaseIndex) = 0;
	virtual void sendLaunch(vp_int32 player, vp_int32 victory) = 0;
	//! [UI] discover > 0: a free tech is chosen (more remain if > 1); 0: sets the research. playerToStealFrom: -1.
	virtual void sendResearch(vp_int32 tech, vp_int32 discover,
		vp_int32 playerToStealFrom, bool shift) = 0;
	//! [UI] notPolicyBranch: id is a policy (true) or a policy branch (false).
	virtual void sendUpdatePolicies(bool notPolicyBranch, vp_int32 id, bool value) = 0;
	//! [UI]
	virtual void sendChangeIdeology() = 0;
	//! [UI] unit: the chosen great person (UnitTypes).
	virtual void sendGreatPersonChoice(vp_int32 player, vp_int32 unit) = 0;
	//! [UI]
	virtual void sendMayaBonusChoice(vp_int32 player, vp_int32 unit) = 0;
	//! [UI]
	virtual void sendFaithGreatPersonChoice(vp_int32 player, vp_int32 unit) = 0;
	//! [UI] goody: GoodyTypes.
	virtual void sendGoodyChoice(vp_int32 player, vp_int32 plotX, vp_int32 plotY,
		vp_int32 goody, vp_int32 unitId) = 0;
	//! [UI] Keeps playing after a victory.
	virtual void sendExtendedGame() = 0;

	// Religion. name: UTF-8, the custom name or NULL. cityX, cityY: the holy city. Beliefs: -1 for none.
	//! [UI]
	virtual void sendFoundPantheon(vp_int32 player, vp_int32 belief) = 0;
	//! [UI]
	virtual void sendFoundReligion(vp_int32 player, vp_int32 religion, const char* name,
		vp_int32 belief1, vp_int32 belief2, vp_int32 belief3,
		vp_int32 belief4, vp_int32 cityX, vp_int32 cityY) = 0;
	//! [UI]
	virtual void sendEnhanceReligion(vp_int32 player, vp_int32 religion, const char* name,
		vp_int32 belief1, vp_int32 belief2, vp_int32 cityX, vp_int32 cityY) = 0;

	// Espionage
	//! [UI]
	virtual void sendMoveSpy(vp_int32 player, vp_int32 spyIndex, vp_int32 targetPlayer,
		vp_int32 targetCity, bool asDiplomat) = 0;
	//! [UI]
	virtual void sendStageCoup(vp_int32 spyPlayer, vp_int32 spyIndex) = 0;

	// Great works
	virtual void sendSetSwappableGreatWork(vp_int32 player, vp_int32 workClass,
		vp_int32 workIndex) = 0;
	virtual void sendSwapGreatWorks(vp_int32 player1, vp_int32 work1, vp_int32 player2,
		vp_int32 work2) = 0;
	virtual void sendMoveGreatWorks(vp_int32 player, vp_int32 city1,
		vp_int32 buildingClass1, vp_int32 workIndex1, vp_int32 city2,
		vp_int32 buildingClass2, vp_int32 workIndex2) = 0;

	// City-states
	virtual void sendMinorPledgeProtection(vp_int32 major, vp_int32 minor, bool protect,
		bool pledgeNowBroken) = 0;
	virtual void sendMinorGiftGold(vp_int32 minor, vp_int32 gold) = 0;
	virtual void sendMinorGiftTileImprovement(vp_int32 major, vp_int32 minor,
		vp_int32 plotX, vp_int32 plotY) = 0;
	virtual void sendMinorBullyGold(vp_int32 bully, vp_int32 minor, vp_int32 gold) = 0;
	virtual void sendMinorBullyUnit(vp_int32 bully, vp_int32 minor, vp_int32 unitType) = 0;
	virtual void sendMinorBuyout(vp_int32 major, vp_int32 minor) = 0;
	//! [UI]
	virtual void sendMinorNoUnitSpawning(vp_int32 minor, bool value) = 0;
	//! [UI] Liberates the city for liberatedPlayer (any player, not only a city-state).
	virtual void sendLiberatePlayer(vp_int32 liberatedPlayer, vp_int32 cityId) = 0;

	// World Congress. league: LeagueTypes. choice: the resolution's choice.
	//! [UI]
	virtual void sendLeagueVoteEnact(vp_int32 league, vp_int32 resolutionId,
		vp_int32 voter, vp_int32 numVotes, vp_int32 choice) = 0;
	//! [UI]
	virtual void sendLeagueVoteRepeal(vp_int32 league, vp_int32 resolutionId,
		vp_int32 voter, vp_int32 numVotes, vp_int32 choice) = 0;
	//! [UI]
	virtual void sendLeagueVoteAbstain(vp_int32 league, vp_int32 voter,
		vp_int32 numVotes) = 0;
	//! [UI] resolution: ResolutionTypes.
	virtual void sendLeagueProposeEnact(vp_int32 league, vp_int32 resolution,
		vp_int32 proposer, vp_int32 choice) = 0;
	//! [UI]
	virtual void sendLeagueProposeRepeal(vp_int32 league, vp_int32 resolutionId,
		vp_int32 proposer) = 0;
	//! [UI] name: UTF-8.
	virtual void sendLeagueEditName(vp_int32 league, vp_int32 player, const char* name) = 0;

	// Diplomacy. The deal must exist for the duration of the call; the engine sends a copy of it.
	virtual void sendFromUIDiploEvent(vp_int32 otherPlayer, vp_int32 event,
		vp_int32 arg1, vp_int32 arg2) = 0;
	//! [UI]
	virtual void sendChangeWar(vp_int32 rivalTeam, bool war) = 0;
	//! [UI] Declares war on rivalTeam despite the warning (e.g. a city-state ally).
	virtual void sendIgnoreWarning(vp_int32 rivalTeam) = 0;
	//! [UI] The diplomatic victory vote (no World Congress).
	virtual void sendDiploVote(vp_int32 votePlayer) = 0;
	virtual void sendNetDealAccepted(vp_int32 fromPlayer, vp_int32 toPlayer, DealHandle deal,
		vp_int32 dealValueToMe, vp_int32 valueImOffering,
		vp_int32 valueTheyreOffering) = 0;
	virtual void sendNetDemandAccepted(vp_int32 fromPlayer, vp_int32 toPlayer,
		DealHandle deal) = 0;

	// Sync checks (network multiplayer). The sender's state of one object, sent on the same ordered stream as the
	// commands. Every other client passes data unchanged to the ISyncArchive of its own copy of the object.
	// The random number generator check of the legacy engine has no send: the engine sends it on its own.
	virtual void sendUnitSyncCheck(vp_int32 player, vp_int32 unitId,
		const ConstArray<vp_uint8>& data) = 0;
	virtual void sendCitySyncCheck(vp_int32 player, vp_int32 cityId,
		const ConstArray<vp_uint8>& data) = 0;
	virtual void sendPlotSyncCheck(vp_int32 player, vp_int32 x, vp_int32 y,
		const ConstArray<vp_uint8>& data) = 0;
	virtual void sendPlayerSyncCheck(vp_int32 player, const ConstArray<vp_uint8>& data) = 0;

	// Chat. text: UTF-8. chatTarget: ChatTargetTypes.
	virtual void sendChat(const char* text, vp_int32 chatTarget, vp_int32 toPlayer) = 0;
};

#endif
