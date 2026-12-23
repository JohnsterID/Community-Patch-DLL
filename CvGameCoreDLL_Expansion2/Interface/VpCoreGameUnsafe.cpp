#include "CvGameCoreDLLPCH.h"
#include "VpCoreImplementations.h"
#include "VpCoreGameUnsafe.h"
#include "VpObjectHandles.h"
#include "CvDealAI.h"
#include "CvDiplomacyAI.h"
#include "CvDiplomacyRequests.h"
#include "CvGameCoreUtils.h"
#include "CvNotifications.h"
#include "CvPreGame.h"

using VpInterface::int32;
using VpInterface::uint32;

namespace
{
	CvPlayerAI& playerOf(int32 player) { return GET_PLAYER((PlayerTypes)player); }

	struct GameUnsafeImplementation : IGameUnsafe
	{
		virtual void update() { GC.getGame().update(); }

		//==============================================================================================================
		// Change the game directly

		virtual void setPausePlayer(int32 player) { GC.getGame().setPausePlayer((PlayerTypes)player); }
		virtual void setDebugMode(bool debugMode) { GC.getGame().setDebugMode(debugMode); }
		virtual void endTurnTimerReset() { GC.getGame().endTurnTimerReset(); }
		virtual void endTurnTimerSemaphoreIncrement() { GC.getGame().endTurnTimerSemaphoreIncrement(); }
		virtual void endTurnTimerSemaphoreDecrement() { GC.getGame().endTurnTimerSemaphoreDecrement(); }
		virtual void unitIsMoving() { GC.getGame().unitIsMoving(); }
		virtual void setTurnActive(int32 player, bool active, bool doTurn)
		{
			playerOf(player).setTurnActive(active, doTurn);
		}
		virtual bool hasTurnTimerExpired(int32 player) { return playerOf(player).hasTurnTimerExpired(); }
		virtual int32 addNotification(int32 player, int32 type, const char* message, const char* summary, int32 x,
			int32 y, int32 gameData, int32 extraGameData)
		{
			return playerOf(player).GetNotifications()->Add((NotificationTypes)type, message, summary, x, y, gameData,
				extraGameData);
		}
		virtual void dismissNotification(int32 player, int32 notification, bool userInvoked)
		{
			playerOf(player).GetNotifications()->Dismiss(notification, userInvoked);
		}
		virtual void rebroadcastNotifications(int32 player) { playerOf(player).GetNotifications()->Rebroadcast(); }
		virtual void activeDiplomacyRequestComplete(int32 player)
		{
			playerOf(player).GetDiplomacyRequests()->ActiveRequestComplete();
		}
		virtual void testUIDiploStatement(int32 aiPlayer, int32 toPlayer, int32 statement, int32 arg1)
		{
			playerOf(aiPlayer).GetDiplomacyAI()->TestUIDiploStatement((PlayerTypes)toPlayer,
				(DiploStatementTypes)statement, arg1);
		}

		//==============================================================================================================
		// Settings of IPregame that also change during a game

