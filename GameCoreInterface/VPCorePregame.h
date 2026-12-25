#pragma once
#ifndef INCLUDED_VP_CORE_PREGAME
#define INCLUDED_VP_CORE_PREGAME

// DRAFT for review.
//
// IPregame: the settings a game is made from. They exist without a game, and stay when the game has been made.
//
// Setters and actions: only while no game is running, that is not from IGameSetup::doGameStarted until the engine has
// stopped updating the game. Anything else is undefined behavior. The few settings that also change during a game (the
// state of the player slots, quick combat, ...) are set through IGameUnsafe, at any time; here they can only be read.
//
// Getters
//  - Numbers and flags: safe at any time without a lock, but the running game changes some of them (e.g. slot status,
//    handicap, game turn), so they can be outdated at once. Exceptions: the game and map options, which are lists.
//  - Texts: UTF-8, never NULL, valid until the setting changes. During a game they need the read lock. Those with a
//    buffer are made for the call: buffer receives as much as fits, zero-terminated; returned is the length of the
//    whole text without the terminator.
//  - All of this only as long as the engine itself does not set anything on another thread.
//
// player: 0 <= player < MAX_PLAYERS. Enums (!VPEnums.h) cross as int32, -1: none; the name says which one.

#include "!VPArray.h"
#include "!VPBasicTypes.h"
#include "VPEngineIniReader.h"
#include "!VPStreamBase.h"

//! A copy of a part of the settings, taken when the object is made. The host of a multiplayer game writes it into a
//! network message; the other clients read it from there and apply it. Made by IPregame::new*Snapshot.
struct IPregameSnapshot {
	virtual void release() = 0;
	virtual bool write(VPStreamBase* stream) = 0;
	//! Replaces the copy. The settings themselves stay as they are until apply.
	virtual bool read(VPStreamBase* stream) = 0;
	//! Puts the copy into the settings. false: it comes from a gamecore with another number of major civilizations;
	//! nothing was applied, and the client leaves the network game.
	virtual bool apply() = 0;
	//! For logs. Valid until the next call on this object.
	virtual const char* getDebugString() = 0;
};

struct IPregame {
	//==================================================================================================================
	// Game

	virtual VPInterface::int32 getGameType() const = 0;                                  //!< GameTypes
	virtual void setGameType(VPInterface::int32 gameType) = 0;
	virtual VPInterface::int32 getGameStartType() const = 0;                             //!< GameStartTypes
	virtual void setGameStartType(VPInterface::int32 gameStartType) = 0;
	virtual VPInterface::int32 getGameMode() const = 0;                                  //!< GameMode
	virtual void setGameMode(VPInterface::int32 gameMode) = 0;
	virtual bool isInternetGame() const = 0;
	virtual void setInternetGame(bool internetGame) = 0;
	virtual bool isPrivateGame() const = 0;
	virtual void setPrivateGame(bool privateGame) = 0;
	// Derived from the settings above
	virtual bool isHotSeat() const = 0;
	virtual bool isHotSeatGame() const = 0;
	virtual bool isNetworkMultiplayerGame() const = 0;
	virtual bool isPitBoss() const = 0;
	virtual bool isPlayByEmail() const = 0;

	virtual bool isGameStarted() const = 0;
	//! true: also picks a civilization for every major player that has none yet, at random.
	virtual void setGameStarted(bool started) = 0;
	virtual const char* getGameName() const = 0;
	virtual void setGameName(const char* name) = 0;
	virtual const char* getVersionString() const = 0;
	virtual void setVersionString(const char* version) = 0;

