#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
#include "LegacyExe.h"
#include <FireWorks/FFastVector.h>
#include "LegacyServices.h"
#include "LegacyObjects.h"
#include "Legacy/CvDll/CvDllCombatInfo.h"

using VpInterface::int32;
using VpInterface::uint32;
using VpInterface::uint8;

// The exe's plot index list. Declared (incomplete) in ICvDLLUtility.h, defined only here. Derives from the vector
// without adding anything, so a reference to it is a reference to the FFastVector the exe expects.
class CvPlotIndexVector : public FFastVector<int, true, c_eMPoolTypeGame>
{
};

namespace
{
	//! A CombatInfo as the gamecore's CvCombatInfo, which the exe reads through CvDllCombatInfo. Sets the members
	//! directly: the setters for units and cities would fire the BattleJoined script event a second time.
	class LegacyCombatInfo : public CvCombatInfo
	{
	public:
		explicit LegacyCombatInfo(const CombatInfo& info)
		{
			for (int i = 0; i < BATTLE_UNIT_COUNT && i < CombatInfo::SIDE_COUNT; ++i)
			{
				m_pUnits[i] = Legacy::unit(info.units[i]);
				m_pCities[i] = Legacy::city(info.cities[i]);
				m_iDamageInflicted[i] = info.damageInflicted[i];
				m_iFinalDamage[i] = info.finalDamage[i];
			}
			m_pTargetPlot = Legacy::plot(info.plot);
			m_iNuclearDamageLevel = info.nuclearDamageLevel;
			m_bAttackerAdvances = info.attackerAdvances;
			m_bVisualize = info.visualize;
			m_bDefenderRetaliates = info.defenderRetaliates;
			m_bAttackIsRanged = info.attackIsRanged;
			m_bAttackIsBombingMission = info.attackIsBombingMission;
			m_bAttackIsAirSweep = info.attackIsAirSweep;
			m_bDefenderCaptured = info.defenderCaptured;

			m_iDamageMemberCount = 0;
			for (uint32 i = 0; i < info.damageMembers.count && m_iDamageMemberCount < MAX_DAMAGE_MEMBER_COUNT; ++i)
			{
				const CombatMember& member = info.damageMembers[i];
				CvCombatMemberEntry& entry = m_kDamageMembers[m_iDamageMemberCount];
				if (CvUnit* pUnit = Legacy::unit(member.unit))
				{
					entry.SetPlayer(pUnit->getOwner());
					entry.SetID(pUnit->GetID(), CvCombatMemberEntry::MEMBER_UNIT);
				}
				else if (CvCity* pCity = Legacy::city(member.city))
				{
					entry.SetPlayer(pCity->getOwner());
					entry.SetID(pCity->GetID(), CvCombatMemberEntry::MEMBER_CITY);
				}
				else
					continue; // gone: the exe would find nothing to show
				entry.SetCombatType((UnitCombatTypes)member.combatType);
				entry.SetEra((EraTypes)member.era);
				entry.SetWeaponType(member.weaponType);
				entry.SetWeaponOption(member.weaponOption);
				entry.SetDamage(member.damage);
				entry.SetFinalDamage(member.finalDamage);
				entry.SetMaxHitPoints(member.maxHitPoints);
				entry.SetPlot(member.x, member.y);
				++m_iDamageMemberCount;
			}
		}
	};

	struct LegacyGameplayEvents : IEngineGameplayEvents
	{
		bool isPresent() { return true; }

