#pragma once
#ifndef INCLUDED_VP_ENGINE
#define INCLUDED_VP_ENGINE

#include "!VpBasicTypes.h"
#include "VpEngineLocalization.h"
#include "VpEngineDatabase.h"
#include "VpEngineLogging.h"
#include "VpEngineFiles.h"
#include "!VpScripting.h"
#include "VpEngineSession.h"
#include "VpEngineNetwork.h"
#include "VpEngineUserInterface.h"
#include "VpEngineGameplayEvents.h"
#include "VpEngineAchievements.h"
#include "VpEngineBinaryPatches.h"

// World Builder maps: !VpWorldBuilderMap.h
struct WbMap;
struct WbTypeDesc;

//! The buttons of IEngine::showErrorBox.
enum ErrorBoxButtons {
	ERROR_BOX_OK = 0,
	//! Cancel is the default.
	ERROR_BOX_OK_CANCEL = 1,
	ERROR_BOX_YES_NO_CANCEL = 2
};

//! The button the user chose in IEngine::showErrorBox.
enum ErrorBoxAnswer {
	//! Also when the box could not be shown.
	ERROR_BOX_ANSWER_CANCEL = 0,
	ERROR_BOX_ANSWER_OK = 1,
	ERROR_BOX_ANSWER_YES = 2,
	ERROR_BOX_ANSWER_NO = 3
};

//! The engine, as the gamecore sees it: small services directly, the large ones through the get functions.
struct IEngine {
	// Localization
	//! A new string with text as its base text (not looked up). NULL gives an empty string.
	virtual ILocString* newLocString(const char* text) = 0;
	//! A new string with the text of textKey in the current language.
	virtual ILocString* lookupLocString(const char* textKey) = 0;

	// Database
	//! The game database, open and with all mods applied by the time of IGamecore::cacheGameData. Never NULL. Always the
	//! same handle, owned by the engine and valid until the dll is unloaded.
	virtual IDbConnection* getGameDatabase() = 0;
	//! A new connection, not open yet (IDbConnection::open).
	virtual IDbConnection* newDbConnection() = 0;
	//! New results. columns: the columns a select returns (NULL: all); kept as a pointer, so it must outlive the
	//! results. single: a query that is stepped once.
	virtual IDbResults* newDbResults(const char* columns, bool single) = 0;
	//! Whether the gamecore should validate the game database after loading it.
	virtual bool shouldValidateGameDatabase() = 0;

	// World Builder maps
	//! Loads a map file into map, replacing all of its contents (the variable-size parts through its storage
	//! virtuals). scenario: also the scenario data. Type indices in the map refer to typeDesc. On failure the map is left
	//! in whatever state the failed load produced.
	virtual bool loadWbMap(WbMap* map, const wchar_t* filename, const WbTypeDesc* typeDesc, bool scenario) = 0;
	//! Writes map to a map file. scenario: also the scenario data.
	virtual bool saveWbMap(const WbMap* map, const wchar_t* filename, const WbTypeDesc* typeDesc, bool scenario) = 0;
	//! The number of playable civs in a map file, without loading it.
	virtual VpInterface::uint32 previewWbMapPlayableCivCount(const wchar_t* filename) = 0;

	// Logs (VpEngineLogging.h)
	//! Appends text (UTF-8, one message) to the log channel, created if necessary. modifier: Logging::Level | Logging::Flags.
	//! May be called from any thread.
	virtual void log(const char* channel, const char* text, int modifier = 0) = 0;

	// Files (VpEngineFiles.h)
	//! The absolute path (UTF-8) of a folder or file the engine knows (EnginePath); a folder ends with a separator. An
	//! empty string if the engine has none. The text stays valid as long as the engine.
	virtual const char* getPath(VpInterface::int32 path) = 0;
	//! Whether the engine's virtual file system has a file of this name (UTF-8, relative to its roots, e.g. a map
	//! script).
	virtual bool fileExists(const char* name) = 0;
	//! Resolves a map script path to the engine's file system. buffer receives a zero-terminated path (UTF-8) of at
	//! most buffer.count bytes. false: not found.
	virtual bool getEvaluatedMapScriptPath(const char* path, const Array<char>& buffer) = 0;

