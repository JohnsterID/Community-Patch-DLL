#include "CvGameCoreDLLPCH.h"
#include "VPCoreImplementations.h"
#include "VPCorePregame.h"
#include "VPContentPackages.h"
#include "CvGameCoreUtils.h"
#include "CvPreGame.h"

// IPregame on the CvPreGame functions, which hold the settings.

using VPInterface::int32;
using VPInterface::uint32;

namespace
{
	//! The game and map settings (IPregame::newSettingsSnapshot).
	class SettingsSnapshot : public IPregameSnapshot
	{
	public:
		SettingsSnapshot();

		virtual void release() { delete this; }
		virtual bool write(VPStreamBase* stream);
		virtual bool read(VPStreamBase* stream);
		virtual bool apply();
		virtual const char* getDebugString();

	private:
		virtual ~SettingsSnapshot() {}

		//	Load Game Screen member
		CvString m_szLoadFileName;
		StorageLocation m_eLoadFileStorage;

		//	Scenario Screen members
		CvString m_szMapScriptName;
		bool m_bIsEarthMap;
		bool m_bIsRandomMapScript;
		bool m_bIsRandomWorldSize;
		bool m_bWBMapNoPlayers;

		WorldSizeTypes m_eWorldSize;
		ClimateTypes m_eClimate;
		SeaLevelTypes m_eSeaLevel;
		EraTypes m_eEra;
		CalendarTypes m_eCalendar;
		int m_iGameTurn;
		bool m_bGameStarted;
		GameSpeedTypes m_eGameSpeed;
		TurnTimerTypes m_eTurnTimerEnabled;
		int m_iTurnTimerTime;		//turn timer time. 0 = use game core's automatically determined time.

		//	Game Name, and other MP settings
		CvString m_szGameName;

		unsigned int m_uiSyncRandSeed;			//	The seeds for the random number generators
		unsigned int m_uiMapRandSeed;

		int m_iNumVictories;
		std::vector<bool> m_abVictories;

		// Game options
		std::vector<CvPreGame::CustomOption> m_aGameOptions;
		std::vector<CvPreGame::CustomOption> m_aMapOptions;

		std::vector<bool> m_abMPOptions;

		// Multiplayer flags
		int m_iMaxTurns;
		int m_iPitbossTurnTime;
		int m_iMaxCityElimination;
		int m_iNumMinorCivs;
		GameMode m_eMode;
		bool m_bStatReporting;

		char m_szDebugString[512];

		// this is not an FAutoVariable since it doesn't need syncing since it is just derived data.
		std::vector<CvPreGame::KnownPlayersBitArray> m_aiKnownPlayersTable;

		int m_iMaxMajorCivs; // MAX_MAJOR_CIVS of the sender's build; -1 if the sender did not send it
	};

	SettingsSnapshot::SettingsSnapshot() :
		m_szLoadFileName(CvPreGame::loadFileName()),
		m_eLoadFileStorage(CvPreGame::loadFileStorage()),
		m_szMapScriptName(CvPreGame::mapScriptName()),
		m_bIsEarthMap(false),
		m_bIsRandomMapScript(CvPreGame::randomMapScript()),
		m_bIsRandomWorldSize(CvPreGame::randomWorldSize()),
		m_bWBMapNoPlayers(CvPreGame::mapNoPlayers()),
		m_eWorldSize(CvPreGame::worldSize()),
		m_eClimate(CvPreGame::climate()),
		m_eSeaLevel(CvPreGame::seaLevel()),
		m_eEra(CvPreGame::era()),
		m_eCalendar(CvPreGame::calendar()),
		m_iGameTurn(CvPreGame::gameTurn()),
		m_bGameStarted(CvPreGame::gameStarted()),
		m_eGameSpeed(CvPreGame::gameSpeed()),
		m_eTurnTimerEnabled(CvPreGame::turnTimer()),
		m_iTurnTimerTime(CvPreGame::pitBossTurnTime()),
		m_szGameName(CvPreGame::gameName()),
		m_uiSyncRandSeed(CvPreGame::syncRandomSeed()),
		m_uiMapRandSeed(CvPreGame::mapRandomSeed()),
		m_iNumVictories(0),
		m_abVictories(CvPreGame::victories()),
		m_aGameOptions(CvPreGame::GetGameOptions()),
		m_aMapOptions(CvPreGame::GetMapOptions()),
		m_abMPOptions(CvPreGame::multiplayerOptions()),
		m_iMaxTurns(CvPreGame::maxTurns()),
		m_iPitbossTurnTime(0),
		m_iMaxCityElimination(CvPreGame::maxCityElimination()),
		m_iNumMinorCivs(CvPreGame::numMinorCivs()),
		m_eMode(CvPreGame::gameMode()),
		m_bStatReporting(false),
		m_aiKnownPlayersTable(CvPreGame::GetKnownPlayersTable()),
		m_iMaxMajorCivs(MAX_MAJOR_CIVS)
	{
		ZeroMemory(m_szDebugString, sizeof m_szDebugString);
	}

