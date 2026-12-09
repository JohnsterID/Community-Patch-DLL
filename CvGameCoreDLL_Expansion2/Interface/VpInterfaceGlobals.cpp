#include "CvGameCoreDLLPCH.h"
#include "VpGamecore.h"
#include "VpInterfaceGlobals.h"

static IEngine* globalEnginePtr;

IEngine* getEngine() { return globalEnginePtr; }
IEngine* getEngineSafe() { PRECONDITION(globalEnginePtr!=NULL,"Engine not yet set!"); return globalEnginePtr; }

IGamecore* getGamecore() {
	static struct VpGamecoreImplementation : IGamecore {
		void oneTimeInit(IEngine* engine) { 
			PRECONDITION(globalEnginePtr==NULL,"Engine already set!");
			PRECONDITION(engine!=NULL,"IEngine* is NULL!");
			globalEnginePtr = engine;
		}
	} VpGamecore;
	return &VpGamecore;
}