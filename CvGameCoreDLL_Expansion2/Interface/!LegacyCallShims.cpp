#include "CvGameCoreDLLPCH.h"
#define I_NEED_LEGACY_ACCESS
#include "!LegacyCallShims.h"
#include "Legacy/LegacyExe.h"

using VpInterface::int32;
using VpInterface::uint32;

namespace
{
	inline IEngineSession* session() { return getEngineSession(); }
	inline IEngineNetwork* network() { return getEngineNetwork(); }
	inline IEngineUserInterface* ui() { return getEngineUserInterface(); }
	inline IEngineGameplayEvents* events() { return getEngineGameplayEvents(); }
	inline IEngineAchievements* achievements() { return getEngineAchievements(); }

	// Ids as handles
	inline CvUnit* unitOf(const IDInfo& id)
	{
		return (id.eOwner >= 0 && id.eOwner < MAX_PLAYERS) ? GET_PLAYER(id.eOwner).getUnit(id.iID) : NULL;
	}
	inline CvCity* cityOf(const IDInfo& id)
	{
		return (id.eOwner >= 0 && id.eOwner < MAX_PLAYERS) ? GET_PLAYER(id.eOwner).getCity(id.iID) : NULL;
	}

	//! The Firaxis package (FiraxisPackage) of a GUID; -1 for any other
	int32 firaxisPackage(const GUID& kID)
	{
		static const char* const s_packageGUIDs[FiraxisPackage::COUNT] = {
			"293C1EE3-1176-44f6-AC1F-59663826DE74", "B685D5DE-7CCA-4e75-81B4-2F60754E6330",
			"ECF7C605-BA11-4CAC-8D80-D71306AAC471", "B3030D39-C0D8-4bc7-91B1-7AD1CAF585AB",
			"112C22B2-5308-42b6-B734-171CCAB3037B", "BBB0D085-A0B1-4475-B007-3E549CF3ADC3",
			"EA67AED5-5859-4875-BF3A-360FE9E55D1B", "7459BA32-5764-44ae-8E95-01AD0E0EFD48",
			"3F49DF54-68B6-44d1-A930-A168628FAA59", "46EAEFFC-7B1D-443d-BFC8-F825DFEFB094",
			"4255F5F7-D3AB-4e55-ACEE-4670082040ED", "0E3751A1-F840-4e1b-9706-519BF484E59D",
			"6DA07636-4123-4018-B643-6575B4EC336B", "8871E748-29A4-4910-8C57-8C99E32D0167",
			"CBE91AF6-0683-4326-BC77-58BB489E509F",
		};
		for (int32 i = 0; i < FiraxisPackage::COUNT; ++i)
		{
			GUID guid;
			if (ExtractGUID(s_packageGUIDs[i], guid) && memcmp(&guid, &kID, sizeof(GUID)) == 0)
				return i;
		}
		return -1;
	}
}

//======================================================================================================================
// LegacyEngineUtilityShim

// Session
void LegacyEngineUtilityShim::DoTurn() { session()->doTurn(); }
bool LegacyEngineUtilityShim::CanAdvanceTurn() { return session()->canAdvanceTurn(); }
float LegacyEngineUtilityShim::getSecsPerTurn() { return session()->getSecsPerTurn(); }
int LegacyEngineUtilityShim::getTurnsPerMinute() { return session()->getTurnsPerMinute(); }
void LegacyEngineUtilityShim::PublishNewGameTurn(int gameTurn) { session()->publishNewGameTurn(gameTurn); }
void LegacyEngineUtilityShim::PublishActivePlayer(PlayerTypes ePlayer, PlayerTypes eOldPlayer) { session()->publishActivePlayer(ePlayer, eOldPlayer); }
bool LegacyEngineUtilityShim::GetAutorun() { return session()->getAutorun(); }
void LegacyEngineUtilityShim::sendTurnComplete() { session()->sendTurnComplete(); }
bool LegacyEngineUtilityShim::sendTurnUnready() { return session()->sendTurnUnready(); }
void LegacyEngineUtilityShim::sendAutoMoves() { session()->sendAutoMoves(); }
bool LegacyEngineUtilityShim::HasSentTurnComplete() { return session()->hasSentTurnComplete(); }
bool LegacyEngineUtilityShim::HasReceivedTurnComplete(PlayerTypes ePlayer) { return session()->hasReceivedTurnComplete(ePlayer); }
bool LegacyEngineUtilityShim::HasReceivedTurnAllCompleteFromAllPlayers() { return session()->hasReceivedTurnAllCompleteFromAllPlayers(); }
void LegacyEngineUtilityShim::sendPlayerInitialAIProcessed() { session()->sendPlayerInitialAIProcessed(); }
bool LegacyEngineUtilityShim::allAICivsProcessedThisTurn() { return session()->allAICivsProcessedThisTurn(); }
void LegacyEngineUtilityShim::SendAICivsProcessed() { session()->sendAICivsProcessed(); }
void LegacyEngineUtilityShim::sendTurnReminder(PlayerTypes toPlayer) { session()->sendTurnReminder(toPlayer); }
void LegacyEngineUtilityShim::FlushTurnReminders() { session()->flushTurnReminders(); }
void LegacyEngineUtilityShim::sendPbemTurn(PlayerTypes ePlayer) { session()->sendPbemTurn(ePlayer); }
void LegacyEngineUtilityShim::DoMapSetup(int iWorldNumPlots) { session()->doMapSetup(iWorldNumPlots); }
void LegacyEngineUtilityShim::SaveGame(SaveGameTypes eSaveGame) { session()->saveGame(eSaveGame); }
void LegacyEngineUtilityShim::LoadGame() { session()->loadGame(); }
void LegacyEngineUtilityShim::AutoSave(bool bInitial, bool bPostTurn) { session()->autoSave(bInitial, bPostTurn); }
void LegacyEngineUtilityShim::QuickSave() { session()->quickSave(); }
void LegacyEngineUtilityShim::QuickLoad() { session()->quickLoad(); }
bool LegacyEngineUtilityShim::saveReplay() { return session()->saveReplay(); }
void LegacyEngineUtilityShim::RestartGame() { session()->restartGame(); }

