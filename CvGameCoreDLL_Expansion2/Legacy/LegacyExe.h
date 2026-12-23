#pragma once
#ifndef INCLUDED_LEGACY_EXE
#define INCLUDED_LEGACY_EXE

#include "Legacy/LegacyInterfaces.h"

// The exe's own interfaces, for the bridge only. The gamecore reaches the exe through the engine services, which the
// bridge implements on these.

namespace Legacy
{
	//! The exe's utility interface; NULL until the exe has handed it over, and again once the dll is being unloaded.
	ICvEngineUtility4* exe();
	void setExe(ICvEngineUtility4* pExe);
	//! The exe's user interface; NULL until the exe has set it.
	ICvUserInterface2* exeUI();
	void setExeUI(ICvUserInterface2* pUI);
}

#endif
