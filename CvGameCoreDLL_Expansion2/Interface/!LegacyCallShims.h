#pragma once
#ifndef INCLUDED_LEGACY_CALL_SHIMS
#define INCLUDED_LEGACY_CALL_SHIMS

// TEMPORARY (interface migration): the legacy call surface of gDLL (ICvEngineUtility4) and of the user interface
// (ICvUserInterface2, GC.GetEngineUserInterface() and DLLUI), with the exe's names and signatures, so that the
// gamecore's call sites compile unchanged. Each method forwards to the new engine services (VpEngine.h), converting
// the legacy arguments where they differ. Only the methods the gamecore calls are here.
//
// Migrating a call site means calling the engine service instead; a method goes once nothing calls it any more.
// The methods in the TEMP block at the end have no engine service yet and still go to the exe directly.
// Calls with the exe's object wrappers (ICvUnit1 and the others) are not here: they call the engine services directly.

class LegacyEngineUtilityShim
{
public:
	// Session
	void DoTurn();
	bool CanAdvanceTurn();
	float getSecsPerTurn();
	int getTurnsPerMinute();
	void PublishNewGameTurn(int gameTurn);
	void PublishActivePlayer(PlayerTypes ePlayer, PlayerTypes eOldPlayer);
	bool GetAutorun();
	void sendTurnComplete();
	bool sendTurnUnready();
	void sendAutoMoves();
	bool HasSentTurnComplete();
	bool HasReceivedTurnComplete(PlayerTypes ePlayer);
	bool HasReceivedTurnAllCompleteFromAllPlayers();
	void sendPlayerInitialAIProcessed();
	bool allAICivsProcessedThisTurn();
	void SendAICivsProcessed();
	void sendTurnReminder(PlayerTypes toPlayer);
	void FlushTurnReminders();
	void sendPbemTurn(PlayerTypes ePlayer);
	void DoMapSetup(int iWorldNumPlots);
	void SaveGame(SaveGameTypes eSaveGame);
	void LoadGame();
	void AutoSave(bool bInitial = false, bool bPostTurn = false);
	void QuickSave();
	void QuickLoad();
	bool saveReplay();
	void RestartGame();

	// Network
	bool IsHost();
	bool IsPitbossHost();
	bool IsPlayerConnected(PlayerTypes playerId);
	bool IsPlayerKicked(int iPlayerID);
	bool IsPlayerHotJoining(int iPlayerID);
	int getAssignedNetworkID(int iPlayerID);
	bool ReseatConnectedPlayer(PlayerTypes p);
	void openSlot(PlayerTypes eID);
	void closeSlot(PlayerTypes eID);
	void netDisconnect();
	void getPassword(PlayerTypes ePlayer);
	void BeginSendBundle();
	void EndSendBundle();
	void sendPlayerInfo(PlayerTypes eActivePlayer);
	void sendPlayerOption(PlayerOptionTypes eOption, bool bValue);
	void sendPushMission(int iUnitID, MissionTypes eMission, int iData1, int iData2, int iFlags, bool bShift);
	void sendSwapUnits(int iUnitID, MissionTypes eMission, int iData1, int iData2, int iFlags, bool bShift);
	void sendAutoMission(int iUnitID);
	void sendDoCommand(int iUnitID, CommandTypes eCommand, int iData1, int iData2, bool bAlt);
	void sendPushOrder(int iCityID, OrderTypes eOrder, int iData, bool bAlt, bool bShift, bool bCtrl);
	void sendPopOrder(int iCity, int iNum);
	void sendSwapOrder(int iCity, int iNum0);
	void sendPurchase(int iCity, UnitTypes eUnitType, BuildingTypes eBuildingType, ProjectTypes eProjectType, int ePurchaseYield);
	void sendDoTask(int iCity, TaskTypes eTask, int iData1, int iData2, bool bOption, bool bAlt, bool bShift, bool bCtrl);
	void SendFaithPurchase(PlayerTypes ePlayer, FaithPurchaseTypes eFaithPurchaseType, int iFaithPurchaseIndex);
	void sendLaunch(PlayerTypes ePlayer, VictoryTypes eVictory);
	void sendSetSwappableGreatWork(PlayerTypes ePlayer, int iWorkClass, int iWorkIndex);
	void sendSwapGreatWorks(PlayerTypes ePlayer1, int iWork1, PlayerTypes ePlayer2, int iWork2);
	void sendMoveGreatWorks(PlayerTypes ePlayer, int iCity1, int iBuildingClass1, int iWorkIndex1, int iCity2, int iBuildingClass2, int iWorkIndex2);
	void sendMinorPledgeProtection(PlayerTypes eMajor, PlayerTypes eMinor, bool bProtect, bool bPledgeNowBroken);
	void sendMinorGiftGold(PlayerTypes eMinor, int iGold);
	void sendMinorGiftTileImprovement(PlayerTypes eMajor, PlayerTypes eMinor, int iPlotX, int iPlotY);
	void sendMinorBullyGold(PlayerTypes eBully, PlayerTypes eMinor, int iGold);
	void sendMinorBullyUnit(PlayerTypes eBully, PlayerTypes eMinor, UnitTypes eUnitType);
	void sendMinorBuyout(PlayerTypes eMajor, PlayerTypes eMinor);
	void sendFromUIDiploEvent(PlayerTypes eOtherPlayer, FromUIDiploEventTypes eEvent, int iArg1, int iArg2);
	void sendChat(const CvString& szChatString, ChatTargetTypes eTargetType, PlayerTypes toWho);

