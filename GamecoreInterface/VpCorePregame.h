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
//    handicap, game turn), so they can be outdated at once. Exception: the game options, which are a list.
//  - Texts: UTF-8, never NULL, valid until the setting changes. During a game they need the read lock. Those with a
//    buffer are made for the call: buffer receives as much as fits, zero-terminated; returned is the length of the
//    whole text without the terminator.
//  - All of this only as long as the engine itself does not set anything on another thread.
//
// player: 0 <= player < MAX_PLAYERS. Enums (CvEnums.h) cross as int32, -1: none; the name says which one.

#include "!VpArray.h"
#include "!VpBasicTypes.h"
#include "VpEngineIniReader.h"
#include "!VpStreamBase.h"

//! The id of a content package: the bytes of a Windows GUID. Not the enum FiraxisPackage (VpEngine.h), because packages
//! by others (EUI, VPUI, modpacks) are installed like a DLC, with ids of their own.
struct PackageId {
	VpInterface::uint32 data1;
	VpInterface::uint16 data2;
	VpInterface::uint16 data3;
	VpInterface::uint8 data4[8];
};
VP_ASSERT_SIZE(PackageId, 16, 16);

//! A copy of a part of the settings, taken when the object is made. The host of a multiplayer game writes it into a
//! network message; the other clients read it from there and apply it. Made by IPregame::new*Snapshot.
struct IPregameSnapshot {
	virtual void release() = 0;
	virtual bool write(VpStreamBase* stream) = 0;
	//! Replaces the copy. The settings themselves stay as they are until apply.
	virtual bool read(VpStreamBase* stream) = 0;
	//! Puts the copy into the settings. false: it comes from a gamecore with another number of major civilizations;
	//! nothing was applied, and the client leaves the network game.
	virtual bool apply() = 0;
	//! For logs. Valid until the next call on this object.
	virtual const char* getDebugString() = 0;
};

struct IPregame {
	//==================================================================================================================
	// Game

	virtual VpInterface::int32 getGameType() const = 0;                                  //!< GameTypes
	virtual void setGameType(VpInterface::int32 gameType) = 0;
	virtual VpInterface::int32 getGameStartType() const = 0;                             //!< GameStartTypes
	virtual void setGameStartType(VpInterface::int32 gameStartType) = 0;
	virtual VpInterface::int32 getGameMode() const = 0;                                  //!< GameMode
	virtual void setGameMode(VpInterface::int32 gameMode) = 0;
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

	virtual VpInterface::int32 getEra() const = 0;                                       //!< EraTypes
	virtual void setEra(VpInterface::int32 era) = 0;
	virtual VpInterface::int32 getGameSpeed() const = 0;                                 //!< GameSpeedTypes
	virtual void setGameSpeed(VpInterface::int32 gameSpeed) = 0;
	virtual VpInterface::int32 getGameTurn() const = 0;
	virtual void setGameTurn(VpInterface::int32 turn) = 0;
	virtual VpInterface::int32 getMaxTurns() const = 0;
	virtual void setMaxTurns(VpInterface::int32 maxTurns) = 0;
	virtual VpInterface::uint32 getSyncRandomSeed() const = 0;
	virtual void setSyncRandomSeed(VpInterface::uint32 seed) = 0;
	virtual VpInterface::int32 getTurnTimer() const = 0;                                 //!< TurnTimerTypes
	virtual void setTurnTimer(VpInterface::int32 turnTimer) = 0;
	virtual float getEndTurnTimerLength() const = 0;
	virtual void setEndTurnTimerLength(float length) = 0;
	virtual VpInterface::int32 getPitBossTurnTime() const = 0;                           //!< set through IGameUnsafe
	virtual bool isMultiplayerAIEnabled() const = 0;
	virtual void setMultiplayerAIEnabled(bool enabled) = 0;

	virtual bool isVictory(VpInterface::int32 victory) const = 0;                        //!< VictoryTypes
	virtual void setVictory(VpInterface::int32 victory, bool valid) = 0;
	//! valid: by VictoryTypes, no more than there are victories. The others keep their value.
	virtual void setVictories(const ConstArray<bool>& valid) = 0;

