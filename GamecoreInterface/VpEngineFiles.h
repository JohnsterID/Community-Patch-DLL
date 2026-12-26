#pragma once
#ifndef INCLUDED_VP_ENGINE_FILES
#define INCLUDED_VP_ENGINE_FILES

// Files: the gamecore reads and writes files itself, with the standard library or the OS. The engine only says where
// the folders and files it knows about are (IEngine::getPath).

//! The folders and files IEngine::getPath knows.
enum EnginePath {
	//! The engine's cache folder (also holds the saved game database and stats.db).
	ENGINE_PATH_CACHE_FOLDER = 0,
	//! The user's config.ini.
	ENGINE_PATH_USER_CONFIG_INI = 1,
	//! The folder the game is installed in, with its Assets folder.
	ENGINE_PATH_GAME_FOLDER = 2,

	NUM_ENGINE_PATHS
};

//! Read access to the engine's game ini file (config.ini), given to the gamecore for the duration of one call
//! (pregame: load the setup from the ini). Do not keep the reference.
//!
//! A key that is missing is added to the ini with its description and default value; the default is then returned.
//! Reads do not change the reader, even when they add a missing key.
//!
//! Text a getter returns is valid until the reader is released (for this reader: the end of the call it was given to).
struct IIniReader {
	//! The value of szKey in szGroup.
	virtual const char* getString(const char* szGroup, const char* szKey, const char* szDescription, const char* szDefault) = 0;
	virtual int getInt(const char* szGroup, const char* szKey, const char* szDescription, int iDefault) = 0;

protected:
	~IIniReader() {}
};

#endif
