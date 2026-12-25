#pragma once
#ifndef INCLUDED_VP_CORE_NETWORK
#define INCLUDED_VP_CORE_NETWORK

// DRAFT for review.
//
// INetworkResponses: applies the commands of IEngineNetwork (VPEngineNetwork.h) when they arrive. Every client, the
// sender included, gets every command, in the same order, and must call the function of the same name (send* ->
// response*). That is what keeps the clients in sync.
//
// The functions change the game. They neither take nor check a lock: the same rules as for IGameUnsafe. Before the game
// is set up (IGame::isFinalInitialized) and for an invalid player they do nothing.
//
// player: the player the command is for, normally the one who sent it. Ids (unitId, cityId, ...) are plain ids of
// that player's objects; if the object is gone, nothing happens. The other arguments: see the send function.
//
// Not here, because they are more than a command: deals, demands, turn control, connections (IGameUnsafe); the pregame
// settings (IPregameSnapshot); received sync checks (ISyncArchive); chat (engine only).

#include "!VPBasicTypes.h"

//! State of the game's synchronous random number generator.
struct SyncRandomState {
	VPInterface::uint64 seed;
	VPInterface::uint32 callCount;
	VPInterface::uint32 resetCount;
};
VP_ASSERT_SIZE(SyncRandomState, 16, 16);

//! For INetworkResponses::sendSyncChecks.
enum SyncObjectTypes {
	SYNC_OBJECT_PLAYERS,
	SYNC_OBJECT_CITIES,
	SYNC_OBJECT_UNITS,
	SYNC_OBJECT_PLOTS
};

struct INetworkResponses {
	// Options
	virtual void responsePlayerOption(VPInterface::int32 player, VPInterface::int32 playerOption, bool value) = 0;

	// Units
	virtual void responsePushMission(VPInterface::int32 player, VPInterface::int32 unitId, VPInterface::int32 mission,
		VPInterface::int32 data1, VPInterface::int32 data2, VPInterface::int32 flags, bool shift) = 0;
	virtual void responseSwapUnits(VPInterface::int32 player, VPInterface::int32 unitId, VPInterface::int32 mission,
		VPInterface::int32 data1, VPInterface::int32 data2, VPInterface::int32 flags, bool shift) = 0;
	virtual void responseAutoMission(VPInterface::int32 player, VPInterface::int32 unitId) = 0;
	virtual void responseDoCommand(VPInterface::int32 player, VPInterface::int32 unitId, VPInterface::int32 command,
		VPInterface::int32 data1, VPInterface::int32 data2, bool alt) = 0;
	virtual void responseRenameUnit(VPInterface::int32 player, VPInterface::int32 unitId, const char* name) = 0;
	virtual void responseGiftUnit(VPInterface::int32 player, VPInterface::int32 minor, VPInterface::int32 unitId) = 0;
	virtual void responseReturnCivilian(VPInterface::int32 player, bool returnIt, VPInterface::int32 toPlayer,
		VPInterface::int32 unitId) = 0;
	virtual void responseBarbarianRansom(VPInterface::int32 player, VPInterface::int32 optionChosen,
		VPInterface::int32 unitId) = 0;
	//! Kills the unit. No send: only the legacy engine has a command for it.
	virtual void responseDestroyUnit(VPInterface::int32 player, VPInterface::int32 unitId) = 0;
	virtual void responseAdvancedStartAction(VPInterface::int32 action, VPInterface::int32 player, VPInterface::int32 x,
		VPInterface::int32 y, VPInterface::int32 data, bool add) = 0;

