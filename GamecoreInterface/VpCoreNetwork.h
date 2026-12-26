#pragma once
#ifndef INCLUDED_VP_CORE_NETWORK
#define INCLUDED_VP_CORE_NETWORK

// INetworkResponses: applies the commands of IEngineNetwork (VpEngineNetwork.h) when they arrive. Every client, the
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

#include "!VpBasicTypes.h"

//! State of the game's synchronous random number generator.
struct SyncRandomState {
	VpInterface::uint64 seed;
	VpInterface::uint32 callCount;
	VpInterface::uint32 resetCount;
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
	virtual bool compare(const ConstArray<VpInterface::uint8>& data) const = 0;
	//! Takes over the sender's values, except for members that are only compared. A unit whose position changes is also
	//! moved to its new plot. Changes the game; the same rules as for INetworkResponses.
	virtual void apply(const ConstArray<VpInterface::uint8>& data) = 0;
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
	virtual void responsePlayerOption(VpInterface::int32 player, VpInterface::int32 playerOption, bool value) = 0;

	// Units
	virtual void responsePushMission(VpInterface::int32 player, VpInterface::int32 unitId, VpInterface::int32 mission,
		VpInterface::int32 data1, VpInterface::int32 data2, VpInterface::int32 flags, bool shift) = 0;
	virtual void responseSwapUnits(VpInterface::int32 player, VpInterface::int32 unitId, VpInterface::int32 mission,
		VpInterface::int32 data1, VpInterface::int32 data2, VpInterface::int32 flags, bool shift) = 0;
	virtual void responseAutoMission(VpInterface::int32 player, VpInterface::int32 unitId) = 0;
	virtual void responseDoCommand(VpInterface::int32 player, VpInterface::int32 unitId, VpInterface::int32 command,
		VpInterface::int32 data1, VpInterface::int32 data2, bool alt) = 0;
	virtual void responseRenameUnit(VpInterface::int32 player, VpInterface::int32 unitId, const char* name) = 0;
	virtual void responseGiftUnit(VpInterface::int32 player, VpInterface::int32 minor, VpInterface::int32 unitId) = 0;
	virtual void responseReturnCivilian(VpInterface::int32 player, bool returnIt, VpInterface::int32 toPlayer,
		VpInterface::int32 unitId) = 0;
	virtual void responseBarbarianRansom(VpInterface::int32 player, VpInterface::int32 optionChosen,
		VpInterface::int32 unitId) = 0;
	//! Kills the unit. No send: only the legacy engine has a command for it.
	virtual void responseDestroyUnit(VpInterface::int32 player, VpInterface::int32 unitId) = 0;
	virtual void responseAdvancedStartAction(VpInterface::int32 action, VpInterface::int32 player, VpInterface::int32 x,
		VpInterface::int32 y, VpInterface::int32 data, bool add) = 0;

	// Cities
	virtual void responsePushOrder(VpInterface::int32 player, VpInterface::int32 cityId, VpInterface::int32 order,
		VpInterface::int32 data, bool alt, bool shift, bool ctrl) = 0;
	virtual void responsePopOrder(VpInterface::int32 player, VpInterface::int32 cityId, VpInterface::int32 num) = 0;
	virtual void responseSwapOrder(VpInterface::int32 player, VpInterface::int32 cityId, VpInterface::int32 num) = 0;
	virtual void responsePurchase(VpInterface::int32 player, VpInterface::int32 cityId, VpInterface::int32 unitType,
		VpInterface::int32 buildingType, VpInterface::int32 projectType, VpInterface::int32 purchaseYield) = 0;
	virtual void responseDoTask(VpInterface::int32 player, VpInterface::int32 cityId, VpInterface::int32 task,
		VpInterface::int32 data1, VpInterface::int32 data2, bool option, bool alt, bool shift, bool ctrl) = 0;
	virtual void responseRenameCity(VpInterface::int32 player, VpInterface::int32 cityId, const char* name) = 0;
	virtual void responseCityBuyPlot(VpInterface::int32 player, VpInterface::int32 cityId, VpInterface::int32 x,
		VpInterface::int32 y) = 0;
	virtual void responseSellBuilding(VpInterface::int32 player, VpInterface::int32 cityId,
		VpInterface::int32 building) = 0;
	virtual void responseSetCityAIFocus(VpInterface::int32 player, VpInterface::int32 cityId,
		VpInterface::int32 focus) = 0;
	virtual void responseSetCityAvoidGrowth(VpInterface::int32 player, VpInterface::int32 cityId, bool avoidGrowth) = 0;
	virtual void responseUpdateCityCitizens(VpInterface::int32 player, VpInterface::int32 cityId) = 0;

