#pragma once
#ifndef INCLUDED_VP_ENGINE
#define INCLUDED_VP_ENGINE

#include "VpBasicTypes.h"
#include "VpEngineLocalization.h"
#include "VpEngineDatabase.h"
#include "VpEngineLogging.h"
#include "VpEngineFiles.h"
#include "VpEngineScripting.h"
#include "VpScriptEvents.h"

// World Builder maps: VpEngineWorldBuilder.h
struct WbMap;
struct WbTypeDesc;

struct IEngine {
	// Localization
	//! A new string with text as its base text (not looked up). NULL gives an empty string.
	virtual ILocString* newLocString(const char* text) = 0;
	//! A new string with the text of textKey in the current language.
	virtual ILocString* lookupLocString(const char* textKey) = 0;

	// Database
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

	// Script events (VpScriptEvents.h)
	//! Fires the script event eventId (an index into IGamecore::getScriptEvents) with argCount arguments of the types
	//! the registry declares. Returns whether at least one listener ran; false if there is none (or no script system).
	//! result: NULL for a Hook; otherwise it receives the combined result (TestAll/TestAny: Boolean, Accumulate:
	//! Integer), and is left alone when false is returned.
	virtual bool fireScriptEvent(VpInterface::uint32 eventId, const ScriptValue* args, VpInterface::int32 argCount,
		ScriptValue* result) = 0;
};


#endif
