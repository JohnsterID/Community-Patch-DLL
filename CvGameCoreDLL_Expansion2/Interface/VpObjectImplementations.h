#pragma once
#ifndef INCLUDED_VP_OBJECT_IMPLEMENTATIONS
#define INCLUDED_VP_OBJECT_IMPLEMENTATIONS

// The gamecore's implementations of the object interfaces (IPlayer, IUnit, ...). Each CvPlayer, CvUnit, ... has one as
// a member and hands it out with getInterface(); it lives and dies with its object. ObjectHandles::interfaceOf does the
// same for a pointer that may be NULL. Internal: the gamecore itself uses its own classes.

#include "VpCoreCity.h"
#include "VpCoreDeal.h"
#include "VpCorePlayer.h"
#include "VpCorePlot.h"
#include "VpCoreTeam.h"
#include "VpCoreUnit.h"

class CvPlayer;
class CvTeam;
class CvPlot;
class CvUnit;
class CvCity;
class CvDeal;

//! Not copyable: a copy of an object needs an implementation of its own, attached to the copy.
template<class INTERFACE, class OBJECT>
class ObjectImplementation : public INTERFACE
{
public:
	//! For the constructors of OBJECT.
	void attach(OBJECT* object) { m_object = object; }

protected:
	ObjectImplementation() : m_object(0) {}
	OBJECT* m_object;

private:
	ObjectImplementation(const ObjectImplementation&);
	ObjectImplementation& operator=(const ObjectImplementation&);
};

class PlayerImplementation : public ObjectImplementation<IPlayer, CvPlayer>
{
public:
	virtual VpInterface::int32 getId() const;
	virtual VpInterface::int32 getTeam() const;
	virtual const char* getName() const;
	virtual const char* getNickName() const;
	virtual VpInterface::int32 getCivilizationType() const;
	virtual VpInterface::int32 getMinorCivType() const;
	virtual VpInterface::int32 getLeaderType() const;
	virtual const char* getLeaderTypeKey() const;
	virtual VpInterface::int32 getPlayerColor() const;
	virtual VpInterface::int32 getArtStyleType() const;
	virtual const char* getEmbarkedGraphicOverride() const;
	virtual bool isHuman() const;
	virtual bool isMinorCiv() const;
	virtual bool isBarbarian() const;
	virtual bool isAlive() const;
	virtual bool isEverAlive() const;
	virtual bool isOption(VpInterface::int32 playerOption) const;
	virtual bool isTurnActive() const;
	virtual bool isSimultaneousTurns() const;
	virtual bool hasBusyUnit() const;
	virtual bool hasBusyUnitOrCity() const;
	virtual bool hasUnitsThatNeedAIUpdate() const;
	virtual VpInterface::int32 getScore(bool final, bool victory) const;
	virtual VpInterface::int32 getCurrentEra() const;
	virtual VpInterface::int32 getGold() const;
	virtual VpInterface::int32 calculateBaseNetGold() const;
	virtual VpInterface::int32 getNumPolicyBranchesFinished() const;
	virtual bool mayNotAnnex() const;
	virtual VpInterface::int32 getNumCities() const;
	virtual ICity* getCityByIndex(VpInterface::int32 index) const;
	virtual ICity* getCity(VpInterface::int32 id) const;
	virtual ICity* getCapitalCity() const;
	virtual bool hasLostCapital() const;
	virtual VpInterface::int32 getStartingPlot() const;
	virtual VpInterface::int32 getCityDistanceHighwaterMark() const;
	virtual VpInterface::int32 getNumUnits() const;
	virtual IUnit* getUnitByIndex(VpInterface::int32 index) const;
	virtual IUnit* getUnit(VpInterface::int32 id) const;
	virtual IUnit* getFirstReadyUnit() const;
	virtual bool mayUserDismissNotification(VpInterface::int32 notification) const;
	virtual void write(VpStreamBase* stream) const;
	virtual ISyncArchive* getSyncArchive() const;
};

