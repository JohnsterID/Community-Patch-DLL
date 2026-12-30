#pragma once
#ifndef INCLUDED_VP_CORE_TEAM
#define INCLUDED_VP_CORE_TEAM

// ITeam: a team, read-only. Rules for all game objects (lifetime, locks): !VpGameObjects.h.

#include "!VpBasicTypes.h"
#include "!VpGameObjects.h"

struct ITeam {
	virtual vp_int32 getId() const = 0;       //!< TeamTypes
	virtual vp_int32 getLeaderId() const = 0; //!< PlayerTypes
	virtual bool isAlive() const = 0;
	virtual bool isBarbarian() const = 0;

	virtual bool isHasMet(vp_int32 team) const = 0;
	virtual bool isAtWar(vp_int32 team) const = 0;
	virtual vp_int32 getAtWarCount(bool ignoreMinors) const = 0;

	virtual vp_int32 getCurrentEra() const = 0;                 //!< EraTypes
	virtual vp_int32 getProjectCount(vp_int32 project) const = 0;    //!< ProjectTypes
	virtual bool isBridgeBuilding() const = 0;
	virtual bool canEmbarkAllWaterPassage() const = 0;
	//! Fills techs with up to techs.count of the researched techs (TechTypes), ascending; returns how many it filled.
	virtual vp_uint32 getTechs(const Array<vp_int32>& techs) const = 0;

	//! Writes the team, for a save (order of the parts: VpCoreGameSetup.h).
	virtual void write(VPStreamBase* stream) const = 0;
};

#endif