	// Player
	virtual void responseFaithPurchase(VpInterface::int32 player, VpInterface::int32 faithPurchaseType,
		VpInterface::int32 faithPurchaseIndex) = 0;
	virtual void responseLaunch(VpInterface::int32 player, VpInterface::int32 victory) = 0;
	virtual void responseResearch(VpInterface::int32 player, VpInterface::int32 tech, VpInterface::int32 discover,
		VpInterface::int32 playerToStealFrom, bool shift) = 0;
	virtual void responseUpdatePolicies(VpInterface::int32 player, bool notPolicyBranch, VpInterface::int32 id,
		bool value) = 0;
	virtual void responseChangeIdeology(VpInterface::int32 player) = 0;
	//! branch: PolicyBranchTypes. No send: only the legacy engine has a command for it.
	virtual void responseIdeologyChoice(VpInterface::int32 player, VpInterface::int32 branch) = 0;
	virtual void responseGreatPersonChoice(VpInterface::int32 player, VpInterface::int32 unit) = 0;
	virtual void responseMayaBonusChoice(VpInterface::int32 player, VpInterface::int32 unit) = 0;
	virtual void responseFaithGreatPersonChoice(VpInterface::int32 player, VpInterface::int32 unit) = 0;
	virtual void responseGoodyChoice(VpInterface::int32 player, VpInterface::int32 plotX, VpInterface::int32 plotY,
		VpInterface::int32 goody, VpInterface::int32 unitId) = 0;
	//! choice: ArchaeologyChoiceType. No send: only the legacy engine has a command for it.
	virtual void responseArchaeologyChoice(VpInterface::int32 player, VpInterface::int32 choice) = 0;
	virtual void responseExtendedGame(VpInterface::int32 player) = 0;

	// Religion
	virtual void responseFoundPantheon(VpInterface::int32 player, VpInterface::int32 belief) = 0;
	virtual void responseFoundReligion(VpInterface::int32 player, VpInterface::int32 religion, const char* name,
		VpInterface::int32 belief1, VpInterface::int32 belief2, VpInterface::int32 belief3, VpInterface::int32 belief4,
		VpInterface::int32 cityX, VpInterface::int32 cityY) = 0;
	virtual void responseEnhanceReligion(VpInterface::int32 player, VpInterface::int32 religion, const char* name,
		VpInterface::int32 belief1, VpInterface::int32 belief2, VpInterface::int32 cityX, VpInterface::int32 cityY) = 0;

	// Espionage
	virtual void responseMoveSpy(VpInterface::int32 player, VpInterface::int32 spyIndex,
		VpInterface::int32 targetPlayer, VpInterface::int32 targetCity, bool asDiplomat) = 0;
	virtual void responseStageCoup(VpInterface::int32 spyPlayer, VpInterface::int32 spyIndex) = 0;

	// Great works
	virtual void responseSetSwappableGreatWork(VpInterface::int32 player, VpInterface::int32 workClass,
		VpInterface::int32 workIndex) = 0;
	virtual void responseSwapGreatWorks(VpInterface::int32 player1, VpInterface::int32 work1,
		VpInterface::int32 player2, VpInterface::int32 work2) = 0;
	//! On the legacy engine this message also carries the gamecore's own commands (events, vassals, worker plans, ...),
	//! packed into its arguments.
	virtual void responseMoveGreatWorks(VpInterface::int32 player, VpInterface::int32 city1,
		VpInterface::int32 buildingClass1, VpInterface::int32 workIndex1, VpInterface::int32 city2,
		VpInterface::int32 buildingClass2, VpInterface::int32 workIndex2) = 0;

