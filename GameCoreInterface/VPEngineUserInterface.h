#pragma once
#ifndef INCLUDED_VP_ENGINE_USER_INTERFACE
#define INCLUDED_VP_ENGINE_USER_INTERFACE

// DRAFT for review.
//
// IEngineUserInterface: the local user's interface. Two halves, kept in this order so that a later split costs
// nothing:
//  - Output: what the gamecore tells the interface (dirty bits, messages, popups, notifications, camera, selection).
//  - State: what the gamecore reads back (selection, open screens, settings, input). This is local to the client:
//    it must never decide anything that changes synchronized game state (multiplayer determinism).
// Optional: the engine may provide none (the IEngine getter returns NULL). The gamecore then uses a stand-in of its own
// whose isPresent() is false, whose methods do nothing and whose getters return the neutral value given (no local user:
// nothing selected, no screen open, the turn cannot be ended by the user).
// Reached through IEngine::get*(), queried in oneTimeInit. Valid from then until the dll is unloaded; gamecore
// thread.
// Objects: !VPGameObjects.h. Texts: UTF-8, valid for the duration of the call; NULL where noted.

#include "!VPArray.h"
#include "!VPBasicTypes.h"
#include "!VPGameObjects.h"

//! A popup (the legacy CvPopupInfo).
struct PopupInfo {
	VPInterface::int32 type; //!< ButtonPopupTypes
	VPInterface::int32 data1;
	VPInterface::int32 data2;
	VPInterface::int32 data3;
	VPInterface::int32 flags;
	bool option1;
	bool option2;
	const char* text;        //!< NULL: none. The engine shows at most 511 bytes.
};
VP_ASSERT_SIZE(PopupInfo, 28, 32);

//! The status argument of publishPlayerTurnStatus.
namespace TurnStatus {
	enum Type {
		TURN_START = 0,
		TURN_END = 1,
		TURN_STEP = 2
	};
}

struct IEngineUserInterface {
	//! true for the engine's implementation, false for the gamecore's stand-in. Lets call sites skip preparing
	//! expensive arguments (texts, paths, combat data) when nothing would receive them.
	virtual bool isPresent() = 0;

	//==================================================================================================================
	// Output

	// Dirty bits
	virtual void setDirty(VPInterface::int32 dirtyBit, bool value) = 0;          //!< InterfaceDirtyBits
	virtual void makeInterfaceDirty() = 0;
	virtual void setSpecificCityInfoDirty(CityHandle city, VPInterface::int32 cityUpdateType) = 0;
	virtual void makeSelectionListDirty() = 0;
	virtual void publishEndTurnDirty() = 0;

	// Messages. parentEvent: a combat event id (IEngineGameplayEvents) or 0. Returns the message's event id.
	// sound, icon: NULL for none. messageType: InterfaceMessageTypes. flashColor: ColorTypes.
	virtual VPInterface::uint32 addMessage(VPInterface::uint32 parentEvent, VPInterface::int32 player, bool force,
		VPInterface::int32 length, const char* text, const char* sound = 0, VPInterface::int32 messageType = 0,
		const char* icon = 0, VPInterface::int32 flashColor = -1, VPInterface::int32 flashX = -1,
		VPInterface::int32 flashY = -1, bool showOffScreenArrows = false, bool showOnScreenArrows = false) = 0;
	virtual VPInterface::uint32 addUnitMessage(VPInterface::uint32 parentEvent, UnitHandle unit,
		VPInterface::int32 player, bool force, VPInterface::int32 length, const char* text, const char* sound = 0,
		VPInterface::int32 messageType = 0, const char* icon = 0, VPInterface::int32 flashColor = -1,
		VPInterface::int32 flashX = -1, VPInterface::int32 flashY = -1, bool showOffScreenArrows = false,
		bool showOnScreenArrows = false) = 0;
	virtual VPInterface::uint32 addPlotMessage(VPInterface::uint32 parentEvent, VPInterface::int32 plot,
		VPInterface::int32 player, bool force, VPInterface::int32 length, const char* text, const char* sound = 0,
		VPInterface::int32 messageType = 0, const char* icon = 0, VPInterface::int32 flashColor = -1,
		VPInterface::int32 flashX = -1, VPInterface::int32 flashY = -1, bool showOffScreenArrows = false,
		bool showOnScreenArrows = false) = 0;
	virtual VPInterface::uint32 addCityMessage(VPInterface::uint32 parentEvent, CityHandle city,
		VPInterface::int32 player, bool force, VPInterface::int32 length, const char* text, const char* sound = 0,
		VPInterface::int32 messageType = 0, const char* icon = 0, VPInterface::int32 flashColor = -1,
		VPInterface::int32 flashX = -1, VPInterface::int32 flashY = -1, bool showOffScreenArrows = false,
		bool showOnScreenArrows = false) = 0;
	virtual void clearEventMessages() = 0;
	//! Floating text over a plot.
	virtual void addPopupText(VPInterface::int32 x, VPInterface::int32 y, const char* text, float delay = 0) = 0;

