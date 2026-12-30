#include "LegacyPCH.h"
#include "LegacyExe.h"
#include "LegacyServices.h"
#include "LegacyObjects.h"
#include "LegacyCore.h"
#include "VPCoreCity.h"
#include "VPCorePlayer.h"
#include "VPCoreUnit.h"

namespace
{
	inline ICvUserInterface2* ui() { return Legacy::exeUI(); }

	//! The exe's id of a unit or city; (NO_PLAYER, -1) for a stale handle
	inline IDInfo idInfo(UnitHandle h) { const IUnit* p = Legacy::game()->resolveUnit(h); return p ? IDInfo((PlayerTypes)p->getOwner(), p->getId()) : IDInfo(); }
	inline IDInfo idInfo(CityHandle h) { const ICity* p = Legacy::game()->resolveCity(h); return p ? IDInfo((PlayerTypes)p->getOwner(), p->getId()) : IDInfo(); }

	// The handles of the objects behind the exe's wrappers (owned references, released here)
	inline void unwrapTo(ICvUnit1* p, UnitHandle* out) { CvInterfacePtr<ICvUnit1> ref(p); *out = Legacy::unwrap(ref.get()); }
	inline void unwrapTo(ICvCity1* p, CityHandle* out) { CvInterfacePtr<ICvCity1> ref(p); *out = Legacy::unwrap(ref.get()); }
	inline void unwrapTo(ICvDeal1* p, DealHandle* out) { CvInterfacePtr<ICvDeal1> ref(p); *out = Legacy::unwrap(ref.get()); }

	struct LegacyUserInterface : IEngineUserInterface
	{
		//! False until the exe has set its user interface
		bool isPresent() { return ui() != NULL; }

		//==============================================================================================================
		// Output

		// Dirty bits
		void setDirty(vp_int32 dirtyBit, bool value) { ui()->setDirty((InterfaceDirtyBits)dirtyBit, value); }
		void makeInterfaceDirty() { ui()->makeInterfaceDirty(); }
		void setSpecificCityInfoDirty(CityHandle city, vp_int32 cityUpdateType)
		{
			CvInterfacePtr<ICvCity1> pCity = Legacy::wrap(city);
			ui()->SetSpecificCityInfoDirty(pCity.get(), (CityUpdateTypes)cityUpdateType);
		}
		void makeSelectionListDirty() { ui()->makeSelectionListDirty(); }
		void publishEndTurnDirty() { ui()->PublishEndTurnDirty(); }

		// Messages
		vp_uint32 addMessage(vp_uint32 parentEvent, vp_int32 player, bool force, vp_int32 length, const char* text, const char* sound,
			vp_int32 messageType, const char* icon, vp_int32 flashColor, vp_int32 flashX, vp_int32 flashY, bool showOffScreenArrows,
			bool showOnScreenArrows)
		{
			return ui()->AddMessage(parentEvent, (PlayerTypes)player, force, length, text, sound,
				(InterfaceMessageTypes)messageType, icon, (ColorTypes)flashColor, flashX, flashY, showOffScreenArrows,
				showOnScreenArrows);
		}
		vp_uint32 addUnitMessage(vp_uint32 parentEvent, UnitHandle unit, vp_int32 player, bool force, vp_int32 length, const char* text,
			const char* sound, vp_int32 messageType, const char* icon, vp_int32 flashColor, vp_int32 flashX, vp_int32 flashY,
			bool showOffScreenArrows, bool showOnScreenArrows)
		{
			return ui()->AddUnitMessage(parentEvent, idInfo(unit), (PlayerTypes)player, force, length, text, sound,
				(InterfaceMessageTypes)messageType, icon, (ColorTypes)flashColor, flashX, flashY, showOffScreenArrows,
				showOnScreenArrows);
		}
		vp_uint32 addPlotMessage(vp_uint32 parentEvent, vp_int32 plot, vp_int32 player, bool force, vp_int32 length, const char* text,
			const char* sound, vp_int32 messageType, const char* icon, vp_int32 flashColor, vp_int32 flashX, vp_int32 flashY,
			bool showOffScreenArrows, bool showOnScreenArrows)
		{
			return ui()->AddPlotMessage(parentEvent, plot, (PlayerTypes)player, force, length, text, sound,
				(InterfaceMessageTypes)messageType, icon, (ColorTypes)flashColor, flashX, flashY, showOffScreenArrows,
				showOnScreenArrows);
		}
		vp_uint32 addCityMessage(vp_uint32 parentEvent, CityHandle city, vp_int32 player, bool force, vp_int32 length, const char* text,
			const char* sound, vp_int32 messageType, const char* icon, vp_int32 flashColor, vp_int32 flashX, vp_int32 flashY,
			bool showOffScreenArrows, bool showOnScreenArrows)
		{
			return ui()->AddCityMessage(parentEvent, idInfo(city), (PlayerTypes)player, force, length, text, sound,
				(InterfaceMessageTypes)messageType, icon, (ColorTypes)flashColor, flashX, flashY, showOffScreenArrows,
				showOnScreenArrows);
		}
		void clearEventMessages() { ui()->clearEventMessages(); }
		void addPopupText(vp_int32 x, vp_int32 y, const char* text, float delay) { ui()->AddPopupText(x, y, text, delay); }