	// Game options, by the option's type (e.g. "GAMEOPTION_RAGING_BARBARIANS") or by GameOptionTypes. During a game
	// reading them needs the write lock: an option that has not been set is added with its default from the database.
	// To ask about an option of the running game use IGame::isOption.
	//! false: there is no such option, value stays as it is.
	virtual bool getGameOption(const char* option, VpInterface::int32* value) const = 0;
	virtual bool getGameOptionById(VpInterface::int32 gameOption, VpInterface::int32* value) const = 0;
	//! The options that have been set, 0 <= index < getNumGameOptions(). The type stays valid until an option changes.
	virtual VpInterface::uint32 getNumGameOptions() const = 0;
	virtual const char* getGameOptionByIndex(VpInterface::uint32 index, VpInterface::int32* value) const = 0;
	//! Any type is accepted, also one that is not in the database. false: option is NULL or empty.
	virtual bool setGameOption(const char* option, VpInterface::int32 value) = 0;
	//! false: there is no such option.
	virtual bool setGameOptionById(VpInterface::int32 gameOption, VpInterface::int32 value) = 0;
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
	virtual VpInterface::uint32 getMapRandomSeed() const = 0;
	virtual void setMapRandomSeed(VpInterface::uint32 seed) = 0;

	virtual VpInterface::int32 getWorldSize() const = 0;                                 //!< WorldSizeTypes
	virtual void setWorldSize(VpInterface::int32 worldSize, bool resetSlots = true) = 0;
	//! Takes the closest world size and changes its grid. players, minorCivs: 0 keeps the default.
	virtual void setCustomWorldSize(VpInterface::int32 width, VpInterface::int32 height, VpInterface::int32 players = 0,
		VpInterface::int32 minorCivs = 0) = 0;
	virtual bool isRandomWorldSize() const = 0;
	virtual void setRandomWorldSize(bool randomWorldSize) = 0;
	// Of the world size as it is set, which can differ from the database after setCustomWorldSize
	virtual const char* getWorldType() const = 0;
	virtual const char* getWorldDescriptionKey() const = 0;
	virtual VpInterface::int32 getWorldDefaultPlayers() const = 0;
	virtual VpInterface::int32 getWorldDefaultMinorCivs() const = 0;

	virtual VpInterface::int32 getClimate() const = 0;                                   //!< ClimateTypes
	virtual void setClimate(VpInterface::int32 climate) = 0;
	virtual VpInterface::int32 getSeaLevel() const = 0;                                  //!< SeaLevelTypes
	virtual void setSeaLevel(VpInterface::int32 seaLevel) = 0;

	//! false: the option has not been set, value stays as it is.
	virtual bool getMapOption(const char* option, VpInterface::int32* value) const = 0;
	virtual bool setMapOption(const char* option, VpInterface::int32 value) = 0;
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
	virtual VpInterface::int32 getSlotStatus(VpInterface::int32 player) const = 0;                    //!< SlotStatus
	virtual VpInterface::int32 getSlotClaim(VpInterface::int32 player) const = 0;                     //!< SlotClaim
	virtual VpInterface::int32 getActiveSlotCount() const = 0;
	virtual bool isHuman(VpInterface::int32 player) const = 0;
	virtual bool isReady(VpInterface::int32 player) const = 0;
	virtual VpInterface::int32 getNetID(VpInterface::int32 player) const = 0;
	virtual VpInterface::int32 getHandicap(VpInterface::int32 player) const = 0;                      //!< HandicapTypes
	virtual VpInterface::int32 getActivePlayer() const = 0;                              //!< PlayerTypes
	virtual const char* getNickname(VpInterface::int32 player) const = 0;
	//! Without the part after '@'.
	virtual const char* getNicknameDisplayed(VpInterface::int32 player) const = 0;
	//! NO_PLAYER: nobody has this nickname.
	virtual VpInterface::int32 findPlayerByNickname(const char* nickname) const = 0;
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

