#pragma once
#ifndef INCLUDED_LEGACY_MODPACK_MAKER
#define INCLUDED_LEGACY_MODPACK_MAKER

typedef struct lua_State lua_State;

// The script functions of the modpack maker ((5) Modpack Maker for VP). They copy the active mods into
// Assets\DLC\VP_MODPACK. They only work with files of the game, so they belong to the bridge.

namespace Legacy
{
	//! Adds the functions to the table Game of L. Call it after the gamecore has registered its API there.
	void registerModpackMaker(lua_State* L);
}

#endif