	const char* SettingsSnapshot::getDebugString()
	{
		_snprintf_s(m_szDebugString, _TRUNCATE, "NetInitInfo : m_szLoadFileName=\"%s\", "\
		        "m_szMapScriptName=\"%s\", "\
		        "m_bWBMapNoPlayers=\"%s\", "\
		        "m_eWorldSize=%d, "\
		        "m_eClimate=%d "\
		        "m_eSeaLevel=%d "\
		        "m_eEra=%d "\
		        "m_eCalendar=%d "\
		        "m_iGameTurn=%d "\
				"m_bGameStarted=%d "\
		        "m_eGameSpeed=%d "\
		        "m_eTurnTimer=%d "\
		        "m_szGameName=\"%s\" "\
		        "m_uiSyncRandSeed=%u "\
		        "m_uiMapRandSeed=%u "\
				"m_aiKnownPlayersTable.size()=%u"
		        , CvPreGame::loadFileName().c_str()
		        , CvPreGame::mapScriptName().c_str()
		        , CvPreGame::mapNoPlayers() ? "true" : "false"
		        , static_cast<int>(CvPreGame::worldSize())
		        , static_cast<int>(CvPreGame::climate())
		        , static_cast<int>(CvPreGame::seaLevel())
		        , static_cast<int>(CvPreGame::era())
		        , static_cast<int>(CvPreGame::calendar())
		        , CvPreGame::gameTurn()
				, static_cast<int>(CvPreGame::gameStarted())
		        , static_cast<int>(CvPreGame::gameSpeed())
		        , static_cast<int>(CvPreGame::turnTimer())
		        , CvPreGame::gameName().c_str()
		        , CvPreGame::syncRandomSeed()
		        , CvPreGame::mapRandomSeed()
				, static_cast<unsigned int>(CvPreGame::GetKnownPlayersTable().size())
		       );
		return m_szDebugString;
	}

	bool SettingsSnapshot::read(VPStreamBase* stream)
	{
		VPStream kStream(stream);
		kStream >> m_szLoadFileName;
		kStream >> m_eLoadFileStorage;
		kStream >> m_szMapScriptName;
		kStream >> m_bIsEarthMap;
		kStream >> m_bIsRandomMapScript;
		kStream >> m_bIsRandomWorldSize;
		kStream >> m_bWBMapNoPlayers;
		kStream >> m_eWorldSize;
		kStream >> m_eClimate;
		kStream >> m_eSeaLevel;
		kStream >> m_eEra;
		kStream >> m_eCalendar;
		kStream >> m_iGameTurn;
		kStream >> m_bGameStarted;
		kStream >> m_eGameSpeed;
		kStream >> m_eTurnTimerEnabled;
		kStream >> m_iTurnTimerTime;
		kStream >> m_szGameName;
		kStream >> m_uiSyncRandSeed;
		kStream >> m_uiMapRandSeed;

		kStream >> m_iNumVictories;
		kStream >> m_abVictories;

		kStream >> m_aGameOptions;
		kStream >> m_aMapOptions;
		kStream >> m_abMPOptions;
		kStream >> m_iMaxTurns;
		kStream >> m_iPitbossTurnTime;
		kStream >> m_iMaxCityElimination;
		kStream >> m_iNumMinorCivs;
		kStream >> m_eMode;
		kStream >> m_bStatReporting;
		kStream >> m_aiKnownPlayersTable;
		m_iMaxMajorCivs = -1;
		if (!kStream.AtEnd())
			kStream >> m_iMaxMajorCivs;
		return true;
	}

	bool SettingsSnapshot::write(VPStreamBase* stream)
	{
		VPStream kStream(stream);
		kStream << m_szLoadFileName;
		kStream << m_eLoadFileStorage;
		kStream << m_szMapScriptName;
		kStream << m_bIsEarthMap;
		kStream << m_bIsRandomMapScript;
		kStream << m_bIsRandomWorldSize;
		kStream << m_bWBMapNoPlayers;
		kStream << m_eWorldSize;
		kStream << m_eClimate;
		kStream << m_eSeaLevel;
		kStream << m_eEra;
		kStream << m_eCalendar;
		kStream << m_iGameTurn;
		kStream << m_bGameStarted;
		kStream << m_eGameSpeed;
		kStream << m_eTurnTimerEnabled;
		kStream << m_iTurnTimerTime;
		kStream << m_szGameName;
		kStream << m_uiSyncRandSeed;
		kStream << m_uiMapRandSeed;
		kStream << m_iNumVictories;
		kStream << m_abVictories;
		kStream << m_aGameOptions;
		kStream << m_aMapOptions;
		kStream << m_abMPOptions;
		kStream << m_iMaxTurns;
		kStream << m_iPitbossTurnTime;
		kStream << m_iMaxCityElimination;
		kStream << m_iNumMinorCivs;
		kStream << m_eMode;
		kStream << m_bStatReporting;
		kStream << m_aiKnownPlayersTable;
		kStream << m_iMaxMajorCivs;
		return true;
	}

