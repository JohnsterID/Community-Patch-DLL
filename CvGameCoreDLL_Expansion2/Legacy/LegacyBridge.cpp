#include "CvGameCoreDLLPCH.h"
#define I_NEED_LEGACY_ACCESS
#include "VpGamecore.h"
#include "LegacyLocalization.h"
#include "LegacyDatabase.h"
#include "LegacyWorldBuilder.h"
#include "LegacyLogging.h"
#include "LegacyFiles.h"
#include "LegacyScripting.h"


static struct LegacyBridgeImplementation : IEngine {
	LegacyBridgeImplementation() {
		getGamecore()->oneTimeInit(this);
	}

	// Localization
	ILocString* newLocString(const char* text) { return legacyNewLocString(text); }
	ILocString* lookupLocString(const char* textKey) { return legacyLookupLocString(textKey); }

	// Database
	IDbConnection* newDbConnection() { return legacyNewDbConnection(); }
	IDbResults* newDbResults(const char* columns, bool single) { return legacyNewDbResults(columns, single); }

	// World Builder maps
	bool loadWbMap(WbMap* map, const wchar_t* filename, const WbTypeDesc* typeDesc, bool scenario) { return legacyLoadWbMap(map, filename, typeDesc, scenario); }
	bool saveWbMap(const WbMap* map, const wchar_t* filename, const WbTypeDesc* typeDesc, bool scenario) { return legacySaveWbMap(map, filename, typeDesc, scenario); }
	VpInterface::uint32 previewWbMapPlayableCivCount(const wchar_t* filename) { return legacyPreviewWbMapPlayableCivCount(filename); }

	// Logs
	void log(const char* channel, const char* text, int modifier) { legacyLog(channel, text, modifier); }

	// Files
	const char* getPath(EnginePath path) { return legacyGetPath(path); }
	bool TEMP_fileExists(const char* name) { return legacyFileExists(name); }

	// Scripting
	IRemoteLuaState* createRemoteLuaState(const char* name) { return legacyCreateRemoteLuaState(name); }
	bool fireScriptEvent(VpInterface::uint32 eventId, const ScriptValue* args, VpInterface::int32 argCount, ScriptValue* result) { return legacyFireScriptEvent(eventId, args, argCount, result); }
} LegacyEngine;