// Network
bool LegacyEngineUtilityShim::IsHost() { return network()->isHost(); }
bool LegacyEngineUtilityShim::IsPitbossHost() { return network()->isPitbossHost(); }
bool LegacyEngineUtilityShim::IsPlayerConnected(PlayerTypes playerId) { return network()->isPlayerConnected(playerId); }
bool LegacyEngineUtilityShim::IsPlayerKicked(int iPlayerID) { return network()->isPlayerKicked(iPlayerID); }
bool LegacyEngineUtilityShim::IsPlayerHotJoining(int iPlayerID) { return network()->isPlayerHotJoining(iPlayerID); }
int LegacyEngineUtilityShim::getAssignedNetworkID(int iPlayerID) { return network()->getAssignedNetworkID(iPlayerID); }
bool LegacyEngineUtilityShim::ReseatConnectedPlayer(PlayerTypes p) { return network()->reseatConnectedPlayer(p); }
void LegacyEngineUtilityShim::openSlot(PlayerTypes eID) { network()->openSlot(eID); }
void LegacyEngineUtilityShim::closeSlot(PlayerTypes eID) { network()->closeSlot(eID); }
void LegacyEngineUtilityShim::netDisconnect() { network()->netDisconnect(); }
void LegacyEngineUtilityShim::getPassword(PlayerTypes ePlayer) { network()->getPassword(ePlayer); }
void LegacyEngineUtilityShim::BeginSendBundle() { network()->beginSendBundle(); }
void LegacyEngineUtilityShim::EndSendBundle() { network()->endSendBundle(); }
void LegacyEngineUtilityShim::sendPlayerInfo(PlayerTypes eActivePlayer) { network()->sendPlayerInfo(eActivePlayer); }
void LegacyEngineUtilityShim::sendPlayerOption(PlayerOptionTypes eOption, bool bValue) { network()->sendPlayerOption(eOption, bValue); }
void LegacyEngineUtilityShim::sendPushMission(int iUnitID, MissionTypes eMission, int iData1, int iData2, int iFlags, bool bShift)
{
	network()->sendPushMission(iUnitID, eMission, iData1, iData2, iFlags, bShift);
}
void LegacyEngineUtilityShim::sendSwapUnits(int iUnitID, MissionTypes eMission, int iData1, int iData2, int iFlags, bool bShift)
{
	network()->sendSwapUnits(iUnitID, eMission, iData1, iData2, iFlags, bShift);
}
void LegacyEngineUtilityShim::sendAutoMission(int iUnitID) { network()->sendAutoMission(iUnitID); }
void LegacyEngineUtilityShim::sendDoCommand(int iUnitID, CommandTypes eCommand, int iData1, int iData2, bool bAlt)
{
	network()->sendDoCommand(iUnitID, eCommand, iData1, iData2, bAlt);
}
void LegacyEngineUtilityShim::sendPushOrder(int iCityID, OrderTypes eOrder, int iData, bool bAlt, bool bShift, bool bCtrl)
{
	network()->sendPushOrder(iCityID, eOrder, iData, bAlt, bShift, bCtrl);
}
void LegacyEngineUtilityShim::sendPopOrder(int iCity, int iNum) { network()->sendPopOrder(iCity, iNum); }
void LegacyEngineUtilityShim::sendSwapOrder(int iCity, int iNum0) { network()->sendSwapOrder(iCity, iNum0); }
void LegacyEngineUtilityShim::sendPurchase(int iCity, UnitTypes eUnitType, BuildingTypes eBuildingType, ProjectTypes eProjectType, int ePurchaseYield)
{
	network()->sendPurchase(iCity, eUnitType, eBuildingType, eProjectType, ePurchaseYield);
}
void LegacyEngineUtilityShim::sendDoTask(int iCity, TaskTypes eTask, int iData1, int iData2, bool bOption, bool bAlt, bool bShift, bool bCtrl)
{
	network()->sendDoTask(iCity, eTask, iData1, iData2, bOption, bAlt, bShift, bCtrl);
}
void LegacyEngineUtilityShim::SendFaithPurchase(PlayerTypes ePlayer, FaithPurchaseTypes eFaithPurchaseType, int iFaithPurchaseIndex)
{
	network()->sendFaithPurchase(ePlayer, eFaithPurchaseType, iFaithPurchaseIndex);
}
void LegacyEngineUtilityShim::sendLaunch(PlayerTypes ePlayer, VictoryTypes eVictory) { network()->sendLaunch(ePlayer, eVictory); }
void LegacyEngineUtilityShim::sendSetSwappableGreatWork(PlayerTypes ePlayer, int iWorkClass, int iWorkIndex)
{
	network()->sendSetSwappableGreatWork(ePlayer, iWorkClass, iWorkIndex);
}
void LegacyEngineUtilityShim::sendSwapGreatWorks(PlayerTypes ePlayer1, int iWork1, PlayerTypes ePlayer2, int iWork2)
{
	network()->sendSwapGreatWorks(ePlayer1, iWork1, ePlayer2, iWork2);
}
void LegacyEngineUtilityShim::sendMoveGreatWorks(PlayerTypes ePlayer, int iCity1, int iBuildingClass1, int iWorkIndex1, int iCity2, int iBuildingClass2, int iWorkIndex2)
{
	network()->sendMoveGreatWorks(ePlayer, iCity1, iBuildingClass1, iWorkIndex1, iCity2, iBuildingClass2, iWorkIndex2);
}
void LegacyEngineUtilityShim::sendMinorPledgeProtection(PlayerTypes eMajor, PlayerTypes eMinor, bool bProtect, bool bPledgeNowBroken)
{
	network()->sendMinorPledgeProtection(eMajor, eMinor, bProtect, bPledgeNowBroken);
}
void LegacyEngineUtilityShim::sendMinorGiftGold(PlayerTypes eMinor, int iGold) { network()->sendMinorGiftGold(eMinor, iGold); }
void LegacyEngineUtilityShim::sendMinorGiftTileImprovement(PlayerTypes eMajor, PlayerTypes eMinor, int iPlotX, int iPlotY)
{
	network()->sendMinorGiftTileImprovement(eMajor, eMinor, iPlotX, iPlotY);
}
void LegacyEngineUtilityShim::sendMinorBullyGold(PlayerTypes eBully, PlayerTypes eMinor, int iGold) { network()->sendMinorBullyGold(eBully, eMinor, iGold); }
void LegacyEngineUtilityShim::sendMinorBullyUnit(PlayerTypes eBully, PlayerTypes eMinor, UnitTypes eUnitType) { network()->sendMinorBullyUnit(eBully, eMinor, eUnitType); }
void LegacyEngineUtilityShim::sendMinorBuyout(PlayerTypes eMajor, PlayerTypes eMinor) { network()->sendMinorBuyout(eMajor, eMinor); }
void LegacyEngineUtilityShim::sendFromUIDiploEvent(PlayerTypes eOtherPlayer, FromUIDiploEventTypes eEvent, int iArg1, int iArg2)
{
	network()->sendFromUIDiploEvent(eOtherPlayer, eEvent, iArg1, iArg2);
}
void LegacyEngineUtilityShim::sendChat(const CvString& szChatString, ChatTargetTypes eTargetType, PlayerTypes toWho)
{
	network()->sendChat(szChatString.c_str(), eTargetType, toWho);
}