	virtual VPInterface::int32 getEra() const = 0;                                       //!< EraTypes
	virtual void setEra(VPInterface::int32 era) = 0;
	virtual VPInterface::int32 getGameSpeed() const = 0;                                 //!< GameSpeedTypes
	virtual void setGameSpeed(VPInterface::int32 gameSpeed) = 0;
	virtual VPInterface::int32 getGameTurn() const = 0;
	virtual void setGameTurn(VPInterface::int32 turn) = 0;
	virtual VPInterface::int32 getMaxTurns() const = 0;
	virtual void setMaxTurns(VPInterface::int32 maxTurns) = 0;
	virtual VPInterface::uint32 getSyncRandomSeed() const = 0;
	virtual void setSyncRandomSeed(VPInterface::uint32 seed) = 0;
	virtual VPInterface::int32 getTurnTimer() const = 0;                                 //!< TurnTimerTypes
	virtual void setTurnTimer(VPInterface::int32 turnTimer) = 0;
	virtual float getEndTurnTimerLength() const = 0;
	virtual void setEndTurnTimerLength(float length) = 0;
	virtual VPInterface::int32 getPitBossTurnTime() const = 0;                           //!< set through IGameUnsafe

	virtual bool isVictory(VPInterface::int32 victory) const = 0;                        //!< VictoryTypes
	virtual void setVictory(VPInterface::int32 victory, bool valid) = 0;
	//! valid: by VictoryTypes, no more than there are victories. The others keep their value.
	virtual void setVictories(const ConstArray<bool>& valid) = 0;

	// Game options, by the option's type (e.g. "GAMEOPTION_RAGING_BARBARIANS") or by GameOptionTypes. During a game
	// reading them needs the write lock: an option that has not been set is added with its default from the database.
	// To ask about an option of the running game use IGame::isOption.
	//! false: there is no such option, value stays as it is.
	virtual bool getGameOption(const char* option, VPInterface::int32* value) const = 0;
	virtual bool getGameOptionById(VPInterface::int32 gameOption, VPInterface::int32* value) const = 0;
	//! The options that have been set, 0 <= index < getNumGameOptions(). The type stays valid until an option changes.
	virtual VPInterface::uint32 getNumGameOptions() const = 0;
	virtual const char* getGameOptionByIndex(VPInterface::uint32 index, VPInterface::int32* value) const = 0;
	//! Any type is accepted, also one that is not in the database. false: option is NULL or empty.
	virtual bool setGameOption(const char* option, VPInterface::int32 value) = 0;
	//! false: there is no such option.
	virtual bool setGameOptionById(VPInterface::int32 gameOption, VPInterface::int32 value) = 0;
	virtual void resetGameOptions() = 0;

	//==================================================================================================================
	// Map

	//! The path of the map script or World Builder map, in the engine's file system.
	virtual const char* getMapScriptName() const = 0;
	//! Another name also resets the map options.
	virtual void setMapScriptName(const char* name) = 0;
	virtual bool isWBMapScript() const = 0;
	virtual bool isRandomMapScript() const = 0;
	virtual void setRandomMapScript(bool randomMapScript) = 0;
	virtual VPInterface::uint32 getMapRandomSeed() const = 0;
	virtual void setMapRandomSeed(VPInterface::uint32 seed) = 0;

	virtual VPInterface::int32 getWorldSize() const = 0;                                 //!< WorldSizeTypes
	virtual void setWorldSize(VPInterface::int32 worldSize, bool resetSlots = true) = 0;
	//! Takes the closest world size and changes its grid. players, minorCivs: 0 keeps the default.
	virtual void setCustomWorldSize(VPInterface::int32 width, VPInterface::int32 height, VPInterface::int32 players = 0,
		VPInterface::int32 minorCivs = 0) = 0;
	virtual bool isRandomWorldSize() const = 0;
	virtual void setRandomWorldSize(bool randomWorldSize) = 0;
	// Of the world size as it is set, which can differ from the database after setCustomWorldSize
	virtual const char* getWorldType() const = 0;
	virtual const char* getWorldDescriptionKey() const = 0;
	virtual VPInterface::int32 getWorldDefaultPlayers() const = 0;
	virtual VPInterface::int32 getWorldDefaultMinorCivs() const = 0;

