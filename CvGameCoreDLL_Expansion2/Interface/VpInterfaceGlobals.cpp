#include "CvGameCoreDLLPCH.h"
#include "VpCore.h"
#include "!VpVersion.h"
#include "VpInterfaceGlobals.h"
#include "VpCoreImplementations.h"
#include "VpEngineStandIns.h"
#include "Lua/!VpScriptingSupport.h"
#include "CvGameDataLoader.h"

// The commit id for the startup log lines
#include "../../commit_id.inc"

// Initialized with constants only, so it is usable before any constructor of the dll has run.
CoreSettings gSettings = {
	false, // logging
	false, // aiLogging
	false, // aiPerfLogging
	false, // builderAILogging
	false, // playerAndCityAILogSplit
	false, // tutorialLogging
	false, // tutorialDebugging
	false, // outOfSyncDebugging
	0,     // randLogging
	false, // allowRClickMovementWhileScrolling
	false, // postTurnAutosaves
	false, // persistSettings
	true,  // multiplayerAIEnabled
	false, // graphicsInitialized
	false  // binaryPatches
};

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

bool isGamecoreInterfaceCompatible(VpInterface::uint32 engineVersion, VpInterface::uint32 engineBuild) {
	return engineVersion == VP_INTERFACE_VERSION && engineBuild == getInterfaceBuildNumber();
}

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

			CUSTOMLOG("%s - Startup (Version %u%s - Build %s %s%s)", MOD_DLL_NAME, MOD_DLL_VERSION_NUMBER, MOD_DLL_VERSION_STATUS, __DATE__, __TIME__, MOD_DLL_CUSTOM_BUILD_NAME);
			CUSTOMLOG("Supporting %i major civilizations", MAX_MAJOR_CIVS);
			//identify the build
			CUSTOMLOG("Gamecore was built from git version %s\n", CURRENT_GAMECORE_VERSION);

			IDbConnection* gameDatabase = engine->getGameDatabase();
			PRECONDITION(gameDatabase!=NULL,"The engine has no game database!");
			GC.SetGameDatabase(new Database::Connection(gameDatabase));
			GC.init();
		}
		bool cacheGameData() { return CvGameDataLoader().CacheGameData(); }
		CoreSettings* getSettings() { return &gSettings; }
		IPregame* getPregame() { return getPregameImplementation(); }
		IWorldBuilderMaps* getWorldBuilderMaps() { return getWorldBuilderMapsImplementation(); }
		IGameSetup* getGameSetup() { return getGameSetupImplementation(); }
		IGame* getGame() { return getGameImplementation(); }
		IGameUnsafe* getGameUnsafe() { return getGameUnsafeImplementation(); }
		INetworkResponses* getNetworkResponses() { return getNetworkResponsesImplementation(); }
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
		void uninit() { GC.uninit(); }
	} VpGamecore;
	return &VpGamecore;
}