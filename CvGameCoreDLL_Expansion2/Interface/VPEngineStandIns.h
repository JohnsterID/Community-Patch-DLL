#pragma once
#ifndef INCLUDED_VP_ENGINE_STAND_INS
#define INCLUDED_VP_ENGINE_STAND_INS

#include "VPEngine.h"

// The gamecore's own implementations of the optional engine services, for an engine that provides none (their IEngine
// getter returns NULL). isPresent() is false, every method does nothing and every getter returns the neutral value its
// interface documents. Valid until the dll is unloaded. Generated from the interface headers; keep them in step.
// Included by VPInterfaceGlobals.cpp only.

struct UserInterfaceStandIn : IEngineUserInterface
{
	static IEngineUserInterface* getInstance()
	{
		static UserInterfaceStandIn s_instance;
		return &s_instance;
	}

	bool isPresent() { return false; }
	void setDirty(int32 /*dirtyBit*/, bool /*value*/) {}
	void makeInterfaceDirty() {}
	void setSpecificCityInfoDirty(CityHandle /*city*/, int32 /*cityUpdateType*/) {}
	void makeSelectionListDirty() {}
	void publishEndTurnDirty() {}
	uint32 addMessage(uint32 /*parentEvent*/, int32 /*player*/, bool /*force*/, int32 /*length*/, const char* /*text*/, const char* /*sound*/, int32 /*messageType*/, const char* /*icon*/, int32 /*flashColor*/, int32 /*flashX*/, int32 /*flashY*/, bool /*showOffScreenArrows*/, bool /*showOnScreenArrows*/) { return 0; }
	uint32 addUnitMessage(uint32 /*parentEvent*/, UnitHandle /*unit*/, int32 /*player*/, bool /*force*/, int32 /*length*/, const char* /*text*/, const char* /*sound*/, int32 /*messageType*/, const char* /*icon*/, int32 /*flashColor*/, int32 /*flashX*/, int32 /*flashY*/, bool /*showOffScreenArrows*/, bool /*showOnScreenArrows*/) { return 0; }
	uint32 addPlotMessage(uint32 /*parentEvent*/, int32 /*plot*/, int32 /*player*/, bool /*force*/, int32 /*length*/, const char* /*text*/, const char* /*sound*/, int32 /*messageType*/, const char* /*icon*/, int32 /*flashColor*/, int32 /*flashX*/, int32 /*flashY*/, bool /*showOffScreenArrows*/, bool /*showOnScreenArrows*/) { return 0; }
	uint32 addCityMessage(uint32 /*parentEvent*/, CityHandle /*city*/, int32 /*player*/, bool /*force*/, int32 /*length*/, const char* /*text*/, const char* /*sound*/, int32 /*messageType*/, const char* /*icon*/, int32 /*flashColor*/, int32 /*flashX*/, int32 /*flashY*/, bool /*showOffScreenArrows*/, bool /*showOnScreenArrows*/) { return 0; }
	void clearEventMessages() {}
	void addPopupText(int32 /*x*/, int32 /*y*/, const char* /*text*/, float /*delay*/) {}
	void addPopup(const PopupInfo& /*popup*/) {}
	void addPopupData(int32 /*popupType*/, const ConstArray<int32>& /*ints*/, const ConstArray<bool>& /*bools*/) {}
	void addNotification(int32 /*id*/, int32 /*type*/, const char* /*tooltip*/, const char* /*summary*/, int32 /*gameData*/, int32 /*extraGameData*/, int32 /*player*/, int32 /*x*/, int32 /*y*/) {}
	void removeNotification(int32 /*id*/, int32 /*player*/) {}
	void activateNotification(int32 /*id*/, int32 /*type*/, const char* /*text*/, int32 /*x*/, int32 /*y*/, int32 /*gameData*/, int32 /*extraGameData*/, int32 /*player*/) {}
	void lookAt(int32 /*plot*/, int32 /*lookAtType*/) {}
	void lookAtSelectionPlot(bool /*release*/) {}
	void updateCountryBorder(int32 /*plot*/) {}
	void addHexToUIRange(int32 /*plot*/) {}
	void addDeferredWonderCommand(int32 /*wonderCommandType*/, CityHandle /*city*/, int32 /*building*/, int32 /*state*/) {}
	void toggleYieldVisibleMode() {}
	void toggleResourceVisibleMode() {}
	void toggleStrategicView() {}
	void minimapUnitSelect(int32 /*x*/, int32 /*y*/) {}
	void minimapNotification(int32 /*x*/, int32 /*y*/, int32 /*id*/) {}
	void selectUnit(UnitHandle /*unit*/, bool /*clear*/, bool /*toggle*/, bool /*sound*/) {}
	void selectGroup(UnitHandle /*unit*/, bool /*shift*/, bool /*ctrl*/, bool /*alt*/) {}
	void insertIntoSelectionList(UnitHandle /*unit*/, bool /*clear*/, bool /*toggle*/, bool /*group*/, bool /*sound*/, bool /*minimalChange*/) {}
	bool removeFromSelectionList(UnitHandle /*unit*/) { return false; }
	void clearSelectionList() {}
	void visuallyDeselectUnit(UnitHandle /*unit*/) {}
	void setLastSelectedUnit(UnitHandle /*unit*/) {}
	bool doAutoUnitCycle() { return false; }
	void setNoSelectionListCycle(bool /*value*/) {}
	void setCycleSelectionCounter(int32 /*value*/) {}
	void changeCycleSelectionCounter(int32 /*change*/) {}
	void setSelectedUnitRevealingNewPlots(bool /*value*/) {}
	void selectCity(CityHandle /*city*/, bool /*testProduction*/) {}
	void selectLookAtCity(bool /*add*/) {}
	void addSelectedCity(CityHandle /*city*/, bool /*toggle*/) {}
	void clearSelectedCities() {}
	void publishActivePlayerTurnStart() {}
	void publishActivePlayerTurnEnd() {}
	void publishRemotePlayerTurnStart() {}
	void publishPlayerTurnStatus(int32 /*status*/, int32 /*player*/, const char* /*tag*/) {}
	void doTurn() {}
	void setCanEndTurn(bool /*value*/) {}
	void updateEndTurn() {}
	void setEndTurnBlockingChanged(int32 /*previousBlockingType*/, int32 /*newBlockingType*/) {}
	void updateEndTurnTimer(float /*percentComplete*/) {}
	void setEndTurnCounter(int32 /*value*/) {}
	void changeEndTurnCounter(int32 /*change*/) {}
	void setInterfaceMode(int32 /*interfaceMode*/) {}
	void openPlayerDealScreen(int32 /*player*/) {}
	void openOptionsScreen() {}
	void openEndGameMenu() {}
	void exitingToMainMenu(const char* /*loadFile*/) {}
	void searchForPediaEntry(const char* /*text*/) {}
	void diplomacyAILeaderMessage(int32 /*player*/, int32 /*diploUIState*/, const char* /*message*/, int32 /*animation*/, int32 /*data1*/) {}
	void notifySpecificAILeaderInGame(int32 /*player*/) {}
	void clearDiplomacyTradeTable() {}
	void setScratchDeal(DealHandle /*deal*/) {}
	void setAIRequestingConcessions(bool /*value*/) {}
	void setHumanMakingDemand(bool /*value*/) {}
	void setOfferTradeRepeatCount(int32 /*value*/) {}
	void changeOfferTradeRepeatCount(int32 /*change*/) {}
	void setForceDiscussionModeQuitOnBack(bool /*value*/) {}
	void setDealInTransit(bool /*value*/) {}
	void setCombatFocus(bool /*value*/) {}
	void setHasMovedUnit(bool /*value*/) {}
	void setForcePopup(bool /*value*/) {}
	void setDontShowPopups(bool /*value*/) {}
	void setPolicyNotificationSeen(bool /*value*/) {}
	void setAdvisorBadAttackInterrupt(bool /*value*/) {}
	void setAdvisorCityAttackInterrupt(bool /*value*/) {}
	void getHeadSelectedUnit(UnitHandle* unit) { *unit = UnitHandle::none(); }
	void getLastSelectedUnit(UnitHandle* unit) { *unit = UnitHandle::none(); }
	bool isUnitSelected(UnitHandle /*unit*/) { return false; }
	int32 getLengthSelectionList() { return 0; }
	uint32 getSelectedUnits(const Array<UnitHandle>& /*units*/) { return 0; }
	int32 getSelectionPlot() { return -1; }
	bool isSelectedUnitRevealingNewPlots() { return false; }
	void getHeadSelectedCity(CityHandle* city) { *city = CityHandle::none(); }
	bool isCitySelected(CityHandle /*city*/) { return false; }
	bool isCitySelection() { return false; }
	uint32 getSelectedCities(const Array<CityHandle>& /*cities*/) { return 0; }
	bool isPopupQueued() { return false; }
	bool isPopupQueueEmpty() { return false; }
	bool isModalStackEmpty() { return false; }
	bool isDiploActive() { return false; }
	bool isDiploOrPopupWaiting() { return false; }
	bool isOptionNoRewardPopups() { return false; }
	bool isPolicyNotificationSeen() { return false; }
	void getScratchDeal(DealHandle* deal) { *deal = DealHandle::none(); }
	int32 getStartDiploRepeatCount() { return 0; }
	int32 getOfferTradeRepeatCount() { return 0; }
	bool isCityScreenUp() { return false; }
	bool isFocused() { return false; }
	bool isFocusedWidget() { return false; }
	bool canDoInterfaceMode(int32 /*interfaceMode*/, bool /*testVisible*/) { return false; }
	int32 getInterfaceModeValue() { return 0; }
	bool isHasMovedUnit() { return false; }
	bool canEndTurn() { return false; }
	int32 getEndTurnCounter() { return 0; }
	bool waitingForRemotePlayers() { return false; }
	bool isProcessingMessages() { return false; }
	bool isSPAutoEndTurnEnabled() { return false; }
	bool isMPAutoEndTurnEnabled() { return false; }
	int32 getTutorialLevel() { return 0; }
	bool getAdvisorBadAttackInterrupt() { return false; }
	bool getAdvisorCityAttackInterrupt() { return false; }
	bool altKey() { return false; }
	bool shiftKey() { return false; }
};