// User interface
void LegacyEngineUtilityShim::GameplayMinimapUnitSelect(int iX, int iY) { ui()->minimapUnitSelect(iX, iY); }
void LegacyEngineUtilityShim::GameplayMinimapNotification(int iX, int iY, int iID) { ui()->minimapNotification(iX, iY, iID); }
void LegacyEngineUtilityShim::GameplayOpenOptionsScreen() { ui()->openOptionsScreen(); }
void LegacyEngineUtilityShim::GameplaySearchForPediaEntry(const char* c) { ui()->searchForPediaEntry(c); }
void LegacyEngineUtilityShim::GameplayDiplomacyAILeaderMessage(PlayerTypes ePlayer, DiploUIStateTypes eDiploUIState, const char* szLeaderMessage, LeaderheadAnimationTypes eAction, int iData1)
{
	ui()->diplomacyAILeaderMessage(ePlayer, eDiploUIState, szLeaderMessage, eAction, iData1);
}
void LegacyEngineUtilityShim::NotifySpecificAILeaderInGame(PlayerTypes ePlayer) { ui()->notifySpecificAILeaderInGame(ePlayer); }
void LegacyEngineUtilityShim::DoClearDiplomacyTradeTable() { ui()->clearDiplomacyTradeTable(); }
void LegacyEngineUtilityShim::SetAdvisorBadAttackInterrupt(bool bValue) { ui()->setAdvisorBadAttackInterrupt(bValue); }
void LegacyEngineUtilityShim::SetAdvisorCityAttackInterrupt(bool bValue) { ui()->setAdvisorCityAttackInterrupt(bValue); }
bool LegacyEngineUtilityShim::GetAdvisorBadAttackInterrupt() { return ui()->getAdvisorBadAttackInterrupt(); }
bool LegacyEngineUtilityShim::GetAdvisorCityAttackInterrupt() { return ui()->getAdvisorCityAttackInterrupt(); }
int LegacyEngineUtilityShim::GetTutorialLevel() { return ui()->getTutorialLevel(); }
bool LegacyEngineUtilityShim::altKey() { return ui()->altKey(); }
bool LegacyEngineUtilityShim::shiftKey() { return ui()->shiftKey(); }

