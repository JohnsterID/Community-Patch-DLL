#pragma once
#ifndef INCLUDED_VP_ENGINE
#define INCLUDED_VP_ENGINE

#include "!VpArray.h"
#include "!VpBasicTypes.h"
#include "VpEngineLocalization.h"
#include "VpEngineDatabase.h"
#include "VpEngineLogging.h"
#include "VpEngineFiles.h"
#include "VpEngineScripting.h"
#include "!VpScriptEvents.h"
#include "VpEngineSession.h"
#include "VpEngineNetwork.h"
#include "VpEngineUserInterface.h"
#include "VpEngineGameplayEvents.h"
#include "VpEngineAchievements.h"
#include "VpEngineBinaryPatches.h"

// World Builder maps: VpEngineWorldBuilder.h
struct WbMap;
struct WbTypeDesc;

//! The Firaxis content packages (DLC and expansions). The set is final; the engine maps each to its package id.
namespace FiraxisPackage {
	enum Type {
		DLC_01,        //!< 293C1EE3-1176-44f6-AC1F-59663826DE74
		DLC_02,        //!< B685D5DE-7CCA-4e75-81B4-2F60754E6330
		DLC_03,        //!< ECF7C605-BA11-4CAC-8D80-D71306AAC471
		DLC_04,        //!< B3030D39-C0D8-4bc7-91B1-7AD1CAF585AB
		DLC_05,        //!< 112C22B2-5308-42b6-B734-171CCAB3037B
		DLC_06,        //!< BBB0D085-A0B1-4475-B007-3E549CF3ADC3 (Wonders of the Ancient World)
		DLC_07,        //!< EA67AED5-5859-4875-BF3A-360FE9E55D1B
		DLC_DELUXE,    //!< 7459BA32-5764-44ae-8E95-01AD0E0EFD48
		DLC_SP_MAPS,   //!< 3F49DF54-68B6-44d1-A930-A168628FAA59
		DLC_SP_MAPS_2, //!< 46EAEFFC-7B1D-443d-BFC8-F825DFEFB094
		DLC_SP_MAPS_3, //!< 4255F5F7-D3AB-4e55-ACEE-4670082040ED
		EXPANSION_1,   //!< 0E3751A1-F840-4e1b-9706-519BF484E59D (Gods and Kings)
		EXPANSION_2,   //!< 6DA07636-4123-4018-B643-6575B4EC336B (Brave New World)
		SHARED,        //!< 8871E748-29A4-4910-8C57-8C99E32D0167
		TABLET,        //!< CBE91AF6-0683-4326-BC77-58BB489E509F
		COUNT
	};
}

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
	//! results. single: a query that is stepped once (the legacy SingleResult).
	virtual IDbResults* newDbResults(const char* columns, bool single) = 0;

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
	//! The absolute path (UTF-8) of a folder or file the engine knows; a folder ends with a separator. An empty string
	//! if the engine has none. The text stays valid as long as the engine.
	virtual const char* getPath(EnginePath path) = 0;
	//! TEMPORARY (until the scripting and netcode migration): whether the engine's virtual file system has a file of
	//! this name (UTF-8, relative to its roots, e.g. a map script).
	virtual bool TEMP_fileExists(const char* name) = 0;

	// Scripting (VpEngineScripting.h)
	//! A new Lua state of the engine for the gamecore's own scripts (e.g. a map script), with the gamecore API
	//! registered; name identifies it in the engine's logs. NULL if the engine has none. Free it with release().
	virtual IRemoteLuaState* createRemoteLuaState(const char* name) = 0;

	// Script events (!VpScriptEvents.h)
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

	// DRAFT for review: the remaining small services of the legacy ICvEngineUtility.
	// Not mirrored: GetScriptSystem (scripting interface), netMessageDebugLog (log), the gamecore lock and thread
	// queries (threading model), stripSpecialCharacters (in the gamecore), Init/UninitGlobals (init/shutdown protocol),
	// GetAudioTagIndex (the engine reads the soundscapes from the database), GetAutorun (IEngineSession),
	// IsProcessingGameCoreMessages (IEngineUserInterface).

	// Mods and DLC
	//! Whether the mod (its id, UTF-8) is active, in any version.
	virtual bool isModActivated(const char* modId) = 0;
	//! Whether the package (FiraxisPackage) is installed and owned by the current user.
	virtual bool isDLCValid(VpInterface::int32 package) = 0;

	// Database and map scripts
	//! Whether the gamecore should validate the game database after loading it.
	virtual bool shouldValidateGameDatabase() = 0;
	//! Resolves a map script path to the engine's file system. buffer receives a zero-terminated path (UTF-8) of at
	//! most buffer.count bytes. false: not found.
	virtual bool getEvaluatedMapScriptPath(const char* path, const Array<char>& buffer) = 0;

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
};


#endif
