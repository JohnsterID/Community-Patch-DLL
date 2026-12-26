#pragma once
#ifndef INCLUDED_VP_CONTENT_PACKAGES
#define INCLUDED_VP_CONTENT_PACKAGES

// Content packages have a GUID in the gamecore (and in saves) and a number, FiraxisPackage (!VpEnums.h), in the
// interfaces.

#include <guiddef.h>
#include "!VpBasicTypes.h"
#include "!VpEnums.h"

namespace ContentPackages
{
	//! The FiraxisPackage of a GUID; -1 for any other, also the empty one of the base game.
	VpInterface::int32 fromGUID(const GUID& id);
	//! false, and an empty id, if package is not a FiraxisPackage.
	bool toGUID(VpInterface::int32 package, GUID& id);
}

#endif