// Gameplay events: plots, map
void LegacyEngineUtilityShim::GameplayFOWChanged(int x, int y, int eFOWType, bool bSetAll) { events()->fowChanged(x, y, eFOWType, bSetAll); }
void LegacyEngineUtilityShim::GameplayWorldAnchor(GenericWorldAnchorTypes eAnchor, bool bAdd, int iX, int iY, int iData1) { events()->worldAnchor(eAnchor, bAdd, iX, iY, iData1); }
void LegacyEngineUtilityShim::GameplayBridgeChanged(bool bBridge, unsigned char newBridgeStyle) { events()->bridgeChanged(bBridge, newBridgeStyle); }
void LegacyEngineUtilityShim::TradeVisuals_NewRoute(int iRoute, int iPlayer, TradeConnectionType type, int nPlots, int x[], int y[])
{
	const CvMap& kMap = GC.getMap();
	std::vector<int32> plots;
	plots.reserve(nPlots > 0 ? nPlots : 0);
	for (int i = 0; i < nPlots; ++i)
		if (const CvPlot* pPlot = kMap.plot(x[i], y[i]))
			plots.push_back(pPlot->GetPlotIndex());
	events()->tradeRouteOverlayAdd(iRoute, iPlayer, type, plots.empty() ? ConstArray<int32>::empty() : ConstArray<int32>::make(&plots[0], (uint32)plots.size()));
}
void LegacyEngineUtilityShim::TradeVisuals_UpdateRouteDirection(int iRoute, bool bForwards) { events()->tradeRouteOverlaySetDirection(iRoute, bForwards); }
void LegacyEngineUtilityShim::TradeVisuals_DestroyRoute(int iRoute, int iPlayer) { events()->tradeRouteOverlayRemove(iRoute, iPlayer); }
void LegacyEngineUtilityShim::TradeVisuals_ActivatePopupRoute(int iRoute) { events()->tradeRouteOverlayHighlight(iRoute); }
void LegacyEngineUtilityShim::TradeVisuals_DeactivatePopupRoute() { events()->tradeRouteOverlayClearHighlight(); }

// Gameplay events: players, teams, the game
void LegacyEngineUtilityShim::GameplayEraChanged(PlayerTypes playerID, EraTypes newEra) { events()->eraChanged(playerID, newEra); }
void LegacyEngineUtilityShim::GameplayTechAcquired(TeamTypes eTeam, TechTypes eTech) { events()->techAcquired(eTeam, eTech); }
void LegacyEngineUtilityShim::GameplayMetTeam(TeamTypes eMyTeam, TeamTypes eTheirTeam) { events()->metTeam(eMyTeam, eTheirTeam); }
void LegacyEngineUtilityShim::GameplayWarStateChanged(TeamTypes eTeam1, TeamTypes eTeam2, bool bWar) { events()->warStateChanged(eTeam1, eTeam2, bWar); }
void LegacyEngineUtilityShim::GameplayGoldenAgeStarted() { events()->goldenAgeStarted(); }
void LegacyEngineUtilityShim::GameplayGoldenAgeEnded() { events()->goldenAgeEnded(); }
void LegacyEngineUtilityShim::GameplayTurnChanged(int iNewTurn) { events()->turnChanged(iNewTurn); }
void LegacyEngineUtilityShim::GameplayActivePlayerChanged(PlayerTypes eNewPlayer) { events()->activePlayerChanged(eNewPlayer); }

