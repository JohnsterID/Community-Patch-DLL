-- Loaded by GamecorePost.lua.
--
-- Adapters for script functions that take tables. The gamecore no longer accepts tables as input (a table passed to it
-- arrives as an opaque value it cannot read), so it registers these functions under other names with plain
-- arguments; the adapters below unpack the tables and take the original names.

-- Kept as locals: the adapters must not depend on what scripts do to these globals later.
local type, error, pairs, ipairs, unpack, tonumber, format = type, error, pairs, ipairs, unpack, tonumber, string.format ;
local Game, Player, City, Fractal = Game, Player, City, Fractal ;

-- Fractal: flags tables ({ FRAC_WRAP_X = true, ... }; any non-nil value sets a flag) -> the sum of the Fractal.FRAC_* bits
if Fractal and Fractal.CreateWithFlagBits then
	local flagNames = { "FRAC_WRAP_X", "FRAC_WRAP_Y", "FRAC_PERCENT", "FRAC_POLAR", "FRAC_CENTER_RIFT", "FRAC_INVERT_HEIGHTS" } ;
	local function flagBits( flags, argn, fname )
		if type(flags) ~= "table" then
			error(format("bad argument #%d to '%s' (table expected, got %s)", argn, fname, type(flags)), 3) ;
		end
		local bits = 0 ;
		for _, name in ipairs(flagNames) do
			if flags[name] ~= nil then bits = bits + Fractal[name] end
		end
		return bits ;
	end

	local CreateWithFlagBits = Fractal.CreateWithFlagBits ;
	Fractal.Create = function( iNewXs, iNewYs, iGrain, flags, iFracXExp, iFracYExp )
		return CreateWithFlagBits(iNewXs, iNewYs, iGrain, flagBits(flags, 4, "Create"), iFracXExp, iFracYExp) ;
	end

	local CreateRiftsWithFlagBits = Fractal.CreateRiftsWithFlagBits ;
	Fractal.CreateRifts = function( iNewXs, iNewYs, iGrain, flags, pRifts, iFracXExp, iFracYExp )
		return CreateRiftsWithFlagBits(iNewXs, iNewYs, iGrain, flagBits(flags, 4, "CreateRifts"), pRifts, iFracXExp, iFracYExp) ;
	end

	local BuildRidgesWithFlagBits = Fractal.BuildRidgesWithFlagBits ;
	Fractal.BuildRidges = function( frac, iNumSeeds, flags, iBlendRidge, iBlendFract )
		return BuildRidgesWithFlagBits(frac, iNumSeeds, flagBits(flags, 3, "BuildRidges"), iBlendRidge, iBlendFract) ;
	end
end

-- player:SetPersona({ Boldness = 7, ... }): sets every trait whose value is a number (unknown traits are ignored)
if Player and Player.SetPersonaTrait then
	local SetPersonaTrait = Player.SetPersonaTrait ;
	Player.SetPersona = function( player, persona )
		if type(persona) ~= "table" then error("SetPersona requires a table argument", 2) end
		for trait, value in pairs(persona) do
			if type(trait) == "string" and tonumber(value) then SetPersonaTrait(player, trait, value) end
		end
	end
end