	virtual VpInterface::int32 getTeamType(VpInterface::int32 player) const = 0;                      //!< TeamTypes
	virtual void setTeamType(VpInterface::int32 player, VpInterface::int32 team) = 0;
	//! PlayerColorTypes
	virtual VpInterface::int32 getPlayerColor(VpInterface::int32 player) const = 0;
	virtual void setPlayerColor(VpInterface::int32 player, VpInterface::int32 playerColor) = 0;
	virtual bool isPlayable(VpInterface::int32 player) const = 0;
	virtual void setPlayable(VpInterface::int32 player, bool playable) = 0;
	virtual bool isWhiteFlag(VpInterface::int32 player) const = 0;
	virtual void setWhiteFlag(VpInterface::int32 player, bool whiteFlag) = 0;
	virtual bool isMinorCiv(VpInterface::int32 player) const = 0;
	virtual void setMinorCiv(VpInterface::int32 player, bool minorCiv) = 0;
	virtual VpInterface::int32 getMinorCivType(VpInterface::int32 player) const = 0;                  //!< MinorCivTypes
	virtual void setMinorCivType(VpInterface::int32 player, VpInterface::int32 minorCiv) = 0;
	virtual VpInterface::int32 getNumMinorCivs() const = 0;
	virtual void setNumMinorCivs(VpInterface::int32 count) = 0;

	// Civilization. A key is the type in the database, a package id the package it comes from. Setting the civilization
	// also sets both; all bytes 0: the base game.
	//! CivilizationTypes
	virtual VpInterface::int32 getCivilization(VpInterface::int32 player) const = 0;
	virtual void setCivilization(VpInterface::int32 player, VpInterface::int32 civilization) = 0;
	virtual const char* getCivilizationKey(VpInterface::int32 player) const = 0;
	virtual void setCivilizationKey(VpInterface::int32 player, const char* key) = 0;
	virtual void getCivilizationKeyPackageID(VpInterface::int32 player, PackageId* package) const = 0;
	virtual void setCivilizationKeyPackageID(VpInterface::int32 player, const PackageId* package) = 0;
	//! Whether the local user has the civilization.
	virtual bool isCivilizationKeyAvailable(VpInterface::int32 player) const = 0;
	// Names given by the user, or the text keys of the defaults: in the current language, and as they are set
	virtual VpInterface::uint32 getCivilizationDescription(VpInterface::int32 player,
		const Array<char>& buffer) const = 0;
	virtual const char* getCivilizationDescriptionKey(VpInterface::int32 player) const = 0;
	virtual void setCivilizationDescription(VpInterface::int32 player, const char* description) = 0;
	virtual VpInterface::uint32 getCivilizationShortDescription(VpInterface::int32 player,
		const Array<char>& buffer) const = 0;
	virtual const char* getCivilizationShortDescriptionKey(VpInterface::int32 player) const = 0;
	virtual void setCivilizationShortDescription(VpInterface::int32 player, const char* description) = 0;
	virtual VpInterface::uint32 getCivilizationAdjective(VpInterface::int32 player,
		const Array<char>& buffer) const = 0;
	virtual const char* getCivilizationAdjectiveKey(VpInterface::int32 player) const = 0;
	virtual void setCivilizationAdjective(VpInterface::int32 player, const char* adjective) = 0;

	// Leader, like the civilization
	//! LeaderHeadTypes
	virtual VpInterface::int32 getLeaderHead(VpInterface::int32 player) const = 0;
	virtual void setLeaderHead(VpInterface::int32 player, VpInterface::int32 leader) = 0;
	virtual const char* getLeaderKey(VpInterface::int32 player) const = 0;
	virtual void setLeaderKey(VpInterface::int32 player, const char* key) = 0;
	virtual void getLeaderKeyPackageID(VpInterface::int32 player, PackageId* package) const = 0;
	virtual void setLeaderKeyPackageID(VpInterface::int32 player, const PackageId* package) = 0;
	virtual bool isLeaderKeyAvailable(VpInterface::int32 player) const = 0;
	virtual VpInterface::uint32 getLeaderName(VpInterface::int32 player, const Array<char>& buffer) const = 0;
	virtual const char* getLeaderNameKey(VpInterface::int32 player) const = 0;
	virtual void setLeaderName(VpInterface::int32 player, const char* name) = 0;

