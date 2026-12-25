#include "CvGameCoreDLLPCH.h"
#include "VPCoreImplementations.h"
#include "VPCoreDeal.h"
#include "VPCoreGame.h"
#include "VPObjectHandles.h"
#include "CvCultureClasses.h"
#include "CvGameCoreUtils.h"
#include "CvGameTextMgr.h"

// The read-only side of the game: IGame and IGameDeals.

using VPInterface::int32;
using VPInterface::uint32;
using ObjectHandles::interfaceOf;

namespace
{
	struct GameImplementation : IGame
	{
		// Simple values
		virtual int32 getActivePlayer() const { return GC.getGame().getActivePlayer(); }
		virtual int32 getActiveTeam() const { return GC.getGame().getActiveTeam(); }
		virtual int32 getGameTurn() const { return GC.getGame().getGameTurn(); }
		virtual int32 getGameState() const { return GC.getGame().getGameState(); }
		virtual bool isFinalInitialized() const { return GC.getGame().isFinalInitialized(); }
		virtual bool isDebugMode() const { return GC.getGame().isDebugMode(); }
		virtual bool wasTunerEverConnected() const { return GC.getGame().TunerEverConnected(); }
		virtual bool isPaused() const { return GC.getGame().isPaused(); }
		virtual bool isGameMultiPlayer() const { return GC.getGame().isGameMultiPlayer(); }
		virtual bool isNetworkMultiPlayer() const { return GC.getGame().isNetworkMultiPlayer(); }
		virtual bool isHotSeat() const { return GC.getGame().isHotSeat(); }
		virtual bool isPbem() const { return GC.getGame().isPbem(); }
		virtual bool isOption(int32 gameOption) const { return GC.getGame().isOption((GameOptionTypes)gameOption); }
		virtual bool isMPOption(int32 multiplayerOption) const
		{
			return GC.getGame().isMPOption((MultiplayerOptionTypes)multiplayerOption);
		}

		// Objects
		virtual IMap* getMap() const { return getMapImplementation(); }
		virtual IGameDeals* getGameDeals() const { return getGameDealsImplementation(); }
		virtual IPlayer* getPlayer(int32 player) const { return GET_PLAYER((PlayerTypes)player).getInterface(); }
		virtual ITeam* getTeam(int32 team) const { return GET_TEAM((TeamTypes)team).getInterface(); }
		virtual IUnit* resolveUnit(UnitHandle unit) const { return interfaceOf(ObjectHandles::unit(unit)); }
		virtual ICity* resolveCity(CityHandle city) const { return interfaceOf(ObjectHandles::city(city)); }
		virtual IDeal* resolveDeal(DealHandle deal) const { return interfaceOf(ObjectHandles::deal(deal)); }

		// Turns
		virtual int32 getElapsedGameTurns() const { return GC.getGame().getElapsedGameTurns(); }
		virtual int32 getMaxTurns() const { return GC.getGame().getMaxTurns(); }
		virtual int32 getNumGameTurnActive() const { return GC.getGame().getNumGameTurnActive(); }
		virtual int32 countNumHumanGameTurnActive() const { return GC.getGame().countNumHumanGameTurnActive(); }
		virtual int32 getPausePlayer() const { return GC.getGame().getPausePlayer(); }
		virtual bool getPbemTurnSent() const { return GC.getGame().getPbemTurnSent(); }
		virtual void getTurnTimerData(float* curTurnTime, float* turnStartTime) const
		{
			GC.getGame().GetTurnTimerData(*curTurnTime, *turnStartTime);
		}
		virtual uint32 getDateString(int32 gameTurn, bool save, const Array<char>& buffer) const
		{
			const CvGame& kGame = GC.getGame();
			CvString strDate;
			CvGameTextMgr::setDateStr(strDate, gameTurn, save, kGame.getCalendar(), kGame.getStartYear(),
				kGame.getGameSpeedType());
			return copyText(strDate, buffer);
		}

		// Victory
		virtual int32 getWinner() const { return GC.getGame().getWinner(); }
		virtual int32 getVictory() const { return GC.getGame().getVictory(); }
		virtual int32 getWinningTurn() const { return GC.getGame().GetWinningTurn(); }
		virtual int32 getVotesNeededForDiploVictory() const { return GC.getGame().GetVotesNeededForDiploVictory(); }

