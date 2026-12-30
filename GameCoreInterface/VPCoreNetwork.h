#pragma once
#ifndef INCLUDED_VP_CORE_NETWORK
#define INCLUDED_VP_CORE_NETWORK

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
	vp_uint64 seed;
	vp_uint32 callCount;
	vp_uint32 resetCount;
};
VP_ASSERT_SIZE(SyncRandomState, 16, 16);

//! ISyncArchive: the synced members of one player, city, unit or plot, for the sync checks of a network multiplayer
//! game. They find clients whose games have drifted apart, and repair small differences.
//!
//! - The engine calls INetworkResponses::sendSyncChecks at a moment that is the same in the command stream for everyone.
//!   The gamecore then sends the members that have changed since its last check, one message per object, with
//!   IEngineNetwork::send*SyncCheck. Each object is sent by one client only: the one whose player owns it, or the host
//!   for the AI players.
//! - Every other client that gets such a message looks the object up and passes the data to its archive: compare, and if
//!   that returns false, apply. An object that does not exist there cannot be repaired: the engine should resync.
//!
//! The data is opaque to the engine. Data that another version of the gamecore has sent is recognized: compare logs it
//! and returns true, apply does nothing.
struct ISyncArchive {
	//! Compares the sender's values with the own ones and logs every member that differs. true: all are the same.
	//! Needs the read lock.
	virtual bool compare(const ConstArray<vp_uint8>& data) const = 0;
	//! Takes over the sender's values, except for members that are only compared. A unit whose position changes is also
	//! moved to its new plot. Changes the game; the same rules as for INetworkResponses.
	virtual void apply(const ConstArray<vp_uint8>& data) = 0;
};

//! For INetworkResponses::sendSyncChecks.
enum SyncObjectTypes {
	SYNC_OBJECT_PLAYERS,
	SYNC_OBJECT_CITIES,
	SYNC_OBJECT_UNITS,
	SYNC_OBJECT_PLOTS
};

struct INetworkResponses {
	// Options
	virtual void responsePlayerOption(vp_int32 player, vp_int32 playerOption, bool value) = 0;

	// Units
	virtual void responsePushMission(vp_int32 player, vp_int32 unitId, vp_int32 mission,
		vp_int32 data1, vp_int32 data2, vp_int32 flags, bool shift) = 0;
	virtual void responseSwapUnits(vp_int32 player, vp_int32 unitId, vp_int32 mission,
		vp_int32 data1, vp_int32 data2, vp_int32 flags, bool shift) = 0;
	virtual void responseAutoMission(vp_int32 player, vp_int32 unitId) = 0;
	virtual void responseDoCommand(vp_int32 player, vp_int32 unitId, vp_int32 command,
		vp_int32 data1, vp_int32 data2, bool alt) = 0;
	virtual void responseRenameUnit(vp_int32 player, vp_int32 unitId, const char* name) = 0;
	virtual void responseGiftUnit(vp_int32 player, vp_int32 minor, vp_int32 unitId) = 0;
	virtual void responseReturnCivilian(vp_int32 player, bool returnIt, vp_int32 toPlayer,
		vp_int32 unitId) = 0;
	virtual void responseBarbarianRansom(vp_int32 player, vp_int32 optionChosen,
		vp_int32 unitId) = 0;
	//! Kills the unit. No send: only the legacy engine has a command for it.
	virtual void responseDestroyUnit(vp_int32 player, vp_int32 unitId) = 0;
	virtual void responseAdvancedStartAction(vp_int32 action, vp_int32 player, vp_int32 x,
		vp_int32 y, vp_int32 data, bool add) = 0;