		// Popups
		void addPopup(const PopupInfo& popup)
		{
			CvPopupInfo kPopup((ButtonPopupTypes)popup.type, popup.data1, popup.data2, popup.data3, popup.flags,
				popup.option1, popup.option2);
			if (popup.text)
				strncpy_s(kPopup.szText, sizeof(kPopup.szText), popup.text, _TRUNCATE);
			ui()->AddPopup(kPopup);
		}
		void addPopupData(vp_int32 popupType, const ConstArray<vp_int32>& ints, const ConstArray<bool>& bools)
		{
			ui()->AddPopup(popupType, (int)ints.count, ints.data, (int)bools.count, bools.data);
		}

		// Notifications
		void addNotification(vp_int32 id, vp_int32 type, const char* tooltip, const char* summary, vp_int32 gameData,
			vp_int32 extraGameData, vp_int32 player, vp_int32 x, vp_int32 y)
		{
			ui()->AddNotification(id, (NotificationTypes)type, tooltip, summary, gameData, extraGameData, (PlayerTypes)player, x, y);
		}
		void removeNotification(vp_int32 id, vp_int32 player) { ui()->RemoveNotification(id, (PlayerTypes)player); }
		void activateNotification(vp_int32 id, vp_int32 type, const char* text, vp_int32 x, vp_int32 y, vp_int32 gameData,
			vp_int32 extraGameData, vp_int32 player)
		{
			ui()->ActivateNotification(id, (NotificationTypes)type, text, x, y, gameData, extraGameData, (PlayerTypes)player);
		}

		// Camera and map display
		void lookAt(vp_int32 plot, vp_int32 lookAtType)
		{
			CvInterfacePtr<ICvPlot1> pPlot = Legacy::wrapPlot(plot);
			ui()->lookAt(pPlot.get(), (CameraLookAtTypes)lookAtType);
		}
		void lookAtSelectionPlot(bool release) { ui()->lookAtSelectionPlot(release); }
		void updateCountryBorder(vp_int32 plot)
		{
			CvInterfacePtr<ICvPlot1> pPlot = Legacy::wrapPlot(plot);
			ui()->UpdateCountryBorder(pPlot.get());
		}
		void addHexToUIRange(vp_int32 plot)
		{
			CvInterfacePtr<ICvPlot1> pPlot = Legacy::wrapPlot(plot);
			ui()->AddHexToUIRange(pPlot.get());
		}
		void addDeferredWonderCommand(vp_int32 wonderCommandType, CityHandle city, vp_int32 building, vp_int32 state)
		{
			CvInterfacePtr<ICvCity1> pCity = Legacy::wrap(city);
			ui()->AddDeferredWonderCommand((WonderCommandType)wonderCommandType, pCity.get(), (BuildingTypes)building, state);
		}
		void toggleYieldVisibleMode() { ui()->toggleYieldVisibleMode(); }
		void toggleResourceVisibleMode() { ui()->toggleResourceVisibleMode(); }
		void toggleStrategicView() { ui()->ToggleStrategicView(); }
		void minimapUnitSelect(vp_int32 x, vp_int32 y) { Legacy::exe()->GameplayMinimapUnitSelect(x, y); }
		void minimapNotification(vp_int32 x, vp_int32 y, vp_int32 id) { Legacy::exe()->GameplayMinimapNotification(x, y, id); }

