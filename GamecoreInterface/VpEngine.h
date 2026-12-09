#pragma once
#ifndef INCLUDED_VP_ENGINE
#define INCLUDED_VP_ENGINE

#include "VpEngineLocalization.h"

struct IEngine {
	// Localization
	//! A new string with text as its base text (not looked up). NULL gives an empty string.
	virtual ILocString* newLocString(const char* text) = 0;
	//! A new string with the text of textKey in the current language.
	virtual ILocString* lookupLocString(const char* textKey) = 0;
};


#endif
