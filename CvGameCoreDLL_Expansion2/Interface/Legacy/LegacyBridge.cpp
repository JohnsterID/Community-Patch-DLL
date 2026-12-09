#include "CvGameCoreDLLPCH.h"
#define I_NEED_LEGACY_ACCESS
#include "VpGamecore.h"
#include "LegacyLocalization.h"


static struct LegacyBridgeImplementation : IEngine {
	LegacyBridgeImplementation() {
		getGamecore()->oneTimeInit(this);
	}

	// Localization
	ILocString* newLocString(const char* text) { return legacyNewLocString(text); }
	ILocString* lookupLocString(const char* textKey) { return legacyLookupLocString(textKey); }
} LegacyEngine;