	// City-states
	virtual void responseMinorPledgeProtection(VpInterface::int32 major, VpInterface::int32 minor, bool protect,
		bool pledgeNowBroken) = 0;
	virtual void responseMinorGiftGold(VpInterface::int32 player, VpInterface::int32 minor,
		VpInterface::int32 gold) = 0;
	virtual void responseMinorGiftTileImprovement(VpInterface::int32 major, VpInterface::int32 minor,
		VpInterface::int32 plotX, VpInterface::int32 plotY) = 0;
	virtual void responseMinorBullyGold(VpInterface::int32 bully, VpInterface::int32 minor,
		VpInterface::int32 gold) = 0;
	virtual void responseMinorBullyUnit(VpInterface::int32 bully, VpInterface::int32 minor,
		VpInterface::int32 unitType) = 0;
	virtual void responseMinorBuyout(VpInterface::int32 major, VpInterface::int32 minor) = 0;
	virtual void responseMinorNoUnitSpawning(VpInterface::int32 player, VpInterface::int32 minor, bool value) = 0;
	virtual void responseLiberatePlayer(VpInterface::int32 player, VpInterface::int32 liberatedPlayer,
		VpInterface::int32 cityId) = 0;

	// World Congress
	virtual void responseLeagueVoteEnact(VpInterface::int32 league, VpInterface::int32 resolutionId,
		VpInterface::int32 voter, VpInterface::int32 numVotes, VpInterface::int32 choice) = 0;
	virtual void responseLeagueVoteRepeal(VpInterface::int32 league, VpInterface::int32 resolutionId,
		VpInterface::int32 voter, VpInterface::int32 numVotes, VpInterface::int32 choice) = 0;
	virtual void responseLeagueVoteAbstain(VpInterface::int32 league, VpInterface::int32 voter,
		VpInterface::int32 numVotes) = 0;
	virtual void responseLeagueProposeEnact(VpInterface::int32 league, VpInterface::int32 resolution,
		VpInterface::int32 proposer, VpInterface::int32 choice) = 0;
	virtual void responseLeagueProposeRepeal(VpInterface::int32 league, VpInterface::int32 resolutionId,
		VpInterface::int32 proposer) = 0;
	virtual void responseLeagueEditName(VpInterface::int32 league, VpInterface::int32 player, const char* name) = 0;

	// Diplomacy
	virtual void responseFromUIDiploEvent(VpInterface::int32 player, VpInterface::int32 otherPlayer,
		VpInterface::int32 event, VpInterface::int32 arg1, VpInterface::int32 arg2) = 0;
	virtual void responseChangeWar(VpInterface::int32 player, VpInterface::int32 rivalTeam, bool war) = 0;
	virtual void responseIgnoreWarning(VpInterface::int32 player, VpInterface::int32 rivalTeam) = 0;
	virtual void responseDiploVote(VpInterface::int32 player, VpInterface::int32 votePlayer) = 0;
	//! A deal between two humans was accepted, rejected or withdrawn; actBy: who did it. Finalizes the deal and
	//! notifies both. No send: the engine sends it when the user answers.
	virtual void responsePlayerDealFinalized(VpInterface::int32 fromPlayer, VpInterface::int32 toPlayer,
		VpInterface::int32 actBy, bool accepted) = 0;

	//! Sends the sync checks for all objects of one kind that this client is responsible for (see ISyncArchive).
	//! objects: SyncObjectTypes. Does nothing outside of network multiplayer. Changes nothing in the game.
	virtual void sendSyncChecks(VpInterface::int32 objects) = 0;

	// The game's random number generator. The engine compares it between the clients (network multiplayer).
	virtual void getSyncRandomState(SyncRandomState* state) const = 0;
	virtual void setSyncRandomState(const SyncRandomState* state) = 0;
	//! Compares the state another client has sent with the own one, and logs a difference. false: they differ.
	virtual bool checkSyncRandomState(const SyncRandomState* remoteState) const = 0;
};

#endif