	// Cities
	virtual void responsePushOrder(VPInterface::int32 player, VPInterface::int32 cityId, VPInterface::int32 order,
		VPInterface::int32 data, bool alt, bool shift, bool ctrl) = 0;
	virtual void responsePopOrder(VPInterface::int32 player, VPInterface::int32 cityId, VPInterface::int32 num) = 0;
	virtual void responseSwapOrder(VPInterface::int32 player, VPInterface::int32 cityId, VPInterface::int32 num) = 0;
	virtual void responsePurchase(VPInterface::int32 player, VPInterface::int32 cityId, VPInterface::int32 unitType,
		VPInterface::int32 buildingType, VPInterface::int32 projectType, VPInterface::int32 purchaseYield) = 0;
	virtual void responseDoTask(VPInterface::int32 player, VPInterface::int32 cityId, VPInterface::int32 task,
		VPInterface::int32 data1, VPInterface::int32 data2, bool option, bool alt, bool shift, bool ctrl) = 0;
	virtual void responseRenameCity(VPInterface::int32 player, VPInterface::int32 cityId, const char* name) = 0;
	virtual void responseCityBuyPlot(VPInterface::int32 player, VPInterface::int32 cityId, VPInterface::int32 x,
		VPInterface::int32 y) = 0;
	virtual void responseSellBuilding(VPInterface::int32 player, VPInterface::int32 cityId,
		VPInterface::int32 building) = 0;
	virtual void responseSetCityAIFocus(VPInterface::int32 player, VPInterface::int32 cityId,
		VPInterface::int32 focus) = 0;
	virtual void responseSetCityAvoidGrowth(VPInterface::int32 player, VPInterface::int32 cityId, bool avoidGrowth) = 0;
	virtual void responseUpdateCityCitizens(VPInterface::int32 player, VPInterface::int32 cityId) = 0;

	// Player
	virtual void responseFaithPurchase(VPInterface::int32 player, VPInterface::int32 faithPurchaseType,
		VPInterface::int32 faithPurchaseIndex) = 0;
	virtual void responseLaunch(VPInterface::int32 player, VPInterface::int32 victory) = 0;
	virtual void responseResearch(VPInterface::int32 player, VPInterface::int32 tech, VPInterface::int32 discover,
		VPInterface::int32 playerToStealFrom, bool shift) = 0;
	virtual void responseUpdatePolicies(VPInterface::int32 player, bool notPolicyBranch, VPInterface::int32 id,
		bool value) = 0;
	virtual void responseChangeIdeology(VPInterface::int32 player) = 0;
	//! branch: PolicyBranchTypes. No send: only the legacy engine has a command for it.
	virtual void responseIdeologyChoice(VPInterface::int32 player, VPInterface::int32 branch) = 0;
	virtual void responseGreatPersonChoice(VPInterface::int32 player, VPInterface::int32 unit) = 0;
	virtual void responseMayaBonusChoice(VPInterface::int32 player, VPInterface::int32 unit) = 0;
	virtual void responseFaithGreatPersonChoice(VPInterface::int32 player, VPInterface::int32 unit) = 0;
	virtual void responseGoodyChoice(VPInterface::int32 player, VPInterface::int32 plotX, VPInterface::int32 plotY,
		VPInterface::int32 goody, VPInterface::int32 unitId) = 0;
	//! choice: ArchaeologyChoiceType. No send: only the legacy engine has a command for it.
	virtual void responseArchaeologyChoice(VPInterface::int32 player, VPInterface::int32 choice) = 0;
	virtual void responseExtendedGame(VPInterface::int32 player) = 0;

	// Religion
	virtual void responseFoundPantheon(VPInterface::int32 player, VPInterface::int32 belief) = 0;
	virtual void responseFoundReligion(VPInterface::int32 player, VPInterface::int32 religion, const char* name,
		VPInterface::int32 belief1, VPInterface::int32 belief2, VPInterface::int32 belief3, VPInterface::int32 belief4,
		VPInterface::int32 cityX, VPInterface::int32 cityY) = 0;
	virtual void responseEnhanceReligion(VPInterface::int32 player, VPInterface::int32 religion, const char* name,
		VPInterface::int32 belief1, VPInterface::int32 belief2, VPInterface::int32 cityX, VPInterface::int32 cityY) = 0;

	// Espionage
	virtual void responseMoveSpy(VPInterface::int32 player, VPInterface::int32 spyIndex,
		VPInterface::int32 targetPlayer, VPInterface::int32 targetCity, bool asDiplomat) = 0;
	virtual void responseStageCoup(VPInterface::int32 spyPlayer, VPInterface::int32 spyIndex) = 0;

	// Great works
	virtual void responseSetSwappableGreatWork(VPInterface::int32 player, VPInterface::int32 workClass,
		VPInterface::int32 workIndex) = 0;
	virtual void responseSwapGreatWorks(VPInterface::int32 player1, VPInterface::int32 work1,
		VPInterface::int32 player2, VPInterface::int32 work2) = 0;
	//! On the legacy engine this message also carries the gamecore's own commands (events, vassals, worker plans, ...),
	//! packed into its arguments.
	virtual void responseMoveGreatWorks(VPInterface::int32 player, VPInterface::int32 city1,
		VPInterface::int32 buildingClass1, VPInterface::int32 workIndex1, VPInterface::int32 city2,
		VPInterface::int32 buildingClass2, VPInterface::int32 workIndex2) = 0;