		// Unit selection
		void selectUnit(UnitHandle unit, bool clear, bool toggle, bool sound)
		{
			CvInterfacePtr<ICvUnit1> pUnit = Legacy::wrap(unit);
			ui()->selectUnit(pUnit.get(), clear, toggle, sound);
		}
		void selectGroup(UnitHandle unit, bool shift, bool ctrl, bool alt)
		{
			CvInterfacePtr<ICvUnit1> pUnit = Legacy::wrap(unit);
			ui()->selectGroup(pUnit.get(), shift, ctrl, alt);
		}
		void insertIntoSelectionList(UnitHandle unit, bool clear, bool toggle, bool group, bool sound, bool minimalChange)
		{
			CvInterfacePtr<ICvUnit1> pUnit = Legacy::wrap(unit);
			ui()->InsertIntoSelectionList(pUnit.get(), clear, toggle, group, sound, minimalChange);
		}
		bool removeFromSelectionList(UnitHandle unit)
		{
			CvInterfacePtr<ICvUnit1> pUnit = Legacy::wrap(unit);
			return ui()->RemoveFromSelectionList(pUnit.get());
		}
		void clearSelectionList() { ui()->ClearSelectionList(); }
		void visuallyDeselectUnit(UnitHandle unit)
		{
			CvInterfacePtr<ICvUnit1> pUnit = Legacy::wrap(unit);
			ui()->VisuallyDeselectUnit(pUnit.get());
		}
		void setLastSelectedUnit(UnitHandle unit)
		{
			CvInterfacePtr<ICvUnit1> pUnit = Legacy::wrap(unit);
			ui()->setLastSelectedUnit(pUnit.get());
		}
		bool doAutoUnitCycle() { return ui()->DoAutoUnitCycle(); }
		void setNoSelectionListCycle(bool value) { ui()->setNoSelectionListCycle(value); }
		void setCycleSelectionCounter(vp_int32 value) { ui()->setCycleSelectionCounter(value); }
		void changeCycleSelectionCounter(vp_int32 change) { ui()->changeCycleSelectionCounter(change); }
		void setSelectedUnitRevealingNewPlots(bool value) { ui()->SetSelectedUnitRevealingNewPlots(value); }

		// City selection
		void selectCity(CityHandle city, bool testProduction)
		{
			CvInterfacePtr<ICvCity1> pCity = Legacy::wrap(city);
			ui()->selectCity(pCity.get(), testProduction);
		}
		void selectLookAtCity(bool add) { ui()->selectLookAtCity(add); }
		void addSelectedCity(CityHandle city, bool toggle)
		{
			CvInterfacePtr<ICvCity1> pCity = Legacy::wrap(city);
			ui()->addSelectedCity(pCity.get(), toggle);
		}
		void clearSelectedCities() { ui()->clearSelectedCities(); }

		// Turn and end turn
		void publishActivePlayerTurnStart() { ui()->PublishActivePlayerTurnStart(); }
		void publishActivePlayerTurnEnd() { ui()->PublishActivePlayerTurnEnd(); }
		void publishRemotePlayerTurnStart() { ui()->PublishRemotePlayerTurnStart(); }
		void publishPlayerTurnStatus(vp_int32 status, vp_int32 player, const char* tag)
		{
			ui()->PublishPlayerTurnStatus((CvDLLInterfaceIFaceBase::TURN_STATUS_TYPE)status, (PlayerTypes)player, tag);
		}
		void doTurn() { ui()->doTurn(); }
		void setCanEndTurn(bool value) { ui()->setCanEndTurn(value); }
		void updateEndTurn() { ui()->UpdateEndTurn(); }
		void setEndTurnBlockingChanged(vp_int32 previousBlockingType, vp_int32 newBlockingType)
		{
			ui()->SetEndTurnBlockingChanged((EndTurnBlockingTypes)previousBlockingType, (EndTurnBlockingTypes)newBlockingType);
		}
		void updateEndTurnTimer(float percentComplete) { ui()->updateEndTurnTimer(percentComplete); }
		void setEndTurnCounter(vp_int32 value) { ui()->setEndTurnCounter(value); }
		void changeEndTurnCounter(vp_int32 change) { ui()->changeEndTurnCounter(change); }

