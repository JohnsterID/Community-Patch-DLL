#pragma once
#ifndef INCLUDED_LEGACY_INTERFACES
#define INCLUDED_LEGACY_INTERFACES

// The legacy exe interfaces, for the bridge only: every bridge source includes this right after the PCH, and nothing
// outside Legacy/ may. The ICv* classes the bridge implements (CvDllInterfaces.h, through ICvDLLUtility.h) and the
// services the exe provides (ICvEngineUtility4 and the others).
//
// The gamecore spells VpStream as FDataStream (see Interface/VpStream.h). These headers must see FirePlace's own
// FDataStream, the class the exe passes, so the renames are switched off around them. To the gamecore that class is
// FStream_Type: only the inbound calls that receive it name it, and they serialize through Legacy::StreamScope
// (Legacy/LegacyStream.h).

#include "Legacy/LegacyStructs.h" // before the renames go: it declares stream operators for the gamecore's stream

#undef FDataStream
#undef ArrayWrapper

#include "ICvDLLUtility.h"
#include "ICvDLLUserInterface.h"
#include "ICvDLLScriptSystem.h"

typedef FDataStream FStream_Type;

// As in Interface/VpStream.h
#define FDataStream VpStream
#define ArrayWrapper VpArrayWrapper

#endif
