/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllPreGame.h"
#include "CvDllContext.h"
#include "CvDllDlcPackageInfo.h"
#include "CvDllWorldInfo.h"
#include "CvPreGame.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyServices.h"
#include "Legacy/LegacyStream.h"

namespace
{
	//! A text that IPregame makes for the call.
	CvString playerText(VpInterface::uint32 (IPregame::*getText)(VpInterface::int32, const Array<char>&) const, PlayerTypes p)
	{
		char szText[256];
		const uint uiLength = (Legacy::pregame()->*getText)(p, Array<char>::make(szText, sizeof(szText)));
		if (uiLength < sizeof(szText))
			return szText;

		std::vector<char> aLongText(uiLength + 1);
		(Legacy::pregame()->*getText)(p, Array<char>::make(&aLongText[0], aLongText.size()));
		return &aLongText[0];
	}

	ICvEnumerator* packageList(const std::vector<VpInterface::int32>& aiPackages, uint uiCount)
	{
		PackageIDList kIDs;
		for (uint i = 0; i < uiCount; ++i)
			kIDs.push_back(legacyPackageGUID(aiPackages[i]));
		return new CvDllDlcPackageInfoList(kIDs);
	}
}

CvDllPreGame::CvDllPreGame()
{
}
//------------------------------------------------------------------------------
CvDllPreGame::~CvDllPreGame()
{
}
//------------------------------------------------------------------------------
void* CvDllPreGame::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
		guidInterface == ICvPreGame1::GetInterfaceId() ||
		guidInterface == ICvPreGame2::GetInterfaceId())
	{
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllPreGame::Destroy()
{
	delete this;
}
//------------------------------------------------------------------------------
void CvDllPreGame::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllPreGame::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
PlayerTypes CvDllPreGame::activePlayer()
{
	return (PlayerTypes)Legacy::pregame()->getActivePlayer();
}
//------------------------------------------------------------------------------
int CvDllPreGame::advancedStartPoints()
{
	return -1;
}
//------------------------------------------------------------------------------
bool CvDllPreGame::autorun()
{
	return Legacy::pregame()->isAutorun();
}
//------------------------------------------------------------------------------
float CvDllPreGame::autorunTurnDelay()
{
	LEGACY_UNUSED_FUNCTION();
	return 0.0f;
}
//------------------------------------------------------------------------------
int CvDllPreGame::autorunTurnLimit()
{
	return Legacy::pregame()->getAutorunTurnLimit();
}
//------------------------------------------------------------------------------
CalendarTypes CvDllPreGame::calendar()
{
	LEGACY_UNUSED_FUNCTION();
	return (CalendarTypes)0;
}
//------------------------------------------------------------------------------
bool CvDllPreGame::canReadyLocalPlayer()
{
	return Legacy::pregame()->canReadyLocalPlayer();
}
//------------------------------------------------------------------------------
CvString CvDllPreGame::civilizationAdjective(PlayerTypes p)
{
	return playerText(&IPregame::getCivilizationAdjective, p);
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::civilizationAdjectiveKey(PlayerTypes p)
{
	return Legacy::pregame()->getCivilizationAdjectiveKey(p);
}
//------------------------------------------------------------------------------
CvString CvDllPreGame::civilizationDescription(PlayerTypes p)
{
	return playerText(&IPregame::getCivilizationDescription, p);
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::civilizationDescriptionKey(PlayerTypes p)
{
	return Legacy::pregame()->getCivilizationDescriptionKey(p);
}
//------------------------------------------------------------------------------
CivilizationTypes CvDllPreGame::civilization(PlayerTypes p)
{
	return (CivilizationTypes)Legacy::pregame()->getCivilization(p);
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::civilizationPassword(PlayerTypes p)
{
	return Legacy::pregame()->getCivilizationPassword(p);
}
//------------------------------------------------------------------------------
CvString CvDllPreGame::civilizationShortDescription(PlayerTypes p)
{
	return playerText(&IPregame::getCivilizationShortDescription, p);
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::civilizationShortDescriptionKey(PlayerTypes p)
{
	return Legacy::pregame()->getCivilizationShortDescriptionKey(p);
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::civilizationKey(PlayerTypes p)
{
	return Legacy::pregame()->getCivilizationKey(p);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::civilizationKeyAvailable(PlayerTypes p)
{
	return Legacy::pregame()->isCivilizationKeyAvailable(p);
}
//------------------------------------------------------------------------------
const GUID CvDllPreGame::civilizationKeyPackageID(PlayerTypes p)
{
	return legacyPackageGUID(Legacy::pregame()->getCivilizationKeyPackage(p));
}
//------------------------------------------------------------------------------
void CvDllPreGame::clearDLCAllowed()
{
	Legacy::pregame()->clearDLCAllowed();
}
//------------------------------------------------------------------------------
ClimateTypes CvDllPreGame::climate()
{
	return (ClimateTypes)Legacy::pregame()->getClimate();
}
//------------------------------------------------------------------------------
void CvDllPreGame::closeAllSlots()
{
	Legacy::pregame()->closeAllSlots();
}
//------------------------------------------------------------------------------
void CvDllPreGame::closeInactiveSlots()
{
	Legacy::pregame()->closeInactiveSlots();
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::emailAddress(PlayerTypes p)
{
	return Legacy::pregame()->getEmailAddress(p);
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::emailAddress()
{
	LEGACY_UNUSED_FUNCTION();
	return "";
}
//------------------------------------------------------------------------------
float CvDllPreGame::endTurnTimerLength()
{
	return Legacy::pregame()->getEndTurnTimerLength();
}
//------------------------------------------------------------------------------
EraTypes CvDllPreGame::era()
{
	return (EraTypes)Legacy::pregame()->getEra();
}
//------------------------------------------------------------------------------
PlayerTypes CvDllPreGame::findPlayerByNickname(const char* const name)
{
	return (PlayerTypes)Legacy::pregame()->findPlayerByNickname(name);
}
//------------------------------------------------------------------------------
GameMode CvDllPreGame::gameMode()
{
	return (GameMode)Legacy::pregame()->getGameMode();
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::gameName()
{
	return Legacy::pregame()->getGameName();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::gameStarted()
{
	return Legacy::pregame()->isGameStarted();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::GetGameOption(const char* szOptionName, int& iValue)
{
	return Legacy::pregame()->getGameOption(szOptionName, &iValue);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::GetGameOption(GameOptionTypes eOption, int& iValue)
{
	return Legacy::pregame()->getGameOptionById(eOption, &iValue);
}
//------------------------------------------------------------------------------
uint CvDllPreGame::GetGameOptionCount()
{
	return Legacy::pregame()->getNumGameOptions();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::GetGameOption(uint uiIndex, char* szOptionNameBuffer, uint nOptionNameBufferSize, int& iValue)
{
	int iOptionValue = 0;
	const char* szOptionName = Legacy::pregame()->getGameOptionByIndex(uiIndex, &iOptionValue);
	if (!szOptionName || strlen(szOptionName) >= nOptionNameBufferSize)
		return false;
	strcpy(szOptionNameBuffer, szOptionName);
	iValue = iOptionValue;
	return true;
}
//------------------------------------------------------------------------------
uint CvDllPreGame::GetMapOptionCount()
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
bool CvDllPreGame::GetMapOption(uint uiIndex, char* szOptionNameBuffer, uint nOptionNameBufferSize, int& iValue)
{
	LEGACY_UNUSED_FUNCTION();
	return false;
}
//------------------------------------------------------------------------------
bool CvDllPreGame::GetMapOption(const char* szOptionName, int& iValue)
{
	return Legacy::pregame()->getMapOption(szOptionName, &iValue);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::GetPersistSettings()
{
	return getGamecore()->getSettings()->persistSettings;
}
//------------------------------------------------------------------------------
GameSpeedTypes CvDllPreGame::gameSpeed()
{
	return (GameSpeedTypes)Legacy::pregame()->getGameSpeed();
}
//------------------------------------------------------------------------------
int CvDllPreGame::gameTurn()
{
	return Legacy::pregame()->getGameTurn();
}
//------------------------------------------------------------------------------
GameTypes CvDllPreGame::gameType()
{
	return (GameTypes)Legacy::pregame()->getGameType();
}
//------------------------------------------------------------------------------
GameStartTypes CvDllPreGame::gameStartType()
{
	return (GameStartTypes)Legacy::pregame()->getGameStartType();
}
//------------------------------------------------------------------------------
HandicapTypes CvDllPreGame::handicap(PlayerTypes p)
{
	return (HandicapTypes)Legacy::pregame()->getHandicap(p);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isDLCAllowed(const GUID& kDLCID)
{
	return Legacy::pregame()->isDLCAllowed(legacyPackageFromGUID(kDLCID));
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isDLCAvailable(PlayerTypes p, const GUID& kDLCID)
{
	return Legacy::pregame()->isDLCAvailable(p, legacyPackageFromGUID(kDLCID));
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isEarthMap()
{
	//This function is no longer used, it only exists for interface compatibility.
	return false;
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isHotSeat()
{
	return Legacy::pregame()->isHotSeat();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isHotSeatGame()
{
	return Legacy::pregame()->isHotSeatGame();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isHuman(PlayerTypes p)
{
	return Legacy::pregame()->isHuman(p);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isInternetGame()
{
	return Legacy::pregame()->isInternetGame();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isMinorCiv(PlayerTypes p)
{
	return Legacy::pregame()->isMinorCiv(p);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isNetworkMultiplayerGame()
{
	return Legacy::pregame()->isNetworkMultiplayerGame();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isPitBoss()
{
	return Legacy::pregame()->isPitBoss();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isPlayable(PlayerTypes p)
{
	return Legacy::pregame()->isPlayable(p);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isPlayByEmail()
{
	return Legacy::pregame()->isPlayByEmail();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isReady(PlayerTypes p)
{
	return Legacy::pregame()->isReady(p);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isVictory(VictoryTypes v)
{
	return Legacy::pregame()->isVictory(v);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isWBMapScript()
{
	return Legacy::pregame()->isWBMapScript();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isWhiteFlag(PlayerTypes p)
{
	return Legacy::pregame()->isWhiteFlag(p);
}
//------------------------------------------------------------------------------
LeaderHeadTypes CvDllPreGame::leaderHead(PlayerTypes p)
{
	return (LeaderHeadTypes)Legacy::pregame()->getLeaderHead(p);
}
//------------------------------------------------------------------------------
CvString CvDllPreGame::leaderName(PlayerTypes p)
{
	return playerText(&IPregame::getLeaderName, p);
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::leaderNameKey(PlayerTypes p)
{
	return Legacy::pregame()->getLeaderNameKey(p);
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::leaderKey(PlayerTypes p)
{
	return Legacy::pregame()->getLeaderKey(p);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::leaderKeyAvailable(PlayerTypes p)
{
	return Legacy::pregame()->isLeaderKeyAvailable(p);
}
//------------------------------------------------------------------------------
const GUID CvDllPreGame::leaderKeyPackageID(PlayerTypes p)
{
	return legacyPackageGUID(Legacy::pregame()->getLeaderKeyPackage(p));
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::loadFileName()
{
	return Legacy::pregame()->getLoadFileName();
}
//------------------------------------------------------------------------------
// loadFromIni: in Legacy/LegacyIniReader.cpp
//------------------------------------------------------------------------------
bool CvDllPreGame::mapNoPlayers()
{
	return Legacy::pregame()->isMapNoPlayers();
}
//------------------------------------------------------------------------------
unsigned int CvDllPreGame::mapRandomSeed()
{
	return Legacy::pregame()->getMapRandomSeed();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::loadWBScenario()
{
	return Legacy::pregame()->isLoadWBScenario();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::overrideScenarioHandicap()
{
	return Legacy::pregame()->isOverrideScenarioHandicap();
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::mapScriptName()
{
	return Legacy::pregame()->getMapScriptName();
}
//------------------------------------------------------------------------------
int CvDllPreGame::maxCityElimination()
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
int CvDllPreGame::maxTurns()
{
	return Legacy::pregame()->getMaxTurns();
}
//------------------------------------------------------------------------------
MinorCivTypes CvDllPreGame::minorCivType(PlayerTypes p)
{
	return (MinorCivTypes)Legacy::pregame()->getMinorCivType(p);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::multiplayerAIEnabled()
{
	return getGamecore()->getSettings()->multiplayerAIEnabled;
}
//------------------------------------------------------------------------------
int CvDllPreGame::netID(PlayerTypes p)
{
	return Legacy::pregame()->getNetID(p);
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::nickname(PlayerTypes p)
{
	return Legacy::pregame()->getNickname(p);
}
//------------------------------------------------------------------------------
const CvString CvDllPreGame::nicknameDisplayed(PlayerTypes p)
{
	return Legacy::pregame()->getNicknameDisplayed(p);
}
//------------------------------------------------------------------------------
int CvDllPreGame::numMinorCivs()
{
	return Legacy::pregame()->getNumMinorCivs();
}
//------------------------------------------------------------------------------
PlayerColorTypes CvDllPreGame::playerColor(PlayerTypes p)
{
	return (PlayerColorTypes)Legacy::pregame()->getPlayerColor(p);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::privateGame()
{
	return Legacy::pregame()->isPrivateGame();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::quickCombat()
{
	return Legacy::pregame()->isQuickCombat();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::quickMovement()
{
	return Legacy::pregame()->isQuickMovement();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::quickstart()
{
	return Legacy::pregame()->isQuickstart();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::randomWorldSize()
{
	return Legacy::pregame()->isRandomWorldSize();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::randomMapScript()
{
	return Legacy::pregame()->isRandomMapScript();
}
//------------------------------------------------------------------------------
void CvDllPreGame::read(FStream_Type& legacyStream, bool bReadVersion)
{
	Legacy::StreamScope kStream(legacyStream);
	Legacy::pregame()->read(kStream.base(), bReadVersion);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::readPlayerSlotInfo(FStream_Type& legacyStream, bool bReadVersion)
{
	Legacy::StreamScope kStream(legacyStream);
	return Legacy::pregame()->readPlayerSlotInfo(kStream.base(), bReadVersion);
}
//------------------------------------------------------------------------------
void CvDllPreGame::resetGame()
{
	Legacy::pregame()->resetGame();
}
//------------------------------------------------------------------------------
void CvDllPreGame::ResetGameOptions()
{
	Legacy::pregame()->resetGameOptions();
}
//------------------------------------------------------------------------------
void CvDllPreGame::ResetMapOptions()
{
	Legacy::pregame()->resetMapOptions();
}
//------------------------------------------------------------------------------
void CvDllPreGame::resetPlayer(PlayerTypes p)
{
	Legacy::pregame()->resetPlayer(p);
}
//------------------------------------------------------------------------------
void CvDllPreGame::resetPlayers()
{
	Legacy::pregame()->resetPlayers();
}
//------------------------------------------------------------------------------
void CvDllPreGame::resetSlots()
{
	Legacy::pregame()->resetSlots();
}
//------------------------------------------------------------------------------
void CvDllPreGame::restoreSlots()
{
	Legacy::pregame()->restoreSlots();
}
//------------------------------------------------------------------------------
void CvDllPreGame::saveSlots()
{
	Legacy::pregame()->saveSlots();
}
//------------------------------------------------------------------------------
SeaLevelTypes CvDllPreGame::seaLevel()
{
	return (SeaLevelTypes)Legacy::pregame()->getSeaLevel();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setActivePlayer(PlayerTypes p)
{
	Legacy::gameUnsafe()->setActivePlayer(p);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setAdminPassword(const CvString& p)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setAdvancedStartPoints(int a)
{
	// Disabled
}
//------------------------------------------------------------------------------
void CvDllPreGame::setAlias(const CvString& a)
{
	Legacy::pregame()->setAlias(a.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setAutorun(bool isAutoStart)
{
	Legacy::pregame()->setAutorun(isAutoStart);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setAutorunTurnDelay(float turnDelay)
{
	Legacy::pregame()->setAutorunTurnDelay(turnDelay);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setAutorunTurnLimit(int turnLimit)
{
	Legacy::pregame()->setAutorunTurnLimit(turnLimit);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setBandwidth(BandwidthType b)
{
	Legacy::pregame()->setBandwidth(b);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setBandwidth(const CvString& b)
{
	Legacy::pregame()->setBandwidth(b == "broadband" ? BANDWIDTH_BROADBAND : BANDWIDTH_MODEM);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setCalendar(CalendarTypes c)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setCalendar(const CvString& c)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setCivilization(PlayerTypes p, CivilizationTypes c)
{
	Legacy::pregame()->setCivilization(p, c);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setCivilizationAdjective(PlayerTypes p, const CvString& a)
{
	Legacy::pregame()->setCivilizationAdjective(p, a.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setCivilizationDescription(PlayerTypes p, const CvString& d)
{
	Legacy::pregame()->setCivilizationDescription(p, d.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setCivilizationPassword(PlayerTypes p, const CvString& pwd)
{
	Legacy::pregame()->setCivilizationPassword(p, pwd.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setCivilizationShortDescription(PlayerTypes p, const CvString& d)
{
	Legacy::pregame()->setCivilizationShortDescription(p, d.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setCivilizationKey(PlayerTypes p, const CvString& d)
{
	Legacy::pregame()->setCivilizationKey(p, d.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setCivilizationKeyPackageID(PlayerTypes p, const GUID& kKey)
{
	Legacy::pregame()->setCivilizationKeyPackage(p, legacyPackageFromGUID(kKey));
}
//------------------------------------------------------------------------------
void CvDllPreGame::setClimate(ClimateTypes c)
{
	Legacy::pregame()->setClimate(c);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setClimate(const CvString& c)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setCustomWorldSize(int iWidth, int iHeight, int iPlayers, int iMinorCivs)
{
	Legacy::pregame()->setCustomWorldSize(iWidth, iHeight, iPlayers, iMinorCivs);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setDLCAllowed(const GUID& kDLCID, bool bState)
{
	Legacy::pregame()->setDLCAllowed(legacyPackageFromGUID(kDLCID), bState);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setEarthMap(bool bIsEarthMap)
{
	//This function is no longer used, it only exists for interface compatibility.
}
//------------------------------------------------------------------------------
void CvDllPreGame::setEmailAddress(PlayerTypes p, const CvString& a)
{
	Legacy::pregame()->setEmailAddress(p, a.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setEmailAddress(const CvString& a)
{
	Legacy::pregame()->setLocalEmailAddress(a.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setEndTurnTimerLength(float f)
{
	Legacy::pregame()->setEndTurnTimerLength(f);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setEra(EraTypes e)
{
	Legacy::pregame()->setEra(e);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setEra(const CvString& e)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setGameMode(GameMode g)
{
	Legacy::pregame()->setGameMode(g);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setGameName(const CvString& g)
{
	Legacy::pregame()->setGameName(g.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setGameSpeed(GameSpeedTypes g)
{
	Legacy::pregame()->setGameSpeed(g);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setGameSpeed(const CvString& g)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setGameStarted(bool bStarted)
{
	Legacy::pregame()->setGameStarted(bStarted);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setGameTurn(int turn)
{
	Legacy::pregame()->setGameTurn(turn);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::SetGameOption(const char* szOptionName, int iValue)
{
	return Legacy::pregame()->setGameOption(szOptionName, iValue);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::SetGameOption(GameOptionTypes eOption, int iValue)
{
	return Legacy::pregame()->setGameOptionById(eOption, iValue);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setGameType(GameTypes g)
{
	Legacy::pregame()->setGameType(g);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setGameType(GameTypes g, GameStartTypes eStartType)
{
	Legacy::pregame()->setGameType(g);
	Legacy::pregame()->setGameStartType(eStartType);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setGameType(const CvString& g)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setGameStartType(GameStartTypes g)
{
	Legacy::pregame()->setGameStartType(g);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setGameUpdateTime(int updateTime)
{
	Legacy::pregame()->setGameUpdateTime(updateTime);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setHandicap(PlayerTypes p, HandicapTypes h)
{
	Legacy::gameUnsafe()->setHandicap(p, h);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setInternetGame(bool isInternetGame)
{
	Legacy::pregame()->setInternetGame(isInternetGame);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setLeaderHead(PlayerTypes p, LeaderHeadTypes l)
{
	Legacy::pregame()->setLeaderHead(p, l);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setLeaderName(PlayerTypes p, const CvString& n)
{
	Legacy::pregame()->setLeaderName(p, n.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setLeaderKey(PlayerTypes p, const CvString& n)
{
	Legacy::pregame()->setLeaderKey(p, n.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setLeaderKeyPackageID(PlayerTypes p, const GUID& n)
{
	Legacy::pregame()->setLeaderKeyPackage(p, legacyPackageFromGUID(n));
}
//------------------------------------------------------------------------------
void CvDllPreGame::setLoadFileName(const CvString& fileName)
{
	Legacy::pregame()->setLoadFileName(fileName.c_str(), STORAGE_LOCAL);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setMapNoPlayers(bool p)
{
	Legacy::pregame()->setMapNoPlayers(p);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setMapRandomSeed(unsigned int newSeed)
{
	Legacy::pregame()->setMapRandomSeed(newSeed);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setLoadWBScenario(bool b)
{
	Legacy::pregame()->setLoadWBScenario(b);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setOverrideScenarioHandicap(bool b)
{
	Legacy::pregame()->setOverrideScenarioHandicap(b);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setMapScriptName(const CvString& s)
{
	Legacy::pregame()->setMapScriptName(s.c_str());
}
//------------------------------------------------------------------------------
bool CvDllPreGame::SetMapOption(const char* szOptionName, int iValue)
{
	return Legacy::pregame()->setMapOption(szOptionName, iValue);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setMaxCityElimination(int m)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setMaxTurns(int maxTurns)
{
	Legacy::pregame()->setMaxTurns(maxTurns);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setMinorCivType(PlayerTypes p, MinorCivTypes m)
{
	Legacy::pregame()->setMinorCivType(p, m);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setMinorCiv(PlayerTypes p, bool isMinor)
{
	Legacy::pregame()->setMinorCiv(p, isMinor);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setMultiplayerAIEnabled(bool isEnabled)
{
	getGamecore()->getSettings()->multiplayerAIEnabled = isEnabled;
}
//------------------------------------------------------------------------------
void CvDllPreGame::setNetID(PlayerTypes p, int id)
{
	Legacy::gameUnsafe()->setNetID(p, id);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setNickname(PlayerTypes p, const CvString& n)
{
	Legacy::gameUnsafe()->setNickname(p, n.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setNumMinorCivs(int n)
{
	Legacy::pregame()->setNumMinorCivs(n);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setPersistSettings(bool bPersist)
{
	getGamecore()->getSettings()->persistSettings = bPersist;
}
//------------------------------------------------------------------------------
void CvDllPreGame::setPlayable(PlayerTypes p, bool playable)
{
	Legacy::pregame()->setPlayable(p, playable);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setPlayerColor(PlayerTypes p, PlayerColorTypes c)
{
	Legacy::pregame()->setPlayerColor(p, c);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setPrivateGame(bool isPrivateGame)
{
	Legacy::pregame()->setPrivateGame(isPrivateGame);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setQuickCombat(bool isQuickCombat)
{
	Legacy::gameUnsafe()->setQuickCombat(isQuickCombat);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setQuickMovement(bool isQuickMovement)
{
	Legacy::gameUnsafe()->setQuickMovement(isQuickMovement);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setQuickHandicap(HandicapTypes h)
{
	Legacy::pregame()->setQuickHandicap(h);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setQuickHandicap(const CvString& h)
{
	for (int i = 0; i < GC.getNumHandicapInfos(); i++)
	{
		CvHandicapInfo* pkHandicapInfo = GC.getHandicapInfo((HandicapTypes)i);
		if (pkHandicapInfo && _stricmp(h.c_str(), pkHandicapInfo->GetType()) == 0)
			Legacy::pregame()->setQuickHandicap(i);
	}
}
//------------------------------------------------------------------------------
void CvDllPreGame::setQuickstart(bool isQuickStart)
{
	Legacy::pregame()->setQuickstart(isQuickStart);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setRandomWorldSize(bool isRandomWorldSize)
{
	Legacy::pregame()->setRandomWorldSize(isRandomWorldSize);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setRandomMapScript(bool isRandomWorldScript)
{
	Legacy::pregame()->setRandomMapScript(isRandomWorldScript);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setReady(PlayerTypes p, bool bIsReady)
{
	Legacy::gameUnsafe()->setReady(p, bIsReady);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setSeaLevel(SeaLevelTypes s)
{
	Legacy::pregame()->setSeaLevel(s);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setSeaLevel(const CvString& s)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setSlotClaim(PlayerTypes p, SlotClaim c)
{
	Legacy::gameUnsafe()->setSlotClaim(p, c);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setSlotStatus(PlayerTypes eID, SlotStatus eSlotStatus)
{
	Legacy::gameUnsafe()->setSlotStatus(eID, eSlotStatus);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setSyncRandomSeed(unsigned int newSeed)
{
	Legacy::pregame()->setSyncRandomSeed(newSeed);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setTeamType(PlayerTypes p, TeamTypes t)
{
	Legacy::pregame()->setTeamType(p, t);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setTransferredMap(bool transferred)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setTurnTimer(TurnTimerTypes t)
{
	Legacy::pregame()->setTurnTimer(t);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setTurnTimer(const CvString& t)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllPreGame::SetCityScreenBlocked(bool bCityScreenBlocked)
{
	Legacy::gameUnsafe()->setCityScreenBlocked(bCityScreenBlocked);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setVersionString(const std::string& v)
{
	Legacy::pregame()->setVersionString(v.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::setVictory(VictoryTypes v, bool isValid)
{
	Legacy::pregame()->setVictory(v, isValid);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setVictories(const std::vector<bool>& v)
{
	bool* pbValid = new bool[v.size() + 1];
	for (size_t i = 0; i < v.size(); ++i)
		pbValid[i] = v[i];
	Legacy::pregame()->setVictories(ConstArray<bool>::make(pbValid, v.size()));
	delete[] pbValid;
}
//------------------------------------------------------------------------------
void CvDllPreGame::setWhiteFlag(PlayerTypes p, bool flag)
{
	Legacy::pregame()->setWhiteFlag(p, flag);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setWorldSize(WorldSizeTypes w, bool bResetSlots)
{
	Legacy::pregame()->setWorldSize(w, bResetSlots);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setWorldSize(const CvString& w)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
SlotClaim CvDllPreGame::slotClaim(PlayerTypes p)
{
	return (SlotClaim)Legacy::pregame()->getSlotClaim(p);
}
//------------------------------------------------------------------------------
SlotStatus CvDllPreGame::slotStatus(PlayerTypes eID)
{
	return (SlotStatus)Legacy::pregame()->getSlotStatus(eID);
}
//------------------------------------------------------------------------------
unsigned int CvDllPreGame::syncRandomSeed()
{
	return Legacy::pregame()->getSyncRandomSeed();
}
//------------------------------------------------------------------------------
bool CvDllPreGame::transferredMap()
{
	return Legacy::pregame()->isTransferredMap();
}
//------------------------------------------------------------------------------
TeamTypes CvDllPreGame::teamType(PlayerTypes p)
{
	return (TeamTypes)Legacy::pregame()->getTeamType(p);
}
//------------------------------------------------------------------------------
TurnTimerTypes CvDllPreGame::turnTimer()
{
	return (TurnTimerTypes)Legacy::pregame()->getTurnTimer();
}
//------------------------------------------------------------------------------
const std::string CvDllPreGame::versionString()
{
	return Legacy::pregame()->getVersionString();
}
//------------------------------------------------------------------------------
WorldSizeTypes CvDllPreGame::worldSize()
{
	return (WorldSizeTypes)Legacy::pregame()->getWorldSize();
}
//------------------------------------------------------------------------------
ICvWorldInfo1* CvDllPreGame::GetWorldInfo()
{
	const CvWorldInfo& kWorldInfo = CvPreGame::worldInfo();
	const CvWorldInfo* pWorldInfo = &(kWorldInfo);
	return new CvDllWorldInfo(const_cast<CvWorldInfo*>(pWorldInfo));
}
//------------------------------------------------------------------------------
void CvDllPreGame::write(FStream_Type& legacyStream)
{
	Legacy::StreamScope kStream(legacyStream);
	Legacy::pregame()->write(kStream.base());
}
//------------------------------------------------------------------------------
int CvDllPreGame::getActiveSlotCount()
{
	return Legacy::pregame()->getActiveSlotCount();
}
//------------------------------------------------------------------------------
int CvDllPreGame::readActiveSlotCountFromSaveGame(FStream_Type& legacyStream, bool bReadVersion)
{
	Legacy::StreamScope kStream(legacyStream);
	return Legacy::pregame()->readActiveSlotCountFromSaveGame(kStream.base(), bReadVersion);
}
//------------------------------------------------------------------------------
StorageLocation CvDllPreGame::LoadFileStorage()
{
	return (StorageLocation)Legacy::pregame()->getLoadFileStorage();
}
//------------------------------------------------------------------------------
void CvDllPreGame::SetLoadFileName(const char* szFileName, StorageLocation eStorage)
{
	Legacy::pregame()->setLoadFileName(szFileName, eStorage);
}
//------------------------------------------------------------------------------
ICvEnumerator* CvDllPreGame::GetDLCAllowed()
{
	const uint uiCount = Legacy::pregame()->getDLCAllowed(Array<VpInterface::int32>::empty());
	std::vector<VpInterface::int32> aiPackages(uiCount + 1);
	Legacy::pregame()->getDLCAllowed(Array<VpInterface::int32>::make(&aiPackages[0], uiCount));
	return packageList(aiPackages, uiCount);
}
//------------------------------------------------------------------------------
ICvEnumerator* CvDllPreGame::GetDLCAvailable(PlayerTypes p)
{
	const uint uiCount = Legacy::pregame()->getDLCAvailable(p, Array<VpInterface::int32>::empty());
	std::vector<VpInterface::int32> aiPackages(uiCount + 1);
	Legacy::pregame()->getDLCAvailable(p, Array<VpInterface::int32>::make(&aiPackages[0], uiCount));
	return packageList(aiPackages, uiCount);
}
//------------------------------------------------------------------------------
void CvDllPreGame::SetDLCAvailable(PlayerTypes p, ICvEnumerator* pList)
{
	std::vector<VpInterface::int32> aiPackages;

	// Because CvEnumerator OWNS the pointer it's passed, use QueryInterface to
	// construct a new pointer.
	CvEnumerator<ICvDlcPackageInfo1> kEnum(pList->QueryInterface<ICvEnumerator>());
	while(kEnum.MoveNext())
	{
		CvInterfacePtr<ICvDlcPackageInfo1> pPackageInfo(kEnum.GetCurrent());
		if(pPackageInfo)
		{
			// Only the packages of the game itself have a number
			const VpInterface::int32 iPackage = legacyPackageFromGUID(pPackageInfo->GetPackageID());
			if (iPackage != -1)
				aiPackages.push_back(iPackage);
		}
	}

	Legacy::pregame()->setDLCAvailable(p, aiPackages.empty() ? ConstArray<VpInterface::int32>::empty()
		: ConstArray<VpInterface::int32>::make(&aiPackages[0], aiPackages.size()));
}
//------------------------------------------------------------------------------
int CvDllPreGame::pitBossTurnTime()
{
	return Legacy::pregame()->getPitBossTurnTime();
}
//------------------------------------------------------------------------------
void CvDllPreGame::setPitBossTurnTime(int turnTime)
{
	Legacy::gameUnsafe()->setPitBossTurnTime(turnTime);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isTurnNotifySteamInvite(PlayerTypes p) const
{
	return Legacy::pregame()->isTurnNotifySteamInvite(p);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setTurnNotifySteamInvite(PlayerTypes p, bool wantsSteamInvite)
{
	Legacy::gameUnsafe()->setTurnNotifySteamInvite(p, wantsSteamInvite);
}
//------------------------------------------------------------------------------
bool CvDllPreGame::isTurnNotifyEmail(PlayerTypes p) const
{
	return Legacy::pregame()->isTurnNotifyEmail(p);
}
//------------------------------------------------------------------------------
void CvDllPreGame::setTurnNotifyEmail(PlayerTypes p, bool wantsEmail)
{
	Legacy::gameUnsafe()->setTurnNotifyEmail(p, wantsEmail);
}
//------------------------------------------------------------------------------
const CvString& CvDllPreGame::getTurnNotifyEmailAddress(PlayerTypes p) const
{
	// The exe gets a reference, so the text needs a place that stays
	static CvString s_strAddresses[MAX_PLAYERS];
	static const CvString s_strNone;
	if (p < 0 || p >= MAX_PLAYERS)
		return s_strNone;
	const char* szAddress = Legacy::pregame()->getTurnNotifyEmailAddress(p);
	if (s_strAddresses[p] != szAddress)
		s_strAddresses[p] = szAddress;
	return s_strAddresses[p];
}
//------------------------------------------------------------------------------
void CvDllPreGame::setTurnNotifyEmailAddress(PlayerTypes p, const CvString& emailAddress)
{
	Legacy::gameUnsafe()->setTurnNotifyEmailAddress(p, emailAddress.c_str());
}
//------------------------------------------------------------------------------
void CvDllPreGame::VerifyHandicap(PlayerTypes p)
{
	Legacy::gameUnsafe()->verifyHandicap(p, false);
}
//------------------------------------------------------------------------------
void CvDllPreGame::ReseatConnectedPlayers()
{
	Legacy::gameUnsafe()->reseatConnectedPlayers();
}


