#pragma once
#ifndef INCLUDED_VP_CORE_TEAM
#define INCLUDED_VP_CORE_TEAM

// DRAFT for review.
//
// ITeam: a team, read-only. Rules for all game objects (lifetime, locks): !VPGameObjects.h.

#include "!VPArray.h"
#include "!VPBasicTypes.h"
#include "!VPGameObjects.h"
#include "!VPStreamBase.h"

struct ITeam {
	virtual VPInterface::int32 getId() const = 0;       //!< TeamTypes
	virtual VPInterface::int32 getLeaderId() const = 0; //!< PlayerTypes
	virtual bool isAlive() const = 0;
	virtual bool isBarbarian() const = 0;

	virtual bool isHasMet(VPInterface::int32 team) const = 0;
	virtual bool isAtWar(VPInterface::int32 team) const = 0;
	virtual VPInterface::int32 getAtWarCount(bool ignoreMinors) const = 0;

	virtual VPInterface::int32 getCurrentEra() const = 0;                 //!< EraTypes
	virtual VPInterface::int32 getProjectCount(VPInterface::int32 project) const = 0;    //!< ProjectTypes
	virtual bool isBridgeBuilding() const = 0;
	virtual bool canEmbarkAllWaterPassage() const = 0;
	//! Fills techs with up to techs.count of the researched techs (TechTypes), ascending; returns how many it filled.
	virtual VPInterface::uint32 getTechs(const Array<VPInterface::int32>& techs) const = 0;

	//! Writes the team, for a save (order of the parts: VPCoreGameSetup.h).
	virtual void write(VPStreamBase* stream) const = 0;
};

#endif