// Achievements
void LegacyEngineUtilityShim::UnlockAchievement(EAchievement eAchievement) { achievements()->unlockAchievement(eAchievement); }
bool LegacyEngineUtilityShim::IsAchievementUnlocked(EAchievement eAchievement) { return achievements()->isAchievementUnlocked(eAchievement); }
bool LegacyEngineUtilityShim::GetSteamStat(ESteamStat eStat, int32* pStat) { return achievements()->getSteamStat(eStat, pStat); }
bool LegacyEngineUtilityShim::SetSteamStat(ESteamStat eStat, int32 nStat) { return achievements()->setSteamStat(eStat, nStat); }
bool LegacyEngineUtilityShim::IncrementSteamStat(ESteamStat eStat) { return achievements()->incrementSteamStat(eStat); }
bool LegacyEngineUtilityShim::IncrementSteamStatAndUnlock(ESteamStat eStat, int nThreshold, EAchievement eAchievement)
{
	return achievements()->incrementSteamStatAndUnlock(eStat, nThreshold, eAchievement);
}
bool LegacyEngineUtilityShim::RecordVictoryInformation(int score) { return achievements()->recordVictoryInformation(score); }
bool LegacyEngineUtilityShim::RecordLeaderboardScore(int score) { return achievements()->recordLeaderboardScore(score); }

// Engine
bool LegacyEngineUtilityShim::IsModActivated(const char* szModID) { return gEngine->isModActivated(szModID); }
bool LegacyEngineUtilityShim::IsDLCValid(const GUID& kID)
{
	const int32 package = firaxisPackage(kID);
	return package >= 0 && gEngine->isDLCValid(package);
}
bool LegacyEngineUtilityShim::ShouldValidateGameDatabase() { return gEngine->shouldValidateGameDatabase(); }
bool LegacyEngineUtilityShim::GetEvaluatedMapScriptPath(const char* szPath, char* szEvaluatedPath, unsigned int szEvaluatedPathSize)
{
	return gEngine->getEvaluatedMapScriptPath(szPath, Array<char>::make(szEvaluatedPath, szEvaluatedPathSize));
}
bool LegacyEngineUtilityShim::getPlayerOption(PlayerOptionTypes ePlayerOption) { return gEngine->getPlayerOption(ePlayerOption); }
bool LegacyEngineUtilityShim::GetDone() { return gEngine->getDone(); }
bool LegacyEngineUtilityShim::TunerEverConnected() { return gEngine->tunerEverConnected(); }

// TEMP: straight to the exe
void LegacyEngineUtilityShim::GetGameCoreLock() { Legacy::exe()->GetGameCoreLock(); }
void LegacyEngineUtilityShim::ReleaseGameCoreLock() { Legacy::exe()->ReleaseGameCoreLock(); }
bool LegacyEngineUtilityShim::TryGameCoreLock() { return Legacy::exe()->TryGameCoreLock(); }
bool LegacyEngineUtilityShim::HasGameCoreLock() { return Legacy::exe()->HasGameCoreLock(); }
bool LegacyEngineUtilityShim::IsGameCoreThread() { return Legacy::exe()->IsGameCoreThread(); }
bool LegacyEngineUtilityShim::IsGameCoreExecuting() { return Legacy::exe()->IsGameCoreExecuting(); }
bool LegacyEngineUtilityShim::IsProcessingGameCoreMessages() { return Legacy::exe()->IsProcessingGameCoreMessages(); }
void LegacyEngineUtilityShim::netMessageDebugLog(const std::string& logMessage) { Legacy::exe()->netMessageDebugLog(logMessage); }
int LegacyEngineUtilityShim::GetAudioTagIndex(const char* szTag, int iScriptType) { return Legacy::exe()->GetAudioTagIndex(szTag, iScriptType); }
void LegacyEngineUtilityShim::stripSpecialCharacters(CvString& szName) { Legacy::exe()->stripSpecialCharacters(szName); }
void LegacyEngineUtilityShim::InitGlobals() { Legacy::exe()->InitGlobals(); }
void LegacyEngineUtilityShim::UninitGlobals() { Legacy::exe()->UninitGlobals(); }

//======================================================================================================================
// LegacyUserInterfaceShim

// Dirty bits
void LegacyUserInterfaceShim::setDirty(InterfaceDirtyBits eDirtyItem, bool bNewValue) { ui()->setDirty(eDirtyItem, bNewValue); }
void LegacyUserInterfaceShim::makeInterfaceDirty() { ui()->makeInterfaceDirty(); }
void LegacyUserInterfaceShim::makeSelectionListDirty() { ui()->makeSelectionListDirty(); }
void LegacyUserInterfaceShim::PublishEndTurnDirty() { ui()->publishEndTurnDirty(); }

