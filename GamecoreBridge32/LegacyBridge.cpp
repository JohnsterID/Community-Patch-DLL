#include "LegacyPCH.h"
#include "LegacyCore.h"
#include "LegacyContentPackages.h"
#include "LegacyLocalization.h"
#include "LegacyDatabase.h"
#include "LegacyWorldBuilder.h"
#include "LegacyLogging.h"
#include "LegacyFiles.h"
#include "LegacyScripting.h"
#include "LegacyServices.h"


static struct LegacyBridgeImplementation : IEngine {
	// Localization
	ILocString* newLocString(const char* text) { return legacyNewLocString(text); }
	ILocString* lookupLocString(const char* textKey) { return legacyLookupLocString(textKey); }

	// Database
	IDbConnection* getGameDatabase() { return legacyGetGameDatabase(); }
	IDbConnection* newDbConnection() { return legacyNewDbConnection(); }
	IDbResults* newDbResults(const char* columns, bool single) { return legacyNewDbResults(columns, single); }
	bool shouldValidateGameDatabase() { return legacyShouldValidateGameDatabase(); }

	// World Builder maps
	bool loadWbMap(WbMap* map, const wchar_t* filename, const WbTypeDesc* typeDesc, bool scenario) { return legacyLoadWbMap(map, filename, typeDesc, scenario); }
	bool saveWbMap(const WbMap* map, const wchar_t* filename, const WbTypeDesc* typeDesc, bool scenario) { return legacySaveWbMap(map, filename, typeDesc, scenario); }
	VpInterface::uint32 previewWbMapPlayableCivCount(const wchar_t* filename) { return legacyPreviewWbMapPlayableCivCount(filename); }

	// Logs
	void log(const char* channel, const char* text, int modifier) { legacyLog(channel, text, modifier); }

	// Files
	const char* getPath(VpInterface::int32 path) { return legacyGetPath(static_cast<EnginePath>(path)); }
	bool fileExists(const char* name) { return legacyFileExists(name); }
	bool getEvaluatedMapScriptPath(const char* path, const Array<char>& buffer) { return legacyGetEvaluatedMapScriptPath(path, buffer); }

	// Scripting
	IRemoteLuaState* createRemoteLuaState(const char* name) { return legacyCreateRemoteLuaState(name); }
	bool fireScriptEvent(VpInterface::uint32 eventId, const ScriptValue* args, VpInterface::int32 argCount, ScriptValue* result) { return legacyFireScriptEvent(eventId, args, argCount, result); }

	// Engine services
	IEngineSession* getSession() { return legacySession(); }
	IEngineNetwork* getNetwork() { return legacyNetwork(); }
	IEngineUserInterface* getUserInterface() { return legacyUserInterface(); }
	IEngineGameplayEvents* getGameplayEvents() { return legacyGameplayEvents(); }
	IEngineAchievements* getAchievements() { return legacyAchievements(); }
	IEngineBinaryPatches* getBinaryPatches() { return legacyBinaryPatches(); }

	// Mods and DLC
	bool isModActivated(const char* modId) { return legacyIsModActivated(modId); }
	bool isScenarioActive(VpInterface::int32 scenario) { return legacyIsScenarioActive(scenario); }
	bool isDLCValid(VpInterface::int32 package) { return legacyIsDLCValid(package); }

	// Application state
	bool getPlayerOption(VpInterface::int32 playerOption) { return legacyGetPlayerOption(playerOption); }
	bool getDone() { return legacyGetDone(); }
	bool tunerEverConnected() { return legacyTunerEverConnected(); }
	void showError(const char* message) { Legacy::showError(message); }
	void exitGame(const char* message) { Legacy::exitGame(message); }
	VpInterface::int32 showErrorBox(const char* title, const char* message, VpInterface::int32 buttons) { return Legacy::showErrorBox(title, message, buttons); }

	// Content packages
	const char* getSuspectContentPackages() { return legacyGetSuspectContentPackages(); }
} LegacyEngine;

IEngine* legacyEngine() { return &LegacyEngine; }


