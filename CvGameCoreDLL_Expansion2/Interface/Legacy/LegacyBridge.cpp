#include "CvGameCoreDLLPCH.h"
#define I_NEED_LEGACY_ACCESS
#include "VpGamecore.h"


static struct LegacyBridgeImplementation : IEngine {
	LegacyBridgeImplementation() {
		getGamecore()->oneTimeInit(this);
	}
} LegacyEngine;