	bool SettingsSnapshot::apply()
	{
		// A build with another MAX_MAJOR_CIVS reads the slots and the game state differently, so this machine
		// cannot play in this game: leave it before the settings are applied.
		if (m_iMaxMajorCivs >= 0 && m_iMaxMajorCivs != MAX_MAJOR_CIVS)
		{
			gNetwork->netDisconnect();
			ReportMajorCivCountMismatch(false, m_iMaxMajorCivs);
			return false;
		}

		// Copy the settings into our initialization data structure

		//The map script path cannot be trusted since this structure is sent over the network.
		//Have the app search for the best candidate.
		char szMapScriptPath[1040] = {0};
		const bool bResult = gEngine->getEvaluatedMapScriptPath(m_szMapScriptName.c_str(), Array<char>::make(szMapScriptPath, 1040));

		CvString strMapScriptPath = szMapScriptPath;

		Log("net_message_debug.log", LOG_LEVEL_DEBUG | LOG_TIMESTAMP, "Evaluating Map Path: (%s)\nOriginal Path: %s\nNew Path: %s", (bResult)? "Success": "Failed", m_szMapScriptName.c_str(), strMapScriptPath.c_str());

		CvPreGame::setMapScriptName(strMapScriptPath);
		CvPreGame::setRandomMapScript(m_bIsRandomMapScript);
		CvPreGame::setTransferredMap(false);		// We'll always set this manually
		CvPreGame::setLoadFileName(m_szLoadFileName, m_eLoadFileStorage);
		CvPreGame::setMapNoPlayers(m_bWBMapNoPlayers);
		CvPreGame::setWorldSize(m_eWorldSize,false);
		CvPreGame::setRandomWorldSize(m_bIsRandomWorldSize);
		CvPreGame::setClimate(m_eClimate);
		CvPreGame::setSeaLevel(m_eSeaLevel);
		CvPreGame::setEra(m_eEra);
		CvPreGame::setCalendar(m_eCalendar);
		CvPreGame::setGameTurn(m_iGameTurn);
		CvPreGame::setGameStarted(m_bGameStarted);
		CvPreGame::setGameSpeed(m_eGameSpeed);
		CvPreGame::setTurnTimer(m_eTurnTimerEnabled);
		CvPreGame::setPitBossTurnTime(m_iTurnTimerTime);
		CvPreGame::setGameName(m_szGameName);
		CvPreGame::setSyncRandomSeed(m_uiSyncRandSeed);
		CvPreGame::setMapRandomSeed(m_uiMapRandSeed);
		CvPreGame::setVictories(m_abVictories);
		CvPreGame::SetGameOptions(m_aGameOptions);
		CvPreGame::SetMapOptions(m_aMapOptions);
		CvPreGame::setMultiplayerOptions(m_abMPOptions);
		CvPreGame::setMaxTurns(m_iMaxTurns);
		CvPreGame::setMaxCityElimination(m_iMaxCityElimination);
		CvPreGame::setNumMinorCivs(m_iNumMinorCivs);
		CvPreGame::setGameMode(m_eMode);
		CvPreGame::SetKnownPlayersTable(m_aiKnownPlayersTable);

		return true;
	}

	//! The status of the player slots (IPregame::newSlotStatusSnapshot): the one in memory, to handle kicked players.
	class SlotStatusSnapshot : public IPregameSnapshot
	{
	public:
		SlotStatusSnapshot() : m_slotStatus(CvPreGame::GetSlotStatus()) {}

		virtual void release() { delete this; }
		virtual bool write(VPStreamBase* stream)
		{
			VPStream saveTo(stream);
			saveTo << m_slotStatus;
			return true;
		}
		virtual bool read(VPStreamBase* stream)
		{
			VPStream loadFrom(stream);
			loadFrom >> m_slotStatus;
			return true;
		}
		virtual bool apply()
		{
			CvPreGame::setAllSlotStatus(m_slotStatus);
			return true;
		}
		virtual const char* getDebugString() { return "Slot status"; }

	private:
		virtual ~SlotStatusSnapshot() {}

