#pragma once
#ifndef INCLUDED_VP_SCRIPTING_EVENT_LIST
#define INCLUDED_VP_SCRIPTING_EVENT_LIST

// Every script event the gamecore fires (see VPScriptingEvents.h for the macros, argument types and results).
//  - The order of the declarations is the order of the ids. Appending is fine anywhere: ids are never stored.
//  - The names are the script-visible names; do not rename an event or change its arguments, since mods listen to it.
//  - Argument names are the names scripts see (playerID, cityID, ...). An object argument (CvCity, ...) arrives as its
//    id, so it is named like one.
//  - A _Vanilla variant fires the same script event with the signature the base game used. It is fired where the
//    MOD_EVENTS_* option of the extended signature is off.

struct ScriptingEventList
{
	// Object UIDs (Lua/CvScriptingUID.cpp)
	SCRIPT_HOOK_0(INVALIDATE_OBJECT_SYNC)

	// Battles (MOD_EVENTS_BATTLES, the BATTLE_* macros of CustomMods.h). The combatant of BattleJoined is a unit or a
	// city.
	SCRIPT_HOOK_0(BattleFinished)
	SCRIPT_HOOK_3(BattleStarted, BattleTypeTypes, battleType, int, x, int, y)
	SCRIPT_HOOK_4(BattleJoined, PlayerTypes, playerID, int, combatantID, BattleUnitTypes, role, bool, isCity)

	// CvBarbarians.cpp
	SCRIPT_EVENT_2(TestAll, true, BarbariansCampCanSpawnUnit, int, plotX, int, plotY)
	SCRIPT_HOOK_3(BarbariansCampCleared, int, plotX, int, plotY, PlayerTypes, playerID)
	SCRIPT_EVENT_2(TestAll, true, BarbariansCanFoundCamp, int, plotX, int, plotY)
	SCRIPT_HOOK_3(BarbariansSpawnedUnit, int, plotX, int, plotY, UnitTypes, unitType)
	SCRIPT_EVENT_3(Accumulate, -1, BarbariansCampGetSpawnUnit, int, plotX, int, plotY, UnitTypes, prefUnitType)

	// CvBeliefClasses.cpp
	SCRIPT_HOOK_6(UnitCaptured, PlayerTypes, byPlayerID, int, byUnitID, PlayerTypes, capturedPlayerID,
		CvUnit, capturedUnitID, bool, isKilled, int, reason)

	// CvBuildingClasses.cpp
	SCRIPT_EVENT_2(TestAll, true, CityBuildingsIsBuildingSellable, PlayerTypes, playerID, int, buildingType)

	// CvCity.cpp
	SCRIPT_HOOK_5(CityTrained, PlayerTypes, playerID, CvCity, cityID, CvUnit, unitID, bool, isGold, bool, isFaithOrCulture)
	SCRIPT_EVENT_3(TestAll, true, CityCanTrain, PlayerTypes, playerID, CvCity, cityID, UnitTypes, unitType)
	SCRIPT_EVENT_2(Accumulate, 0, GetBombardRange, PlayerTypes, playerID, CvCity, cityID)
	SCRIPT_HOOK_3(CapitalChanged, PlayerTypes, playerID, CvCity, newCapitalID, int, oldCapitalID)
	SCRIPT_EVENT_3(TestAll, true, CityEventCanTake, PlayerTypes, playerID, CvCity, cityID, CityEventTypes, eventType)
	SCRIPT_HOOK_3(CityEventActivated, PlayerTypes, playerID, CvCity, cityID, CityEventTypes, chosenEventType)
	SCRIPT_EVENT_3(TestAll, false, OverrideAICityEvent, PlayerTypes, playerID, CvCity, cityID,
		CityEventTypes, chosenEventType)
	SCRIPT_EVENT_3(TestAll, true, CityEventCanActivate, PlayerTypes, playerID, CvCity, cityID, CityEventTypes, eventType)
	SCRIPT_EVENT_3(TestAll, true, CityEventChoiceCanTake, PlayerTypes, playerID, CvCity, cityID,
		CityEventChoiceTypes, chosenEventChoiceType)
	SCRIPT_HOOK_3(CityEventChoiceEnded, PlayerTypes, playerID, CvCity, cityID,
		CityEventChoiceTypes, chosenEventChoiceType)
	SCRIPT_HOOK_3(CityEventChoiceActivated, PlayerTypes, playerID, CvCity, cityID, CityEventChoiceTypes, eventChoiceType)
	SCRIPT_HOOK_3(EventUnitCreated, PlayerTypes, playerID, int, eventChoiceType, CvUnit, unitID)
	SCRIPT_EVENT_3(TestAll, true, CityCanConstruct, PlayerTypes, playerID, CvCity, cityID, BuildingTypes, buildingType)
	SCRIPT_EVENT_3(TestAll, true, CityCanCreate, PlayerTypes, playerID, CvCity, cityID, ProjectTypes, projectType)
	SCRIPT_EVENT_3(TestAll, true, CityCanMaintain, PlayerTypes, playerID, CvCity, cityID, ProcessTypes, processType)
	SCRIPT_HOOK_4(CityEndsWLTKD, PlayerTypes, playerID, int, x, int, y, int, change)
	SCRIPT_HOOK_4(CityInvestedBuilding, PlayerTypes, playerID, CvCity, cityID, BuildingClassTypes, buildingClassType,
		int, isInvested)
	SCRIPT_HOOK_4(CityInvestedUnit, PlayerTypes, playerID, CvCity, cityID, UnitClassTypes, unitClassType,
		int, isInvested)
	SCRIPT_HOOK_4(SetPopulation, int, x, int, y, int, oldPopulation, int, newPopulation)
	SCRIPT_HOOK_6(CityBoughtPlot, PlayerTypes, playerID, CvCity, cityID, int, plotX, int, plotY, bool, isGold,
		bool, isCulture)
	SCRIPT_EVENT_2(TestAny, false, CityCanAirlift, PlayerTypes, playerID, CvCity, cityID)
	SCRIPT_EVENT_2(TestAny, false, CityCanSealift, PlayerTypes, playerID, CvCity, cityID)
	SCRIPT_HOOK_2(CityPuppeted, PlayerTypes, playerID, CvCity, cityID)
	SCRIPT_HOOK_4(CityBeginsWLTKD, PlayerTypes, playerID, int, x, int, y, int, change)
	SCRIPT_HOOK_4(CityExtendsWLTKD, PlayerTypes, playerID, int, x, int, y, int, change)
	SCRIPT_EVENT_4(TestAll, true, CityCanBuyPlot, PlayerTypes, playerID, CvCity, cityID, int, plotX, int, plotY)
	SCRIPT_EVENT_2(TestAll, true, CityCanBuyAnyPlot, PlayerTypes, playerID, CvCity, cityID)
	SCRIPT_EVENT_4(TestAll, true, CityCanAcquirePlot, PlayerTypes, playerID, CvCity, cityID, int, plotX, int, plotY)
	SCRIPT_HOOK_5(CityConstructed, PlayerTypes, playerID, CvCity, cityID, BuildingTypes, building, bool, isGold,
		bool, isFaith)
	SCRIPT_HOOK_5(CityCreated, PlayerTypes, playerID, CvCity, cityID, ProjectTypes, project, bool, isGold, bool, isFaith)
	SCRIPT_HOOK_3(CityProjectComplete, PlayerTypes, playerID, CvCity, cityID, ProjectTypes, projectType)
	SCRIPT_HOOK_4(ProvinceLevelChanged, PlayerTypes, playerID, CvCity, cityID, int, oldLevel, int, newLevel)
	SCRIPT_HOOK_4(LoyaltyStateChanged, PlayerTypes, playerID, CvCity, cityID, int, oldLoyalty, int, loyalty)

