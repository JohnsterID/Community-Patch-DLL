#pragma once
#ifndef INCLUDED_VP_OBJECT_IMPLEMENTATIONS
#define INCLUDED_VP_OBJECT_IMPLEMENTATIONS

// The gamecore's implementations of the object interfaces (IPlayer, IUnit, ...). Each CvPlayer, CvUnit, ... has one as
// a member and hands it out with getInterface(); it lives and dies with its object. ObjectHandles::interfaceOf does the
// same for a pointer that may be NULL. Internal: the gamecore itself uses its own classes.

#include "VPCoreCity.h"
#include "VPCoreDeal.h"
#include "VPCorePlayer.h"
#include "VPCorePlot.h"
#include "VPCoreTeam.h"
#include "VPCoreUnit.h"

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
	virtual VPInterface::int32 getId() const;
	virtual VPInterface::int32 getTeam() const;
	virtual const char* getName() const;
	virtual const char* getNickName() const;
	virtual VPInterface::int32 getCivilizationType() const;
	virtual VPInterface::int32 getMinorCivType() const;
	virtual VPInterface::int32 getLeaderType() const;
	virtual const char* getLeaderTypeKey() const;
	virtual VPInterface::int32 getPlayerColor() const;
	virtual VPInterface::int32 getArtStyleType() const;
	virtual const char* getEmbarkedGraphicOverride() const;
	virtual bool isHuman() const;
	virtual bool isMinorCiv() const;
	virtual bool isBarbarian() const;
	virtual bool isAlive() const;
	virtual bool isEverAlive() const;
	virtual bool isOption(VPInterface::int32 playerOption) const;
	virtual bool isTurnActive() const;
	virtual bool isSimultaneousTurns() const;
	virtual bool hasBusyUnit() const;
	virtual bool hasBusyUnitOrCity() const;
	virtual bool hasUnitsThatNeedAIUpdate() const;
	virtual VPInterface::int32 getScore(bool final, bool victory) const;
	virtual VPInterface::int32 getCurrentEra() const;
	virtual VPInterface::int32 getGold() const;
	virtual VPInterface::int32 calculateBaseNetGold() const;
	virtual VPInterface::int32 getNumPolicyBranchesFinished() const;
	virtual bool mayNotAnnex() const;
	virtual VPInterface::int32 getNumCities() const;
	virtual ICity* getCityByIndex(VPInterface::int32 index) const;
	virtual ICity* getCity(VPInterface::int32 id) const;
	virtual ICity* getCapitalCity() const;
	virtual bool hasLostCapital() const;
	virtual VPInterface::int32 getStartingPlot() const;
	virtual VPInterface::int32 getCityDistanceHighwaterMark() const;
	virtual VPInterface::int32 getNumUnits() const;
	virtual IUnit* getUnitByIndex(VPInterface::int32 index) const;
	virtual IUnit* getUnit(VPInterface::int32 id) const;
	virtual IUnit* getFirstReadyUnit() const;
	virtual bool mayUserDismissNotification(VPInterface::int32 notification) const;
	virtual void write(VPStreamBase* stream) const;
	virtual ISyncArchive* getSyncArchive() const;
};

class TeamImplementation : public ObjectImplementation<ITeam, CvTeam>
{
public:
	virtual VPInterface::int32 getId() const;
	virtual VPInterface::int32 getLeaderId() const;
	virtual bool isAlive() const;
	virtual bool isBarbarian() const;
	virtual bool isHasMet(VPInterface::int32 team) const;
	virtual bool isAtWar(VPInterface::int32 team) const;
	virtual VPInterface::int32 getAtWarCount(bool ignoreMinors) const;
	virtual VPInterface::int32 getCurrentEra() const;
	virtual VPInterface::int32 getProjectCount(VPInterface::int32 project) const;
	virtual bool isBridgeBuilding() const;
	virtual bool canEmbarkAllWaterPassage() const;
	virtual VPInterface::uint32 getTechs(const Array<VPInterface::int32>& techs) const;
	virtual void write(VPStreamBase* stream) const;
};