	// Scripting (!VpScripting.h)
	//! A new Lua state of the engine for the gamecore's own scripts (e.g. a map script), with the gamecore API
	//! registered; name identifies it in the engine's logs. NULL if the engine has none. Free it with release().
	virtual IRemoteLuaState* createRemoteLuaState(const char* name) = 0;
	//! Fires the script event eventId (an index into IGamecore::getScriptEvents) with argCount arguments of the types
	//! the registry declares. Returns whether at least one listener ran; false if there is none (or no script system).
	//! result: NULL for a Hook; otherwise it receives the combined result (TestAll/TestAny: Boolean, Accumulate:
	//! Integer), and is left alone when false is returned.
	virtual bool fireScriptEvent(VpInterface::uint32 eventId, const ScriptValue* args, VpInterface::int32 argCount,
		ScriptValue* result) = 0;

	// Engine services. The gamecore queries them once, in oneTimeInit; each pointer stays valid until the dll is
	// unloaded.
	//! Never NULL.
	virtual IEngineSession* getSession() = 0;
	//! Never NULL.
	virtual IEngineNetwork* getNetwork() = 0;
	//! NULL if the engine has no user interface; the gamecore then uses its stand-in (VpEngineUserInterface.h).
	virtual IEngineUserInterface* getUserInterface() = 0;
	//! NULL if the engine shows no gameplay events; the gamecore then uses its stand-in (VpEngineGameplayEvents.h).
	virtual IEngineGameplayEvents* getGameplayEvents() = 0;
	//! NULL if the engine has no achievements; the gamecore then uses its stand-in (VpEngineAchievements.h).
	virtual IEngineAchievements* getAchievements() = 0;
	//! NULL if the engine has no binary patches; the gamecore then uses its stand-in (VpEngineBinaryPatches.h).
	virtual IEngineBinaryPatches* getBinaryPatches() = 0;

	// Mods and DLC
	//! Whether the mod (its id, UTF-8) is active, in any version.
	virtual bool isModActivated(const char* modId) = 0;
	//! Whether the scenario (FiraxisScenario) is the one being played: isModActivated for its mod.
	virtual bool isScenarioActive(VpInterface::int32 scenario) = 0;
	//! Whether the package (FiraxisPackage) is installed and owned by the current user.
	virtual bool isDLCValid(VpInterface::int32 package) = 0;

	// Application state
	//! A player option (PlayerOptionTypes) of the local user.
	virtual bool getPlayerOption(VpInterface::int32 playerOption) = 0;
	//! The application is shutting down.
	virtual bool getDone() = 0;
	//! FireTuner has been connected at some point in this session.
	virtual bool tunerEverConnected() = 0;
	//! Shows an error message (UTF-8) and waits until the user has closed it, unless the user has turned off error popups.
	virtual void showError(const char* message) = 0;
	//! Shows the message like showError and ends the application. Never returns.
	virtual void exitGame(const char* message) = 0;
	//! Shows an error message with a title (both UTF-8) above the game and waits for the answer (ErrorBoxAnswer).
	//! buttons: ErrorBoxButtons. It does not look at the user's setting for error popups: the caller has to. Any thread
	//! may call it.
	virtual VpInterface::int32 showErrorBox(const char* title, const char* message, VpInterface::int32 buttons) = 0;

	// Content packages
	//! For the message when the game database does not fit this gamecore: the installed packages that can replace its
	//! tables whatever mods are active, as one readable text (UTF-8). Empty: none, or not known. Stays valid.
	virtual const char* getSuspectContentPackages() = 0;
};

#endif