	virtual VPInterface::int32 getClimate() const = 0;                                   //!< ClimateTypes
	virtual void setClimate(VPInterface::int32 climate) = 0;
	virtual VPInterface::int32 getSeaLevel() const = 0;                                  //!< SeaLevelTypes
	virtual void setSeaLevel(VPInterface::int32 seaLevel) = 0;

	//! false: the option has not been set, value stays as it is.
	virtual bool getMapOption(const char* option, VPInterface::int32* value) const = 0;
	//! The options that have been set, 0 <= index < getNumMapOptions(). The name stays valid until an option changes.
	virtual VPInterface::uint32 getNumMapOptions() const = 0;
	virtual const char* getMapOptionByIndex(VPInterface::uint32 index, VPInterface::int32* value) const = 0;
	virtual bool setMapOption(const char* option, VPInterface::int32 value) = 0;
	virtual void resetMapOptions() = 0;

	// World Builder maps and scenarios
	//! The map comes without its players.
	virtual bool isMapNoPlayers() const = 0;
	virtual void setMapNoPlayers(bool noPlayers) = 0;
	virtual bool isLoadWBScenario() const = 0;
	virtual void setLoadWBScenario(bool loadScenario) = 0;
	virtual bool isOverrideScenarioHandicap() const = 0;
	virtual void setOverrideScenarioHandicap(bool overrideHandicap) = 0;
	virtual bool isTransferredMap() const = 0;

	//==================================================================================================================
	// Players

	// State of the slots. Set through IGameUnsafe.
	virtual VPInterface::int32 getSlotStatus(VPInterface::int32 player) const = 0;                    //!< SlotStatus
	virtual VPInterface::int32 getSlotClaim(VPInterface::int32 player) const = 0;                     //!< SlotClaim
	virtual VPInterface::int32 getActiveSlotCount() const = 0;
	virtual bool isHuman(VPInterface::int32 player) const = 0;
	virtual bool isReady(VPInterface::int32 player) const = 0;
	virtual VPInterface::int32 getNetID(VPInterface::int32 player) const = 0;
	virtual VPInterface::int32 getHandicap(VPInterface::int32 player) const = 0;                      //!< HandicapTypes
	virtual VPInterface::int32 getActivePlayer() const = 0;                              //!< PlayerTypes
	virtual const char* getNickname(VPInterface::int32 player) const = 0;
	//! Without the part after '@'.
	virtual const char* getNicknameDisplayed(VPInterface::int32 player) const = 0;
	//! NO_PLAYER: nobody has this nickname.
	virtual VPInterface::int32 findPlayerByNickname(const char* nickname) const = 0;
	//! Whether the local player has all content needed for the settings, so that they can be ready.
	virtual bool canReadyLocalPlayer() const = 0;

	// Slots as a whole
	virtual void resetSlots() = 0;               //!< opens and closes slots to match the world size
	virtual void closeAllSlots() = 0;
	//! The last step before the game is made: setGameStarted(true), gives the open slots to the AI (multiplayer
	//! scenario) or closes them, and sends all players' settings to the other clients.
	virtual void closeInactiveSlots() = 0;
	virtual void saveSlots() = 0;                //!< for one restoreSlots
	virtual void restoreSlots() = 0;

	virtual VPInterface::int32 getTeamType(VPInterface::int32 player) const = 0;                      //!< TeamTypes
	virtual void setTeamType(VPInterface::int32 player, VPInterface::int32 team) = 0;
	//! PlayerColorTypes
	virtual VPInterface::int32 getPlayerColor(VPInterface::int32 player) const = 0;
	virtual void setPlayerColor(VPInterface::int32 player, VPInterface::int32 playerColor) = 0;
	virtual bool isPlayable(VPInterface::int32 player) const = 0;
	virtual void setPlayable(VPInterface::int32 player, bool playable) = 0;
	virtual bool isWhiteFlag(VPInterface::int32 player) const = 0;
	virtual void setWhiteFlag(VPInterface::int32 player, bool whiteFlag) = 0;
	virtual bool isMinorCiv(VPInterface::int32 player) const = 0;
	virtual void setMinorCiv(VPInterface::int32 player, bool minorCiv) = 0;
	virtual VPInterface::int32 getMinorCivType(VPInterface::int32 player) const = 0;                  //!< MinorCivTypes
	virtual void setMinorCivType(VPInterface::int32 player, VPInterface::int32 minorCiv) = 0;
	virtual VPInterface::int32 getNumMinorCivs() const = 0;
	virtual void setNumMinorCivs(VPInterface::int32 count) = 0;

