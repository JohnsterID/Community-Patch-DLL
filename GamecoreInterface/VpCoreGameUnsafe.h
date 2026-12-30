#pragma once
#ifndef INCLUDED_VP_CORE_GAME_UNSAFE
#define INCLUDED_VP_CORE_GAME_UNSAFE

// IGameUnsafe: everything the engine can change in a running game except through the network commands
// (INetworkResponses). A collection, not a design: sorting the groups into better places comes later.
//
// The functions neither take nor check a lock. The engine must keep its threads from racing: no other thread may read
// or change the game during a call. It may use the write lock for that (IGameCore::acquireWriteLock), which is refused
// while another thread updates the game. Exception: update.
// After a call, treat every IUnit, ICity and IDeal pointer and every text as invalid; keep handles across it.
//
// aiPlayer: the AI player that acts. Players: PlayerTypes. Plots: a plot index.

#include "!VpBasicTypes.h"
#include "!VpGameObjects.h"

struct IGameUnsafe {
	//! Advances the game: AI turns, turn changes, missions, ... Call it again and again while a game is running, always
	//! one call at a time. It takes the update and the write lock itself, so the calling thread must not hold the read
	//! lock. It lifts the write lock now and then: other threads that only read (with the read lock) may run meanwhile.
	virtual void update() = 0;

	//==================================================================================================================
	// Change the game directly

	virtual void setPausePlayer(vp_int32 player) = 0;              //!< NO_PLAYER: continue
	virtual void setDebugMode(bool debugMode) = 0;
	virtual void endTurnTimerReset() = 0;
	virtual void endTurnTimerSemaphoreIncrement() = 0;
	virtual void endTurnTimerSemaphoreDecrement() = 0;
	virtual void unitIsMoving() = 0;
	virtual void setTurnActive(vp_int32 player, bool active, bool doTurn = true) = 0;
	//! Not a plain query: it also advances and resets the turn timers.
	virtual bool hasTurnTimerExpired(vp_int32 player) = 0;
	//! type: NotificationTypes. Returns the notification's id, -1 if none was added.
	virtual vp_int32 addNotification(vp_int32 player, vp_int32 type, const char* message,
		const char* summary, vp_int32 x, vp_int32 y, vp_int32 gameData,
		vp_int32 extraGameData = -1) = 0;
	virtual void dismissNotification(vp_int32 player, vp_int32 notification, bool userInvoked) = 0;
	virtual void rebroadcastNotifications(vp_int32 player) = 0;
	virtual void activeDiplomacyRequestComplete(vp_int32 player) = 0;
	//! statement: DiploStatementTypes. For testing.
	virtual void testUIDiploStatement(vp_int32 aiPlayer, vp_int32 toPlayer,
		vp_int32 statement, vp_int32 arg1) = 0;

	//==================================================================================================================
	// Settings of IPregame that also change during a game. Before a game these functions are the way to set them, too.
	// player: 0 <= player < MAX_PLAYERS.

	virtual void setActivePlayer(vp_int32 player) = 0;             //!< the pregame setting only
	virtual void setSlotStatus(vp_int32 player, vp_int32 slotStatus) = 0; //!< SlotStatus
	virtual void setSlotClaim(vp_int32 player, vp_int32 slotClaim) = 0;   //!< SlotClaim
	virtual void setNetID(vp_int32 player, vp_int32 netId) = 0;
	virtual void setNickname(vp_int32 player, const char* nickname) = 0;
	//! Does nothing if the local player is to be ready but cannot (IPregame::canReadyLocalPlayer).
	virtual void setReady(vp_int32 player, bool ready) = 0;
	//! handicap: HandicapTypes. For a human it is also remembered for when an AI has replaced them.
	virtual void setHandicap(vp_int32 player, vp_int32 handicap) = 0;
	//! Corrects the handicap after the slot has changed between human and AI, which must have the AI handicap.
	virtual void verifyHandicap(vp_int32 player, bool humanPlayerSwap = false) = 0;
	//! Asks the engine to move the connected players to their slots (network games), e.g. after loading a save.
	virtual void reseatConnectedPlayers() = 0;
	virtual void setPitBossTurnTime(vp_int32 turnTime) = 0;
	virtual void setTurnNotifySteamInvite(vp_int32 player, bool notify) = 0;
	virtual void setTurnNotifyEmail(vp_int32 player, bool notify) = 0;
	virtual void setTurnNotifyEmailAddress(vp_int32 player, const char* address) = 0;
	virtual void setQuickCombat(bool quickCombat) = 0;                       //!< also sets the game option
	virtual void setQuickMovement(bool quickMovement) = 0;
	virtual void setCityScreenBlocked(bool blocked) = 0;

	//==================================================================================================================
	// Apply a network message that has arrived. The commands: INetworkResponses.