	// Cities
	virtual void responsePushOrder(vp_int32 player, vp_int32 cityId, vp_int32 order,
		vp_int32 data, bool alt, bool shift, bool ctrl) = 0;
	virtual void responsePopOrder(vp_int32 player, vp_int32 cityId, vp_int32 num) = 0;
	virtual void responseSwapOrder(vp_int32 player, vp_int32 cityId, vp_int32 num) = 0;
	virtual void responsePurchase(vp_int32 player, vp_int32 cityId, vp_int32 unitType,
		vp_int32 buildingType, vp_int32 projectType, vp_int32 purchaseYield) = 0;
	virtual void responseDoTask(vp_int32 player, vp_int32 cityId, vp_int32 task,
		vp_int32 data1, vp_int32 data2, bool option, bool alt, bool shift, bool ctrl) = 0;
	virtual void responseRenameCity(vp_int32 player, vp_int32 cityId, const char* name) = 0;
	virtual void responseCityBuyPlot(vp_int32 player, vp_int32 cityId, vp_int32 x,
		vp_int32 y) = 0;
	virtual void responseSellBuilding(vp_int32 player, vp_int32 cityId,
		vp_int32 building) = 0;
	virtual void responseSetCityAIFocus(vp_int32 player, vp_int32 cityId,
		vp_int32 focus) = 0;
	virtual void responseSetCityAvoidGrowth(vp_int32 player, vp_int32 cityId, bool avoidGrowth) = 0;
	virtual void responseUpdateCityCitizens(vp_int32 player, vp_int32 cityId) = 0;

	// Player
	virtual void responseFaithPurchase(vp_int32 player, vp_int32 faithPurchaseType,
		vp_int32 faithPurchaseIndex) = 0;
	virtual void responseLaunch(vp_int32 player, vp_int32 victory) = 0;
	virtual void responseResearch(vp_int32 player, vp_int32 tech, vp_int32 discover,
		vp_int32 playerToStealFrom, bool shift) = 0;
	virtual void responseUpdatePolicies(vp_int32 player, bool notPolicyBranch, vp_int32 id,
		bool value) = 0;
	virtual void responseChangeIdeology(vp_int32 player) = 0;
	//! branch: PolicyBranchTypes. No send: only the legacy engine has a command for it.
	virtual void responseIdeologyChoice(vp_int32 player, vp_int32 branch) = 0;
	virtual void responseGreatPersonChoice(vp_int32 player, vp_int32 unit) = 0;
	virtual void responseMayaBonusChoice(vp_int32 player, vp_int32 unit) = 0;
	virtual void responseFaithGreatPersonChoice(vp_int32 player, vp_int32 unit) = 0;
	virtual void responseGoodyChoice(vp_int32 player, vp_int32 plotX, vp_int32 plotY,
		vp_int32 goody, vp_int32 unitId) = 0;
	//! choice: ArchaeologyChoiceType. No send: only the legacy engine has a command for it.
	virtual void responseArchaeologyChoice(vp_int32 player, vp_int32 choice) = 0;
	virtual void responseExtendedGame(vp_int32 player) = 0;

	// Religion
	virtual void responseFoundPantheon(vp_int32 player, vp_int32 belief) = 0;
	virtual void responseFoundReligion(vp_int32 player, vp_int32 religion, const char* name,
		vp_int32 belief1, vp_int32 belief2, vp_int32 belief3, vp_int32 belief4,
		vp_int32 cityX, vp_int32 cityY) = 0;
	virtual void responseEnhanceReligion(vp_int32 player, vp_int32 religion, const char* name,
		vp_int32 belief1, vp_int32 belief2, vp_int32 cityX, vp_int32 cityY) = 0;

	// Espionage
	virtual void responseMoveSpy(vp_int32 player, vp_int32 spyIndex,
		vp_int32 targetPlayer, vp_int32 targetCity, bool asDiplomat) = 0;
	virtual void responseStageCoup(vp_int32 spyPlayer, vp_int32 spyIndex) = 0;