		// User interface
		virtual bool isFOW() const { return GC.getGame().getFOW(); }
		virtual bool isCityScreenBlocked() const { return GC.getGame().IsCityScreenBlocked(); }
		virtual bool canOpenCityScreen(int32 player, CityHandle city) const
		{
			CvCity* pCity = ObjectHandles::city(city);
			return pCity && GC.getGame().CanOpenCityScreen((PlayerTypes)player, pCity);
		}
		virtual int32 getAction(int32 keyStroke, bool alt, bool shift, bool ctrl) const
		{
			return GC.getGame().GetAction(keyStroke, alt, shift, ctrl);
		}
		virtual bool selectionListIgnoreBuildingDefense() const
		{
			return GC.getGame().selectionListIgnoreBuildingDefense();
		}
		virtual bool canMoveUnitTo(UnitHandle unit, int32 plot) const;
		virtual uint32 getPathPreview(UnitHandle unit, int32 plot, const Array<PathPreviewStep>& steps) const;
		virtual uint32 getReachablePlots(UnitHandle unit, bool attack, const Array<int32>& plots) const;
		virtual uint32 getVariableCitySizeFromPopulation(uint32 population) const
		{
			return GC.getGame().GetVariableCitySizeFromPopulation(population);
		}
		virtual uint32 getGreatWorkAudio(int32 greatWork, const Array<char>& buffer) const;

		// Debug layers
		virtual uint32 getNumHexDebugLayers() const
		{
			uint32 count = 0;
			for (const char** ppName = GC.GetHexDebugLayerNames(); *ppName; ++ppName)
				++count;
			return count;
		}
		virtual const char* getHexDebugLayerName(uint32 index) const { return GC.GetHexDebugLayerNames()[index]; }
		virtual float getHexDebugLayerScale(const char* layer) const { return GC.GetHexDebugLayerScale(layer); }

		// Logs
		virtual void logGameState(bool logHeaders) const { GC.getGame().LogGameState(logHeaders); }

		// Saving
		virtual void writeSupportingClassData(VPStreamBase* stream) const
		{
			VPStream saveTo(stream);
			GC.getGame().WriteSupportingClassData(saveTo);
		}
	};

	bool GameImplementation::canMoveUnitTo(UnitHandle unit, int32 plot) const
	{
		CvUnit* pUnit = ObjectHandles::unit(unit);
		CvPlot* pPlot = ObjectHandles::plot(plot);
		if (pUnit == NULL || pPlot == NULL)
			return false;

		SPathFinderUserData data(pUnit, CvUnit::MOVEFLAG_IGNORE_DANGER | CvUnit::MOVEFLAG_IGNORE_STACKING_SELF, 1);
		// can the unit actually walk there
		return GC.GetPathFinder().DoesPathExist(pUnit->getX(), pUnit->getY(), pPlot->getX(), pPlot->getY(), data);
	}

	uint32 GameImplementation::getPathPreview(UnitHandle unit, int32 plot, const Array<PathPreviewStep>& steps) const
	{
		static TurnCountMode eMode = TC_UI; //change this to TC_DEBUG if interested

		CvUnit* pUnit = ObjectHandles::unit(unit);
		CvPlot* pPlot = ObjectHandles::plot(plot);
		if (pUnit == NULL || pPlot == NULL)
			return 0;

		//no caching!
		SPathFinderUserData data(pUnit, 0);
		//use TC_DEBUG to see path costs in the UI
		SPath path = GC.GetPathFinder().GetPath(pUnit->getX(), pUnit->getY(), pPlot->getX(), pPlot->getY(), data, eMode);
		if (!path)
			return 0;

		const uint32 count = (uint32)path.vPlots.size();
		for (uint32 i = 0; i < count && i < steps.count; ++i)
		{
			steps[i].plot = GC.getMap().plotNum(path.vPlots[i].x, path.vPlots[i].y);
			//in debug mode just use the raw number, it's actually the known cost
			steps[i].turnNumber = eMode == TC_DEBUG ? path.vPlots[i].turns
				: PathHelpers::GetUITurnNumber(pUnit, path.vPlots[i]);
		}
		return count;
	}

