#pragma once
#ifndef INCLUDED_LEGACY_STRUCTS
#define INCLUDED_LEGACY_STRUCTS

// The legacy CvStructs.h, for the bridge only (through LegacyInterfaces.h). The gamecore has its own versions of these
// structs and gives them the legacy names with defines (Interface/!LegacyStructShims.h). Those are switched off here and
// stay off: in the bridge IDInfo and CvPopupInfo are the exe's structs, and the gamecore's are spelled OwnedID and
// PopupRequest.

#undef IDInfo
#undef CvPopupInfo
// The same in both
#undef POPUP_PARAM_INT_ARRAY
#undef POPUP_PARAM_BOOL_ARRAY

#include "CvStructs.h"

#endif