	//! The password of the player (hotseat); empty: none.
	virtual const char* getCivilizationPassword(VpInterface::int32 player) const = 0;
	virtual void setCivilizationPassword(VpInterface::int32 player, const char* password) = 0;
	virtual const char* getEmailAddress(VpInterface::int32 player) const = 0;
	virtual void setEmailAddress(VpInterface::int32 player, const char* address) = 0;
	// How the player wants to hear about their turn. Set through IGameUnsafe.
	virtual bool isTurnNotifySteamInvite(VpInterface::int32 player) const = 0;
	virtual bool isTurnNotifyEmail(VpInterface::int32 player) const = 0;
	virtual const char* getTurnNotifyEmailAddress(VpInterface::int32 player) const = 0;

	virtual void resetPlayer(VpInterface::int32 player) = 0;
	virtual void resetPlayers() = 0;

	//==================================================================================================================
	// Content packages

	virtual bool isDLCAllowed(const PackageId* package) const = 0;
	virtual void setDLCAllowed(const PackageId* package, bool allowed) = 0;
	virtual void clearDLCAllowed() = 0;
	//! Fills packages as far as it reaches; returns how many there are.
	virtual VpInterface::uint32 getDLCAllowed(const Array<PackageId>& packages) const = 0;
	//! Whether the player has the package.
	virtual bool isDLCAvailable(VpInterface::int32 player, const PackageId* package) const = 0;
	virtual VpInterface::uint32 getDLCAvailable(VpInterface::int32 player, const Array<PackageId>& packages) const = 0;
	virtual void setDLCAvailable(VpInterface::int32 player, const ConstArray<PackageId>& packages) = 0;

	//==================================================================================================================
	// Local user and application

	virtual bool isAutorun() const = 0;
	virtual void setAutorun(bool autorun) = 0;
	virtual VpInterface::int32 getAutorunTurnLimit() const = 0;
	virtual void setAutorunTurnLimit(VpInterface::int32 turnLimit) = 0;
	virtual void setAutorunTurnDelay(float turnDelay) = 0;
	virtual bool isQuickstart() const = 0;
	virtual void setQuickstart(bool quickstart) = 0;
	//! HandicapTypes, for a quickstart
	virtual void setQuickHandicap(VpInterface::int32 handicap) = 0;
	virtual bool isQuickCombat() const = 0;                                 //!< set through IGameUnsafe
	virtual bool isQuickMovement() const = 0;                               //!< set through IGameUnsafe
	virtual void setBandwidth(VpInterface::int32 bandwidth) = 0;                         //!< BandwidthType
	virtual void setGameUpdateTime(VpInterface::int32 updateTime) = 0;
	virtual void setAlias(const char* alias) = 0;
	virtual void setLocalEmailAddress(const char* address) = 0;
	//! Whether the engine keeps the settings for the next game.
	virtual bool isPersistSettings() const = 0;
	virtual void setPersistSettings(bool persist) = 0;

	//==================================================================================================================
	// All settings

	virtual void resetGame() = 0;                //!< everything but the players (resetPlayers)
	//! Takes the settings from the ini file. Does nothing once the game is started.
	virtual void loadFromIni(IIniReader* ini) = 0;

	// The save to load
	virtual const char* getLoadFileName() const = 0;
	virtual VpInterface::int32 getLoadFileStorage() const = 0;                           //!< StorageLocation
	virtual void setLoadFileName(const char* fileName, VpInterface::int32 storage) = 0;

	// Saves: the first part (order of the parts: VpCoreGameSetup.h). readVersion: the stream starts with the version.
	virtual void write(VpStreamBase* stream) const = 0;
	virtual void read(VpStreamBase* stream, bool readVersion) = 0;
	//! Reads only the state of the player slots, and only on the host of a network game. Always true.
	virtual bool readPlayerSlotInfo(VpStreamBase* stream, bool readVersion) = 0;
	//! Changes nothing.
	virtual VpInterface::int32 readActiveSlotCountFromSaveGame(VpStreamBase* stream, bool readVersion) const = 0;

	// Network messages. Free the snapshot with release().
	//! The game and map settings.
	virtual IPregameSnapshot* newSettingsSnapshot() const = 0;
	//! The status of all player slots, for a loaded game.
	virtual IPregameSnapshot* newSlotStatusSnapshot() const = 0;
};

#endif