// Messages
uint LegacyUserInterfaceShim::AddMessage(uint uiParentEvent, PlayerTypes ePlayer, bool bForce, int iLength, const char* strString, LPCTSTR pszSound, InterfaceMessageTypes eType, LPCSTR pszIcon, ColorTypes eFlashColor, int iFlashX, int iFlashY, bool bShowOffScreenArrows, bool bShowOnScreenArrows)
{
	return ui()->addMessage(uiParentEvent, ePlayer, bForce, iLength, strString, pszSound, eType, pszIcon, eFlashColor, iFlashX, iFlashY, bShowOffScreenArrows, bShowOnScreenArrows);
}
uint LegacyUserInterfaceShim::AddUnitMessage(uint uiParentEvent, const IDInfo& unitID, PlayerTypes ePlayer, bool bForce, int iLength, const char* szString, LPCTSTR pszSound, InterfaceMessageTypes eType, LPCSTR pszIcon, ColorTypes eFlashColor, int iFlashX, int iFlashY, bool bShowOffScreenArrows, bool bShowOnScreenArrows)
{
	return ui()->addUnitMessage(uiParentEvent, ObjectHandles::handle(unitOf(unitID)), ePlayer, bForce, iLength, szString, pszSound, eType, pszIcon, eFlashColor, iFlashX, iFlashY, bShowOffScreenArrows, bShowOnScreenArrows);
}
uint LegacyUserInterfaceShim::AddPlotMessage(uint uiParentEvent, int iPlotID, PlayerTypes ePlayer, bool bForce, int iLength, const char* szString, LPCTSTR pszSound, InterfaceMessageTypes eType, LPCSTR pszIcon, ColorTypes eFlashColor, int iFlashX, int iFlashY, bool bShowOffScreenArrows, bool bShowOnScreenArrows)
{
	return ui()->addPlotMessage(uiParentEvent, iPlotID, ePlayer, bForce, iLength, szString, pszSound, eType, pszIcon, eFlashColor, iFlashX, iFlashY, bShowOffScreenArrows, bShowOnScreenArrows);
}
uint LegacyUserInterfaceShim::AddCityMessage(uint uiParentEvent, const IDInfo& cityID, PlayerTypes ePlayer, bool bForce, int iLength, const char* szString, LPCTSTR pszSound, InterfaceMessageTypes eType, LPCSTR pszIcon, ColorTypes eFlashColor, int iFlashX, int iFlashY, bool bShowOffScreenArrows, bool bShowOnScreenArrows)
{
	return ui()->addCityMessage(uiParentEvent, ObjectHandles::handle(cityOf(cityID)), ePlayer, bForce, iLength, szString, pszSound, eType, pszIcon, eFlashColor, iFlashX, iFlashY, bShowOffScreenArrows, bShowOnScreenArrows);
}
void LegacyUserInterfaceShim::clearEventMessages() { ui()->clearEventMessages(); }
void LegacyUserInterfaceShim::AddPopupText(int x, int y, const char* szText, float fDelay) { ui()->addPopupText(x, y, szText, fDelay); }

// Popups
void LegacyUserInterfaceShim::AddPopup(const CvPopupInfo& kPopup)
{
	PopupInfo popup;
	popup.type = kPopup.eButtonPopupType;
	popup.data1 = kPopup.iData1;
	popup.data2 = kPopup.iData2;
	popup.data3 = kPopup.iData3;
	popup.flags = kPopup.iFlags;
	popup.option1 = kPopup.bOption1;
	popup.option2 = kPopup.bOption2;
	popup.text = kPopup.szText[0] ? kPopup.szText : NULL;
	ui()->addPopup(popup);
}
void LegacyUserInterfaceShim::AddPopup(int iPopupType, int iIntArraySize, const int* pIntArray, int iBoolArraySize, const bool* pBoolArray)
{
	ui()->addPopupData(iPopupType,
		ConstArray<int32>::make(iIntArraySize > 0 ? pIntArray : NULL, iIntArraySize > 0 ? iIntArraySize : 0),
		ConstArray<bool>::make(iBoolArraySize > 0 ? pBoolArray : NULL, iBoolArraySize > 0 ? iBoolArraySize : 0));
}

// Notifications
void LegacyUserInterfaceShim::AddNotification(int iID, NotificationTypes type, const char* cTooltip, const char* cSummary, int iGameData, int iExtraGameData, PlayerTypes ePlayer, int iX, int iY)
{
	ui()->addNotification(iID, type, cTooltip, cSummary, iGameData, iExtraGameData, ePlayer, iX, iY);
}
void LegacyUserInterfaceShim::RemoveNotification(int iID, PlayerTypes ePlayer) { ui()->removeNotification(iID, ePlayer); }
void LegacyUserInterfaceShim::ActivateNotification(int iID, NotificationTypes type, const char* cString, int iX, int iY, int iGameIndex, int iExtraGameDataValue, PlayerTypes ePlayer)
{
	ui()->activateNotification(iID, type, cString, iX, iY, iGameIndex, iExtraGameDataValue, ePlayer);
}