	// Popups
	virtual void addPopup(const PopupInfo& popup) = 0;
	//! A popup with free-form data (e.g. BUTTONPOPUP_CITY_CAPTURED).
	virtual void addPopupData(VPInterface::int32 popupType, const ConstArray<VPInterface::int32>& ints,
		const ConstArray<bool>& bools) = 0;

	// Notifications. type: NotificationTypes.
	virtual void addNotification(VPInterface::int32 id, VPInterface::int32 type, const char* tooltip,
		const char* summary, VPInterface::int32 gameData, VPInterface::int32 extraGameData, VPInterface::int32 player,
		VPInterface::int32 x = -1, VPInterface::int32 y = -1) = 0;
	virtual void removeNotification(VPInterface::int32 id, VPInterface::int32 player) = 0;
	virtual void activateNotification(VPInterface::int32 id, VPInterface::int32 type, const char* text,
		VPInterface::int32 x, VPInterface::int32 y, VPInterface::int32 gameData, VPInterface::int32 extraGameData,
		VPInterface::int32 player) = 0;

	// Camera and map display
	virtual void lookAt(VPInterface::int32 plot, VPInterface::int32 lookAtType) = 0;  //!< CameraLookAtTypes
	virtual void lookAtSelectionPlot(bool release = false) = 0;
	virtual void updateCountryBorder(VPInterface::int32 plot) = 0;
	virtual void addHexToUIRange(VPInterface::int32 plot) = 0;
	virtual void addDeferredWonderCommand(VPInterface::int32 wonderCommandType, CityHandle city,
		VPInterface::int32 building, VPInterface::int32 state) = 0;
	virtual void toggleYieldVisibleMode() = 0;
	virtual void toggleResourceVisibleMode() = 0;
	virtual void toggleStrategicView() = 0;
	virtual void minimapUnitSelect(VPInterface::int32 x, VPInterface::int32 y) = 0;
	virtual void minimapNotification(VPInterface::int32 x, VPInterface::int32 y, VPInterface::int32 id) = 0;

	// Unit selection
	virtual void selectUnit(UnitHandle unit, bool clear, bool toggle = false, bool sound = false) = 0;
	virtual void selectGroup(UnitHandle unit, bool shift, bool ctrl, bool alt) = 0;
	virtual void insertIntoSelectionList(UnitHandle unit, bool clear, bool toggle, bool group = false,
		bool sound = false, bool minimalChange = false) = 0;
	virtual bool removeFromSelectionList(UnitHandle unit) = 0;
	virtual void clearSelectionList() = 0;
	virtual void visuallyDeselectUnit(UnitHandle unit) = 0;
	virtual void setLastSelectedUnit(UnitHandle unit) = 0;
	//! Selects the next unit that needs orders. false: there is none.
	virtual bool doAutoUnitCycle() = 0;
	virtual void setNoSelectionListCycle(bool value) = 0;
	virtual void setCycleSelectionCounter(VPInterface::int32 value) = 0;
	virtual void changeCycleSelectionCounter(VPInterface::int32 change) = 0;
	virtual void setSelectedUnitRevealingNewPlots(bool value) = 0;

	// City selection
	virtual void selectCity(CityHandle city, bool testProduction = false) = 0;
	virtual void selectLookAtCity(bool add = false) = 0;
	virtual void addSelectedCity(CityHandle city, bool toggle = false) = 0;
	virtual void clearSelectedCities() = 0;

	// Turn and end turn
	virtual void publishActivePlayerTurnStart() = 0;
	virtual void publishActivePlayerTurnEnd() = 0;
	virtual void publishRemotePlayerTurnStart() = 0;
	//! status: TurnStatus::Type. tag: NULL for none.
	virtual void publishPlayerTurnStatus(VPInterface::int32 status, VPInterface::int32 player,
		const char* tag = 0) = 0;
	virtual void doTurn() = 0;
	virtual void setCanEndTurn(bool value) = 0;
	virtual void updateEndTurn() = 0;
	//! EndTurnBlockingTypes
	virtual void setEndTurnBlockingChanged(VPInterface::int32 previousBlockingType,
		VPInterface::int32 newBlockingType) = 0;
	virtual void updateEndTurnTimer(float percentComplete) = 0;
	virtual void setEndTurnCounter(VPInterface::int32 value) = 0;
	virtual void changeEndTurnCounter(VPInterface::int32 change) = 0;

	// Screens and modes
	virtual void setInterfaceMode(VPInterface::int32 interfaceMode) = 0;       //!< InterfaceModeTypes
	virtual void openPlayerDealScreen(VPInterface::int32 player) = 0;
	virtual void openOptionsScreen() = 0;
	virtual void openEndGameMenu() = 0;
	//! loadFile: a save to load next, NULL for none.
	virtual void exitingToMainMenu(const char* loadFile = 0) = 0;
	virtual void searchForPediaEntry(const char* text) = 0;