struct GameplayEventsStandIn : IEngineGameplayEvents
{
	static IEngineGameplayEvents* getInstance()
	{
		static GameplayEventsStandIn s_instance;
		return &s_instance;
	}

	bool isPresent() { return false; }
	void UnitCreated(IUnit& /*unit*/) {}
	void UnitDestroyed(IUnit& /*unit*/) {}
	void UnitDestroyedInCombat(IUnit& /*unit*/) {}
	void UnitMoved(IUnit& /*unit*/, const ConstArray<int32>& /*plots*/) {}
	void UnitTeleported(IUnit& /*unit*/, IPlot& /*plot*/) {}
	void UnitRebased(IUnit& /*unit*/, IPlot& /*oldPlot*/, IPlot& /*plot*/) {}
	void UnitParadrop(IUnit& /*unit*/) {}
	void UnitActivate(IUnit& /*unit*/) {}
	void UnitMissionEnd(IUnit& /*unit*/) {}
	void UnitSetDamage(IUnit& /*unit*/, int32 /*damage*/, int32 /*previousDamage*/) {}
	void UnitFortify(IUnit& /*unit*/, bool /*fortify*/) {}
	void UnitWork(IUnit& /*unit*/, int32 /*workType*/) {}
	void UnitEmbark(IUnit& /*unit*/, bool /*embark*/) {}
	void UnitGarrison(IUnit& /*unit*/, bool /*garrison*/) {}
	void UnitShouldDimFlag(IUnit& /*unit*/, bool /*dim*/) {}
	void UnitVisibility(IUnit& /*unit*/, bool /*visible*/, bool /*changeInvisibility*/, float /*blendTime*/) {}
	void UnitResetAnimationState(IUnit& /*unit*/) {}
	uint32 UnitCombat(const CombatInfo& /*info*/) { return 0; }
	uint32 CityCombat(const CombatInfo& /*info*/) { return 0; }
	void CityCreated(ICity& /*city*/, int32 /*currentEra*/) {}
	void CityDestroyed(ICity& /*city*/, int32 /*newOwner*/) {}
	void CityCaptured(ICity& /*city*/, int32 /*newOwner*/) {}
	void CitySetDamage(ICity& /*city*/, int32 /*damage*/, int32 /*previousDamage*/) {}
	void CityPopulationChanged(ICity& /*city*/, int32 /*newPopulation*/) {}
	void PlotStateChange(IPlot& /*plot*/, int32 /*revealedResource*/, int32 /*revealedImprovement*/, int32 /*revealedImprovementState*/, int32 /*revealedRoute*/, int32 /*routeState*/) {}
	void FeatureChanged(IPlot& /*plot*/, int32 /*newFeature*/) {}
	void YieldMightHaveChanged(IPlot& /*plot*/) {}
	void NaturalWonderRevealed(IPlot& /*plot*/) {}
	void WallCreated(IPlot& /*plot*/) {}
	void DoFX(IPlot* /*plot*/, int32 /*fxType*/) {}
	void FOWChanged(int32 /*x*/, int32 /*y*/, int32 /*fowType*/, bool /*setAll*/) {}
	void WorldAnchor(int32 /*anchor*/, bool /*add*/, int32 /*x*/, int32 /*y*/, int32 /*data1*/) {}
	void BridgeChanged(bool /*bridge*/, uint8 /*newBridgeStyle*/) {}
	void WonderCreated(int32 /*player*/, IPlot& /*plot*/, int32 /*building*/, int32 /*state*/) {}
	void SpaceshipCreated(IPlot& /*plot*/, int32 /*state*/) {}
	void SpaceshipEdited(IPlot& /*plot*/, int32 /*state*/) {}
	void SpaceshipRemoved(IPlot& /*plot*/) {}
	void TradeRouteOverlayAdd(int32 /*route*/, int32 /*player*/, int32 /*connectionType*/, const ConstArray<int32>& /*plots*/) {}
	void TradeRouteOverlaySetDirection(int32 /*route*/, bool /*forwards*/) {}
	void TradeRouteOverlayRemove(int32 /*route*/, int32 /*player*/) {}
	void TradeRouteOverlayHighlight(int32 /*route*/) {}
	void TradeRouteOverlayClearHighlight() {}
	void EraChanged(int32 /*player*/, int32 /*newEra*/) {}
	void TechAcquired(int32 /*team*/, int32 /*tech*/) {}
	void MetTeam(int32 /*myTeam*/, int32 /*theirTeam*/) {}
	void WarStateChanged(int32 /*team1*/, int32 /*team2*/, bool /*war*/) {}
	void GoldenAgeStarted() {}
	void GoldenAgeEnded() {}
	void TurnChanged(int32 /*newTurn*/) {}
	void ActivePlayerChanged(int32 /*newPlayer*/) {}
};