	// User interface (on the exe's utility interface in the legacy engine)
	void GameplayMinimapUnitSelect(int iX, int iY);
	void GameplayMinimapNotification(int iX, int iY, int iID);
	void GameplayOpenOptionsScreen();
	void GameplaySearchForPediaEntry(const char* c);
	void GameplayDiplomacyAILeaderMessage(PlayerTypes ePlayer, DiploUIStateTypes eDiploUIState, const char* szLeaderMessage, LeaderheadAnimationTypes eAction, int iData1 = -1);
	void NotifySpecificAILeaderInGame(PlayerTypes ePlayer);
	void DoClearDiplomacyTradeTable();
	void SetAdvisorBadAttackInterrupt(bool bValue);
	void SetAdvisorCityAttackInterrupt(bool bValue);
	bool GetAdvisorBadAttackInterrupt();
	bool GetAdvisorCityAttackInterrupt();
	int GetTutorialLevel();
	bool altKey();
	bool shiftKey();

	// Gameplay events: plots, map
	void GameplayFOWChanged(int x, int y, int eFOWType, bool bSetAll);
	void GameplayWorldAnchor(GenericWorldAnchorTypes eAnchor, bool bAdd, int iX, int iY, int iData1);
	void GameplayBridgeChanged(bool bBridge, unsigned char newBridgeStyle);
	void TradeVisuals_NewRoute(int iRoute, int iPlayer, TradeConnectionType type, int nPlots, int x[], int y[]);
	void TradeVisuals_UpdateRouteDirection(int iRoute, bool bForwards);
	void TradeVisuals_DestroyRoute(int iRoute, int iPlayer);
	void TradeVisuals_ActivatePopupRoute(int iRoute);
	void TradeVisuals_DeactivatePopupRoute();

	// Gameplay events: players, teams, the game
	void GameplayEraChanged(PlayerTypes playerID, EraTypes newEra);
	void GameplayTechAcquired(TeamTypes eTeam, TechTypes eTech);
	void GameplayMetTeam(TeamTypes eMyTeam, TeamTypes eTheirTeam);
	void GameplayWarStateChanged(TeamTypes eTeam1, TeamTypes eTeam2, bool bWar);
	void GameplayGoldenAgeStarted();
	void GameplayGoldenAgeEnded();
	void GameplayTurnChanged(int iNewTurn);
	void GameplayActivePlayerChanged(PlayerTypes eNewPlayer);

	// Achievements
	void UnlockAchievement(EAchievement eAchievement);
	bool IsAchievementUnlocked(EAchievement eAchievement);
	bool GetSteamStat(ESteamStat eStat, int32* pStat);
	bool SetSteamStat(ESteamStat eStat, int32 nStat);
	bool IncrementSteamStat(ESteamStat eStat);
	bool IncrementSteamStatAndUnlock(ESteamStat eStat, int nThreshold, EAchievement eAchievement);
	bool RecordVictoryInformation(int score);
	bool RecordLeaderboardScore(int score);

