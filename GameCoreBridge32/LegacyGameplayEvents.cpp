#include "LegacyPCH.h"
#include "LegacyExe.h"
#include "LegacyServices.h"
#include "LegacyObjects.h"
#include "LegacyCore.h"
#include "VPCorePlot.h"
#include "CvDllCombatInfo.h"

namespace
{
	struct LegacyGameplayEvents : IEngineGameplayEvents
	{
		bool isPresent() { return true; }

		// Units
		void UnitCreated(IUnit& unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitCreated(p.get()); }
		void UnitDestroyed(IUnit& unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitDestroyed(p.get()); }
		void UnitDestroyedInCombat(IUnit& unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitDestroyedInCombat(p.get()); }
		void UnitMoved(IUnit& unit, const ConstArray<vp_int32>& plots)
		{
			CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit);
			CvPlotIndexVector kPlotArray;
			kPlotArray.reserve(plots.count);
			for (vp_uint32 i = 0; i < plots.count; ++i)
				kPlotArray.push_back(plots[i]);
			Legacy::exe()->GameplayUnitMoved(p.get(), kPlotArray);
		}
		void UnitTeleported(IUnit& unit, IPlot& plot)
		{
			CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit);
			CvInterfacePtr<ICvPlot1> pPlot = Legacy::wrap(plot);
			Legacy::exe()->GameplayUnitTeleported(p.get(), pPlot.get());
		}
		void UnitRebased(IUnit& unit, IPlot& oldPlot, IPlot& plot)
		{
			CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit);
			CvInterfacePtr<ICvPlot1> pOldPlot = Legacy::wrap(oldPlot);
			CvInterfacePtr<ICvPlot1> pPlot = Legacy::wrap(plot);
			Legacy::exe()->GameplayUnitRebased(p.get(), pOldPlot.get(), pPlot.get());
		}
		void UnitParadrop(IUnit& unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitParadrop(p.get()); }
		void UnitActivate(IUnit& unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitActivate(p.get()); }
		void UnitMissionEnd(IUnit& unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitMissionEnd(p.get()); }
		void UnitSetDamage(IUnit& unit, vp_int32 damage, vp_int32 previousDamage)
		{
			CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit);
			Legacy::exe()->GameplayUnitSetDamage(p.get(), damage, previousDamage);
		}
		void UnitFortify(IUnit& unit, bool fortify) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitFortify(p.get(), fortify); }
		void UnitWork(IUnit& unit, vp_int32 workType) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitWork(p.get(), workType); }
		void UnitEmbark(IUnit& unit, bool embark) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitEmbark(p.get(), embark); }
		void UnitGarrison(IUnit& unit, bool garrison) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitGarrison(p.get(), garrison); }
		void UnitShouldDimFlag(IUnit& unit, bool dim) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitShouldDimFlag(p.get(), dim); }
		void UnitVisibility(IUnit& unit, bool visible, bool changeInvisibility, float blendTime)
		{
			CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit);
			Legacy::exe()->GameplayUnitVisibility(p.get(), visible, changeInvisibility, blendTime);
		}
		void UnitResetAnimationState(IUnit& unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitResetAnimationState(p.get()); }

		// Combat
		vp_uint32 UnitCombat(const CombatInfo& info)
		{
			CvInterfacePtr<ICvCombatInfo1> pDllCombatInfo(new CvDllCombatInfo(info));
			return Legacy::exe()->GameplayUnitCombat(pDllCombatInfo.get());
		}
		vp_uint32 CityCombat(const CombatInfo& info)
		{
			CvInterfacePtr<ICvCombatInfo1> pDllCombatInfo(new CvDllCombatInfo(info));
			return Legacy::exe()->GameplayCityCombat(pDllCombatInfo.get());
		}

		// Cities
		void CityCreated(ICity& city, vp_int32 currentEra)
		{
			CvInterfacePtr<ICvCity1> p = Legacy::wrap(city);
			Legacy::exe()->GameplayCityCreated(p.get(), (EraTypes)currentEra);
		}
		void CityDestroyed(ICity& city, vp_int32 newOwner)
		{
			CvInterfacePtr<ICvCity1> p = Legacy::wrap(city);
			Legacy::exe()->GameplayCityDestroyed(p.get(), (PlayerTypes)newOwner);
		}
		void CityCaptured(ICity& city, vp_int32 newOwner)
		{
			CvInterfacePtr<ICvCity1> p = Legacy::wrap(city);
			Legacy::exe()->GameplayCityCaptured(p.get(), (PlayerTypes)newOwner);
		}
		void CitySetDamage(ICity& city, vp_int32 damage, vp_int32 previousDamage)
		{
			CvInterfacePtr<ICvCity1> p = Legacy::wrap(city);
			Legacy::exe()->GameplayCitySetDamage(p.get(), damage, previousDamage);
		}
		void CityPopulationChanged(ICity& city, vp_int32 newPopulation)
		{
			CvInterfacePtr<ICvCity1> p = Legacy::wrap(city);
			Legacy::exe()->GameplayCityPopulationChanged(p.get(), newPopulation);
		}

		// Plots and map
		void PlotStateChange(IPlot& plot, vp_int32 revealedResource, vp_int32 revealedImprovement, vp_int32 revealedImprovementState,
			vp_int32 revealedRoute, vp_int32 routeState)
		{
			CvInterfacePtr<ICvPlot1> p = Legacy::wrap(plot);
			Legacy::exe()->GameplayPlotStateChange(p.get(), (ResourceTypes)revealedResource, (ImprovementTypes)revealedImprovement,
				revealedImprovementState, (RouteTypes)revealedRoute, routeState);
		}
		void FeatureChanged(IPlot& plot, vp_int32 newFeature)
		{
			CvInterfacePtr<ICvPlot1> p = Legacy::wrap(plot);
			Legacy::exe()->GameplayFeatureChanged(p.get(), (FeatureTypes)newFeature);
		}
		void YieldMightHaveChanged(IPlot& plot) { CvInterfacePtr<ICvPlot1> p = Legacy::wrap(plot); Legacy::exe()->GameplayYieldMightHaveChanged(p.get()); }
		void NaturalWonderRevealed(IPlot& plot) { CvInterfacePtr<ICvPlot1> p = Legacy::wrap(plot); Legacy::exe()->GameplayNaturalWonderRevealed(p.get()); }
		void WallCreated(IPlot& plot) { CvInterfacePtr<ICvPlot1> p = Legacy::wrap(plot); Legacy::exe()->GameplayWallCreated(p.get()); }
		void DoFX(vp_int32 plot, vp_int32 fxType) { CvInterfacePtr<ICvPlot1> p = Legacy::wrapPlot(plot); Legacy::exe()->GameplayDoFX(p.get(), fxType); }
		void FOWChanged(vp_int32 x, vp_int32 y, vp_int32 fowType, bool setAll) { Legacy::exe()->GameplayFOWChanged(x, y, fowType, setAll); }
		void WorldAnchor(vp_int32 anchor, bool add, vp_int32 x, vp_int32 y, vp_int32 data1)
		{
			Legacy::exe()->GameplayWorldAnchor((GenericWorldAnchorTypes)anchor, add, x, y, data1);
		}
		void BridgeChanged(bool bridge, vp_uint8 newBridgeStyle) { Legacy::exe()->GameplayBridgeChanged(bridge, newBridgeStyle); }

		// Wonders and spaceship
		void WonderCreated(vp_int32 player, IPlot& plot, vp_int32 building, vp_int32 state)
		{
			CvInterfacePtr<ICvPlot1> p = Legacy::wrap(plot);
			Legacy::exe()->GameplayWonderCreated((PlayerTypes)player, p.get(), (BuildingTypes)building, state);
		}
		void SpaceshipCreated(IPlot& plot, vp_int32 state) { CvInterfacePtr<ICvPlot1> p = Legacy::wrap(plot); Legacy::exe()->GameplaySpaceshipCreated(p.get(), state); }
		void SpaceshipEdited(IPlot& plot, vp_int32 state) { CvInterfacePtr<ICvPlot1> p = Legacy::wrap(plot); Legacy::exe()->GameplaySpaceshipEdited(p.get(), state); }
		void SpaceshipRemoved(IPlot& plot) { CvInterfacePtr<ICvPlot1> p = Legacy::wrap(plot); Legacy::exe()->GameplaySpaceshipRemoved(p.get()); }

		// Trade route overlay (the exe's TradeVisuals, which take the path as coordinates)
		void TradeRouteOverlayAdd(vp_int32 route, vp_int32 player, vp_int32 connectionType, const ConstArray<vp_int32>& plots)
		{
			std::vector<int> x(plots.count + 1), y(plots.count + 1); // + 1: never empty, so &x[0] is valid
			int nPlots = 0;
			for (vp_uint32 i = 0; i < plots.count; ++i)
			{
				if (const IPlot* pPlot = Legacy::map()->getPlot(plots[i]))
				{
					x[nPlots] = pPlot->getX();
					y[nPlots] = pPlot->getY();
					++nPlots;
				}
			}
			Legacy::exe()->TradeVisuals_NewRoute(route, player, (TradeConnectionType)connectionType, nPlots, &x[0], &y[0]);
		}
		void TradeRouteOverlaySetDirection(vp_int32 route, bool forwards) { Legacy::exe()->TradeVisuals_UpdateRouteDirection(route, forwards); }
		void TradeRouteOverlayRemove(vp_int32 route, vp_int32 player) { Legacy::exe()->TradeVisuals_DestroyRoute(route, player); }
		void TradeRouteOverlayHighlight(vp_int32 route) { Legacy::exe()->TradeVisuals_ActivatePopupRoute(route); }
		void TradeRouteOverlayClearHighlight() { Legacy::exe()->TradeVisuals_DeactivatePopupRoute(); }

		// Players, teams and the game
		void EraChanged(vp_int32 player, vp_int32 newEra) { Legacy::exe()->GameplayEraChanged((PlayerTypes)player, (EraTypes)newEra); }
		void TechAcquired(vp_int32 team, vp_int32 tech) { Legacy::exe()->GameplayTechAcquired((TeamTypes)team, (TechTypes)tech); }
		void MetTeam(vp_int32 myTeam, vp_int32 theirTeam) { Legacy::exe()->GameplayMetTeam((TeamTypes)myTeam, (TeamTypes)theirTeam); }
		void WarStateChanged(vp_int32 team1, vp_int32 team2, bool war) { Legacy::exe()->GameplayWarStateChanged((TeamTypes)team1, (TeamTypes)team2, war); }
		void GoldenAgeStarted() { Legacy::exe()->GameplayGoldenAgeStarted(); }
		void GoldenAgeEnded() { Legacy::exe()->GameplayGoldenAgeEnded(); }
		void TurnChanged(vp_int32 newTurn) { Legacy::exe()->GameplayTurnChanged(newTurn); }
		void ActivePlayerChanged(vp_int32 newPlayer) { Legacy::exe()->GameplayActivePlayerChanged((PlayerTypes)newPlayer); }
	};
}

IEngineGameplayEvents* legacyGameplayEvents()
{
	static LegacyGameplayEvents s_gameplayEvents; // function-local: constructed on the first query, also during static init
	return &s_gameplayEvents;
}