	uint32 GameImplementation::getReachablePlots(UnitHandle unit, bool attack, const Array<int32>& plots) const
	{
		CvUnit* pUnit = ObjectHandles::unit(unit);
		if (pUnit == NULL)
			return 0;

		SPathFinderUserData data(pUnit, attack ? CvUnit::MOVEFLAG_ATTACK : CvUnit::MOVEFLAG_IGNORE_STACKING_SELF, 1);
		//potential deadlock - need to use special pathfinder instance
		ReachablePlots reachable = GC.GetPathFinder().GetPlotsInReach(pUnit->getX(), pUnit->getY(), data);

		uint32 count = 0;
		for (ReachablePlots::iterator it = reachable.begin(); it != reachable.end(); ++it)
		{
			CvPlot* pPlot = GC.getMap().plotByIndexUnchecked(it->iPlotIndex);
			if (!pPlot)
				continue;
			if (attack && !(pPlot->isVisible(pUnit->getTeam()) && (pPlot->isVisibleEnemyUnit(pUnit) || pPlot->isEnemyCity(*pUnit))))
				continue;
			if (count < plots.count)
				plots[count] = pPlot->GetPlotIndex();
			++count;
		}
		return count;
	}

	uint32 GameImplementation::getGreatWorkAudio(int32 greatWork, const Array<char>& buffer) const
	{
		const GreatWorkType eType = greatWork == -1 ? NO_GREAT_WORK
			: GC.getGame().GetGameCulture()->GetGreatWorkType(greatWork);
		return copyText(eType == NO_GREAT_WORK ? CvString() : CultureHelpers::GetGreatWorkAudio(eType), buffer);
	}

	struct GameDealsImplementation : IGameDeals
	{
		virtual int32 hasMadeProposal(int32 player) const
		{
			return GC.getGame().GetGameDeals().HasMadeProposal((PlayerTypes)player);
		}
		virtual bool proposedDealExists(int32 fromPlayer, int32 toPlayer) const
		{
			const PlayerTypes eFromPlayer = (PlayerTypes)fromPlayer;
			const PlayerTypes eToPlayer = (PlayerTypes)toPlayer;
			CvGameDeals& kDeals = GC.getGame().GetGameDeals();
			if (isNetworkDealWithAI(eFromPlayer, eToPlayer))
				return kDeals.GetProposedMPDeal(eFromPlayer, eToPlayer, false) != NULL;
			return kDeals.ProposedDealExists(eFromPlayer, eToPlayer);
		}
		virtual IDeal* getProposedDeal(int32 fromPlayer, int32 toPlayer) const
		{
			const PlayerTypes eFromPlayer = (PlayerTypes)fromPlayer;
			const PlayerTypes eToPlayer = (PlayerTypes)toPlayer;
			CvGameDeals& kDeals = GC.getGame().GetGameDeals();
			return interfaceOf(isNetworkDealWithAI(eFromPlayer, eToPlayer)
				? kDeals.GetProposedMPDeal(eFromPlayer, eToPlayer, false) : kDeals.GetProposedDeal(eFromPlayer, eToPlayer));
		}
		virtual uint32 getNumCurrentDeals(int32 player) const
		{
			return GC.getGame().GetGameDeals().GetNumCurrentDeals((PlayerTypes)player);
		}
		virtual IDeal* getCurrentDeal(int32 player, uint32 index) const
		{
			return interfaceOf(GC.getGame().GetGameDeals().GetCurrentDeal((PlayerTypes)player, index));
		}
		virtual uint32 getNumHistoricDeals(int32 player) const
		{
			return GC.getGame().GetGameDeals().GetNumHistoricDeals((PlayerTypes)player);
		}
		virtual IDeal* getHistoricDeal(int32 player, uint32 index) const
		{
			return interfaceOf(GC.getGame().GetGameDeals().GetHistoricDeal((PlayerTypes)player, index));
		}
		virtual IDeal* getTempDeal() const { return interfaceOf(GC.getGame().GetGameDeals().GetTempDeal()); }
		virtual IDeal* getScratchDeal(uint32 id) const { return interfaceOf(GC.getGame().GetGameDeals().GetDeal(id)); }
	};
}

bool isNetworkDealWithAI(PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
{
	// was getting errors in the diplomacy log for human-human deals, bypassing seems ok.
	return (!GET_PLAYER(eFromPlayer).isHuman(ISHUMAN_AI_DIPLOMACY) || !GET_PLAYER(eToPlayer).isHuman(ISHUMAN_AI_DIPLOMACY))
		&& GC.getGame().isReallyNetworkMultiPlayer() && MOD_ACTIVE_DIPLOMACY;
}

static GameImplementation s_game;
IGame* getGameImplementation()
{
	return &s_game;
}

static GameDealsImplementation s_gameDeals;
IGameDeals* getGameDealsImplementation()
{
	return &s_gameDeals;
}