	// Engine (IEngine)
	bool IsModActivated(const char* szModID);
	//! Only the Firaxis packages (FiraxisPackage); false for any other GUID
	bool IsDLCValid(const GUID& kID);
	bool ShouldValidateGameDatabase();
	bool GetEvaluatedMapScriptPath(const char* szPath, char* szEvaluatedPath, unsigned int szEvaluatedPathSize);
	bool getPlayerOption(PlayerOptionTypes ePlayerOption);
	bool GetDone();
	bool TunerEverConnected();

	// TEMP: no engine service yet; these go to the exe directly.
	// Threading: the exe calls the gamecore from its own threads too (UI Lua), and the gamecore picks data copies and
	// locks by these. Until the threading model replaces them they must keep their real answers.
	void GetGameCoreLock();
	void ReleaseGameCoreLock();
	bool TryGameCoreLock();
	bool HasGameCoreLock();
	bool IsGameCoreThread();
	bool IsGameCoreExecuting();
	bool IsProcessingGameCoreMessages();
	// Others
	void netMessageDebugLog(const std::string& logMessage);
	int GetAudioTagIndex(const char* szTag, int iScriptType = -1);
	void stripSpecialCharacters(CvString& szName);
	void InitGlobals();
	void UninitGlobals();
};

class LegacyUserInterfaceShim
{
public:
	// Dirty bits
	void setDirty(InterfaceDirtyBits eDirtyItem, bool bNewValue);
	void makeInterfaceDirty();
	void makeSelectionListDirty();
	void PublishEndTurnDirty();

	// Messages
	uint AddMessage(uint uiParentEvent, PlayerTypes ePlayer, bool bForce, int iLength, const char* strString, LPCTSTR pszSound = NULL, InterfaceMessageTypes eType = MESSAGE_TYPE_INFO, LPCSTR pszIcon = NULL, ColorTypes eFlashColor = NO_COLOR, int iFlashX = -1, int iFlashY = -1, bool bShowOffScreenArrows = false, bool bShowOnScreenArrows = false);
	uint AddUnitMessage(uint uiParentEvent, const IDInfo& unitID, PlayerTypes ePlayer, bool bForce, int iLength, const char* szString, LPCTSTR pszSound = NULL, InterfaceMessageTypes eType = MESSAGE_TYPE_INFO, LPCSTR pszIcon = NULL, ColorTypes eFlashColor = NO_COLOR, int iFlashX = -1, int iFlashY = -1, bool bShowOffScreenArrows = false, bool bShowOnScreenArrows = false);
	uint AddPlotMessage(uint uiParentEvent, int iPlotID, PlayerTypes ePlayer, bool bForce, int iLength, const char* szString, LPCTSTR pszSound = NULL, InterfaceMessageTypes eType = MESSAGE_TYPE_INFO, LPCSTR pszIcon = NULL, ColorTypes eFlashColor = NO_COLOR, int iFlashX = -1, int iFlashY = -1, bool bShowOffScreenArrows = false, bool bShowOnScreenArrows = false);
	uint AddCityMessage(uint uiParentEvent, const IDInfo& cityID, PlayerTypes ePlayer, bool bForce, int iLength, const char* szString, LPCTSTR pszSound = NULL, InterfaceMessageTypes eType = MESSAGE_TYPE_INFO, LPCSTR pszIcon = NULL, ColorTypes eFlashColor = NO_COLOR, int iFlashX = -1, int iFlashY = -1, bool bShowOffScreenArrows = false, bool bShowOnScreenArrows = false);
	void clearEventMessages();
	void AddPopupText(int x, int y, const char* szText, float fDelay = 0);

	// Popups
	void AddPopup(const CvPopupInfo& kPopup);
	void AddPopup(int iPopupType, int iIntArraySize, const int* pIntArray, int iBoolArraySize, const bool* pBoolArray);

