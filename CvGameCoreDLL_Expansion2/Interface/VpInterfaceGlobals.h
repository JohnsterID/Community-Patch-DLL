#pragma once
#ifndef INCLUDED_VP_INTERFACE_GLOBALS
#define INCLUDED_VP_INTERFACE_GLOBALS

#include "VpEngine.h"

//! The engine the gamecore was handed in IGamecore::oneTimeInit.
IEngine* getEngine();
IEngine* getEngineSafe();


#define gEngine (getEngine())
#define gEngineSafe (getEngineSafe())

#endif