// Camera and map display
void LegacyUserInterfaceShim::lookAtSelectionPlot(bool bRelease) { ui()->lookAtSelectionPlot(bRelease); }
void LegacyUserInterfaceShim::toggleYieldVisibleMode() { ui()->toggleYieldVisibleMode(); }
void LegacyUserInterfaceShim::toggleResourceVisibleMode() { ui()->toggleResourceVisibleMode(); }
void LegacyUserInterfaceShim::ToggleStrategicView() { ui()->toggleStrategicView(); }

// Unit selection
void LegacyUserInterfaceShim::ClearSelectionList() { ui()->clearSelectionList(); }
bool LegacyUserInterfaceShim::DoAutoUnitCycle() { return ui()->doAutoUnitCycle(); }
void LegacyUserInterfaceShim::setNoSelectionListCycle(bool bValue) { ui()->setNoSelectionListCycle(bValue); }
void LegacyUserInterfaceShim::setCycleSelectionCounter(int iNewValue) { ui()->setCycleSelectionCounter(iNewValue); }
void LegacyUserInterfaceShim::changeCycleSelectionCounter(int iChange) { ui()->changeCycleSelectionCounter(iChange); }
void LegacyUserInterfaceShim::SetSelectedUnitRevealingNewPlots(bool bValue) { ui()->setSelectedUnitRevealingNewPlots(bValue); }

// City selection
void LegacyUserInterfaceShim::selectLookAtCity(bool bAdd) { ui()->selectLookAtCity(bAdd); }
void LegacyUserInterfaceShim::clearSelectedCities() { ui()->clearSelectedCities(); }

// Turn and end turn
void LegacyUserInterfaceShim::PublishActivePlayerTurnStart() { ui()->publishActivePlayerTurnStart(); }
void LegacyUserInterfaceShim::PublishActivePlayerTurnEnd() { ui()->publishActivePlayerTurnEnd(); }
void LegacyUserInterfaceShim::PublishRemotePlayerTurnStart() { ui()->publishRemotePlayerTurnStart(); }
void LegacyUserInterfaceShim::PublishPlayerTurnStatus(CvDLLInterfaceIFaceBase::TURN_STATUS_TYPE eStatus, PlayerTypes ePlayer, const char* pszTag)
{
	ui()->publishPlayerTurnStatus(eStatus, ePlayer, pszTag);
}
void LegacyUserInterfaceShim::doTurn() { ui()->doTurn(); }
void LegacyUserInterfaceShim::setCanEndTurn(bool bNewValue) { ui()->setCanEndTurn(bNewValue); }
void LegacyUserInterfaceShim::UpdateEndTurn() { ui()->updateEndTurn(); }
void LegacyUserInterfaceShim::SetEndTurnBlockingChanged(EndTurnBlockingTypes ePrevBlockingType, EndTurnBlockingTypes eNewBlockingType)
{
	ui()->setEndTurnBlockingChanged(ePrevBlockingType, eNewBlockingType);
}
void LegacyUserInterfaceShim::updateEndTurnTimer(float percentComplete) { ui()->updateEndTurnTimer(percentComplete); }
void LegacyUserInterfaceShim::setEndTurnCounter(int iNewValue) { ui()->setEndTurnCounter(iNewValue); }
void LegacyUserInterfaceShim::changeEndTurnCounter(int iChange) { ui()->changeEndTurnCounter(iChange); }

// Screens and modes
void LegacyUserInterfaceShim::setInterfaceMode(InterfaceModeTypes eNewValue) { ui()->setInterfaceMode(eNewValue); }
void LegacyUserInterfaceShim::OpenPlayerDealScreen(PlayerTypes ePlayer) { ui()->openPlayerDealScreen(ePlayer); }
void LegacyUserInterfaceShim::OpenEndGameMenu() { ui()->openEndGameMenu(); }
void LegacyUserInterfaceShim::exitingToMainMenu(const char* szLoadFile) { ui()->exitingToMainMenu(szLoadFile); }

// Diplomacy screen
void LegacyUserInterfaceShim::SetAIRequestingConcessions(bool bValue) { ui()->setAIRequestingConcessions(bValue); }
void LegacyUserInterfaceShim::SetHumanMakingDemand(bool bValue) { ui()->setHumanMakingDemand(bValue); }
void LegacyUserInterfaceShim::SetOfferTradeRepeatCount(int iValue) { ui()->setOfferTradeRepeatCount(iValue); }
void LegacyUserInterfaceShim::ChangeOfferTradeRepeatCount(int iChange) { ui()->changeOfferTradeRepeatCount(iChange); }
void LegacyUserInterfaceShim::SetForceDiscussionModeQuitOnBack(bool bValue) { ui()->setForceDiscussionModeQuitOnBack(bValue); }
void LegacyUserInterfaceShim::SetDealInTransit(bool bValue) { ui()->setDealInTransit(bValue); }