	// Notifications
	void AddNotification(int iID, NotificationTypes type, const char* cTooltip, const char* cSummary, int iGameData, int iExtraGameData, PlayerTypes ePlayer, int iX = -1, int iY = -1);
	void RemoveNotification(int iID, PlayerTypes ePlayer);
	void ActivateNotification(int iID, NotificationTypes type, const char* cString, int iX, int iY, int iGameIndex, int iExtraGameDataValue, PlayerTypes ePlayer);

	// Camera and map display
	void lookAtSelectionPlot(bool bRelease = false);
	void toggleYieldVisibleMode();
	void toggleResourceVisibleMode();
	void ToggleStrategicView();

	// Unit selection
	void ClearSelectionList();
	bool DoAutoUnitCycle();
	void setNoSelectionListCycle(bool bValue);
	void setCycleSelectionCounter(int iNewValue);
	void changeCycleSelectionCounter(int iChange);
	void SetSelectedUnitRevealingNewPlots(bool bValue);

	// City selection
	void selectLookAtCity(bool bAdd = false);
	void clearSelectedCities();

	// Turn and end turn
	void PublishActivePlayerTurnStart();
	void PublishActivePlayerTurnEnd();
	void PublishRemotePlayerTurnStart();
	void PublishPlayerTurnStatus(CvDLLInterfaceIFaceBase::TURN_STATUS_TYPE eStatus, PlayerTypes ePlayer, const char* pszTag = NULL);
	void doTurn();
	void setCanEndTurn(bool bNewValue);
	void UpdateEndTurn();
	void SetEndTurnBlockingChanged(EndTurnBlockingTypes ePrevBlockingType, EndTurnBlockingTypes eNewBlockingType);
	void updateEndTurnTimer(float percentComplete);
	void setEndTurnCounter(int iNewValue);
	void changeEndTurnCounter(int iChange);

	// Screens and modes
	void setInterfaceMode(InterfaceModeTypes eNewValue);
	void OpenPlayerDealScreen(PlayerTypes ePlayer);
	void OpenEndGameMenu();
	void exitingToMainMenu(const char* szLoadFile = NULL);

	// Diplomacy screen
	void SetAIRequestingConcessions(bool bValue);
	void SetHumanMakingDemand(bool bValue);
	void SetOfferTradeRepeatCount(int iValue);
	void ChangeOfferTradeRepeatCount(int iChange);
	void SetForceDiscussionModeQuitOnBack(bool bValue);
	void SetDealInTransit(bool bValue);

	// Other flags
	void setCombatFocus(bool bNewValue);
	void setHasMovedUnit(bool bNewValue);
	void SetDontShowPopups(bool bValue);
	void SetPolicyNotificationSeen(bool bValue);

	// State: selection
	bool IsUnitSelected(PlayerTypes playerID, int unitID);
	int GetLengthSelectionList();
	bool IsSelectedUnitRevealingNewPlots();
	bool isCitySelection();

	// State: popups and diplomacy
	bool IsPopupQueueEmpty();
	bool IsModalStackEmpty();
	bool isDiploActive();
	bool isDiploOrPopupWaiting();
	bool IsOptionNoRewardPopups();
	bool IsPolicyNotificationSeen();
	int GetStartDiploRepeatCount();
	int GetOfferTradeRepeatCount();

	// State: screens, modes, turn, settings
	bool isCityScreenUp();
	bool isFocused();
	bool isFocusedWidget();
	bool CanDoInterfaceMode(InterfaceModeTypes eInterfaceMode, bool bTestVisible = false);
	int GetInterfaceModeValue();
	bool isHasMovedUnit();
	bool canEndTurn();
	int getEndTurnCounter();
	bool waitingForRemotePlayers();
	bool IsSPAutoEndTurnEnabled();
	bool IsMPAutoEndTurnEnabled();
	bool IsLoadedGame();

	// TEMP: no engine service; goes to the exe directly. No Lua reads the string back.
	void SetTempString(CvString strString);
};

//! The shims; NULL while the exe has not handed over the interface behind them (as the legacy pointers were).
LegacyEngineUtilityShim* legacyEngineUtilityShim();
LegacyUserInterfaceShim* legacyUserInterfaceShim();

#endif