		virtual void setActivePlayer(int32 player) { CvPreGame::setActivePlayer((PlayerTypes)player); }
		virtual void setSlotStatus(int32 player, int32 slotStatus)
		{
			CvPreGame::setSlotStatus((PlayerTypes)player, (SlotStatus)slotStatus);
		}
		virtual void setSlotClaim(int32 player, int32 slotClaim)
		{
			CvPreGame::setSlotClaim((PlayerTypes)player, (SlotClaim)slotClaim);
		}
		virtual void setNetID(int32 player, int32 netId) { CvPreGame::setNetID((PlayerTypes)player, netId); }
		virtual void setNickname(int32 player, const char* nickname)
		{
			CvPreGame::setNickname((PlayerTypes)player, nickname);
		}
		virtual void setReady(int32 player, bool ready) { CvPreGame::setReady((PlayerTypes)player, ready); }
		virtual void setHandicap(int32 player, int32 handicap)
		{
			CvPreGame::setHandicap((PlayerTypes)player, (HandicapTypes)handicap);
		}
		virtual void verifyHandicap(int32 player, bool humanPlayerSwap)
		{
			CvPreGame::VerifyHandicap((PlayerTypes)player, humanPlayerSwap);
		}
		virtual void reseatConnectedPlayers() { CvPreGame::ReseatConnectedPlayers(); }
		virtual void setPitBossTurnTime(int32 turnTime) { CvPreGame::setPitBossTurnTime(turnTime); }
		virtual void setTurnNotifySteamInvite(int32 player, bool notify)
		{
			CvPreGame::setTurnNotifySteamInvite((PlayerTypes)player, notify);
		}
		virtual void setTurnNotifyEmail(int32 player, bool notify)
		{
			CvPreGame::setTurnNotifyEmail((PlayerTypes)player, notify);
		}
		virtual void setTurnNotifyEmailAddress(int32 player, const char* address)
		{
			CvPreGame::setTurnNotifyEmailAddress((PlayerTypes)player, address);
		}
		virtual void setQuickCombat(bool quickCombat) { CvPreGame::setQuickCombat(quickCombat); }
		virtual void setQuickMovement(bool quickMovement) { CvPreGame::setQuickMovement(quickMovement); }
		virtual void setCityScreenBlocked(bool blocked) { CvPreGame::SetCityScreenBlocked(blocked); }

		//==============================================================================================================
		// Apply a network message that has arrived

		virtual void setLastTurnAICivsProcessed() { GC.getGame().SetLastTurnAICivsProcessed(); }
		virtual void sendPlayerOptions(bool force) { GC.getGame().sendPlayerOptions(force); }
		virtual void turnTimerSync(float curTurnTime, float turnStartTime)
		{
			GC.getGame().TurnTimerSync(curTurnTime, turnStartTime);
		}
		virtual void setBusyUnitUpdatesRemaining(int32 player, int32 updateCount)
		{
			playerOf(player).setBusyUnitUpdatesRemaining(updateCount);
		}
		virtual void playerDisconnected(int32 player) { playerOf(player).disconnected(); }
		virtual void playerReconnected(int32 player) { playerOf(player).reconnected(); }
		virtual void addProposedDeal(DealHandle deal)
		{
			if (CvDeal* pDeal = ObjectHandles::deal(deal))
				GC.getGame().GetGameDeals().AddProposedDeal(*pDeal);
		}
		virtual bool finalizeDeal(int32 fromPlayer, int32 toPlayer, bool accepted)
		{
			const PlayerTypes eFromPlayer = (PlayerTypes)fromPlayer;
			const PlayerTypes eToPlayer = (PlayerTypes)toPlayer;
			CvGameDeals& kDeals = GC.getGame().GetGameDeals();
			if (isNetworkDealWithAI(eFromPlayer, eToPlayer))
				return kDeals.FinalizeMPDealLatest(eFromPlayer, eToPlayer, accepted, true);
			return kDeals.FinalizeDeal(eFromPlayer, eToPlayer, accepted);
		}
		virtual void doAcceptedDeal(int32 aiPlayer, int32 fromPlayer, DealHandle deal, int32 dealValueToMe,
			int32 valueImOffering, int32 valueTheyreOffering)
		{
			if (CvDeal* pDeal = ObjectHandles::deal(deal))
				playerOf(aiPlayer).GetDealAI()->DoAcceptedDeal((PlayerTypes)fromPlayer, *pDeal, dealValueToMe,
					valueImOffering, valueTheyreOffering);
		}
		virtual void doAcceptedDemand(int32 aiPlayer, int32 fromPlayer, DealHandle deal)
		{
			if (CvDeal* pDeal = ObjectHandles::deal(deal))
				playerOf(aiPlayer).GetDealAI()->DoAcceptedDemand((PlayerTypes)fromPlayer, *pDeal);
		}
		virtual void addUnitToPlot(int32 plot, UnitHandle unit, bool update);
		virtual void removeUnitFromPlot(int32 plot, UnitHandle unit, bool update);

		//==============================================================================================================
		// User input that mostly ends in sending a network command