		std::vector<SlotStatus> m_slotStatus;
	};

	//! Packages by others have no number: they are left out.
	uint32 copyPackages(const CvPreGame::PackageIDList& ids, const Array<int32>& packages)
	{
		uint32 count = 0;
		for (CvPreGame::PackageIDList::const_iterator it = ids.begin(); it != ids.end(); ++it)
		{
			const int32 package = ContentPackages::fromGUID(*it);
			if (package == -1)
				continue;
			if (count < packages.count)
				packages[count] = package;
			++count;
		}
		return count;
	}

	struct PregameImplementation : IPregame
	{
		virtual int32 getGameType() const { return CvPreGame::gameType(); }
		virtual void setGameType(int32 gameType) { CvPreGame::setGameType((GameTypes)gameType); }
		virtual int32 getGameStartType() const { return CvPreGame::gameStartType(); }
		virtual void setGameStartType(int32 gameStartType)
		{
			CvPreGame::setGameStartType((GameStartTypes)gameStartType);
		}
		virtual int32 getGameMode() const { return CvPreGame::gameMode(); }
		virtual void setGameMode(int32 gameMode) { CvPreGame::setGameMode((GameMode)gameMode); }
		virtual bool isInternetGame() const { return CvPreGame::isInternetGame(); }
		virtual void setInternetGame(bool internetGame) { CvPreGame::setInternetGame(internetGame); }
		virtual bool isPrivateGame() const { return CvPreGame::privateGame(); }
		virtual void setPrivateGame(bool privateGame) { CvPreGame::setPrivateGame(privateGame); }
		virtual bool isHotSeat() const { return CvPreGame::isHotSeat(); }
		virtual bool isHotSeatGame() const { return CvPreGame::isHotSeatGame(); }
		virtual bool isNetworkMultiplayerGame() const { return CvPreGame::isNetworkMultiplayerGame(); }
		virtual bool isPitBoss() const { return CvPreGame::isPitBoss(); }
		virtual bool isPlayByEmail() const { return CvPreGame::isPlayByEmail(); }
		virtual bool isGameStarted() const { return CvPreGame::gameStarted(); }
		virtual void setGameStarted(bool started) { CvPreGame::setGameStarted(started); }
		virtual const char* getGameName() const { return CvPreGame::gameName().c_str(); }
		virtual void setGameName(const char* name) { CvPreGame::setGameName(name); }
		virtual const char* getVersionString() const { return CvPreGame::versionString().c_str(); }
		virtual void setVersionString(const char* version) { CvPreGame::setVersionString(version); }
		virtual int32 getEra() const { return CvPreGame::era(); }
		virtual void setEra(int32 era) { CvPreGame::setEra((EraTypes)era); }
		virtual int32 getGameSpeed() const { return CvPreGame::gameSpeed(); }
		virtual void setGameSpeed(int32 gameSpeed) { CvPreGame::setGameSpeed((GameSpeedTypes)gameSpeed); }
		virtual int32 getGameTurn() const { return CvPreGame::gameTurn(); }
		virtual void setGameTurn(int32 turn) { CvPreGame::setGameTurn(turn); }
		virtual int32 getMaxTurns() const { return CvPreGame::maxTurns(); }
		virtual void setMaxTurns(int32 maxTurns) { CvPreGame::setMaxTurns(maxTurns); }
		virtual uint32 getSyncRandomSeed() const { return CvPreGame::syncRandomSeed(); }
		virtual void setSyncRandomSeed(uint32 seed) { CvPreGame::setSyncRandomSeed(seed); }
		virtual int32 getTurnTimer() const { return CvPreGame::turnTimer(); }
		virtual void setTurnTimer(int32 turnTimer) { CvPreGame::setTurnTimer((TurnTimerTypes)turnTimer); }
		virtual float getEndTurnTimerLength() const { return CvPreGame::endTurnTimerLength(); }
		virtual void setEndTurnTimerLength(float length) { CvPreGame::setEndTurnTimerLength(length); }
		virtual int32 getPitBossTurnTime() const { return CvPreGame::pitBossTurnTime(); }
		virtual bool isVictory(int32 victory) const { return CvPreGame::isVictory((VictoryTypes)victory); }
		virtual void setVictory(int32 victory, bool valid) { CvPreGame::setVictory((VictoryTypes)victory, valid); }
		virtual void setVictories(const ConstArray<bool>& valid)
		{
			CvPreGame::setVictories(std::vector<bool>(valid.data, valid.data + valid.count));
		}
		virtual bool getGameOption(const char* option, int32* value) const
		{
			return CvPreGame::GetGameOption(option, *value);
		}
		virtual bool getGameOptionById(int32 gameOption, int32* value) const
		{
			return CvPreGame::GetGameOption((GameOptionTypes)gameOption, *value);
		}
		virtual uint32 getNumGameOptions() const { return (uint32)CvPreGame::GetGameOptions().size(); }
		virtual const char* getGameOptionByIndex(uint32 index, int32* value) const
		{
			const std::vector<CvPreGame::CustomOption>& options = CvPreGame::GetGameOptions();
			if (index >= options.size())
				return NULL;
			*value = options[index].GetValue();
			return options[index].GetName();
		}
		virtual bool setGameOption(const char* option, int32 value) { return CvPreGame::SetGameOption(option, value); }
		virtual bool setGameOptionById(int32 gameOption, int32 value)
		{
			return CvPreGame::SetGameOption((GameOptionTypes)gameOption, value);
		}
		virtual void resetGameOptions() { CvPreGame::ResetGameOptions(); }
		virtual const char* getMapScriptName() const { return CvPreGame::mapScriptName().c_str(); }
		virtual void setMapScriptName(const char* name) { CvPreGame::setMapScriptName(name); }
		virtual bool isWBMapScript() const { return CvPreGame::isWBMapScript(); }
		virtual bool isRandomMapScript() const { return CvPreGame::randomMapScript(); }
		virtual void setRandomMapScript(bool randomMapScript) { CvPreGame::setRandomMapScript(randomMapScript); }
		virtual uint32 getMapRandomSeed() const { return CvPreGame::mapRandomSeed(); }
		virtual void setMapRandomSeed(uint32 seed) { CvPreGame::setMapRandomSeed(seed); }
		virtual int32 getWorldSize() const { return CvPreGame::worldSize(); }
		virtual void setWorldSize(int32 worldSize, bool resetSlots)
		{
			CvPreGame::setWorldSize((WorldSizeTypes)worldSize, resetSlots);
		}
		virtual void setCustomWorldSize(int32 width, int32 height, int32 players, int32 minorCivs)
		{
			CvPreGame::setCustomWorldSize(width, height, players, minorCivs);
		}
		virtual bool isRandomWorldSize() const { return CvPreGame::randomWorldSize(); }
		virtual void setRandomWorldSize(bool randomWorldSize) { CvPreGame::setRandomWorldSize(randomWorldSize); }
		virtual const char* getWorldType() const { return CvPreGame::worldInfo().GetType(); }
		virtual const char* getWorldDescriptionKey() const { return CvPreGame::worldInfo().GetDescriptionKey(); }
		virtual int32 getWorldDefaultPlayers() const { return CvPreGame::worldInfo().getDefaultPlayers(); }
		virtual int32 getWorldDefaultMinorCivs() const { return CvPreGame::worldInfo().getDefaultMinorCivs(); }
		virtual int32 getClimate() const { return CvPreGame::climate(); }
		virtual void setClimate(int32 climate) { CvPreGame::setClimate((ClimateTypes)climate); }
		virtual int32 getSeaLevel() const { return CvPreGame::seaLevel(); }
		virtual void setSeaLevel(int32 seaLevel) { CvPreGame::setSeaLevel((SeaLevelTypes)seaLevel); }
		virtual bool getMapOption(const char* option, int32* value) const
		{
			return CvPreGame::GetMapOption(option, *value);
		}
		virtual uint32 getNumMapOptions() const { return (uint32)CvPreGame::GetMapOptions().size(); }
		virtual const char* getMapOptionByIndex(uint32 index, int32* value) const
		{
			const std::vector<CvPreGame::CustomOption>& options = CvPreGame::GetMapOptions();
			if (index >= options.size())
				return NULL;
			*value = options[index].GetValue();
			return options[index].GetName();
		}
		virtual bool setMapOption(const char* option, int32 value) { return CvPreGame::SetMapOption(option, value); }
		virtual void resetMapOptions() { CvPreGame::ResetMapOptions(); }
		virtual bool isMapNoPlayers() const { return CvPreGame::mapNoPlayers(); }
		virtual void setMapNoPlayers(bool noPlayers) { CvPreGame::setMapNoPlayers(noPlayers); }
		virtual bool isLoadWBScenario() const { return CvPreGame::loadWBScenario(); }
		virtual void setLoadWBScenario(bool loadScenario) { CvPreGame::setLoadWBScenario(loadScenario); }
		virtual bool isOverrideScenarioHandicap() const { return CvPreGame::overrideScenarioHandicap(); }
		virtual void setOverrideScenarioHandicap(bool overrideHandicap)
		{
			CvPreGame::setOverrideScenarioHandicap(overrideHandicap);
		}
		virtual bool isTransferredMap() const { return CvPreGame::transferredMap(); }
		virtual int32 getSlotStatus(int32 player) const { return CvPreGame::slotStatus((PlayerTypes)player); }
		virtual int32 getSlotClaim(int32 player) const { return CvPreGame::slotClaim((PlayerTypes)player); }
		virtual int32 getActiveSlotCount() const { return CvPreGame::getActiveSlotCount(); }
		virtual bool isHuman(int32 player) const { return CvPreGame::isHuman((PlayerTypes)player); }
		virtual bool isReady(int32 player) const { return CvPreGame::isReady((PlayerTypes)player); }
		virtual int32 getNetID(int32 player) const { return CvPreGame::netID((PlayerTypes)player); }
		virtual int32 getHandicap(int32 player) const { return CvPreGame::handicap((PlayerTypes)player); }
		virtual int32 getActivePlayer() const { return CvPreGame::activePlayer(); }
		virtual const char* getNickname(int32 player) const { return CvPreGame::nickname((PlayerTypes)player).c_str(); }
		virtual const char* getNicknameDisplayed(int32 player) const
		{
			return CvPreGame::nicknameDisplayed((PlayerTypes)player).c_str();
		}
		virtual int32 findPlayerByNickname(const char* nickname) const
		{
			return CvPreGame::findPlayerByNickname(nickname);
		}
		virtual bool canReadyLocalPlayer() const { return CvPreGame::canReadyLocalPlayer(); }
		virtual void resetSlots() { CvPreGame::resetSlots(); }
		virtual void closeAllSlots() { CvPreGame::closeAllSlots(); }
		virtual void closeInactiveSlots() { CvPreGame::closeInactiveSlots(); }
		virtual void saveSlots() { CvPreGame::saveSlots(); }
		virtual void restoreSlots() { CvPreGame::restoreSlots(); }
		virtual int32 getTeamType(int32 player) const { return CvPreGame::teamType((PlayerTypes)player); }
		virtual void setTeamType(int32 player, int32 team)
		{
			CvPreGame::setTeamType((PlayerTypes)player, (TeamTypes)team);
		}
		virtual int32 getPlayerColor(int32 player) const { return CvPreGame::playerColor((PlayerTypes)player); }
		virtual void setPlayerColor(int32 player, int32 playerColor)
		{
			CvPreGame::setPlayerColor((PlayerTypes)player, (PlayerColorTypes)playerColor);
		}
		virtual bool isPlayable(int32 player) const { return CvPreGame::isPlayable((PlayerTypes)player); }
		virtual void setPlayable(int32 player, bool playable) { CvPreGame::setPlayable((PlayerTypes)player, playable); }
		virtual bool isWhiteFlag(int32 player) const { return CvPreGame::isWhiteFlag((PlayerTypes)player); }
		virtual void setWhiteFlag(int32 player, bool whiteFlag)
		{
			CvPreGame::setWhiteFlag((PlayerTypes)player, whiteFlag);
		}
		virtual bool isMinorCiv(int32 player) const { return CvPreGame::isMinorCiv((PlayerTypes)player); }
		virtual void setMinorCiv(int32 player, bool minorCiv) { CvPreGame::setMinorCiv((PlayerTypes)player, minorCiv); }
		virtual int32 getMinorCivType(int32 player) const { return CvPreGame::minorCivType((PlayerTypes)player); }
		virtual void setMinorCivType(int32 player, int32 minorCiv)
		{
			CvPreGame::setMinorCivType((PlayerTypes)player, (MinorCivTypes)minorCiv);
		}
		virtual int32 getNumMinorCivs() const { return CvPreGame::numMinorCivs(); }
		virtual void setNumMinorCivs(int32 count) { CvPreGame::setNumMinorCivs(count); }
		virtual int32 getCivilization(int32 player) const { return CvPreGame::civilization((PlayerTypes)player); }
		virtual void setCivilization(int32 player, int32 civilization)
		{
			CvPreGame::setCivilization((PlayerTypes)player, (CivilizationTypes)civilization);
		}
		virtual const char* getCivilizationKey(int32 player) const
		{
			return CvPreGame::civilizationKey((PlayerTypes)player).c_str();
		}
		virtual void setCivilizationKey(int32 player, const char* key)
		{
			CvPreGame::setCivilizationKey((PlayerTypes)player, key);
		}
		virtual int32 getCivilizationKeyPackage(int32 player) const
		{
			return ContentPackages::fromGUID(CvPreGame::civilizationKeyPackageID((PlayerTypes)player));
		}
		virtual void setCivilizationKeyPackage(int32 player, int32 package)
		{
			GUID id;
			ContentPackages::toGUID(package, id);
			CvPreGame::setCivilizationKeyPackageID((PlayerTypes)player, id);
		}
		virtual bool isCivilizationKeyAvailable(int32 player) const
		{
			return CvPreGame::civilizationKeyAvailable((PlayerTypes)player);
		}
		virtual uint32 getCivilizationDescription(int32 player, const Array<char>& buffer) const
		{
			return copyText(CvPreGame::civilizationDescription((PlayerTypes)player).c_str(), buffer);
		}
		virtual const char* getCivilizationDescriptionKey(int32 player) const
		{
			return CvPreGame::civilizationDescriptionKey((PlayerTypes)player).c_str();
		}
		virtual void setCivilizationDescription(int32 player, const char* description)
		{
			CvPreGame::setCivilizationDescription((PlayerTypes)player, description);
		}
		virtual uint32 getCivilizationShortDescription(int32 player, const Array<char>& buffer) const
		{
			return copyText(CvPreGame::civilizationShortDescription((PlayerTypes)player).c_str(), buffer);
		}
		virtual const char* getCivilizationShortDescriptionKey(int32 player) const
		{
			return CvPreGame::civilizationShortDescriptionKey((PlayerTypes)player).c_str();
		}
		virtual void setCivilizationShortDescription(int32 player, const char* description)
		{
			CvPreGame::setCivilizationShortDescription((PlayerTypes)player, description);
		}
		virtual uint32 getCivilizationAdjective(int32 player, const Array<char>& buffer) const
		{
			return copyText(CvPreGame::civilizationAdjective((PlayerTypes)player).c_str(), buffer);
		}
		virtual const char* getCivilizationAdjectiveKey(int32 player) const
		{
			return CvPreGame::civilizationAdjectiveKey((PlayerTypes)player).c_str();
		}
		virtual void setCivilizationAdjective(int32 player, const char* adjective)
		{
			CvPreGame::setCivilizationAdjective((PlayerTypes)player, adjective);
		}
		virtual int32 getLeaderHead(int32 player) const { return CvPreGame::leaderHead((PlayerTypes)player); }
		virtual void setLeaderHead(int32 player, int32 leader)
		{
			CvPreGame::setLeaderHead((PlayerTypes)player, (LeaderHeadTypes)leader);
		}
		virtual const char* getLeaderKey(int32 player) const
		{
			return CvPreGame::leaderKey((PlayerTypes)player).c_str();
		}
		virtual void setLeaderKey(int32 player, const char* key) { CvPreGame::setLeaderKey((PlayerTypes)player, key); }
		virtual int32 getLeaderKeyPackage(int32 player) const
		{
			return ContentPackages::fromGUID(CvPreGame::leaderKeyPackageID((PlayerTypes)player));
		}
		virtual void setLeaderKeyPackage(int32 player, int32 package)
		{
			GUID id;
			ContentPackages::toGUID(package, id);
			CvPreGame::setLeaderKeyPackageID((PlayerTypes)player, id);
		}
		virtual bool isLeaderKeyAvailable(int32 player) const
		{
			return CvPreGame::leaderKeyAvailable((PlayerTypes)player);
		}
		virtual uint32 getLeaderName(int32 player, const Array<char>& buffer) const
		{
			return copyText(CvPreGame::leaderName((PlayerTypes)player).c_str(), buffer);
		}
		virtual const char* getLeaderNameKey(int32 player) const
		{
			return CvPreGame::leaderNameKey((PlayerTypes)player).c_str();
		}
		virtual void setLeaderName(int32 player, const char* name)
		{
			CvPreGame::setLeaderName((PlayerTypes)player, name);
		}
		virtual const char* getCivilizationPassword(int32 player) const
		{
			return CvPreGame::civilizationPassword((PlayerTypes)player).c_str();
		}
		virtual void setCivilizationPassword(int32 player, const char* password)
		{
			CvPreGame::setCivilizationPassword((PlayerTypes)player, password);
		}
		virtual const char* getEmailAddress(int32 player) const
		{
			return CvPreGame::emailAddress((PlayerTypes)player).c_str();
		}
		virtual void setEmailAddress(int32 player, const char* address)
		{
			CvPreGame::setEmailAddress((PlayerTypes)player, address);
		}
		virtual bool isTurnNotifySteamInvite(int32 player) const
		{
			return CvPreGame::isTurnNotifySteamInvite((PlayerTypes)player);
		}
		virtual bool isTurnNotifyEmail(int32 player) const { return CvPreGame::isTurnNotifyEmail((PlayerTypes)player); }
		virtual const char* getTurnNotifyEmailAddress(int32 player) const
		{
			return CvPreGame::getTurnNotifyEmailAddress((PlayerTypes)player).c_str();
		}
		virtual void resetPlayer(int32 player) { CvPreGame::resetPlayer((PlayerTypes)player); }
		virtual void resetPlayers() { CvPreGame::resetPlayers(); }
		virtual bool isDLCAllowed(int32 package) const
		{
			GUID id;
			return ContentPackages::toGUID(package, id) && CvPreGame::isDLCAllowed(id);
		}
		virtual void setDLCAllowed(int32 package, bool allowed)
		{
			GUID id;
			if (ContentPackages::toGUID(package, id))
				CvPreGame::setDLCAllowed(id, allowed);
		}
		virtual void clearDLCAllowed() { CvPreGame::clearDLCAllowed(); }
		virtual uint32 getDLCAllowed(const Array<int32>& packages) const
		{
			return copyPackages(CvPreGame::getDLCAllowed(), packages);
		}
		virtual bool isDLCAvailable(int32 player, int32 package) const
		{
			GUID id;
			return ContentPackages::toGUID(package, id) && CvPreGame::isDLCAvailable((PlayerTypes)player, id);
		}
		virtual uint32 getDLCAvailable(int32 player, const Array<int32>& packages) const
		{
			return copyPackages(CvPreGame::getDLCAvailable((PlayerTypes)player), packages);
		}
		virtual void setDLCAvailable(int32 player, const ConstArray<int32>& packages)
		{
			CvPreGame::PackageIDList ids;
			for (uint32 i = 0; i < packages.count; ++i)
			{
				GUID id;
				if (ContentPackages::toGUID(packages[i], id))
					ids.push_back(id);
			}
			CvPreGame::setDLCAvailable((PlayerTypes)player, ids);
		}
		virtual bool isAutorun() const { return CvPreGame::autorun(); }
		virtual void setAutorun(bool autorun) { CvPreGame::setAutorun(autorun); }
		virtual int32 getAutorunTurnLimit() const { return CvPreGame::autorunTurnLimit(); }
		virtual void setAutorunTurnLimit(int32 turnLimit) { CvPreGame::setAutorunTurnLimit(turnLimit); }
		virtual void setAutorunTurnDelay(float turnDelay) { CvPreGame::setAutorunTurnDelay(turnDelay); }
		virtual bool isQuickstart() const { return CvPreGame::quickstart(); }
		virtual void setQuickstart(bool quickstart) { CvPreGame::setQuickstart(quickstart); }
		virtual void setQuickHandicap(int32 handicap) { CvPreGame::setQuickHandicap((HandicapTypes)handicap); }
		virtual bool isQuickCombat() const { return CvPreGame::quickCombat(); }
		virtual bool isQuickMovement() const { return CvPreGame::quickMovement(); }
		virtual void setBandwidth(int32 bandwidth) { CvPreGame::setBandwidth((BandwidthType)bandwidth); }
		virtual void setGameUpdateTime(int32 updateTime) { CvPreGame::setGameUpdateTime(updateTime); }
		virtual void setAlias(const char* alias) { CvPreGame::setAlias(alias); }
		virtual void setLocalEmailAddress(const char* address) { CvPreGame::setEmailAddress(address); }
		virtual void resetGame() { CvPreGame::resetGame(); }
		virtual void loadFromIni(IIniReader* ini) { CvPreGame::loadFromIni(*ini); }
		virtual const char* getLoadFileName() const { return CvPreGame::loadFileName().c_str(); }
		virtual int32 getLoadFileStorage() const { return CvPreGame::loadFileStorage(); }
		virtual void setLoadFileName(const char* fileName, int32 storage)
		{
			CvPreGame::setLoadFileName(fileName, (StorageLocation)storage);
		}
		virtual void write(VPStreamBase* stream) const { VPStream saveTo(stream); CvPreGame::write(saveTo); }
		virtual void read(VPStreamBase* stream, bool readVersion)
		{
			VPStream loadFrom(stream);
			CvPreGame::read(loadFrom, readVersion);
		}
		virtual bool readPlayerSlotInfo(VPStreamBase* stream, bool readVersion)
		{
			VPStream loadFrom(stream);
			return CvPreGame::readPlayerSlotInfo(loadFrom, readVersion);
		}
		virtual int32 readActiveSlotCountFromSaveGame(VPStreamBase* stream, bool readVersion) const
		{
			VPStream loadFrom(stream);
			return CvPreGame::readActiveSlotCountFromSaveGame(loadFrom, readVersion);
		}
		virtual IPregameSnapshot* newSettingsSnapshot() const { return new SettingsSnapshot(); }
		virtual IPregameSnapshot* newSlotStatusSnapshot() const { return new SlotStatusSnapshot(); }
	};
}

static PregameImplementation s_pregame;
IPregame* getPregameImplementation()
{
	return &s_pregame;
}
