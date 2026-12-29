-- Completes the gamecore's Lua API. The DLL runs this file in every Lua context right after it registered its API there
-- (LuaSupport::DoPostProcess in LegacyLuaSupport.cpp), so Game, Map, Player, Team, LuaTypes and so on are globals here,
-- and globals set here are visible wherever the API is.
-- The DLL also sets the global vpdllinternals, its own table; getmetatable in it is the one of Lua's debug library,
-- which most contexts do not have.

print("POSTPROCESS!") ;

-- include does not complain about a file it cannot find
local function load( file )
	if #include(file) == 0 then error(file .. " not found", 0) end
end

load("GamecorePostAdapters.lua") ;

Players = {} ;
Teams = {} ;
for i = 0, 63 do
	Players[i] = LuaTypes.Player.GetByID(i) ;
	Teams[i] = LuaTypes.Team.GetByID(i) ;
end

load("GamecorePostExtras.lua") ;

-- Only these files need it. It gives access to the metatables, which the DLL hides from the scripts.
vpdllinternals = nil ;