	virtual void setLastTurnAICivsProcessed() = 0;
	virtual void sendPlayerOptions(bool force = false) = 0;
	virtual void turnTimerSync(float curTurnTime, float turnStartTime) = 0;
	virtual void setBusyUnitUpdatesRemaining(vp_int32 player, vp_int32 updateCount) = 0;
	virtual void playerDisconnected(vp_int32 player) = 0;
	virtual void playerReconnected(vp_int32 player) = 0;
	virtual void addProposedDeal(DealHandle deal) = 0;
	//! false: nothing was finalized, e.g. because there was no such proposal.
	virtual bool finalizeDeal(vp_int32 fromPlayer, vp_int32 toPlayer, bool accepted) = 0;
	virtual void doAcceptedDeal(vp_int32 aiPlayer, vp_int32 fromPlayer, DealHandle deal,
		vp_int32 dealValueToMe, vp_int32 valueImOffering,
		vp_int32 valueTheyreOffering) = 0;
	virtual void doAcceptedDemand(vp_int32 aiPlayer, vp_int32 fromPlayer, DealHandle deal) = 0;

	//==================================================================================================================
	// User input that mostly ends in sending a network command

	virtual void selectionListMove(vp_int32 plot, bool shift) = 0;
	virtual void handleAction(vp_int32 action) = 0;                //!< see IGame::getAction
	//! Finds out what keeps the active player from ending the turn (EndTurnBlockingTypes), for the engine and for the scripts.
	//! The gamecore does not do it by itself: an engine that never calls it lets the player end a turn over open choices.
	virtual void updateTestEndTurn() = 0;
	//! Returns the AI's DealOfferResponseTypes.
	virtual vp_int32 doHumanOfferDealToThisAI(vp_int32 aiPlayer, DealHandle deal) = 0;
	//! Returns the AI's DemandResponseTypes.
	virtual vp_int32 doHumanDemand(vp_int32 aiPlayer, DealHandle deal) = 0;

	//==================================================================================================================
	// User interface and display

	// Selection
	virtual void selectUnit(UnitHandle unit, bool clear, bool toggle = false, bool sound = false) = 0;
	virtual void selectGroup(UnitHandle unit, bool shift, bool ctrl, bool alt) = 0;
	virtual void selectAll(vp_int32 plot) = 0;
	virtual void selectSettler() = 0;
	virtual void cycleUnits(bool clear, bool forward = true, bool workers = false) = 0;
	virtual bool cyclePlotUnits(vp_int32 plot, bool forward = true, bool automatic = false,
		vp_int32 count = -1) = 0;
	virtual void updateSelectionList() = 0;

	virtual void activateNotification(vp_int32 player, vp_int32 notification) = 0;
	virtual void doBeginDiploWithHuman(vp_int32 aiPlayer) = 0;
	//! What the AI leader says. message: DiploMessageTypes; optionalKey: a text key for the message's first argument.
	//! The text (UTF-8) is kept in the AI player: valid until the next one for the same player.
	virtual const char* getDiploStringForMessage(vp_int32 aiPlayer, vp_int32 message,
		vp_int32 forPlayer = -1, const char* optionalKey = "") = 0;

	// Map display
	virtual void updateCenterUnit(vp_int32 plot) = 0;
	virtual void updatePlotLayout(vp_int32 plot, bool debug) = 0;
	virtual void updateMapLayout(bool debug) = 0;
	virtual void updateDeferredFog() = 0;
	//! The text of a debug layer (IGame::getHexDebugLayerName) for a plot, e.g. the danger for a player. Here because
	//! some layers update cached values of the game. buffer receives as much as fits, zero-terminated; returns the
	//! length of the whole text without the terminator, 0: none.
	virtual vp_uint32 getHexDebugLayerString(const char* layer, vp_int32 plot,
		vp_int32 player, const Array<char>& buffer) = 0;
	//! Sends the gameplay events that show the unit in its present state, e.g. after its model has changed with the
	//! era.
	virtual void setupUnitGraphical(UnitHandle unit) = 0;

	//==================================================================================================================
	// Saving. Only these two parts change the game; the others are in the object interfaces.

	//! Writes the game's own part of a save (order of the parts: VpCoreGameSetup.h). Not just a read: it fires the
	//! GameSave script event (if enabled, and not for the first save of a game) and notes in the game that it has been saved.
	virtual void writeGame(VPStreamBase* stream) = 0;
	//! Writes a replay of the game so far. Not just a read: it first records this turn's statistics of every player,
	//! which fires the script event GatherPerTurnReplayStats.
	virtual void writeReplay(VPStreamBase* stream) = 0;

	//==================================================================================================================
	// Scratch deals: deals under construction, not part of the game yet

	//! A new empty deal, found with IGameDeals::getScratchDeal. Free it with destroyScratchDeal. Returns its id.
	virtual vp_uint32 createScratchDeal() = 0;
	virtual void destroyScratchDeal(vp_uint32 id) = 0;
	//! Copies deal into the temporary deal (IGameDeals::getTempDeal).
	virtual void setTempDeal(DealHandle deal) = 0;
	//! Replaces the contents of to. Its handle stays the same.
	virtual void copyDeal(DealHandle to, DealHandle from) = 0;
	//! Replaces the contents of deal with those that IDeal::write has written. Its handle stays the same.
	virtual void readDeal(DealHandle deal, VPStreamBase* stream) = 0;
	//! The AI changes deal until it is acceptable to it. Returns whether it makes that offer.
	virtual bool doEqualizeDealWithHuman(vp_int32 aiPlayer, DealHandle deal, vp_int32 otherPlayer,
		bool* dealGoodToBeginWith, bool* cantMatchDeal) = 0;
};

#endif