// Other flags
void LegacyUserInterfaceShim::setCombatFocus(bool bNewValue) { ui()->setCombatFocus(bNewValue); }
void LegacyUserInterfaceShim::setHasMovedUnit(bool bNewValue) { ui()->setHasMovedUnit(bNewValue); }
void LegacyUserInterfaceShim::SetDontShowPopups(bool bValue) { ui()->setDontShowPopups(bValue); }
void LegacyUserInterfaceShim::SetPolicyNotificationSeen(bool bValue) { ui()->setPolicyNotificationSeen(bValue); }

// State: selection
bool LegacyUserInterfaceShim::IsUnitSelected(PlayerTypes playerID, int unitID)
{
	CvUnit* pUnit = unitOf(IDInfo(playerID, unitID));
	return pUnit && ui()->isUnitSelected(ObjectHandles::handle(pUnit));
}
int LegacyUserInterfaceShim::GetLengthSelectionList() { return ui()->getLengthSelectionList(); }
bool LegacyUserInterfaceShim::IsSelectedUnitRevealingNewPlots() { return ui()->isSelectedUnitRevealingNewPlots(); }
bool LegacyUserInterfaceShim::isCitySelection() { return ui()->isCitySelection(); }

// State: popups and diplomacy
bool LegacyUserInterfaceShim::IsPopupQueueEmpty() { return ui()->isPopupQueueEmpty(); }
bool LegacyUserInterfaceShim::IsModalStackEmpty() { return ui()->isModalStackEmpty(); }
bool LegacyUserInterfaceShim::isDiploActive() { return ui()->isDiploActive(); }
bool LegacyUserInterfaceShim::isDiploOrPopupWaiting() { return ui()->isDiploOrPopupWaiting(); }
bool LegacyUserInterfaceShim::IsOptionNoRewardPopups() { return ui()->isOptionNoRewardPopups(); }
bool LegacyUserInterfaceShim::IsPolicyNotificationSeen() { return ui()->isPolicyNotificationSeen(); }
int LegacyUserInterfaceShim::GetStartDiploRepeatCount() { return ui()->getStartDiploRepeatCount(); }
int LegacyUserInterfaceShim::GetOfferTradeRepeatCount() { return ui()->getOfferTradeRepeatCount(); }

// State: screens, modes, turn, settings
bool LegacyUserInterfaceShim::isCityScreenUp() { return ui()->isCityScreenUp(); }
bool LegacyUserInterfaceShim::isFocused() { return ui()->isFocused(); }
bool LegacyUserInterfaceShim::isFocusedWidget() { return ui()->isFocusedWidget(); }
bool LegacyUserInterfaceShim::CanDoInterfaceMode(InterfaceModeTypes eInterfaceMode, bool bTestVisible) { return ui()->canDoInterfaceMode(eInterfaceMode, bTestVisible); }
int LegacyUserInterfaceShim::GetInterfaceModeValue() { return ui()->getInterfaceModeValue(); }
bool LegacyUserInterfaceShim::isHasMovedUnit() { return ui()->isHasMovedUnit(); }
bool LegacyUserInterfaceShim::canEndTurn() { return ui()->canEndTurn(); }
int LegacyUserInterfaceShim::getEndTurnCounter() { return ui()->getEndTurnCounter(); }
bool LegacyUserInterfaceShim::waitingForRemotePlayers() { return ui()->waitingForRemotePlayers(); }
bool LegacyUserInterfaceShim::IsSPAutoEndTurnEnabled() { return ui()->isSPAutoEndTurnEnabled(); }
bool LegacyUserInterfaceShim::IsMPAutoEndTurnEnabled() { return ui()->isMPAutoEndTurnEnabled(); }
bool LegacyUserInterfaceShim::IsLoadedGame() { return session()->isLoadedGame(); }

// TEMP: straight to the exe
void LegacyUserInterfaceShim::SetTempString(CvString strString) { Legacy::exeUI()->SetTempString(strString); }

//======================================================================================================================

LegacyEngineUtilityShim* legacyEngineUtilityShim()
{
	static LegacyEngineUtilityShim s_shim;
	return Legacy::exe() ? &s_shim : NULL;
}

LegacyUserInterfaceShim* legacyUserInterfaceShim()
{
	static LegacyUserInterfaceShim s_shim;
	return Legacy::exeUI() ? &s_shim : NULL;
}
