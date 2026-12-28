/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */

#include "LegacyPCH.h"
#include "CvDllGame.h"
#include "CvDllContext.h"
#include "CvDllGameDeals.h"
#include "CvDllPlayer.h"
#include "CvDllRandom.h"

#include "CvExe.h"
#include "LegacyCore.h"
#include "LegacyLogging.h"
#include "LegacyExe.h"
#include "LegacyObjects.h"
#include "LegacyStream.h"
#include "LegacySaveDatabase.h"
#include "LegacySaveReader.h"

CvDllGame::CvDllGame()
	: m_uiRefCount(1)
{
	if(Legacy::exe())
		Legacy::exe()->GetGameCoreLock();
}
//------------------------------------------------------------------------------
CvDllGame::~CvDllGame()
{
	if(Legacy::exe())
		Legacy::exe()->ReleaseGameCoreLock();
}
//------------------------------------------------------------------------------
void* CvDllGame::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
		guidInterface == ICvGame1::GetInterfaceId()	 ||
		guidInterface == ICvGame2::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllGame::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllGame::DecrementReference()
{
	if(m_uiRefCount == 1)
	{
		delete this;
		return 0;
	}
	else
	{
		--m_uiRefCount;
		return m_uiRefCount;
	}
}
//------------------------------------------------------------------------------
unsigned int CvDllGame::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllGame::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllGame::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllGame::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
ICvPlayer1* CvDllGame::GetPlayer(const PlayerTypes ePlayer)
{
	return new CvDllPlayer(ePlayer);
}
//------------------------------------------------------------------------------
PlayerTypes CvDllGame::GetActivePlayer()
{
	return (PlayerTypes)Legacy::game()->getActivePlayer();
}
//------------------------------------------------------------------------------
TeamTypes CvDllGame::GetActiveTeam()
{
	return (TeamTypes)Legacy::game()->getActiveTeam();
}
//------------------------------------------------------------------------------
int CvDllGame::GetGameTurn() const
{
	return Legacy::game()->getGameTurn();
}
//------------------------------------------------------------------------------
void CvDllGame::ChangeNumGameTurnActive(int iChange, const char* why)
{
	// The number is counted from the players; the gamecore has only ever logged this call
	const CvString strLine = CvString::format("changeNumGameTurnActive(%d) m_iNumActive=%d : %s", iChange,
		GetNumGameTurnActive(), why ? why : "");
	legacyLog("net_message_debug.log", strLine.c_str(), 0);
}
//------------------------------------------------------------------------------
int CvDllGame::CountHumanPlayersAlive() const
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
int CvDllGame::CountNumHumanGameTurnActive()
{
	return Legacy::game()->countNumHumanGameTurnActive();
}
//------------------------------------------------------------------------------
bool CvDllGame::CyclePlotUnits(ICvPlot1* pPlot, bool bForward, bool bAuto, int iCount)
{
	return Legacy::gameUnsafe()->cyclePlotUnits(Legacy::unwrapPlot(pPlot), bForward, bAuto, iCount);
}
//------------------------------------------------------------------------------
void CvDllGame::CycleUnits(bool bClear, bool bForward, bool bWorkers)
{
	Legacy::gameUnsafe()->cycleUnits(bClear, bForward, bWorkers);
}
//------------------------------------------------------------------------------
void CvDllGame::DoGameStarted()
{
	Legacy::gameSetup()->doGameStarted();
}
//------------------------------------------------------------------------------
void CvDllGame::EndTurnTimerReset()
{
	Legacy::gameUnsafe()->endTurnTimerReset();
}
//------------------------------------------------------------------------------
void CvDllGame::EndTurnTimerSemaphoreDecrement()
{
	Legacy::gameUnsafe()->endTurnTimerSemaphoreDecrement();
}
//------------------------------------------------------------------------------
void CvDllGame::EndTurnTimerSemaphoreIncrement()
{
	Legacy::gameUnsafe()->endTurnTimerSemaphoreIncrement();
}
//------------------------------------------------------------------------------
int CvDllGame::GetAction(int iKeyStroke, bool bAlt, bool bShift, bool bCtrl)
{
	return Legacy::game()->getAction(iKeyStroke, bAlt, bShift, bCtrl);
}
//------------------------------------------------------------------------------
int CvDllGame::IsAction(int iKeyStroke, bool bAlt, bool bShift, bool bCtrl)
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
ImprovementTypes CvDllGame::GetBarbarianCampImprovementType()
{
	LEGACY_UNUSED_FUNCTION();
	return NO_IMPROVEMENT;
}
//------------------------------------------------------------------------------
int CvDllGame::GetElapsedGameTurns() const
{
	return Legacy::game()->getElapsedGameTurns();
}
//------------------------------------------------------------------------------
bool CvDllGame::GetFOW()
{
	return Legacy::game()->isFOW();
}
//------------------------------------------------------------------------------
ICvGameDeals1* CvDllGame::GetGameDeals()
{
	return new CvDllGameDeals();
}
//------------------------------------------------------------------------------
GameSpeedTypes CvDllGame::GetGameSpeedType() const
{
	LEGACY_UNUSED_FUNCTION();
	return NO_GAMESPEED;
}
//------------------------------------------------------------------------------
GameStateTypes CvDllGame::GetGameState()
{
	return (GameStateTypes)Legacy::game()->getGameState();
}
//------------------------------------------------------------------------------
HandicapTypes CvDllGame::GetHandicapType() const
{
	LEGACY_UNUSED_FUNCTION();
	return NO_HANDICAP;
}
//------------------------------------------------------------------------------
ICvRandom1* CvDllGame::GetRandomNumberGenerator()
{
	return new CvDllRandom(NULL);
}
//------------------------------------------------------------------------------
int CvDllGame::GetJonRandNum(int iNum, const char* pszLog)
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
int CvDllGame::GetMaxTurns() const
{
	return Legacy::game()->getMaxTurns();
}
//------------------------------------------------------------------------------
int CvDllGame::GetNumGameTurnActive()
{
	return Legacy::game()->getNumGameTurnActive();
}
//------------------------------------------------------------------------------
PlayerTypes CvDllGame::GetPausePlayer()
{
	return (PlayerTypes)Legacy::game()->getPausePlayer();
}
//------------------------------------------------------------------------------
bool CvDllGame::GetPbemTurnSent() const
{
	return Legacy::game()->getPbemTurnSent();
}
//------------------------------------------------------------------------------
ICvUnit1* CvDllGame::GetPlotUnit(ICvPlot1* pPlot, int iIndex)
{
	LEGACY_UNUSED_FUNCTION();
	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllGame::GetVariableCitySizeFromPopulation(unsigned int nPopulation)
{
	return Legacy::game()->getVariableCitySizeFromPopulation(nPopulation);
}
//------------------------------------------------------------------------------
VictoryTypes CvDllGame::GetVictory() const
{
	return (VictoryTypes)Legacy::game()->getVictory();
}
//------------------------------------------------------------------------------
int CvDllGame::GetVotesNeededForDiploVictory() const
{
	return Legacy::game()->getVotesNeededForDiploVictory();
}
//------------------------------------------------------------------------------
TeamTypes CvDllGame::GetWinner() const
{
	return (TeamTypes)Legacy::game()->getWinner();
}
//------------------------------------------------------------------------------
int CvDllGame::GetWinningTurn() const
{
	return Legacy::game()->getWinningTurn();
}
//------------------------------------------------------------------------------
void CvDllGame::HandleAction(int iAction)
{
	Legacy::gameUnsafe()->handleAction(iAction);
}
//------------------------------------------------------------------------------
bool CvDllGame::HasTurnTimerExpired()
{
	ASSERT(0, "Obsolete");
	return false;
}
//------------------------------------------------------------------------------
bool CvDllGame::HasTurnTimerExpired(PlayerTypes playerID)
{
	LEGACY_UNUSED_FUNCTION();
	return false;
}
//------------------------------------------------------------------------------
void CvDllGame::TurnTimerSync(float fCurTurnTime, float fTurnStartTime)
{
	Legacy::gameUnsafe()->turnTimerSync(fCurTurnTime, fTurnStartTime);
}
//------------------------------------------------------------------------------
void CvDllGame::GetTurnTimerData(float& fCurTurnTime, float& fTurnStartTime)
{
	Legacy::game()->getTurnTimerData(&fCurTurnTime, &fTurnStartTime);
}
//------------------------------------------------------------------------------
void CvDllGame::Init(HandicapTypes eHandicap)
{
	// Before the engine builds this game's map
	Exe::TryReleaseTerrainReserve();
	Legacy::resetSaveDatabase();
	Legacy::gameSetup()->initGame(eHandicap);
}
//------------------------------------------------------------------------------
bool CvDllGame::Init2()
{
	return Legacy::gameSetup()->initPlayersAndMap();
}
//------------------------------------------------------------------------------
void CvDllGame::InitScoreCalculation()
{
	Legacy::gameSetup()->initScoreCalculation();
}
//------------------------------------------------------------------------------
void CvDllGame::InitTacticalAnalysisMap(int iNumPlots)
{
	//handled in Tactical AI now ...
}
//------------------------------------------------------------------------------
bool CvDllGame::IsCityScreenBlocked()
{
	return Legacy::game()->isCityScreenBlocked();
}
//------------------------------------------------------------------------------
bool CvDllGame::CanOpenCityScreen(PlayerTypes eOpener, ICvCity1* pkCity)
{
	return Legacy::game()->canOpenCityScreen(eOpener, Legacy::unwrap(pkCity));
}
//------------------------------------------------------------------------------
bool CvDllGame::IsDebugMode() const
{
	return Legacy::game()->isDebugMode();
}
//------------------------------------------------------------------------------
bool CvDllGame::IsFinalInitialized() const
{
	return Legacy::game()->isFinalInitialized();
}
//------------------------------------------------------------------------------
bool CvDllGame::IsGameMultiPlayer() const
{
	return Legacy::game()->isGameMultiPlayer();
}
//------------------------------------------------------------------------------
bool CvDllGame::IsHotSeat() const
{
	return Legacy::game()->isHotSeat();
}
//------------------------------------------------------------------------------
bool CvDllGame::IsMPOption(MultiplayerOptionTypes eIndex) const
{
	return Legacy::game()->isMPOption(eIndex);
}
//------------------------------------------------------------------------------
bool CvDllGame::IsNetworkMultiPlayer() const
{
	return Legacy::game()->isNetworkMultiPlayer();
}
//------------------------------------------------------------------------------
bool CvDllGame::IsOption(GameOptionTypes eIndex) const
{
	return Legacy::game()->isOption(eIndex);
}
//------------------------------------------------------------------------------
bool CvDllGame::IsPaused()
{
	return Legacy::game()->isPaused();
}
//------------------------------------------------------------------------------
bool CvDllGame::IsPbem() const
{
	return Legacy::game()->isPbem();
}
//------------------------------------------------------------------------------
bool CvDllGame::IsTeamGame() const
{
	LEGACY_UNUSED_FUNCTION();
	return false;
}
//------------------------------------------------------------------------------
void CvDllGame::LogGameState(bool bLogHeaders)
{
	Legacy::game()->logGameState(bLogHeaders);
}
//------------------------------------------------------------------------------
void CvDllGame::ResetTurnTimer()
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllGame::SelectAll(ICvPlot1* pPlot)
{
	Legacy::gameUnsafe()->selectAll(Legacy::unwrapPlot(pPlot));
}
//------------------------------------------------------------------------------
void CvDllGame::SelectGroup(ICvUnit1* pUnit, bool bShift, bool bCtrl, bool bAlt)
{
	Legacy::gameUnsafe()->selectGroup(Legacy::unwrap(pUnit), bShift, bCtrl, bAlt);
}
//------------------------------------------------------------------------------
bool CvDllGame::SelectionListIgnoreBuildingDefense()
{
	return Legacy::game()->selectionListIgnoreBuildingDefense();
}
//------------------------------------------------------------------------------
void CvDllGame::SelectionListMove(ICvPlot1* pPlot, bool bShift)
{
	Legacy::gameUnsafe()->selectionListMove(Legacy::unwrapPlot(pPlot), bShift);
}
//------------------------------------------------------------------------------
void CvDllGame::SelectSettler()
{
	Legacy::gameUnsafe()->selectSettler();
}
//------------------------------------------------------------------------------
void CvDllGame::SelectUnit(ICvUnit1* pUnit, bool bClear, bool bToggle, bool bSound)
{
	Legacy::gameUnsafe()->selectUnit(Legacy::unwrap(pUnit), bClear, bToggle, bSound);
}
//------------------------------------------------------------------------------
void CvDllGame::SendPlayerOptions(bool bForce)
{
	Legacy::gameUnsafe()->sendPlayerOptions(bForce);
}
//------------------------------------------------------------------------------
void CvDllGame::SetDebugMode(bool bDebugMode)
{
	Legacy::gameUnsafe()->setDebugMode(bDebugMode);
}
//------------------------------------------------------------------------------
void CvDllGame::SetFinalInitialized(bool bNewValue)
{
	Legacy::gameSetup()->setFinalInitialized(bNewValue);
}
//------------------------------------------------------------------------------
void CvDllGame::SetInitialTime(unsigned int uiNewValue)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllGame::SetMPOption(MultiplayerOptionTypes eIndex, bool bEnabled)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
void CvDllGame::SetPausePlayer(PlayerTypes eNewValue)
{
	Legacy::gameUnsafe()->setPausePlayer(eNewValue);
}
//------------------------------------------------------------------------------
void CvDllGame::SetTimeStr(_Inout_z_cap_c_(256) char* szString, int iGameTurn, bool bSave)
{
	if (szString)
		Legacy::game()->getDateString(iGameTurn, bSave, Array<char>::make(szString, 256));
}
//------------------------------------------------------------------------------
bool CvDllGame::TunerEverConnected() const
{
	return Legacy::game()->wasTunerEverConnected();
}
//------------------------------------------------------------------------------
void CvDllGame::Uninit()
{
	// There exists a bug that allows the game core to be shutdown early if mods are loaded.
	// Executing `SetGameViewRenderType(GameViewTypes.GAMEVIEW_NONE)` in Lua will trigger this.
	// 
	// Because the first step of the shutdown process deinitializes the game instance, this
	// should trap before the program has a chance to enter a broken state which hopefully
	// protects users from any exploits that could be leveraged while the state is broken.
	if (Legacy::pregame()->isGameStarted())
		BUILTIN_TRAP();

	Legacy::gameSetup()->uninitGame();
}
//------------------------------------------------------------------------------
void CvDllGame::UnitIsMoving()
{
	Legacy::gameUnsafe()->unitIsMoving();
}
//------------------------------------------------------------------------------
void CvDllGame::Update()
{
	Exe::AnnounceTunerAfterLoad();
	Legacy::gameUnsafe()->update();
}
//------------------------------------------------------------------------------
void CvDllGame::UpdateSelectionList()
{
	Legacy::gameUnsafe()->updateSelectionList();
}
//------------------------------------------------------------------------------
void CvDllGame::UpdateTestEndTurn()
{
	Legacy::gameUnsafe()->updateTestEndTurn();
}
//------------------------------------------------------------------------------
void CvDllGame::Read(FDataStream& legacyStream)
{
	Legacy::SaveReader::begin(legacyStream);
	Legacy::StreamScope kStream(legacyStream, Legacy::SaveReader::get(legacyStream));
	// Before the load allocates the game's data and the engine builds its map
	Exe::TryReleaseTerrainReserve();
	Legacy::resetSaveDatabase();
	Legacy::gameSetup()->readGame(kStream.base());
	Legacy::readSaveDatabase(kStream.base());
	Exe::OnGameLoaded();
}
//------------------------------------------------------------------------------
void CvDllGame::Write(FDataStream& legacyStream) const
{
	Legacy::StreamScope kStream(legacyStream);
	Legacy::gameUnsafe()->writeGame(kStream.base());
	Legacy::writeSaveDatabase(kStream.base());
}
//------------------------------------------------------------------------------
void CvDllGame::ReadSupportingClassData(FDataStream& legacyStream)
{
	Legacy::StreamScope kStream(legacyStream, Legacy::SaveReader::get(legacyStream));
	Legacy::gameSetup()->readSupportingClassData(kStream.base());
	Legacy::SaveReader::end();
}
//------------------------------------------------------------------------------
void CvDllGame::WriteSupportingClassData(FDataStream& legacyStream) const
{
	Legacy::StreamScope kStream(legacyStream);
	Legacy::game()->writeSupportingClassData(kStream.base());
}
//------------------------------------------------------------------------------
void CvDllGame::WriteReplay(FDataStream& legacyStream) const
{
	Legacy::StreamScope kStream(legacyStream);
	Legacy::gameUnsafe()->writeReplay(kStream.base());
}
//------------------------------------------------------------------------------
bool CvDllGame::CanMoveUnitTo(ICvUnit1* pUnit, ICvPlot1* pPlot) const
{
	return Legacy::game()->canMoveUnitTo(Legacy::unwrap(pUnit), Legacy::unwrapPlot(pPlot));
}

//------------------------------------------------------------------------------
void CvDllGame::NetMessageStaticsReset()
{
	// Nothing to reset
}
//------------------------------------------------------------------------------
bool CvDllGame::GetGreatWorkAudio(int GreatWorkIndex, char* strSound, int length)
{
	char szAudio[512];
	const uint uiLength = Legacy::game()->getGreatWorkAudio(GreatWorkIndex, Array<char>::make(szAudio, sizeof(szAudio)));
	if (uiLength == 0 || uiLength >= sizeof(szAudio) || (int)uiLength >= length)
		return false;
	return strcpy_s(strSound, length, szAudio) == 0;
}
//------------------------------------------------------------------------------
void CvDllGame::SetLastTurnAICivsProcessed()
{
	Legacy::gameUnsafe()->setLastTurnAICivsProcessed();
}