-- player:SetEconomicStrategies(ids) / player:SetMilitaryStrategies(ids): anything but a table enables none
local function strategiesAdapter( setIDs )
	return function( player, ids )
		if type(ids) == "table" then return setIDs(player, unpack(ids, 1, #ids)) end
		return setIDs(player) ;
	end
end
if Player and Player.SetEconomicStrategyIDs then
	Player.SetEconomicStrategies = strategiesAdapter(Player.SetEconomicStrategyIDs) ;
end
if Player and Player.SetMilitaryStrategyIDs then
	Player.SetMilitaryStrategies = strategiesAdapter(Player.SetMilitaryStrategyIDs) ;
end

-- player/city:GetCompetitiveSpawnUnitType(bIncludeRanged, ..., bRandom, unitCombatIDs): unitCombatIDs is a table or nil
local function spawnAdapter( getForCombats )
	return function( obj, bIncludeRanged, bIncludeShips, bIncludeRecon, bIncludeUUs, bNoResource, bMinorCivGift, bRandom, unitCombatIDs )
		if unitCombatIDs == nil then
			return getForCombats(obj, bIncludeRanged, bIncludeShips, bIncludeRecon, bIncludeUUs, bNoResource, bMinorCivGift, bRandom) ;
		end
		if type(unitCombatIDs) ~= "table" then error("Argument must be table or nil", 2) end
		return getForCombats(obj, bIncludeRanged, bIncludeShips, bIncludeRecon, bIncludeUUs, bNoResource, bMinorCivGift, bRandom, unpack(unitCombatIDs, 1, #unitCombatIDs)) ;
	end
end
if Player and Player.GetCompetitiveSpawnUnitTypeForCombats then
	Player.GetCompetitiveSpawnUnitType = spawnAdapter(Player.GetCompetitiveSpawnUnitTypeForCombats) ;
end
if City and City.GetCompetitiveSpawnUnitTypeForCombats then
	City.GetCompetitiveSpawnUnitType = spawnAdapter(City.GetCompetitiveSpawnUnitTypeForCombats) ;
end

-- Functions that return structured data. The gamecore returns only records, tables (sequences of records,
-- columns named once) and lists; it registers the functions whose results had other shapes as <name>Rows,
-- and the adapters below rebuild the original tables. Results whose first value is nil are passed on
-- unchanged.
local function adapt( tab, name, rebuild )
	local rows = tab and tab[name .. "Rows"] ;
	if not rows then return end
	local function finish( ... )
		if (...) == nil then return ... end
		return rebuild(...) ;
	end
	tab[name] = function( ... ) return finish(rows(...)) end
end
-- Child rows (parentColumn: the parent's row number) -> a list field of each parent, entries made by entry(row)
local function attach( parents, children, parentColumn, field, entry )
	for i = 1, #parents do parents[i][field] = {} end
	for i = 1, #children do
		local list = parents[children[i][parentColumn]][field] ;
		list[#list + 1] = entry(children[i]) ;
	end
end
local function xy( row ) return { X = row.X, Y = row.Y } end

-- Game.GetReplayMessage(i): message, plots (only if the message has plots)
adapt(Game, "GetReplayMessage", function( message, plots )
	if plots then
		message.Plots = {} ;
		for i = 1, #plots do message.Plots[i] = xy(plots[i]) end
	end
	return message ;
end) ;
-- Game.GetReplayMessages(): messages (HasPlots), plots {Message, X, Y}
adapt(Game, "GetReplayMessages", function( messages, plots )
	for i = 1, #messages do
		local message = messages[i] ;
		if message.HasPlots then message.Plots = {} ; message.HasPlots = nil end
	end
	for i = 1, #plots do
		local list = messages[plots[i].Message].Plots ;
		list[#list + 1] = xy(plots[i]) ;
	end
	return messages ;
end) ;
-- Game.GetAdvisorCounsel(): {Advisor, Index, Text} -> { [advisor] = { [index] = text } } (indices from 0)
adapt(Game, "GetAdvisorCounsel", function( rows )
	local t = {} ;
	for i = 1, #rows do
		local row = rows[i] ;
		if row.Index == 0 then t[row.Advisor] = {} end
		t[row.Advisor][row.Index] = row.Text ;
	end
	return t ;
end) ;
-- player:GetEconomicStrategies() / GetMilitaryStrategies(): {ID, Turns} -> strategy IDs, active turns
local function strategies( rows )
	local ids, turns = {}, {} ;
	for i = 1, #rows do ids[i] = rows[i].ID ; turns[i] = rows[i].Turns end
	return ids, turns ;
end
adapt(Player, "GetEconomicStrategies", strategies) ;
adapt(Player, "GetMilitaryStrategies", strategies) ;
-- player:GetReplayData(): {DataSet, Turn, Value} -> { [dataSet] = { [turn] = value } }
adapt(Player, "GetReplayData", function( rows )
	local t = {} ;
	for i = 1, #rows do
		local row = rows[i] ;
		local data = t[row.DataSet] ;
		if not data then data = {} ; t[row.DataSet] = data end
		if row.Turn ~= nil then data[row.Turn] = row.Value end
	end
	return t ;
end) ;
-- player:GetImprovementOptions(x, y): options, score parts {Option, Key, Value}, yields {Option, Yield, Value}
adapt(Player, "GetImprovementOptions", function( options, parts, yields )
	attach(options, parts, "Option", "ScoreParts", function( row ) return { Key = row.Key, Value = row.Value } end) ;
	for i = 1, #options do options[i].Yields = {} end
	for i = 1, #yields do
		local row = yields[i] ;
		options[row.Option].Yields[row.Yield] = row.Value ;
	end
	return options ;
end) ;
-- player:GetPotentialInternationalTradeRouteDestinations(unit) / ...From(unit, city): destinations, yields
local function destinations( dests, yields )
	attach(dests, yields, "Destination", "Yields", function( row ) return { Mine = row.Mine, Theirs = row.Theirs } end) ;
	return dests ;
end
adapt(Player, "GetPotentialInternationalTradeRouteDestinations", destinations) ;
adapt(Player, "GetPotentialInternationalTradeRouteDestinationsFrom", destinations) ;