struct AchievementsStandIn : IEngineAchievements
{
	static IEngineAchievements* getInstance()
	{
		static AchievementsStandIn s_instance;
		return &s_instance;
	}

	bool isPresent() { return false; }
	void unlockAchievement(int32 /*achievement*/) {}
	bool isAchievementUnlocked(int32 /*achievement*/) { return false; }
	bool getSteamStat(int32 /*stat*/, int32* /*value*/) { return false; }
	bool setSteamStat(int32 /*stat*/, int32 /*value*/) { return false; }
	bool incrementSteamStat(int32 /*stat*/) { return false; }
	bool incrementSteamStatAndUnlock(int32 /*stat*/, int32 /*threshold*/, int32 /*achievement*/) { return false; }
	bool recordVictoryInformation(int32 /*score*/) { return false; }
	bool recordLeaderboardScore(int32 /*score*/) { return false; }
};

struct BinaryPatchesStandIn : IEngineBinaryPatches
{
	static IEngineBinaryPatches* getInstance()
	{
		static BinaryPatchesStandIn s_instance;
		return &s_instance;
	}

	bool isPresent() { return false; }
	const char* getBuildName() { return "Unknown"; }
	const char* getReasonName(int32 /*reason*/) { return "unsupported_exe"; } // the only reason it gives
	int32 canScheduleResync() { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 tryScheduleResync() { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 canEnableTunerInMultiplayer() { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 tryEnableTunerInMultiplayer() { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 canDisableEngineYieldIconManager() { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 tryDisableEngineYieldIconManager() { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 canGrowUICommandStream() { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 tryGrowUICommandStream() { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 canGetUICommandStreamUsage() { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 tryGetUICommandStreamUsage(uint32* /*used*/, uint32* /*capacity*/) { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 tryReadEventStreamStats(EventStreamStats* /*stats*/) { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 canRepairCityArt() { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
	int32 tryRepairCityArt(CityHandle /*city*/) { return BinaryPatch::REASON_UNSUPPORTED_EXE; }
};

#endif
