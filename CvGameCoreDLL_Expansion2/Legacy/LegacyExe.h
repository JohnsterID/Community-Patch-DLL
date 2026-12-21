#pragma once
#ifndef INCLUDED_LEGACY_EXE
#define INCLUDED_LEGACY_EXE

// The exe's own interfaces, for the bridge sources. In the gamecore gDLL and GC.GetEngineUserInterface() are the call
// shims (Interface/!LegacyCallShims.h), which forward to the engine services, which the bridge implements on these.

namespace Legacy
{
	//! The exe's utility interface; NULL until the exe has handed it over.
	inline ICvEngineUtility4* exe() { return GC.getDLLIFace(); }
	//! The exe's user interface; NULL until the exe has set it.
	inline ICvUserInterface2* exeUI() { return GC.GetLegacyEngineUserInterface(); }
}

#endif