	// CvCityAI.cpp
	SCRIPT_EVENT_3(TestAll, false, OverrideAICityEventChoice, PlayerTypes, playerID, CvCity, cityID,
		CityEventTypes, chosenEventType)

	// CvCityCitizens.cpp
	SCRIPT_HOOK_5(CityPrepared, PlayerTypes, playerID, CvCity, cityID, SpecialistTypes, specialistType, int, gppChange,
		int, gpThreshold)

	// CvCityConnections.cpp
	SCRIPT_EVENT_2(TestAny, false, CityConnections, PlayerTypes, playerID, bool, isDirect)
	SCRIPT_EVENT_6(TestAny, false, CityConnected, PlayerTypes, playerID, int, cityX, int, cityY, int, toCityX,
		int, toCityY, bool, isDirect)

	// CvCityStrategyAI.cpp
	SCRIPT_EVENT_3(TestAll, true, CityStrategyCanActivate, int, cityStrategyType, PlayerTypes, playerID, CvCity, cityID)

	// CvContractClasses.cpp
	SCRIPT_EVENT_2(Accumulate, -1, GetContractDuration, PlayerTypes, playerID, ContractTypes, contractType)
	SCRIPT_EVENT_2(Accumulate, -1, GetContractMaintenance, PlayerTypes, playerID, ContractTypes, contractType)
	SCRIPT_HOOK_4(ContractStarted, PlayerTypes, playerID, ContractTypes, contractType, int, turns, int, maintenance)
	SCRIPT_EVENT_2(Accumulate, 0, GetNumContractUnit, ContractTypes, contractType, UnitTypes, unitType)
	SCRIPT_HOOK_0(ContractsRefreshed)
	SCRIPT_HOOK_2(ContractEnded, PlayerTypes, holderID, ContractTypes, contractType)