		virtual void selectionListMove(int32 plot, bool shift)
		{
			GC.getGame().selectionListMove(ObjectHandles::plot(plot), shift);
		}
		virtual void handleAction(int32 action) { GC.getGame().handleAction(action); }
		virtual void updateTestEndTurn() { GC.getGame().updateTestEndTurn(); }
		virtual int32 doHumanOfferDealToThisAI(int32 aiPlayer, DealHandle deal)
		{
			CvDeal* pDeal = ObjectHandles::deal(deal);
			return pDeal ? playerOf(aiPlayer).GetDealAI()->DoHumanOfferDealToThisAI(pDeal) : -1;
		}
		virtual int32 doHumanDemand(int32 aiPlayer, DealHandle deal)
		{
			CvDeal* pDeal = ObjectHandles::deal(deal);
			return pDeal ? playerOf(aiPlayer).GetDealAI()->DoHumanDemand(pDeal) : -1;
		}

		//==============================================================================================================
		// User interface and display

		virtual void selectUnit(UnitHandle unit, bool clear, bool toggle, bool sound)
		{
			if (CvUnit* pUnit = ObjectHandles::unit(unit))
				GC.getGame().selectUnit(pUnit, clear, toggle, sound);
		}
		virtual void selectGroup(UnitHandle unit, bool shift, bool ctrl, bool alt)
		{
			if (CvUnit* pUnit = ObjectHandles::unit(unit))
				GC.getGame().selectGroup(pUnit, shift, ctrl, alt);
		}
		virtual void selectAll(int32 plot) { GC.getGame().selectAll(ObjectHandles::plot(plot)); }
		virtual void selectSettler() { GC.getGame().SelectSettler(); }
		virtual void cycleUnits(bool clear, bool forward, bool workers)
		{
			GC.getGame().cycleUnits(clear, forward, workers);
		}
		virtual bool cyclePlotUnits(int32 plot, bool forward, bool automatic, int32 count)
		{
			CvPlot* pPlot = ObjectHandles::plot(plot);
			return pPlot && GC.getGame().cyclePlotUnits(pPlot, forward, automatic, count);
		}
		virtual void updateSelectionList() { GC.getGame().updateSelectionList(); }
		virtual void activateNotification(int32 player, int32 notification)
		{
			playerOf(player).GetNotifications()->Activate(notification);
		}
		virtual void doBeginDiploWithHuman(int32 aiPlayer) { playerOf(aiPlayer).GetDiplomacyAI()->DoBeginDiploWithHuman(); }
		virtual const char* getDiploStringForMessage(int32 aiPlayer, int32 message, int32 forPlayer,
			const char* optionalKey)
		{
			return playerOf(aiPlayer).GetDiplomacyAI()->GetDiploStringForMessage((DiploMessageTypes)message,
				(PlayerTypes)forPlayer, optionalKey);
		}
		virtual void updateCenterUnit(int32 plot)
		{
			if (CvPlot* pPlot = ObjectHandles::plot(plot))
				pPlot->updateCenterUnit();
		}
		virtual void updatePlotLayout(int32 plot, bool debug)
		{
			if (CvPlot* pPlot = ObjectHandles::plot(plot))
				UpdatePlotLayoutBatched(*pPlot, debug);
		}
		virtual void updateMapLayout(bool debug)
		{
			if (!IsMapLayoutHeld(debug))
				GC.getMap().updateLayout(debug);
		}
		virtual void updateDeferredFog() { GC.getMap().updateDeferredFog(); }
		virtual uint32 getHexDebugLayerString(const char* layer, int32 plot, int32 player, const Array<char>& buffer)
		{
			char szText[256] = {0};
			if (CvPlot* pPlot = ObjectHandles::plot(plot))
				GC.GetHexDebugLayerString(pPlot, layer, (PlayerTypes)player, szText, sizeof(szText));
			return copyText(szText, buffer);
		}
		virtual void setupUnitGraphical(UnitHandle unit)
		{
			if (CvUnit* pUnit = ObjectHandles::unit(unit))
				pUnit->setupGraphical();
		}