	// City-states
	virtual void responseMinorPledgeProtection(VPInterface::int32 major, VPInterface::int32 minor, bool protect,
		bool pledgeNowBroken) = 0;
	virtual void responseMinorGiftGold(VPInterface::int32 player, VPInterface::int32 minor,
		VPInterface::int32 gold) = 0;
	virtual void responseMinorGiftTileImprovement(VPInterface::int32 major, VPInterface::int32 minor,
		VPInterface::int32 plotX, VPInterface::int32 plotY) = 0;
	virtual void responseMinorBullyGold(VPInterface::int32 bully, VPInterface::int32 minor,
		VPInterface::int32 gold) = 0;
	virtual void responseMinorBullyUnit(VPInterface::int32 bully, VPInterface::int32 minor,
		VPInterface::int32 unitType) = 0;
	virtual void responseMinorBuyout(VPInterface::int32 major, VPInterface::int32 minor) = 0;
	virtual void responseMinorNoUnitSpawning(VPInterface::int32 player, VPInterface::int32 minor, bool value) = 0;
	virtual void responseLiberatePlayer(VPInterface::int32 player, VPInterface::int32 liberatedPlayer,
		VPInterface::int32 cityId) = 0;

	// World Congress
	virtual void responseLeagueVoteEnact(VPInterface::int32 league, VPInterface::int32 resolutionId,
		VPInterface::int32 voter, VPInterface::int32 numVotes, VPInterface::int32 choice) = 0;
	virtual void responseLeagueVoteRepeal(VPInterface::int32 league, VPInterface::int32 resolutionId,
		VPInterface::int32 voter, VPInterface::int32 numVotes, VPInterface::int32 choice) = 0;
	virtual void responseLeagueVoteAbstain(VPInterface::int32 league, VPInterface::int32 voter,
		VPInterface::int32 numVotes) = 0;
	virtual void responseLeagueProposeEnact(VPInterface::int32 league, VPInterface::int32 resolution,
		VPInterface::int32 proposer, VPInterface::int32 choice) = 0;
	virtual void responseLeagueProposeRepeal(VPInterface::int32 league, VPInterface::int32 resolutionId,
		VPInterface::int32 proposer) = 0;
	virtual void responseLeagueEditName(VPInterface::int32 league, VPInterface::int32 player, const char* name) = 0;

	// Diplomacy
	virtual void responseFromUIDiploEvent(VPInterface::int32 player, VPInterface::int32 otherPlayer,
		VPInterface::int32 event, VPInterface::int32 arg1, VPInterface::int32 arg2) = 0;
	virtual void responseChangeWar(VPInterface::int32 player, VPInterface::int32 rivalTeam, bool war) = 0;
	virtual void responseIgnoreWarning(VPInterface::int32 player, VPInterface::int32 rivalTeam) = 0;
	virtual void responseDiploVote(VPInterface::int32 player, VPInterface::int32 votePlayer) = 0;
	//! A deal between two humans was accepted, rejected or withdrawn; actBy: who did it. Finalizes the deal and
	//! notifies both. No send: the engine sends it when the user answers.
	virtual void responsePlayerDealFinalized(VPInterface::int32 fromPlayer, VPInterface::int32 toPlayer,
		VPInterface::int32 actBy, bool accepted) = 0;

	//! Sends the sync checks for all objects of one kind that this client is responsible for (see ISyncArchive).
	//! objects: SyncObjectTypes. Does nothing outside of network multiplayer. Changes nothing in the game.
	virtual void sendSyncChecks(VPInterface::int32 objects) = 0;

	// The game's random number generator. The engine compares it between the clients (network multiplayer).
	virtual void getSyncRandomState(SyncRandomState* state) const = 0;
	virtual void setSyncRandomState(const SyncRandomState* state) = 0;
	//! Compares the state another client has sent with the own one, and logs a difference. false: they differ.
	virtual bool checkSyncRandomState(const SyncRandomState* remoteState) const = 0;
};

#endif