	// CvDealClasses.cpp
	SCRIPT_EVENT_2(TestAll, true, IsAbleToMakePeace, PlayerTypes, playerID, TeamTypes, againstTeamID)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanMakePeace, PlayerTypes, playerID, TeamTypes, againstTeamID)
	SCRIPT_EVENT_2(TestAll, true, CanMakeVassal, TeamTypes, toTeamID, TeamTypes, fromTeamID)

	// CvDiplomacyAI.cpp
	SCRIPT_EVENT_2(Accumulate, 0, AiFlatApproachChange, PlayerTypes, playerID, int, approach)
	SCRIPT_EVENT_2(Accumulate, 0, AiPercentApproachMod, PlayerTypes, playerID, int, approach)
	SCRIPT_EVENT_3(Accumulate, 0, GetDiploModifier, int, diploModifierType, PlayerTypes, fromPlayerID,
		PlayerTypes, toPlayerID)
	SCRIPT_EVENT_2(Accumulate, 0, GetScenarioDiploModifier1, PlayerTypes, playerID, PlayerTypes, otherPlayerID)
	SCRIPT_EVENT_2(Accumulate, 0, GetScenarioDiploModifier2, PlayerTypes, playerID, PlayerTypes, otherPlayerID)
	SCRIPT_EVENT_2(Accumulate, 0, GetScenarioDiploModifier3, PlayerTypes, playerID, PlayerTypes, otherPlayerID)

	// Interface/VPCoreNetwork.cpp
	SCRIPT_HOOK_3(CitySoldBuilding, PlayerTypes, playerID, int, cityID, BuildingTypes, building)

	// CvEconomicAI.cpp
	SCRIPT_EVENT_2(TestAll, true, EconomicStrategyCanActivate, int, economicStrategyType, PlayerTypes, playerID)

	// CvEspionageClasses.cpp
	SCRIPT_HOOK_5(EspionageState, int, playerID, int, spyID, int, state, int, x, int, y)
	SCRIPT_EVENT_3(TestAll, true, EspionageCanMoveSpyTo, PlayerTypes, playerID, PlayerTypes, cityOwnerID, CvCity, cityID)
	SCRIPT_EVENT_3(TestAll, true, EspionageCanStageCoup, PlayerTypes, playerID, PlayerTypes, cityOwnerID, CvCity, cityID)
	SCRIPT_HOOK_7(EspionageNotificationData, int, cityX, int, cityY, PlayerTypes, attackingPlayerID,
		PlayerTypes, playerID, int, spyResult, TechTypes, stolenTechType, int, amountStolen)
	SCRIPT_HOOK_5(EspionageResult, int, playerID, int, spyID, int, result, int, x, int, y)

	// CvGame.cpp
	SCRIPT_HOOK_2(TerraformingMap, TerraformingEventTypes, eventType, int, isLoad)
	SCRIPT_HOOK_0(GameCoreUpdateBegin)
	SCRIPT_HOOK_0(GameCoreUpdateEnd)
	SCRIPT_HOOK_1(TurnComplete, PlayerTypes, playerID)
	SCRIPT_HOOK_5(PushingMissionTo, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY, int, data2)
	SCRIPT_HOOK_4(UiDiploEvent, FromUIDiploEventTypes, eventType, PlayerTypes, aiPlayerID, int, arg1, int, arg2)
	SCRIPT_HOOK_0(GameCoreTestVictory)
	SCRIPT_HOOK_0(GameSave)

	// CvGameCoreStructs.cpp
	SCRIPT_EVENT_2(Accumulate, 0, BattleDamageDelta, BattleUnitTypes, role, int, baseDamage)

	// CvHomelandAI.cpp
	SCRIPT_EVENT_2(TestAny, false, UnitGetSpecialExploreTarget, PlayerTypes, playerID, CvUnit, unitID)

	// CvMilitaryAI.cpp
	SCRIPT_EVENT_2(TestAll, true, MilitaryStrategyCanActivate, int, militaryStrategyType, PlayerTypes, playerID)

	// CvMinorCivAI.cpp
	SCRIPT_HOOK_8(MinorGift, PlayerTypes, minorPlayerID, PlayerTypes, majorPlayerID, int, giftData, int, friendshipBoost,
		int, unusedValue, bool, isFirstMajorCiv, bool, unusedFlag, const char*, txtKeySuffix)
	SCRIPT_HOOK_3(SetAlly, PlayerTypes, playerID, PlayerTypes, oldAllyID, PlayerTypes, newAllyID)
	SCRIPT_HOOK_5(MinorFriendsChanged, PlayerTypes, minorID, PlayerTypes, majorID, bool, isFriend, int, oldFriendship,
		int, newFriendship)
	SCRIPT_HOOK_5(MinorAlliesChanged, PlayerTypes, minorID, PlayerTypes, majorID, bool, isAlly, int, oldFriendship,
		int, newFriendship)
	SCRIPT_HOOK_2(PlayerProtected, PlayerTypes, playerID, PlayerTypes, minorID)
	SCRIPT_HOOK_3(PlayerRevoked, PlayerTypes, playerID, PlayerTypes, minorID, bool, isPledgeNowBroken)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanProtect, PlayerTypes, playerID, PlayerTypes, minorID)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanRevoke, PlayerTypes, playerID, PlayerTypes, minorID)
	SCRIPT_HOOK_3(MinorGiftUnit, PlayerTypes, playerID, PlayerTypes, majorID, UnitTypes, unitType)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanBuyOut, PlayerTypes, playerID, PlayerTypes, minorID)
	SCRIPT_HOOK_2(PlayerBoughtOut, PlayerTypes, playerID, PlayerTypes, minorID)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanBullyGold, PlayerTypes, playerID, PlayerTypes, minorID)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanBullyUnit, PlayerTypes, playerID, PlayerTypes, minorID)
	SCRIPT_HOOK_7(PlayerBullied, PlayerTypes, bullyID, PlayerTypes, minorID, int, gold, int, unitType, int, plotX,
		int, plotY, int, yieldType)
	SCRIPT_HOOK_5(ElectionResultSuccess, int, playerID, int, spyID, int, value, int, x, int, y)
	SCRIPT_HOOK_5(ElectionResultFailure, int, playerID, int, spyID, int, diminishAmount, int, x, int, y)
	SCRIPT_HOOK_6(PlayerGifted, PlayerTypes, playerID, PlayerTypes, minorID, int, gold, int, unitType, int, plotX,
		int, plotY)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanGiftImprovement, PlayerTypes, playerID, PlayerTypes, minorID)

	// CvPlayer.cpp
	SCRIPT_EVENT_2(TestAny, false, PlayerCanRaze, PlayerTypes, playerID, CvCity, cityID)
	SCRIPT_EVENT_2(TestAll, false, OverrideAIEvent, PlayerTypes, playerID, EventTypes, eventType)
	SCRIPT_HOOK_9(CityCaptureComplete, PlayerTypes, oldOwnerID, bool, isCapital, int, x, int, y, PlayerTypes, newOwnerID,
		int, population, bool, isConquest, int, greatWorksCount, int, capturedGreatWorksCount)
	SCRIPT_EVENT_4(TestAll, true, ConquerorValidBuilding, PlayerTypes, playerID, CvCity, cityID,
		PlayerTypes, conquerorID, BuildingTypes, buildingType)
	SCRIPT_EVENT_2(TestAll, true, EventCanTake, PlayerTypes, playerID, EventTypes, eventType)
	SCRIPT_EVENT_2(TestAll, true, EventCanActivate, PlayerTypes, playerID, EventTypes, eventType)
	SCRIPT_EVENT_2(TestAll, true, EventChoiceCanTake, PlayerTypes, playerID, EventChoiceTypes, chosenEventChoiceType)
	SCRIPT_HOOK_2(EventActivated, PlayerTypes, playerID, EventTypes, chosenEventType)
	SCRIPT_HOOK_2(EventChoiceEnded, PlayerTypes, playerID, EventChoiceTypes, chosenEventChoiceType)
	SCRIPT_HOOK_2(EventChoiceActivated, PlayerTypes, playerID, EventChoiceTypes, eventChoiceType)
	SCRIPT_HOOK_3(PlayerLiberated, PlayerTypes, playerID, PlayerTypes, otherPlayerID, CvCity, cityID)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanLiberate, PlayerTypes, playerID, PlayerTypes, otherPlayerID)
	SCRIPT_HOOK_1(PlayerDoTurn, PlayerTypes, playerID)
	SCRIPT_EVENT_2(TestAll, false, CanRazeOverride, PlayerTypes, playerID, CvCity, cityID)
	SCRIPT_EVENT_2(TestAll, true, CanRaze, PlayerTypes, playerID, CvCity, cityID)
	SCRIPT_HOOK_3(CityRazed, PlayerTypes, playerID, int, x, int, y)
	SCRIPT_EVENT_2(TestAll, true, GoodyHutCanResearch, PlayerTypes, playerID, TechTypes, tech)
	SCRIPT_EVENT_4(TestAny, false, GoodyHutCanNotReceive, PlayerTypes, playerID, int, unitID, GoodyTypes, goody,
		bool, isPick)
	SCRIPT_HOOK_4(UnitUpgraded, int, playerID, CvUnit, oldUnitID, CvUnit, newUnitID, bool, isGoodyHut)
	SCRIPT_HOOK_2(GoodyHutTechResearched, PlayerTypes, playerID, TechTypes, tech)
	SCRIPT_HOOK_5(GoodyHutReceivedBonus, PlayerTypes, playerID, CvUnit, unitID, GoodyTypes, goodyType, int, x, int, y)
	SCRIPT_EVENT_3(TestAny, false, PlayerCanFoundCityRegardless, PlayerTypes, playerID, int, plotX, int, plotY)
	SCRIPT_EVENT_3(TestAll, true, PlayerCanFoundCity, PlayerTypes, playerID, int, plotX, int, plotY)
	SCRIPT_HOOK_3(PlayerCityFounded, PlayerTypes, playerID, int, x, int, y)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanTrain, PlayerTypes, playerID, UnitTypes, unitType)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanConstruct, PlayerTypes, playerID, BuildingTypes, buildingType)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanCreate, PlayerTypes, playerID, ProjectTypes, projectType)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanMaintain, PlayerTypes, playerID, ProcessTypes, processType)
	SCRIPT_HOOK_3(CityFlipped, CvCity, cityID, PlayerTypes, recipientID, PlayerTypes, playerID)
	SCRIPT_EVENT_2(Accumulate, 0, CityFlipChance, CvCity, cityID, PlayerTypes, playerID)
	SCRIPT_EVENT_3(Accumulate, 0, CityFlipRecipientChance, CvCity, cityID, PlayerTypes, playerID,
		PlayerTypes, recipientID)
	SCRIPT_HOOK_2(PlayerAdoptPolicy, PlayerTypes, playerID, PolicyTypes, policyType)
	SCRIPT_HOOK_3(PlayerAnarchyBegins, PlayerTypes, playerID, bool, isBegin, int, turns)
	SCRIPT_HOOK_2(ChangeGoldenAgeProgressMeter, PlayerTypes, playerID, int, change)
	SCRIPT_HOOK_3(PlayerGoldenAge, PlayerTypes, playerID, bool, isStart, int, turns)
	SCRIPT_HOOK_4(UnitKilledInCombat, PlayerTypes, playerID, PlayerTypes, killedPlayerID, UnitTypes, unitType,
		CvUnit, unitID)
	SCRIPT_HOOK_5(GreatPersonExpended, PlayerTypes, playerID, CvUnit, unitID, UnitTypes, unitType, int, x, int, y)
	SCRIPT_HOOK_VARIANT_2(GreatPersonExpended_Vanilla, GreatPersonExpended, PlayerTypes, playerID,
		UnitTypes, greatPersonUnitType)
	SCRIPT_HOOK_3(PietyChange, PlayerTypes, playerID, int, currentPiety, int, pietyChange)
	SCRIPT_HOOK_3(PietyRateChange, PlayerTypes, playerID, int, currentPietyRate, int, pietyRateChange)
	SCRIPT_HOOK_3(PlayerSecularizes, PlayerTypes, playerID, ReligionTypes, stateReligionType, bool, isSecular)
	SCRIPT_HOOK_2(PlayerAdoptsGovernment, PlayerTypes, playerID, int, govID)
	SCRIPT_HOOK_2(ReformCooldownChanges, PlayerTypes, playerID, int, change)
	SCRIPT_HOOK_2(ReformCooldownRateChanges, PlayerTypes, playerID, int, change)
	SCRIPT_HOOK_2(GovernmentCooldownChanges, PlayerTypes, playerID, int, change)
	SCRIPT_HOOK_2(GovernmentCooldownRateChanges, PlayerTypes, playerID, int, change)
	SCRIPT_HOOK_3(PlayerAdoptsCurrency, PlayerTypes, playerID, int, value, int, currencyType)
	SCRIPT_HOOK_1(PlayerEndTurnInitiated, PlayerTypes, playerID)
	SCRIPT_HOOK_1(PlayerDoneTurn, PlayerTypes, playerID)
	SCRIPT_HOOK_1(PlayerEndTurnCompleted, PlayerTypes, playerID)
	SCRIPT_EVENT_1(TestAll, true, PlayerCanDisband, PlayerTypes, playerID)
	SCRIPT_HOOK_1(GatherPerTurnReplayStats, PlayerTypes, playerID)

	// CvPlayerAI.cpp
	SCRIPT_HOOK_1(PlayerPreAIUnitUpdate, PlayerTypes, playerID)
	SCRIPT_EVENT_2(Accumulate, -1, AiOverrideChooseNextTech, PlayerTypes, playerID, bool, isFreeTech)
	SCRIPT_EVENT_2(TestAny, false, OverrideAIEventChoice, PlayerTypes, playerID, EventTypes, chosenEventType)

	// CvPlot.cpp
	SCRIPT_EVENT_3(TestAll, true, PlotCanImprove, int, x, int, y, ImprovementTypes, improvement)
	SCRIPT_HOOK_8(TerraformingPlot, TerraformingEventTypes, eventType, int, x, int, y, int, info, int, newValue,
		int, oldValue, int, newExtra, int, oldExtra)
	SCRIPT_HOOK_4(TileOwnershipChanged, int, plotX, int, plotY, PlayerTypes, ownerID, PlayerTypes, oldOwnerID)
	SCRIPT_HOOK_5(TileFeatureChanged, int, plotX, int, plotY, PlayerTypes, ownerID, FeatureTypes, oldFeature,
		FeatureTypes, newFeature)
	SCRIPT_HOOK_2(BarbariansCampFounded, int, plotX, int, plotY)
	SCRIPT_HOOK_6(TileImprovementChanged, int, plotX, int, plotY, PlayerTypes, ownerID, ImprovementTypes, oldImprovement,
		ImprovementTypes, newImprovement, bool, isPillaged)
	SCRIPT_HOOK_6(TileRouteChanged, int, plotX, int, plotY, PlayerTypes, ownerID, RouteTypes, oldRoute,
		RouteTypes, newRoute, bool, isPillaged)
	SCRIPT_HOOK_7(NaturalWonderDiscovered, TeamTypes, teamID, FeatureTypes, featureType, int, x, int, y, bool, isFirst,
		PlayerTypes, playerID, CvUnit, unitID)
	SCRIPT_HOOK_VARIANT_5(NaturalWonderDiscovered_Vanilla, NaturalWonderDiscovered, TeamTypes, teamID,
		FeatureTypes, featureType, int, x, int, y, bool, isFirst)
	SCRIPT_HOOK_7(TileRevealed, int, x, int, y, TeamTypes, teamID, TeamTypes, fromTeamID, bool, isFirstMajor,
		PlayerTypes, playerID, CvUnit, unitID)
	SCRIPT_HOOK_4(BuildFinished, PlayerTypes, playerID, int, x, int, y, ImprovementTypes, improvementType)

	// CvPolicyClasses.cpp
	SCRIPT_EVENT_2(TestAll, true, PlayerCanAdoptPolicy, PlayerTypes, playerID, PolicyTypes, policyType)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanAdoptTenet, PlayerTypes, playerID, PolicyTypes, tenet)
	SCRIPT_HOOK_2(PlayerAdoptPolicyBranch, PlayerTypes, playerID, PolicyBranchTypes, branchType)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanAdoptPolicyBranch, PlayerTypes, playerID, PolicyBranchTypes, branchType)
	SCRIPT_HOOK_2(IdeologyAdopted, PlayerTypes, playerID, PolicyBranchTypes, branchType)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanAdoptIdeology, PlayerTypes, playerID, PolicyBranchTypes, ideology)
	SCRIPT_HOOK_3(IdeologySwitched, PlayerTypes, playerID, PolicyBranchTypes, oldBranchType,
		PolicyBranchTypes, newBranchType)

	// CvPromotionClasses.cpp
	SCRIPT_EVENT_3(TestAll, true, CanHavePromotion, int, playerID, CvUnit, unitID, int, promotionType)
	SCRIPT_EVENT_3(TestAll, true, UnitCanHavePromotion, PlayerTypes, playerID, CvUnit, unitID, int, promotionType)

	// CvReligionClasses.cpp
	SCRIPT_EVENT_1(TestAll, true, PlayerCanFoundPantheon, PlayerTypes, playerID)
	SCRIPT_EVENT_3(Accumulate, -1, GetReligionToFound, PlayerTypes, playerID, ReligionTypes, preferredReligion,
		bool, isAlreadyFounded)
	SCRIPT_HOOK_4(PantheonFounded, PlayerTypes, playerID, int, capitalCityID, ReligionTypes, religionType,
		BeliefTypes, beliefType)
	SCRIPT_HOOK_8(ReligionFounded, PlayerTypes, playerID, CvCity, holyCityID, ReligionTypes, religion,
		BeliefTypes, belief1, BeliefTypes, belief2, BeliefTypes, belief3, BeliefTypes, belief4, BeliefTypes, belief5)
	SCRIPT_HOOK_4(ReligionEnhanced, PlayerTypes, playerID, ReligionTypes, religion, BeliefTypes, belief1,
		BeliefTypes, belief2)
	SCRIPT_HOOK_3(ReligionReformed, PlayerTypes, playerID, ReligionTypes, religion, BeliefTypes, belief1)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanHaveBelief, PlayerTypes, playerID, BeliefTypes, belief)
	SCRIPT_EVENT_3(TestAll, true, ReligionCanHaveBelief, PlayerTypes, playerID, ReligionTypes, religion,
		BeliefTypes, belief)
	SCRIPT_HOOK_3(PlayerStateReligionAdopted, PlayerTypes, playerID, ReligionTypes, stateReligion,
		ReligionTypes, oldReligion)
	SCRIPT_HOOK_3(PlayerStateReligionChanged, PlayerTypes, playerID, ReligionTypes, stateReligion,
		ReligionTypes, oldReligion)
	SCRIPT_HOOK_4(CityConvertsReligion, PlayerTypes, playerID, ReligionTypes, religionType, int, x, int, y)
	SCRIPT_HOOK_3(CityConvertsPantheon, PlayerTypes, playerID, int, x, int, y)
	SCRIPT_EVENT_1(Accumulate, -2, GetReligionToSpread, PlayerTypes, playerID)

	// CvTeam.cpp
	SCRIPT_EVENT_2(TestAll, true, IsAbleToDeclareWar, PlayerTypes, playerID, TeamTypes, againstTeamID)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanDeclareWar, PlayerTypes, playerID, TeamTypes, againstTeamID)
	SCRIPT_EVENT_2(TestAll, true, CanDeclareWar, TeamTypes, teamID, TeamTypes, againstTeamID)
	SCRIPT_HOOK_3(DeclareWar, PlayerTypes, playerID, TeamTypes, againstTeamID, bool, isAggressor)
	SCRIPT_HOOK_VARIANT_2(DeclareWar_Vanilla, DeclareWar, TeamTypes, teamID, TeamTypes, againstTeamID)
	SCRIPT_HOOK_3(MakePeace, PlayerTypes, playerID, TeamTypes, againstTeamID, bool, isPacifier)
	SCRIPT_HOOK_VARIANT_2(MakePeace_Vanilla, MakePeace, TeamTypes, teamID, TeamTypes, againstTeamID)
	SCRIPT_HOOK_2(TeamMeet, TeamTypes, teamID, TeamTypes, otherTeamID)
	SCRIPT_HOOK_3(TeamTechResearched, TeamTypes, teamID, TechTypes, techType, int, change)
	SCRIPT_HOOK_1(CircumnavigatedGlobe, TeamTypes, teamID)
	SCRIPT_HOOK_3(TeamSetEra, TeamTypes, teamID, EraTypes, era, bool, isFirst)
	SCRIPT_HOOK_VARIANT_2(TeamSetEra_Vanilla, TeamSetEra, TeamTypes, teamID, EraTypes, eraType)

	// CvTechClasses.cpp
	SCRIPT_EVENT_2(TestAll, true, PlayerCanEverResearch, PlayerTypes, playerID, TechTypes, techType)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanResearch, PlayerTypes, playerID, TechTypes, techType)
	SCRIPT_HOOK_3(TeamSetHasTech, TeamTypes, teamID, TechTypes, techType, bool, hasTech)

	// CvTradeClasses.cpp
	SCRIPT_EVENT_6(TestAll, true, PlayerCanCreateTradeRoute, PlayerTypes, fromPlayerID, CvCity, fromCityID,
		PlayerTypes, toPlayerID, CvCity, toCityID, DomainTypes, domain, TradeConnectionType, connectionType)
	SCRIPT_HOOK_6(PlayerTradeRouteCompleted, PlayerTypes, originPlayerID, CvCity, originCityID,
		PlayerTypes, destPlayerID, CvCity, destCityID, DomainTypes, domainType, TradeConnectionType, connectionType)
	SCRIPT_HOOK_9(PlayerPlunderedTradeRoute, PlayerTypes, playerID, CvUnit, unitID, int, plunderedGold,
		PlayerTypes, fromPlayerID, CvCity, fromCityID, PlayerTypes, toPlayerID, CvCity, toCityID,
		TradeConnectionType, routeType, DomainTypes, routeDomain)

	// CvTraitClasses.cpp
	SCRIPT_EVENT_2(TestAll, true, AreaCanHaveAnyResource, PlayerTypes, playerID, int, areaID)
	SCRIPT_HOOK_5(PlaceResource, PlayerTypes, playerID, ResourceTypes, resource, int, count, int, plotX, int, plotY)
	SCRIPT_HOOK_3(PlayerEndOfMayaLongCount, PlayerTypes, playerID, int, baktun, int, baktunPreviousTurn)

	// CvUnit.cpp
	SCRIPT_EVENT_3(TestAll, true, UnitCanHaveName, PlayerTypes, playerID, CvUnit, unitID, int, name)
	SCRIPT_EVENT_3(TestAll, true, UnitCanHaveGreatWork, PlayerTypes, playerID, CvUnit, unitID, GreatWorkType, greatWork)
	SCRIPT_HOOK_5(UnitCreated, PlayerTypes, playerID, CvUnit, unitID, UnitTypes, unitType, int, plotX, int, plotY)
	SCRIPT_HOOK_5(UnitConverted, PlayerTypes, oldPlayerID, PlayerTypes, newPlayerID, CvUnit, oldUnitID,
		CvUnit, newUnitID, bool, isUpgrade)
	SCRIPT_EVENT_2(TestAny, false, CanSaveUnit, PlayerTypes, unitOwnerID, CvUnit, unitID)
	SCRIPT_HOOK_7(UnitPrekill, int, playerID, CvUnit, unitID, UnitTypes, unitType, int, x, int, y, bool, isDelay,
		PlayerTypes, byPlayerID)
	SCRIPT_EVENT_8(TestAll, true, CanDoCommand, PlayerTypes, playerID, CvUnit, unitID, CommandTypes, commandType,
		int, data1, int, data2, int, x, int, y, bool, isTestVisible)
	SCRIPT_EVENT_6(TestAll, true, CanMoveInto, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY,
		bool, isAttack, bool, isDeclareWar)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanDisbandUnit, PlayerTypes, playerID, CvUnit, unitID)
	SCRIPT_EVENT_3(TestAll, true, PlayerCanGiftUnit, PlayerTypes, playerID, PlayerTypes, minorID, CvUnit, unitID)
	SCRIPT_EVENT_4(TestAny, false, CanLoadAt, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY)
	SCRIPT_EVENT_4(TestAny, false, CanAirliftTo, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY)
	SCRIPT_EVENT_4(TestAny, false, CanAirliftFrom, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY)
	SCRIPT_EVENT_4(TestAny, false, CanSealiftTo, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY)
	SCRIPT_EVENT_4(TestAny, false, CanSealiftFrom, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY)
	SCRIPT_EVENT_4(TestAll, false, CannotParadropFrom, int, playerID, CvUnit, unitID, int, plotX, int, plotY)
	SCRIPT_EVENT_4(TestAny, false, CanParadropFrom, int, playerID, CvUnit, unitID, int, plotX, int, plotY)
	SCRIPT_HOOK_6(ParadropAt, int, playerID, CvUnit, unitID, int, fromX, int, fromY, int, toX, int, toY)
	SCRIPT_HOOK_3(GreatWorkCreated, PlayerTypes, playerID, CvUnit, unitID, int, greatWork)
	SCRIPT_EVENT_4(TestAny, false, CanRebaseInCity, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY)
	SCRIPT_EVENT_5(TestAny, false, CanRebaseTo, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY,
		bool, isCity)
	SCRIPT_EVENT_VARIANT_4(TestAny, false, CanRebaseTo_Vanilla, CanRebaseTo, PlayerTypes, playerID, CvUnit, unitID,
		int, xDest, int, yDest)
	SCRIPT_HOOK_4(RebaseTo, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY)
	SCRIPT_EVENT_4(TestAll, true, UnitCanPillage, PlayerTypes, playerID, CvUnit, unitID, ImprovementTypes, improvement,
		RouteTypes, route)
	SCRIPT_EVENT_4(Accumulate, 0, UnitPillageGold, PlayerTypes, playerID, CvUnit, unitID, ImprovementTypes, improvement,
		int, gold)
	SCRIPT_HOOK_5(UnitCityFounded, PlayerTypes, playerID, CvUnit, unitID, UnitTypes, unitType, int, plotX, int, plotY)
	SCRIPT_EVENT_2(TestAll, true, PlayerCanFoundReligion, PlayerTypes, playerID, CvCity, cityID)
	SCRIPT_EVENT_2(Accumulate, -1, GetBeliefToFound, PlayerTypes, playerID, ReligionTypes, religionType)
	SCRIPT_EVENT_4(TestAll, true, PlayerCanSpreadReligion, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY)
	SCRIPT_EVENT_4(TestAll, true, PlayerCanRemoveHeresy, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY)
	SCRIPT_EVENT_5(TestAll, true, PlayerCanBuild, PlayerTypes, playerID, CvUnit, unitID, int, x, int, y,
		BuildTypes, build)
	SCRIPT_HOOK_6(PlayerBuilding, PlayerTypes, playerID, CvUnit, unitID, int, x, int, y, BuildTypes, build,
		bool, isStarting)
	SCRIPT_HOOK_5(PlayerBuilt, PlayerTypes, playerID, CvUnit, unitID, int, x, int, y, BuildTypes, build)
	SCRIPT_HOOK_3(UnitPromoted, int, playerID, CvUnit, unitID, PromotionTypes, promotionType)
	SCRIPT_EVENT_2(TestAll, true, CanHaveAnyUpgrade, PlayerTypes, playerID, CvUnit, unitID)
	SCRIPT_EVENT_2(TestAll, true, UnitCanHaveAnyUpgrade, PlayerTypes, playerID, CvUnit, unitID)
	SCRIPT_EVENT_4(TestAll, true, CanHaveUpgrade, PlayerTypes, playerID, CvUnit, unitID, int, unitClassType,
		UnitTypes, unitType)
	SCRIPT_EVENT_4(TestAll, true, UnitCanHaveUpgrade, PlayerTypes, playerID, CvUnit, unitID, int, unitClassType,
		UnitTypes, upgradeUnitType)
	SCRIPT_EVENT_4(Accumulate, -1, UnitCaptureType, PlayerTypes, playerID, CvUnit, unitID, UnitTypes, unitType,
		CivilizationTypes, byCiv)
	SCRIPT_EVENT_2(TestAny, false, CanDisplaceCivilian, PlayerTypes, playerID, CvUnit, unitID)
	SCRIPT_HOOK_4(UnitSetXY, PlayerTypes, playerID, CvUnit, unitID, int, x, int, y)
	SCRIPT_EVENT_5(TestAny, false, UnitCanRangeAttackAt, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY,
		bool, isNeedWar)

	// CvUnitCombat.cpp
	SCRIPT_HOOK_5(NuclearDetonation, PlayerTypes, playerID, int, x, int, y, bool, isWar, bool, isBystanders)
	SCRIPT_EVENT_15(TestAll, false, MustAbortAttack, PlayerTypes, attackingPlayerID, int, attackingUnitID,
		int, attackerDamage, int, attackerFinalDamage, int, attackerMaxHP, PlayerTypes, defendingPlayerID,
		int, defendingUnitID, int, defenderDamage, int, defenderFinalDamage, int, defenderMaxHP,
		PlayerTypes, interceptingPlayerID, int, interceptingUnitID, int, interceptorDamage, int, plotX, int, plotY)
	SCRIPT_HOOK_15(CombatResult, PlayerTypes, attackingPlayerID, int, attackingUnitID, int, attackerDamage,
		int, attackerFinalDamage, int, attackerMaxHP, PlayerTypes, defendingPlayerID, int, defendingUnitID,
		int, defenderDamage, int, defenderFinalDamage, int, defenderMaxHP, PlayerTypes, interceptingPlayerID,
		int, interceptingUnitID, int, interceptorDamage, int, plotX, int, plotY)
	SCRIPT_HOOK_15(CombatEnded, PlayerTypes, attackingPlayerID, int, attackingUnitID, int, attackerDamage,
		int, attackerFinalDamage, int, attackerMaxHP, PlayerTypes, defendingPlayerID, int, defendingUnitID,
		int, defenderDamage, int, defenderFinalDamage, int, defenderMaxHP, PlayerTypes, interceptingPlayerID,
		int, interceptingUnitID, int, interceptorDamage, int, plotX, int, plotY)
	SCRIPT_EVENT_4(Accumulate, 0, UnitRangeAttackAt, PlayerTypes, playerID, CvUnit, unitID, int, plotX, int, plotY)

	// CvUnitMission.cpp
	SCRIPT_EVENT_7(Accumulate, 0, CustomMissionDoStep, PlayerTypes, playerID, CvUnit, unitID, MissionTypes, mission,
		int, data1, int, data2, int, flags, int, turn)
	SCRIPT_EVENT_7(TestAny, false, CustomMissionCompleted, PlayerTypes, playerID, CvUnit, unitID, MissionTypes, mission,
		int, data1, int, data2, int, flags, int, turn)
	SCRIPT_EVENT_7(Accumulate, 0, CustomMissionCameraTime, PlayerTypes, playerID, CvUnit, unitID,
		MissionTypes, missionType, int, data1, int, data2, int, flags, int, turn)
	SCRIPT_EVENT_3(TestAll, true, CanStartMission, PlayerTypes, playerID, CvUnit, unitID, int, mission)
	SCRIPT_EVENT_10(TestAny, false, CustomMissionPossible, PlayerTypes, playerID, CvUnit, unitID, int, missionType,
		int, data1, int, data2, int, flags, int, turn, int, plotX, int, plotY, bool, isTestVisible)
	SCRIPT_EVENT_7(Accumulate, 0, CustomMissionSetActivity, PlayerTypes, playerID, CvUnit, unitID, MissionTypes, mission,
		int, data1, int, data2, int, flags, int, turn)
	SCRIPT_EVENT_7(Accumulate, 0, CustomMissionStart, PlayerTypes, playerID, CvUnit, unitID, MissionTypes, mission,
		int, data1, int, data2, int, flags, int, turn)
	SCRIPT_EVENT_7(Accumulate, -1, CustomMissionTargetPlot, PlayerTypes, playerID, CvUnit, unitID, MissionTypes, mission,
		int, data1, int, data2, int, flags, int, turn)
	SCRIPT_EVENT_7(Accumulate, 0, CustomMissionTimerInc, PlayerTypes, playerID, CvUnit, unitID, MissionTypes, mission,
		int, data1, int, data2, int, flags, int, turn)

	// CvVotingClasses.cpp
	SCRIPT_EVENT_4(TestAll, true, PlayerCanPropose, PlayerTypes, playerID, int, resolution, int, choice, bool, isEnact)
	SCRIPT_HOOK_5(ResolutionResult, ResolutionTypes, resolution, PlayerTypes, playerID, int, choice, bool, isEnact,
		bool, isPassed)
	SCRIPT_EVENT_2(TestAny, false, ResolutionProposing, PlayerTypes, playerID, LeagueTypes, leagueType)
	SCRIPT_EVENT_2(TestAny, false, ResolutionVoting, PlayerTypes, playerID, LeagueTypes, leagueType)

	// Lua/CvLuaGame.cpp
	SCRIPT_HOOK_4(TestEvent, int, arg1, int, arg2, int, arg3, int, arg4)
	SCRIPT_EVENT_4(Accumulate, 0, TestAccumulator, int, arg1, int, arg2, int, arg3, int, arg4)
};

extern const ScriptingEventList gScriptingEvents;

//! All script events: ScriptingEvents.<Name>.<Kind>(arguments)
#define ScriptingEvents gScriptingEvents

#endif