		// Units
		void unitCreated(UnitHandle unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitCreated(p.get()); }
		void unitDestroyed(UnitHandle unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitDestroyed(p.get()); }
		void unitDestroyedInCombat(UnitHandle unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitDestroyedInCombat(p.get()); }
		void unitMoved(UnitHandle unit, const ConstArray<int32>& plots)
		{
			CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit);
			CvPlotIndexVector kPlotArray;
			kPlotArray.reserve(plots.count);
			for (uint32 i = 0; i < plots.count; ++i)
				kPlotArray.push_back(plots[i]);
			Legacy::exe()->GameplayUnitMoved(p.get(), kPlotArray);
		}
		void unitTeleported(UnitHandle unit, int32 plot)
		{
			CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit);
			CvInterfacePtr<ICvPlot1> pPlot = Legacy::wrapPlot(plot);
			Legacy::exe()->GameplayUnitTeleported(p.get(), pPlot.get());
		}
		void unitRebased(UnitHandle unit, int32 oldPlot, int32 plot)
		{
			CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit);
			CvInterfacePtr<ICvPlot1> pOldPlot = Legacy::wrapPlot(oldPlot);
			CvInterfacePtr<ICvPlot1> pPlot = Legacy::wrapPlot(plot);
			Legacy::exe()->GameplayUnitRebased(p.get(), pOldPlot.get(), pPlot.get());
		}
		void unitParadrop(UnitHandle unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitParadrop(p.get()); }
		void unitActivate(UnitHandle unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitActivate(p.get()); }
		void unitMissionEnd(UnitHandle unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitMissionEnd(p.get()); }
		void unitSetDamage(UnitHandle unit, int32 damage, int32 previousDamage)
		{
			CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit);
			Legacy::exe()->GameplayUnitSetDamage(p.get(), damage, previousDamage);
		}
		void unitFortify(UnitHandle unit, bool fortify) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitFortify(p.get(), fortify); }
		void unitWork(UnitHandle unit, int32 workType) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitWork(p.get(), workType); }
		void unitEmbark(UnitHandle unit, bool embark) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitEmbark(p.get(), embark); }
		void unitGarrison(UnitHandle unit, bool garrison) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitGarrison(p.get(), garrison); }
		void unitShouldDimFlag(UnitHandle unit, bool dim) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitShouldDimFlag(p.get(), dim); }
		void unitVisibility(UnitHandle unit, bool visible, bool changeInvisibility, float blendTime)
		{
			CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit);
			Legacy::exe()->GameplayUnitVisibility(p.get(), visible, changeInvisibility, blendTime);
		}
		void unitResetAnimationState(UnitHandle unit) { CvInterfacePtr<ICvUnit1> p = Legacy::wrap(unit); Legacy::exe()->GameplayUnitResetAnimationState(p.get()); }

		// Combat
		uint32 unitCombat(const CombatInfo& info)
		{
			LegacyCombatInfo kCombatInfo(info);
			CvInterfacePtr<ICvCombatInfo1> pDllCombatInfo(new CvDllCombatInfo(&kCombatInfo));
			return Legacy::exe()->GameplayUnitCombat(pDllCombatInfo.get());
		}
		uint32 cityCombat(const CombatInfo& info)
		{
			LegacyCombatInfo kCombatInfo(info);
			CvInterfacePtr<ICvCombatInfo1> pDllCombatInfo(new CvDllCombatInfo(&kCombatInfo));
			return Legacy::exe()->GameplayCityCombat(pDllCombatInfo.get());
		}

		// Cities
		void cityCreated(CityHandle city, int32 currentEra)
		{
			CvInterfacePtr<ICvCity1> p = Legacy::wrap(city);
			Legacy::exe()->GameplayCityCreated(p.get(), (EraTypes)currentEra);
		}
		void cityDestroyed(CityHandle city, int32 newOwner)
		{
			CvInterfacePtr<ICvCity1> p = Legacy::wrap(city);
			Legacy::exe()->GameplayCityDestroyed(p.get(), (PlayerTypes)newOwner);
		}
		void cityCaptured(CityHandle city, int32 newOwner)
		{
			CvInterfacePtr<ICvCity1> p = Legacy::wrap(city);
			Legacy::exe()->GameplayCityCaptured(p.get(), (PlayerTypes)newOwner);
		}
		void citySetDamage(CityHandle city, int32 damage, int32 previousDamage)
		{
			CvInterfacePtr<ICvCity1> p = Legacy::wrap(city);
			Legacy::exe()->GameplayCitySetDamage(p.get(), damage, previousDamage);
		}
		void cityPopulationChanged(CityHandle city, int32 newPopulation)
		{
			CvInterfacePtr<ICvCity1> p = Legacy::wrap(city);
			Legacy::exe()->GameplayCityPopulationChanged(p.get(), newPopulation);
		}

		// Plots and map
		void plotStateChange(int32 plot, int32 revealedResource, int32 revealedImprovement, int32 revealedImprovementState,
			int32 revealedRoute, int32 routeState)
		{
			CvInterfacePtr<ICvPlot1> p = Legacy::wrapPlot(plot);
			Legacy::exe()->GameplayPlotStateChange(p.get(), (ResourceTypes)revealedResource, (ImprovementTypes)revealedImprovement,
				revealedImprovementState, (RouteTypes)revealedRoute, routeState);
		}
		void featureChanged(int32 plot, int32 newFeature)
		{
			CvInterfacePtr<ICvPlot1> p = Legacy::wrapPlot(plot);
			Legacy::exe()->GameplayFeatureChanged(p.get(), (FeatureTypes)newFeature);
		}
		void yieldMightHaveChanged(int32 plot) { CvInterfacePtr<ICvPlot1> p = Legacy::wrapPlot(plot); Legacy::exe()->GameplayYieldMightHaveChanged(p.get()); }
		void naturalWonderRevealed(int32 plot) { CvInterfacePtr<ICvPlot1> p = Legacy::wrapPlot(plot); Legacy::exe()->GameplayNaturalWonderRevealed(p.get()); }
		void wallCreated(int32 plot) { CvInterfacePtr<ICvPlot1> p = Legacy::wrapPlot(plot); Legacy::exe()->GameplayWallCreated(p.get()); }
		void doFX(int32 plot, int32 fxType) { CvInterfacePtr<ICvPlot1> p = Legacy::wrapPlot(plot); Legacy::exe()->GameplayDoFX(p.get(), fxType); }
		void fowChanged(int32 x, int32 y, int32 fowType, bool setAll) { Legacy::exe()->GameplayFOWChanged(x, y, fowType, setAll); }
		void worldAnchor(int32 anchor, bool add, int32 x, int32 y, int32 data1)
		{
			Legacy::exe()->GameplayWorldAnchor((GenericWorldAnchorTypes)anchor, add, x, y, data1);
		}
		void bridgeChanged(bool bridge, uint8 newBridgeStyle) { Legacy::exe()->GameplayBridgeChanged(bridge, newBridgeStyle); }

		// Wonders and spaceship
		void wonderCreated(int32 player, int32 plot, int32 building, int32 state)
		{
			CvInterfacePtr<ICvPlot1> p = Legacy::wrapPlot(plot);
			Legacy::exe()->GameplayWonderCreated((PlayerTypes)player, p.get(), (BuildingTypes)building, state);
		}
		void spaceshipCreated(int32 plot, int32 state) { CvInterfacePtr<ICvPlot1> p = Legacy::wrapPlot(plot); Legacy::exe()->GameplaySpaceshipCreated(p.get(), state); }
		void spaceshipEdited(int32 plot, int32 state) { CvInterfacePtr<ICvPlot1> p = Legacy::wrapPlot(plot); Legacy::exe()->GameplaySpaceshipEdited(p.get(), state); }
		void spaceshipRemoved(int32 plot) { CvInterfacePtr<ICvPlot1> p = Legacy::wrapPlot(plot); Legacy::exe()->GameplaySpaceshipRemoved(p.get()); }

		// Trade route overlay (the exe's TradeVisuals, which take the path as coordinates)
		void tradeRouteOverlayAdd(int32 route, int32 player, int32 connectionType, const ConstArray<int32>& plots)
		{
			const CvMap& kMap = GC.getMap();
			std::vector<int> x(plots.count + 1), y(plots.count + 1); // + 1: never empty, so &x[0] is valid
			int nPlots = 0;
			for (uint32 i = 0; i < plots.count; ++i)
			{
				if (const CvPlot* pPlot = kMap.plotByIndex(plots[i]))
				{
					x[nPlots] = pPlot->getX();
					y[nPlots] = pPlot->getY();
					++nPlots;
				}
			}
			Legacy::exe()->TradeVisuals_NewRoute(route, player, (TradeConnectionType)connectionType, nPlots, &x[0], &y[0]);
		}
		void tradeRouteOverlaySetDirection(int32 route, bool forwards) { Legacy::exe()->TradeVisuals_UpdateRouteDirection(route, forwards); }
		void tradeRouteOverlayRemove(int32 route, int32 player) { Legacy::exe()->TradeVisuals_DestroyRoute(route, player); }
		void tradeRouteOverlayHighlight(int32 route) { Legacy::exe()->TradeVisuals_ActivatePopupRoute(route); }
		void tradeRouteOverlayClearHighlight() { Legacy::exe()->TradeVisuals_DeactivatePopupRoute(); }

		// Players, teams and the game
		void eraChanged(int32 player, int32 newEra) { Legacy::exe()->GameplayEraChanged((PlayerTypes)player, (EraTypes)newEra); }
		void techAcquired(int32 team, int32 tech) { Legacy::exe()->GameplayTechAcquired((TeamTypes)team, (TechTypes)tech); }
		void metTeam(int32 myTeam, int32 theirTeam) { Legacy::exe()->GameplayMetTeam((TeamTypes)myTeam, (TeamTypes)theirTeam); }
		void warStateChanged(int32 team1, int32 team2, bool war) { Legacy::exe()->GameplayWarStateChanged((TeamTypes)team1, (TeamTypes)team2, war); }
		void goldenAgeStarted() { Legacy::exe()->GameplayGoldenAgeStarted(); }
		void goldenAgeEnded() { Legacy::exe()->GameplayGoldenAgeEnded(); }
		void turnChanged(int32 newTurn) { Legacy::exe()->GameplayTurnChanged(newTurn); }
		void activePlayerChanged(int32 newPlayer) { Legacy::exe()->GameplayActivePlayerChanged((PlayerTypes)newPlayer); }
	};
}

IEngineGameplayEvents* legacyGameplayEvents()
{
	static LegacyGameplayEvents s_gameplayEvents; // function-local: constructed on the first query, also during static init
	return &s_gameplayEvents;
}