		// Screens and modes
		void setInterfaceMode(vp_int32 interfaceMode) { ui()->setInterfaceMode((InterfaceModeTypes)interfaceMode); }
		void openPlayerDealScreen(vp_int32 player) { ui()->OpenPlayerDealScreen((PlayerTypes)player); }
		void openOptionsScreen() { Legacy::exe()->GameplayOpenOptionsScreen(); }
		void openEndGameMenu() { ui()->OpenEndGameMenu(); }
		void exitingToMainMenu(const char* loadFile) { ui()->exitingToMainMenu(loadFile); }
		void searchForPediaEntry(const char* text) { Legacy::exe()->GameplaySearchForPediaEntry(text); }

		// Diplomacy screen
		void diplomacyAILeaderMessage(vp_int32 player, vp_int32 diploUIState, const char* message, vp_int32 animation, vp_int32 data1)
		{
			Legacy::exe()->GameplayDiplomacyAILeaderMessage((PlayerTypes)player, (DiploUIStateTypes)diploUIState, message,
				(LeaderheadAnimationTypes)animation, data1);
		}
		void notifySpecificAILeaderInGame(vp_int32 player) { Legacy::exe()->NotifySpecificAILeaderInGame((PlayerTypes)player); }
		void clearDiplomacyTradeTable() { Legacy::exe()->DoClearDiplomacyTradeTable(); }
		void setScratchDeal(DealHandle deal)
		{
			CvInterfacePtr<ICvDeal1> pDeal = Legacy::wrap(deal);
			ui()->SetScratchDeal(pDeal.get());
		}
		void setAIRequestingConcessions(bool value) { ui()->SetAIRequestingConcessions(value); }
		void setHumanMakingDemand(bool value) { ui()->SetHumanMakingDemand(value); }
		void setOfferTradeRepeatCount(vp_int32 value) { ui()->SetOfferTradeRepeatCount(value); }
		void changeOfferTradeRepeatCount(vp_int32 change) { ui()->ChangeOfferTradeRepeatCount(change); }
		void setForceDiscussionModeQuitOnBack(bool value) { ui()->SetForceDiscussionModeQuitOnBack(value); }
		void setDealInTransit(bool value) { ui()->SetDealInTransit(value); }

		// Other interface flags
		void setCombatFocus(bool value) { ui()->setCombatFocus(value); }
		void setHasMovedUnit(bool value) { ui()->setHasMovedUnit(value); }
		void setForcePopup(bool value) { ui()->setForcePopup(value); }
		void setDontShowPopups(bool value) { ui()->SetDontShowPopups(value); }
		void setPolicyNotificationSeen(bool value) { ui()->SetPolicyNotificationSeen(value); }
		void setAdvisorBadAttackInterrupt(bool value) { Legacy::exe()->SetAdvisorBadAttackInterrupt(value); }
		void setAdvisorCityAttackInterrupt(bool value) { Legacy::exe()->SetAdvisorCityAttackInterrupt(value); }

		//==============================================================================================================
		// State

		// Unit selection
		void getHeadSelectedUnit(UnitHandle* unit) { unwrapTo(ui()->GetHeadSelectedUnit(), unit); }
		void getLastSelectedUnit(UnitHandle* unit) { unwrapTo(ui()->getLastSelectedUnit(), unit); }
		bool isUnitSelected(UnitHandle unit)
		{
			const IDInfo id = idInfo(unit);
			return id.eOwner != NO_PLAYER && ui()->IsUnitSelected(id.eOwner, id.iID);
		}
		vp_int32 getLengthSelectionList() { return ui()->GetLengthSelectionList(); }
		vp_uint32 getSelectedUnits(const Array<UnitHandle>& units)
		{
			vp_uint32 count = 0;
			CvEnumerator<ICvUnit1> selectedUnits(ui()->GetSelectedUnits());
			while (selectedUnits.MoveNext())
			{
				CvInterfacePtr<ICvUnit1> pUnit(selectedUnits.GetCurrent());
				if (!pUnit)
					continue;
				if (count < units.count)
					units[count] = Legacy::unwrap(pUnit.get());
				++count;
			}
			return count;
		}
		vp_int32 getSelectionPlot()
		{
			CvInterfacePtr<ICvPlot1> pPlot(ui()->getSelectionPlot());
			return Legacy::unwrapPlot(pPlot.get());
		}
		bool isSelectedUnitRevealingNewPlots() { return ui()->IsSelectedUnitRevealingNewPlots(); }