	// Great works
	virtual void responseSetSwappableGreatWork(vp_int32 player, vp_int32 workClass,
		vp_int32 workIndex) = 0;
	virtual void responseSwapGreatWorks(vp_int32 player1, vp_int32 work1,
		vp_int32 player2, vp_int32 work2) = 0;
	//! On the legacy engine this message also carries the gamecore's own commands (events, vassals, worker plans, ...),
	//! packed into its arguments.
	virtual void responseMoveGreatWorks(vp_int32 player, vp_int32 city1,
		vp_int32 buildingClass1, vp_int32 workIndex1, vp_int32 city2,
		vp_int32 buildingClass2, vp_int32 workIndex2) = 0;

	// City-states
	virtual void responseMinorPledgeProtection(vp_int32 major, vp_int32 minor, bool protect,
		bool pledgeNowBroken) = 0;
	virtual void responseMinorGiftGold(vp_int32 player, vp_int32 minor,
		vp_int32 gold) = 0;
	virtual void responseMinorGiftTileImprovement(vp_int32 major, vp_int32 minor,
		vp_int32 plotX, vp_int32 plotY) = 0;
	virtual void responseMinorBullyGold(vp_int32 bully, vp_int32 minor,
		vp_int32 gold) = 0;
	virtual void responseMinorBullyUnit(vp_int32 bully, vp_int32 minor,
		vp_int32 unitType) = 0;
	virtual void responseMinorBuyout(vp_int32 major, vp_int32 minor) = 0;
	virtual void responseMinorNoUnitSpawning(vp_int32 player, vp_int32 minor, bool value) = 0;
	virtual void responseLiberatePlayer(vp_int32 player, vp_int32 liberatedPlayer,
		vp_int32 cityId) = 0;

	// World Congress
	virtual void responseLeagueVoteEnact(vp_int32 league, vp_int32 resolutionId,
		vp_int32 voter, vp_int32 numVotes, vp_int32 choice) = 0;
	virtual void responseLeagueVoteRepeal(vp_int32 league, vp_int32 resolutionId,
		vp_int32 voter, vp_int32 numVotes, vp_int32 choice) = 0;
	virtual void responseLeagueVoteAbstain(vp_int32 league, vp_int32 voter,
		vp_int32 numVotes) = 0;
	virtual void responseLeagueProposeEnact(vp_int32 league, vp_int32 resolution,
		vp_int32 proposer, vp_int32 choice) = 0;
	virtual void responseLeagueProposeRepeal(vp_int32 league, vp_int32 resolutionId,
		vp_int32 proposer) = 0;
	virtual void responseLeagueEditName(vp_int32 league, vp_int32 player, const char* name) = 0;

	// Diplomacy
	virtual void responseFromUIDiploEvent(vp_int32 player, vp_int32 otherPlayer,
		vp_int32 event, vp_int32 arg1, vp_int32 arg2) = 0;
	virtual void responseChangeWar(vp_int32 player, vp_int32 rivalTeam, bool war) = 0;
	virtual void responseIgnoreWarning(vp_int32 player, vp_int32 rivalTeam) = 0;
	virtual void responseDiploVote(vp_int32 player, vp_int32 votePlayer) = 0;
	//! A deal between two humans was accepted, rejected or withdrawn; actBy: who did it. Finalizes the deal and
	//! notifies both. No send: the engine sends it when the user answers.
	virtual void responsePlayerDealFinalized(vp_int32 fromPlayer, vp_int32 toPlayer,
		vp_int32 actBy, bool accepted) = 0;

	//! Sends the sync checks for all objects of one kind that this client is responsible for (see ISyncArchive).
	//! objects: SyncObjectTypes. Does nothing outside of network multiplayer. Changes nothing in the game.
	virtual void sendSyncChecks(vp_int32 objects) = 0;

	// The game's random number generator. The engine compares it between the clients (network multiplayer).
	virtual void getSyncRandomState(SyncRandomState* state) const = 0;
	virtual void setSyncRandomState(const SyncRandomState* state) = 0;
	//! Compares the state another client has sent with the own one, and logs a difference. false: they differ.
	virtual bool checkSyncRandomState(const SyncRandomState* remoteState) const = 0;
};

#endif