	// Civilization. A key is the type in the database, a package (FiraxisPackage) is where it comes from; -1: the base
	// game or a mod. Setting the civilization also sets both.
	virtual VPInterface::int32 getCivilization(VPInterface::int32 player) const = 0;
	virtual void setCivilization(VPInterface::int32 player, VPInterface::int32 civilization) = 0;
	virtual const char* getCivilizationKey(VPInterface::int32 player) const = 0;
	virtual void setCivilizationKey(VPInterface::int32 player, const char* key) = 0;
	virtual VPInterface::int32 getCivilizationKeyPackage(VPInterface::int32 player) const = 0; //!< FiraxisPackage
	virtual void setCivilizationKeyPackage(VPInterface::int32 player, VPInterface::int32 package) = 0;
	//! Whether the local user has the civilization.
	virtual bool isCivilizationKeyAvailable(VPInterface::int32 player) const = 0;
	// Names given by the user, or the text keys of the defaults: in the current language, and as they are set
	virtual VPInterface::uint32 getCivilizationDescription(VPInterface::int32 player,
		const Array<char>& buffer) const = 0;
	virtual const char* getCivilizationDescriptionKey(VPInterface::int32 player) const = 0;
	virtual void setCivilizationDescription(VPInterface::int32 player, const char* description) = 0;
	virtual VPInterface::uint32 getCivilizationShortDescription(VPInterface::int32 player,
		const Array<char>& buffer) const = 0;
	virtual const char* getCivilizationShortDescriptionKey(VPInterface::int32 player) const = 0;
	virtual void setCivilizationShortDescription(VPInterface::int32 player, const char* description) = 0;
	virtual VPInterface::uint32 getCivilizationAdjective(VPInterface::int32 player,
		const Array<char>& buffer) const = 0;
	virtual const char* getCivilizationAdjectiveKey(VPInterface::int32 player) const = 0;
	virtual void setCivilizationAdjective(VPInterface::int32 player, const char* adjective) = 0;

	// Leader, like the civilization
	//! LeaderHeadTypes
	virtual VPInterface::int32 getLeaderHead(VPInterface::int32 player) const = 0;
	virtual void setLeaderHead(VPInterface::int32 player, VPInterface::int32 leader) = 0;
	virtual const char* getLeaderKey(VPInterface::int32 player) const = 0;
	virtual void setLeaderKey(VPInterface::int32 player, const char* key) = 0;
	virtual VPInterface::int32 getLeaderKeyPackage(VPInterface::int32 player) const = 0; //!< FiraxisPackage
	virtual void setLeaderKeyPackage(VPInterface::int32 player, VPInterface::int32 package) = 0;
	virtual bool isLeaderKeyAvailable(VPInterface::int32 player) const = 0;
	virtual VPInterface::uint32 getLeaderName(VPInterface::int32 player, const Array<char>& buffer) const = 0;
	virtual const char* getLeaderNameKey(VPInterface::int32 player) const = 0;
	virtual void setLeaderName(VPInterface::int32 player, const char* name) = 0;

	//! The password of the player (hotseat); empty: none.
	virtual const char* getCivilizationPassword(VPInterface::int32 player) const = 0;
	virtual void setCivilizationPassword(VPInterface::int32 player, const char* password) = 0;
	virtual const char* getEmailAddress(VPInterface::int32 player) const = 0;
	virtual void setEmailAddress(VPInterface::int32 player, const char* address) = 0;
	// How the player wants to hear about their turn. Set through IGameUnsafe.
	virtual bool isTurnNotifySteamInvite(VPInterface::int32 player) const = 0;
	virtual bool isTurnNotifyEmail(VPInterface::int32 player) const = 0;
	virtual const char* getTurnNotifyEmailAddress(VPInterface::int32 player) const = 0;