		//==============================================================================================================
		// Saving

		virtual void writeGame(VpStreamBase* stream)
		{
			VpStream saveTo(stream);
			GC.getGame().Write(saveTo);
#ifdef EA_EVENT_GAME_SAVE // Paz - set m_bSavedOnce = true AFTER the first save
			GC.getGame().SetGameEventsSaveGame(true);
#endif
		}
		virtual void writeReplay(VpStreamBase* stream)
		{
			VpStream saveTo(stream);
			GC.getGame().writeReplay(saveTo);
		}

		//==============================================================================================================
		// Scratch deals

		virtual uint32 createScratchDeal() { return GC.getGame().GetGameDeals().CreateDeal(); }
		virtual void destroyScratchDeal(uint32 id) { GC.getGame().GetGameDeals().DestroyDeal(id); }
		virtual void setTempDeal(DealHandle deal)
		{
			if (CvDeal* pDeal = ObjectHandles::deal(deal))
				GC.getGame().GetGameDeals().SetTempDeal(pDeal);
		}
		virtual void copyDeal(DealHandle to, DealHandle from)
		{
			CvDeal* pTo = ObjectHandles::deal(to);
			CvDeal* pFrom = ObjectHandles::deal(from);
			if (pTo && pFrom)
				*pTo = *pFrom;
		}
		virtual void readDeal(DealHandle deal, VpStreamBase* stream)
		{
			if (CvDeal* pDeal = ObjectHandles::deal(deal))
			{
				VpStream loadFrom(stream);
				loadFrom >> *pDeal;
			}
		}
		virtual bool doEqualizeDealWithHuman(int32 aiPlayer, DealHandle deal, int32 otherPlayer,
			bool* dealGoodToBeginWith, bool* cantMatchDeal)
		{
			CvDeal* pDeal = ObjectHandles::deal(deal);
			return pDeal && playerOf(aiPlayer).GetDealAI()->DoEqualizeDeal(pDeal, (PlayerTypes)otherPlayer,
				*dealGoodToBeginWith, *cantMatchDeal, true);
		}
	};

	void GameUnsafeImplementation::addUnitToPlot(int32 plot, UnitHandle unit, bool update)
	{
		CvPlot* pPlot = ObjectHandles::plot(plot);
		CvUnit* pUnit = ObjectHandles::unit(unit);
		if (!pPlot || !pUnit)
			return;
		// units on another map layer (trade units) are not in the plot's unit list, same as in CvUnit::setXY
		if (pUnit->GetMapLayer() != DEFAULT_UNIT_MAP_LAYER)
		{
			GC.getMap().plotManager().AddUnit(pUnit->GetIDInfo(), pPlot->getX(), pPlot->getY(), pUnit->GetMapLayer());
			if (update)
				pPlot->updateCenterUnit();
			return;
		}
		pPlot->addUnit(pUnit, update);
	}

	void GameUnsafeImplementation::removeUnitFromPlot(int32 plot, UnitHandle unit, bool update)
	{
		CvPlot* pPlot = ObjectHandles::plot(plot);
		CvUnit* pUnit = ObjectHandles::unit(unit);
		if (!pPlot || !pUnit)
			return;
		// units on another map layer (trade units) are not in the plot's unit list, same as in CvUnit::setXY
		if (pUnit->GetMapLayer() != DEFAULT_UNIT_MAP_LAYER)
		{
			GC.getMap().plotManager().RemoveUnit(pUnit->GetIDInfo(), pPlot->getX(), pPlot->getY(), pUnit->GetMapLayer());
			if (update)
				pPlot->updateCenterUnit();
			return;
		}
		// the engine calls this only after a unit sync check has changed the unit's coordinates, to move the unit from
		// its old plot to the new one: the unit is no longer at this plot, so skip the position check
		pPlot->removeUnit(pUnit, update, false);
	}
}

static GameUnsafeImplementation s_gameUnsafe;
IGameUnsafe* getGameUnsafeImplementation()
{
	return &s_gameUnsafe;
}