	// Diplomacy screen
	//! Shows the AI leader of player with a message. diploUIState: DiploUIStateTypes; animation: LeaderheadAnimationTypes.
	virtual void diplomacyAILeaderMessage(VPInterface::int32 player, VPInterface::int32 diploUIState,
		const char* message, VPInterface::int32 animation, VPInterface::int32 data1 = -1) = 0;
	virtual void notifySpecificAILeaderInGame(VPInterface::int32 player) = 0;
	virtual void clearDiplomacyTradeTable() = 0;
	virtual void setScratchDeal(DealHandle deal) = 0;
	virtual void setAIRequestingConcessions(bool value) = 0;
	virtual void setHumanMakingDemand(bool value) = 0;
	virtual void setOfferTradeRepeatCount(VPInterface::int32 value) = 0;
	virtual void changeOfferTradeRepeatCount(VPInterface::int32 change) = 0;
	virtual void setForceDiscussionModeQuitOnBack(bool value) = 0;
	virtual void setDealInTransit(bool value) = 0;

	// Other interface flags the gamecore sets
	virtual void setCombatFocus(bool value) = 0;
	virtual void setHasMovedUnit(bool value) = 0;
	virtual void setForcePopup(bool value) = 0;
	virtual void setDontShowPopups(bool value) = 0;
	virtual void setPolicyNotificationSeen(bool value) = 0;
	virtual void setAdvisorBadAttackInterrupt(bool value) = 0;
	virtual void setAdvisorCityAttackInterrupt(bool value) = 0;

	//==================================================================================================================
	// State (local to this client)

	// Unit selection
	// Handles come back through an out parameter, never as a return value (!VPGameObjects.h). None: no unit.
	virtual void getHeadSelectedUnit(UnitHandle* unit) = 0;
	virtual void getLastSelectedUnit(UnitHandle* unit) = 0;
	virtual bool isUnitSelected(UnitHandle unit) = 0;
	virtual VPInterface::int32 getLengthSelectionList() = 0;
	//! Fills units with up to units.count selected units; returns how many are selected.
	virtual VPInterface::uint32 getSelectedUnits(const Array<UnitHandle>& units) = 0;
	//! The plot of the selection; -1 for none.
	virtual VPInterface::int32 getSelectionPlot() = 0;
	virtual bool isSelectedUnitRevealingNewPlots() = 0;

	// City selection
	virtual void getHeadSelectedCity(CityHandle* city) = 0;
	virtual bool isCitySelected(CityHandle city) = 0;
	virtual bool isCitySelection() = 0;
	//! Fills cities with up to cities.count selected cities; returns how many are selected.
	virtual VPInterface::uint32 getSelectedCities(const Array<CityHandle>& cities) = 0;

	// Popups and diplomacy
	virtual bool isPopupQueued() = 0;
	virtual bool isPopupQueueEmpty() = 0;
	virtual bool isModalStackEmpty() = 0;
	virtual bool isDiploActive() = 0;
	virtual bool isDiploOrPopupWaiting() = 0;
	virtual bool isOptionNoRewardPopups() = 0;
	virtual bool isPolicyNotificationSeen() = 0;
	virtual void getScratchDeal(DealHandle* deal) = 0;
	virtual VPInterface::int32 getStartDiploRepeatCount() = 0;
	virtual VPInterface::int32 getOfferTradeRepeatCount() = 0;

	// Screens, modes and turn
	virtual bool isCityScreenUp() = 0;
	virtual bool isFocused() = 0;
	virtual bool isFocusedWidget() = 0;
	virtual bool canDoInterfaceMode(VPInterface::int32 interfaceMode, bool testVisible = false) = 0;
	virtual VPInterface::int32 getInterfaceModeValue() = 0;
	virtual bool isHasMovedUnit() = 0;
	virtual bool canEndTurn() = 0;
	virtual VPInterface::int32 getEndTurnCounter() = 0;
	virtual bool waitingForRemotePlayers() = 0;
	//! Whether the interface is still working off what the gamecore has sent it (its display lags behind the game
	//! state). For the scripts: Game.IsProcessingMessages.
	virtual bool isProcessingMessages() = 0;

	// Settings and input
	virtual bool isSPAutoEndTurnEnabled() = 0;
	virtual bool isMPAutoEndTurnEnabled() = 0;
	virtual VPInterface::int32 getTutorialLevel() = 0;
	virtual bool getAdvisorBadAttackInterrupt() = 0;
	virtual bool getAdvisorCityAttackInterrupt() = 0;
	virtual bool altKey() = 0;
	virtual bool shiftKey() = 0;
};

#endif