class TeamImplementation : public ObjectImplementation<ITeam, CvTeam>
{
public:
	virtual VpInterface::int32 getId() const;
	virtual VpInterface::int32 getLeaderId() const;
	virtual bool isAlive() const;
	virtual bool isBarbarian() const;
	virtual bool isHasMet(VpInterface::int32 team) const;
	virtual bool isAtWar(VpInterface::int32 team) const;
	virtual VpInterface::int32 getAtWarCount(bool ignoreMinors) const;
	virtual VpInterface::int32 getCurrentEra() const;
	virtual VpInterface::int32 getProjectCount(VpInterface::int32 project) const;
	virtual bool isBridgeBuilding() const;
	virtual bool canEmbarkAllWaterPassage() const;
	virtual VpInterface::uint32 getTechs(const Array<VpInterface::int32>& techs) const;
	virtual void write(VpStreamBase* stream) const;
};

class PlotImplementation : public ObjectImplementation<IPlot, CvPlot>
{
public:
	virtual VpInterface::int32 getPlotIndex() const;
	virtual VpInterface::uint64 getUID() const;
	virtual VpInterface::int32 getX() const;
	virtual VpInterface::int32 getY() const;
	virtual VpInterface::int32 getContinentType() const;
	virtual bool isAdjacent(VpInterface::int32 plot) const;
	virtual VpInterface::int32 getPlotType() const;
	virtual VpInterface::int32 getTerrainType() const;
	virtual VpInterface::int32 getFeatureType() const;
	virtual bool isWater() const;
	virtual bool isHills() const;
	virtual bool isMountain() const;
	virtual bool isImpassable() const;
	virtual bool isRiver() const;
	virtual bool isNEOfRiver() const;
	virtual bool isWOfRiver() const;
	virtual bool isNWOfRiver() const;
	virtual VpInterface::int32 getRiverEFlowDirection() const;
	virtual VpInterface::int32 getRiverSEFlowDirection() const;
	virtual VpInterface::int32 getRiverSWFlowDirection() const;
	virtual VpInterface::int32 getResourceType(VpInterface::int32 team) const;
	virtual VpInterface::int32 getNumResource() const;
	virtual VpInterface::int32 getImprovementType() const;
	virtual VpInterface::int32 getRouteType() const;
	virtual bool isImprovementPillaged() const;
	virtual bool isRoutePillaged() const;
	virtual bool isCityConnection(VpInterface::int32 player) const;
	virtual VpInterface::int32 getWorldAnchor() const;
	virtual VpInterface::int32 getWorldAnchorData() const;
	virtual VpInterface::int32 getBuildTime(VpInterface::int32 build, VpInterface::int32 player) const;
	virtual VpInterface::int32 getBuildProgress(VpInterface::int32 build) const;
	virtual VpInterface::int32 getOwner() const;
	virtual VpInterface::int32 getTeam() const;
	virtual bool isVisible(VpInterface::int32 team, bool debug) const;
	virtual bool isRevealed(VpInterface::int32 team, bool debug) const;
	virtual VpInterface::int32 getRevealedOwner(VpInterface::int32 team) const;
	virtual VpInterface::int32 getRevealedImprovementType(VpInterface::int32 team) const;
	virtual VpInterface::int32 getRevealedRouteType(VpInterface::int32 team) const;
	virtual VpInterface::int32 getActiveFogOfWarMode() const;
	virtual bool isCity() const;
	virtual ICity* getCity() const;
	virtual bool isEnemyCity(UnitHandle unit) const;
	virtual bool isFighting() const;
	virtual IUnit* getCenterUnit() const;
	virtual VpInterface::int32 getNumUnits() const;
	virtual IUnit* getUnitByIndex(VpInterface::int32 index) const;
	virtual ISyncArchive* getSyncArchive() const;
};

