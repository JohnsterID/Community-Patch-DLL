#include "CvGameCoreDLLPCH.h"
#include "VpGamecore.h"
#include "VpInterfaceGlobals.h"
#include "VpEngineStandIns.h"
#include "Lua/!VpScriptingSupport.h"

static IEngine* globalEnginePtr;
static IEngineSession* globalSessionPtr;
static IEngineNetwork* globalNetworkPtr;
static IEngineUserInterface* globalUserInterfacePtr;
static IEngineGameplayEvents* globalGameplayEventsPtr;
static IEngineAchievements* globalAchievementsPtr;
static IEngineBinaryPatches* globalBinaryPatchesPtr;

IEngine* getEngine() { return globalEnginePtr; }
IEngine* getEngineSafe() { PRECONDITION(globalEnginePtr!=NULL,"Engine not yet set!"); return globalEnginePtr; }
IEngineSession* getEngineSession() { return globalSessionPtr; }
IEngineNetwork* getEngineNetwork() { return globalNetworkPtr; }
IEngineUserInterface* getEngineUserInterface() { return globalUserInterfacePtr; }
IEngineGameplayEvents* getEngineGameplayEvents() { return globalGameplayEventsPtr; }
IEngineAchievements* getEngineAchievements() { return globalAchievementsPtr; }
IEngineBinaryPatches* getEngineBinaryPatches() { return globalBinaryPatchesPtr; }

IGamecore* getGamecore() {
	static struct VpGamecoreImplementation : IGamecore {
		void oneTimeInit(IEngine* engine) { 
			PRECONDITION(globalEnginePtr==NULL,"Engine already set!");
			PRECONDITION(engine!=NULL,"IEngine* is NULL!");
			globalEnginePtr = engine;
			globalSessionPtr = engine->getSession();
			globalNetworkPtr = engine->getNetwork();
			PRECONDITION(globalSessionPtr!=NULL && globalNetworkPtr!=NULL,"The engine has no session or network!");
			globalUserInterfacePtr = engine->getUserInterface();
			if(!globalUserInterfacePtr) globalUserInterfacePtr = UserInterfaceStandIn::getInstance();
			globalGameplayEventsPtr = engine->getGameplayEvents();
			if(!globalGameplayEventsPtr) globalGameplayEventsPtr = GameplayEventsStandIn::getInstance();
			globalAchievementsPtr = engine->getAchievements();
			if(!globalAchievementsPtr) globalAchievementsPtr = AchievementsStandIn::getInstance();
			globalBinaryPatchesPtr = engine->getBinaryPatches();
			if(!globalBinaryPatchesPtr) globalBinaryPatchesPtr = BinaryPatchesStandIn::getInstance();
		}
		IScriptApi* getScriptApi() { return ScriptingSupport::getScriptApi(); }
		const ScriptEventDesc* getScriptEvents(VpInterface::uint32* count) { return ScriptEventSupport::getRegistry(count); }
		void acquireReadLock() { Threading::beginRead(); }
		void releaseReadLock() { Threading::endRead(); }
		bool acquireWriteLock() { return Threading::beginWrite(); }
		void releaseWriteLock() { Threading::endWrite(); }
		bool hasReadLock() { return Threading::hasReadLock(); }
		bool hasWriteLock() { return Threading::hasWriteLock(); }
		bool isUpdating() { return Threading::isBusy(); }
		bool isUpdateThread() { return Threading::isUpdateThread(); }
	} VpGamecore;
	return &VpGamecore;
}