class PlotImplementation : public ObjectImplementation<IPlot, CvPlot>
{
public:
	virtual VPInterface::int32 getPlotIndex() const;
	virtual VPInterface::uint64 getUID() const;
	virtual VPInterface::int32 getX() const;
	virtual VPInterface::int32 getY() const;
	virtual VPInterface::int32 getContinentType() const;
	virtual bool isAdjacent(VPInterface::int32 plot) const;
	virtual VPInterface::int32 getPlotType() const;
	virtual VPInterface::int32 getTerrainType() const;
	virtual VPInterface::int32 getFeatureType() const;
	virtual bool isWater() const;
	virtual bool isHills() const;
	virtual bool isMountain() const;
	virtual bool isImpassable() const;
	virtual bool isRiver() const;
	virtual bool isNEOfRiver() const;
	virtual bool isWOfRiver() const;
	virtual bool isNWOfRiver() const;
	virtual VPInterface::int32 getRiverEFlowDirection() const;
	virtual VPInterface::int32 getRiverSEFlowDirection() const;
	virtual VPInterface::int32 getRiverSWFlowDirection() const;
	virtual VPInterface::int32 getResourceType(VPInterface::int32 team) const;
	virtual VPInterface::int32 getNumResource() const;
	virtual VPInterface::int32 getImprovementType() const;
	virtual VPInterface::int32 getRouteType() const;
	virtual bool isRoutePillaged() const;
	virtual bool isCityConnection(VPInterface::int32 player) const;
	virtual VPInterface::int32 getWorldAnchor() const;
	virtual VPInterface::int32 getWorldAnchorData() const;
	virtual VPInterface::int32 getBuildTime(VPInterface::int32 build, VPInterface::int32 player) const;
	virtual VPInterface::int32 getBuildProgress(VPInterface::int32 build) const;
	virtual VPInterface::int32 getOwner() const;
	virtual VPInterface::int32 getTeam() const;
	virtual bool isVisible(VPInterface::int32 team, bool debug) const;
	virtual bool isRevealed(VPInterface::int32 team, bool debug) const;
	virtual VPInterface::int32 getActiveFogOfWarMode() const;
	virtual bool isCity() const;
	virtual ICity* getCity() const;
	virtual bool isEnemyCity(UnitHandle unit) const;
	virtual bool isFighting() const;
	virtual IUnit* getCenterUnit() const;
	virtual VPInterface::int32 getNumUnits() const;
	virtual IUnit* getUnitByIndex(VPInterface::int32 index) const;
	virtual ISyncArchive* getSyncArchive() const;
};

class UnitImplementation : public ObjectImplementation<IUnit, CvUnit>
{
public:
	virtual VPInterface::uint64 getUID() const;
	virtual VPInterface::int32 getId() const;
	virtual VPInterface::int32 getOwner() const;
	virtual VPInterface::int32 getTeam() const;
	virtual VPInterface::int32 getUnitType() const;
	virtual VPInterface::int32 getUnitCombatType() const;
	virtual VPInterface::int32 getDomainType() const;
	virtual VPInterface::int32 getCivilizationType() const;
	virtual VPInterface::uint32 getName(const Array<char>& buffer) const;
	virtual VPInterface::int32 getPlotIndex() const;
	virtual VPInterface::int32 getX() const;
	virtual VPInterface::int32 getY() const;
	virtual VPInterface::int32 getFacingDirection(bool checkLineOfSight) const;
	virtual VPInterface::int32 getDamage() const;
	virtual VPInterface::int32 getMaxHitPoints() const;
	virtual VPInterface::int32 getMoves() const;
	virtual bool isEmbarked() const;
	virtual bool isGarrisoned() const;
	virtual bool isBusy() const;
	virtual bool isDelayedDeathExported() const;
	virtual bool isInvisible(VPInterface::int32 team, bool debug) const;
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
	virtual bool canMoveInto(VPInterface::int32 plot, VPInterface::int32 moveFlags) const;
	virtual bool canSwapWithUnitHere(VPInterface::int32 plot) const;
	virtual bool canEmbarkOnto(VPInterface::int32 fromPlot, VPInterface::int32 toPlot, bool ignoreEmbarked) const;
	virtual bool canDisembarkOnto(VPInterface::int32 fromPlot, VPInterface::int32 toPlot, bool ignoreEmbarked) const;
	virtual VPInterface::int32 getDeclareWarMove(VPInterface::int32 plot) const;
	virtual bool canDoInterfaceMode(VPInterface::int32 interfaceMode, bool testVisibility) const;
	virtual ISyncArchive* getSyncArchive() const;
};

class CityImplementation : public ObjectImplementation<ICity, CvCity>
{
public:
	virtual VPInterface::uint64 getUID() const;
	virtual VPInterface::int32 getId() const;
	virtual VPInterface::int32 getOwner() const;
	virtual VPInterface::int32 getTeam() const;
	virtual const char* getNameKey() const;
	virtual VPInterface::int32 getPlotIndex() const;
	virtual VPInterface::int32 getX() const;
	virtual VPInterface::int32 getY() const;
	virtual VPInterface::int32 getCityPlot(VPInterface::int32 index) const;
	virtual VPInterface::int32 getNumWorkablePlots() const;
	virtual bool isWorkingPlot(VPInterface::int32 plot) const;
	virtual bool canWork(VPInterface::int32 plot) const;
	virtual bool canBuyPlot(VPInterface::int32 plot, bool ignoreCost) const;
	virtual VPInterface::int32 getPopulation() const;
	virtual VPInterface::int32 getCitySizeType() const;
	virtual bool isPuppet() const;
	virtual VPInterface::int32 getMaxHitPoints() const;
	virtual VPInterface::int32 getStrengthValue(bool forRangeStrike) const;
	virtual const char* getCityBombardEffectTag() const;
	virtual VPInterface::int32 getYieldRate(VPInterface::int32 yield) const;
	virtual VPInterface::int32 getFoodTurnsLeft() const;
	virtual ISyncArchive* getSyncArchive() const;
};

class DealImplementation : public ObjectImplementation<IDeal, CvDeal>
{
public:
	virtual VPInterface::uint64 getUID() const;
	virtual VPInterface::int32 getOtherPlayer(VPInterface::int32 player) const;
	virtual void write(VPStreamBase* stream) const;
};

#endif