	virtual void resetPlayer(VPInterface::int32 player) = 0;
	virtual void resetPlayers() = 0;

	//==================================================================================================================
	// Content packages: FiraxisPackage (VPEngine.h). Packages by others (UI mods, modpacks) are not known here.

	virtual bool isDLCAllowed(VPInterface::int32 package) const = 0;
	virtual void setDLCAllowed(VPInterface::int32 package, bool allowed) = 0;
	virtual void clearDLCAllowed() = 0;
	//! Fills packages as far as it reaches; returns how many there are.
	virtual VPInterface::uint32 getDLCAllowed(const Array<VPInterface::int32>& packages) const = 0;
	//! Whether the player has the package.
	virtual bool isDLCAvailable(VPInterface::int32 player, VPInterface::int32 package) const = 0;
	virtual VPInterface::uint32 getDLCAvailable(VPInterface::int32 player,
		const Array<VPInterface::int32>& packages) const = 0;
	virtual void setDLCAvailable(VPInterface::int32 player,
		const ConstArray<VPInterface::int32>& packages) = 0;

	//==================================================================================================================
	// Local user and application

	virtual bool isAutorun() const = 0;
	virtual void setAutorun(bool autorun) = 0;
	virtual VPInterface::int32 getAutorunTurnLimit() const = 0;
	virtual void setAutorunTurnLimit(VPInterface::int32 turnLimit) = 0;
	virtual void setAutorunTurnDelay(float turnDelay) = 0;
	virtual bool isQuickstart() const = 0;
	virtual void setQuickstart(bool quickstart) = 0;
	//! HandicapTypes, for a quickstart
	virtual void setQuickHandicap(VPInterface::int32 handicap) = 0;
	virtual bool isQuickCombat() const = 0;                                 //!< set through IGameUnsafe
	virtual bool isQuickMovement() const = 0;                               //!< set through IGameUnsafe
	virtual void setBandwidth(VPInterface::int32 bandwidth) = 0;                         //!< BandwidthType
	virtual void setGameUpdateTime(VPInterface::int32 updateTime) = 0;
	virtual void setAlias(const char* alias) = 0;
	virtual void setLocalEmailAddress(const char* address) = 0;

	//==================================================================================================================
	// All settings

	virtual void resetGame() = 0;                //!< everything but the players (resetPlayers)
	//! Takes the settings from the ini file. Does nothing once the game is started.
	virtual void loadFromIni(IIniReader* ini) = 0;

	// The save to load
	virtual const char* getLoadFileName() const = 0;
	virtual VPInterface::int32 getLoadFileStorage() const = 0;                           //!< StorageLocation
	virtual void setLoadFileName(const char* fileName, VPInterface::int32 storage) = 0;

	// Saves: the first part (order of the parts: VPCoreGameSetup.h). readVersion: the stream starts with the version.
	virtual void write(VPStreamBase* stream) const = 0;
	virtual void read(VPStreamBase* stream, bool readVersion) = 0;
	//! Reads only the state of the player slots, and only on the host of a network game. Always true.
	virtual bool readPlayerSlotInfo(VPStreamBase* stream, bool readVersion) = 0;
	//! Changes nothing.
	virtual VPInterface::int32 readActiveSlotCountFromSaveGame(VPStreamBase* stream, bool readVersion) const = 0;

	// Network messages. Free the snapshot with release().
	//! The game and map settings.
	virtual IPregameSnapshot* newSettingsSnapshot() const = 0;
	//! The status of all player slots, for a loaded game.
	virtual IPregameSnapshot* newSlotStatusSnapshot() const = 0;
};

#endif
