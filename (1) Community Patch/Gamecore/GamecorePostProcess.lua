function do_gamecore_post( core, vpreg, debug )
	-- Loaded and run by the DLL in every Lua context right after it registered its API there (LuaSupport::DoPostProcess,
	-- part of every RegisterScriptLibraries): core is that context's globals, where the API was registered.
	if core then
		local string = string ;
	
		print("POSTPROCESS!") ;

		-- Adapters for script functions that take tables. The gamecore accepts no tables as input (a table passed to it
		-- arrives as an opaque value it cannot read), so it registers these functions under other names with plain
		-- arguments; the adapters below unpack the tables and take the original names.
		(function()
			local type, error, pairs, ipairs, unpack, tonumber, format = type, error, pairs, ipairs, unpack, tonumber, string.format ;

			-- Fractal: flags tables ({ FRAC_WRAP_X = true, ... }; any non-nil value sets a flag) -> the sum of the Fractal.FRAC_* bits
			local Fractal = core.Fractal ;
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

			local Player = core.Player ;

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
			local City = core.City ;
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

			local Game = core.Game ;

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
		end)();
	
		-- The DLL already put Game, Map, the types (Player, ...) and LuaTypes into core.
		core.Players = {};
		core.Teams = {};

		for i = 0, 63 do
			core.Players[i] = core.LuaTypes.Player.GetByID(i);
			core.Teams[i] = core.LuaTypes.Team.GetByID(i);
		end


		local iterators = { 
			__EVER_CREATED = 0;
			countActiveOrLost = function(tt) return tt.__EVER_CREATED - #tt end;
			tryPop = function(tt) local i = #tt if i > 0 then local val = tt[i]; tt[i] = nil; return val; end end;
			push = function(tt,val) tt[#tt+1] = val end;
			notifyNew = function(tt) tt.__EVER_CREATED = tt.__EVER_CREATED + 1 end;
		}; -- if debug then debug.iterators = iterators; end
	
		local function getSingleValueIterator( nextKeyValPairFunc )
			local initfunc = iterators:tryPop() ;
			if not initfunc then
				local nextfunc = nil ;
				local current_key = nil ;
				local closure = function()
					local current_val ;
					current_key, current_val = nextfunc(current_key) ;
					if current_key == nil then 
						current_val = nil
						nextfunc = nil
						iterators:push(initfunc) ; -- Put the iterator structure back into the pool
					end
					return current_val ;
				end
				initfunc = function( newNextKeyValPairFunc )
					nextfunc = newNextKeyValPairFunc ;
					return closure ;
				end
				iterators:notifyNew();
			end
			return initfunc( nextKeyValPairFunc ) ;
		end
	
		local closure14 = function( func, A,B,C,D ) local ret = (function( arg ) return func( arg, A,B,C,D) end); return ret; end;
	
		(function()
	
			local mttPlayer = debug.getmetatable(core.Players[0]) ;
			mttPlayer.__tostring = function(p) return string.format("Player#%u(%s)",p:GetID(),p:GetName()) end ;
			mttPlayer.__len = function(p) return p:GetID() end ;
		
			local Player = core.Player
			local Players = core.Players ;
		
			local IsAlive = Player.IsAlive ;
			local IsEverAlive = Player.IsEverAlive ;
			local IsMajor = Player.IsMajorCiv ;
			local IsMinor = Player.IsMinorCiv ;
			local IsBarb = Player.IsBarbarian ;
		
			local nextPlayerKeyVal = function( prev, major, minor, barb, dead )
				for it = (prev and prev+1 or 0), 63 do
					local pl = Players[it] ;
					if ((dead and IsEverAlive or IsAlive)(pl)) and ( 
						( major and IsMajor(pl) ) or
						( minor and IsMinor(pl) ) or
						( barb and IsBarb(pl) ) ) 
					then
						return it,pl;
					end
				end
			end
		
			local filters = { get = function(tab,A,B,C,D)
				local val = (A and 0 or 1) + (B and 0 or 2) + (C and 0 or 4) + (D and 0 or 8);
				local ret = tab[val] ;
				if not ret then ret = closure14(nextPlayerKeyVal,A,B,C,D); tab[val] = ret; end
				return ret;
			end;};
		
			local aliveMajorsItFilter = filters:get(true,false,false,false);
			local aliveMajorsIt = function() return getSingleValueIterator(aliveMajorsItFilter) end ;
			Players.Majors = aliveMajorsIt ;
		
			local aliveMinorsItFilter = filters:get(false,true,false,false);
			Players.Minors = function() return getSingleValueIterator(aliveMinorsItFilter) end ;
		
			Players.Filtered = function(includeMajor,includeMinors,includeBarbarians,includeDead)
				return getSingleValueIterator( filters:get(includeMajor,includeMinors,includeBarbarians,includeDead) );
			end;
		
			setmetatable(Players,{ __call = function(_,includeMinors,includeDead) 
				if not includeMinors and not includeDead then return aliveMajorsIt(); end
				return getSingleValueIterator( filters:get(true,includeMinors,false,includeDead) ) ;
			end;});
		end)();
	end
end