		// City selection
		void getHeadSelectedCity(CityHandle* city) { unwrapTo(ui()->getHeadSelectedCity(), city); }
		bool isCitySelected(CityHandle city)
		{
			CvInterfacePtr<ICvCity1> pCity = Legacy::wrap(city);
			return pCity && ui()->isCitySelected(pCity.get());
		}
		bool isCitySelection() { return ui()->isCitySelection(); }
		vp_uint32 getSelectedCities(const Array<CityHandle>& cities)
		{
			vp_uint32 count = 0;
			for (IDInfo* pNode = ui()->headSelectedCitiesNode(); pNode != NULL; pNode = ui()->nextSelectedCitiesNode(pNode))
			{
				if (pNode->eOwner < 0 || pNode->eOwner >= MAX_PLAYERS)
					continue;
				const ICity* pCity = Legacy::game()->getPlayer(pNode->eOwner)->getCity(pNode->iID);
				if (!pCity)
					continue;
				if (count < cities.count)
					cities[count] = pCity->getHandle();
				++count;
			}
			return count;
		}

		// Popups and diplomacy
		bool isPopupQueued() { return ui()->isPopupQueued(); }
		bool isPopupQueueEmpty() { return ui()->IsPopupQueueEmpty(); }
		bool isModalStackEmpty() { return ui()->IsModalStackEmpty(); }
		bool isDiploActive() { return ui()->isDiploActive(); }
		bool isDiploOrPopupWaiting() { return ui()->isDiploOrPopupWaiting(); }
		bool isOptionNoRewardPopups() { return ui()->IsOptionNoRewardPopups(); }
		bool isPolicyNotificationSeen() { return ui()->IsPolicyNotificationSeen(); }
		void getScratchDeal(DealHandle* deal) { unwrapTo(ui()->GetScratchDeal(), deal); }
		vp_int32 getStartDiploRepeatCount() { return ui()->GetStartDiploRepeatCount(); }
		vp_int32 getOfferTradeRepeatCount() { return ui()->GetOfferTradeRepeatCount(); }

		// Screens, modes and turn
		bool isCityScreenUp() { return ui()->isCityScreenUp(); }
		bool isFocused() { return ui()->isFocused(); }
		bool isFocusedWidget() { return ui()->isFocusedWidget(); }
		bool canDoInterfaceMode(vp_int32 interfaceMode, bool testVisible) { return ui()->CanDoInterfaceMode((InterfaceModeTypes)interfaceMode, testVisible); }
		vp_int32 getInterfaceModeValue() { return ui()->GetInterfaceModeValue(); }
		bool isHasMovedUnit() { return ui()->isHasMovedUnit(); }
		bool canEndTurn() { return ui()->canEndTurn(); }
		vp_int32 getEndTurnCounter() { return ui()->getEndTurnCounter(); }
		bool waitingForRemotePlayers() { return ui()->waitingForRemotePlayers(); }
		bool isProcessingMessages() { return Legacy::exe()->IsProcessingGameCoreMessages(); }

		// Settings and input
		bool isSPAutoEndTurnEnabled() { return ui()->IsSPAutoEndTurnEnabled(); }
		bool isMPAutoEndTurnEnabled() { return ui()->IsMPAutoEndTurnEnabled(); }
		vp_int32 getTutorialLevel() { return Legacy::exe()->GetTutorialLevel(); }
		bool getAdvisorBadAttackInterrupt() { return Legacy::exe()->GetAdvisorBadAttackInterrupt(); }
		bool getAdvisorCityAttackInterrupt() { return Legacy::exe()->GetAdvisorCityAttackInterrupt(); }
		bool altKey() { return Legacy::exe()->altKey(); }
		bool shiftKey() { return Legacy::exe()->shiftKey(); }
	};
}

IEngineUserInterface* legacyUserInterface()
{
	static LegacyUserInterface s_userInterface; // function-local: constructed on the first query, also during static init
	return &s_userInterface;
}
