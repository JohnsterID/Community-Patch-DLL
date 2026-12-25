#pragma once
#ifndef INCLUDED_VP_ENGINE_FILES
#define INCLUDED_VP_ENGINE_FILES

// DRAFT for review: names are placeholders.
//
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

#endif