class UnitImplementation : public ObjectImplementation<IUnit, CvUnit>
{
public:
	virtual VpInterface::uint64 getUID() const;
	virtual VpInterface::int32 getId() const;
	virtual VpInterface::int32 getOwner() const;
	virtual VpInterface::int32 getTeam() const;
	virtual VpInterface::int32 getUnitType() const;
	virtual VpInterface::int32 getUnitCombatType() const;
	virtual VpInterface::int32 getDomainType() const;
	virtual VpInterface::int32 getCivilizationType() const;
	virtual VpInterface::uint32 getName(const Array<char>& buffer) const;
	virtual VpInterface::int32 getPlotIndex() const;
	virtual VpInterface::int32 getX() const;
	virtual VpInterface::int32 getY() const;
	virtual VpInterface::int32 getFacingDirection(bool checkLineOfSight) const;
	virtual VpInterface::int32 getDamage() const;
	virtual VpInterface::int32 getMaxHitPoints() const;
	virtual VpInterface::int32 getMoves() const;
	virtual bool isEmbarked() const;
	virtual bool isGarrisoned() const;
	virtual bool isBusy() const;
	virtual bool isDelayedDeathExported() const;
	virtual bool isInvisible(VpInterface::int32 team, bool debug) const;
	virtual bool getHeadMission(UnitMission* mission) const;
	virtual bool isBarbarian() const;
	virtual bool isCombatUnit() const;
	virtual bool isHoveringUnit() const;
	virtual bool isTrade() const;
	virtual bool canFound() const;
	virtual bool canWork() const;
	virtual bool canMoveImpassable() const;
	virtual bool isSelected() const;
	virtual bool isFirstTimeSelected() const;
	virtual bool readyToSelect() const;
	virtual bool canMoveInto(VpInterface::int32 plot, VpInterface::int32 moveFlags) const;
	virtual bool canSwapWithUnitHere(VpInterface::int32 plot) const;
	virtual bool canEmbarkOnto(VpInterface::int32 fromPlot, VpInterface::int32 toPlot, bool ignoreEmbarked) const;
	virtual bool canDisembarkOnto(VpInterface::int32 fromPlot, VpInterface::int32 toPlot, bool ignoreEmbarked) const;
	virtual VpInterface::int32 getDeclareWarMove(VpInterface::int32 plot) const;
	virtual bool canDoInterfaceMode(VpInterface::int32 interfaceMode, bool testVisibility) const;
	virtual ISyncArchive* getSyncArchive() const;
};

class CityImplementation : public ObjectImplementation<ICity, CvCity>
{
public:
	virtual VpInterface::uint64 getUID() const;
	virtual VpInterface::int32 getId() const;
	virtual VpInterface::int32 getOwner() const;
	virtual VpInterface::int32 getTeam() const;
	virtual const char* getNameKey() const;
	virtual VpInterface::int32 getPlotIndex() const;
	virtual VpInterface::int32 getX() const;
	virtual VpInterface::int32 getY() const;
	virtual VpInterface::int32 getCityPlot(VpInterface::int32 index) const;
	virtual VpInterface::int32 getNumWorkablePlots() const;
	virtual bool isWorkingPlot(VpInterface::int32 plot) const;
	virtual bool canWork(VpInterface::int32 plot) const;
	virtual bool canBuyPlot(VpInterface::int32 plot, bool ignoreCost) const;
	virtual VpInterface::int32 getPopulation() const;
	virtual VpInterface::int32 getCitySizeType() const;
	virtual bool isPuppet() const;
	virtual VpInterface::int32 getMaxHitPoints() const;
	virtual VpInterface::int32 getDamage() const;
	virtual VpInterface::int32 getStrengthValue(bool forRangeStrike) const;
	virtual const char* getCityBombardEffectTag() const;
	virtual VpInterface::int32 getYieldRate(VpInterface::int32 yield) const;
	virtual VpInterface::int32 getFoodTurnsLeft() const;
	virtual ISyncArchive* getSyncArchive() const;
};

class DealImplementation : public ObjectImplementation<IDeal, CvDeal>
{
public:
	virtual VpInterface::uint64 getUID() const;
	virtual VpInterface::int32 getOtherPlayer(VpInterface::int32 player) const;
	virtual void write(VpStreamBase* stream) const;
};

#endif
