-------------------------------------------------
-- Multiplayer with the mods activated in the Mods menu
--
-- The engine turns Mods-menu mods off when a multiplayer room opens
-- (Modding.ActivateAllowedDLC) and again at the launch. The room screens call
-- ModdedMP.ActivateAllowedDLC instead, and the DLL keeps the mods through the
-- launch. Every player then plays with their own activated mods and DLC, so
-- they must be the same everywhere:
--
--   host -> players: PreGame game options, which the engine sends to everyone:
--     MODMP_MODS = number of mods; per mod (i = 1..n) MODMP_M<i>_G1..G6 = ID,
--     MODMP_M<i>_V = version, MODMP_M<i>_N1..N8 = start of the name;
--     MODMP_DLCS = number of DLC packages; MODMP_D<i>_G1..G6 = package ID.
--     A GUID is 32 hex digits, six numbers of up to 24 bits each.
--   player -> host: a chat line starting with CHAT_TAG, not shown in the chat:
--     "OK <hash>" after the player's own check passed, "?" from the host asks
--     everyone to send it again.
--
-- A player whose mods or DLC differ from the host's gets the list of
-- differences and leaves the room. The host cannot launch until every other
-- human in the room has sent the hash of the host's own list, so a player
-- without this check (no mods, or an older version) cannot be launched with.
-- Such a player sends nothing: after DROP_UNCHECKED seconds the host says so in
-- the room chat (which every version shows) and removes the player.
-------------------------------------------------
ModdedMP = {};

local CHAT_TAG = "~MODMP~ ";
local NAME_INTS = 8;            -- 3 bytes each
local GUID_INTS = 6;
local WAIT_FOR_HOST = 20;       -- seconds before a host that publishes nothing counts as unmodded
local DROP_UNCHECKED = 20;      -- seconds before a player that sends nothing counts as having no check
local DROP_DELAY = 3;           -- seconds between the chat notice and the removal
local POPUP_MAX = 255;          -- bytes of text that Events.FrontEndPopup shows; it cuts a longer text or shows none

local g_tConfirmed = {};        -- host: playerID -> hash the player sent
local g_fRoomTime = nil;        -- player: os.clock() at room entry
local g_strSentHash = nil;      -- player: hash last sent to the host
local g_bLeaving = false;
local g_strLeaveText = nil;     -- player: leave on the next frame with this text
local g_bTickAdded = false;
local g_fnExit = nil;           -- player: the room's exit handler
local g_tWarned = {};           -- host: players already named as not confirmed
local g_tSeen = {};             -- host: playerID -> os.clock() since it is in the room without a confirmation
local g_tDropAt = {};           -- host: playerID -> os.clock() of the removal (false once removed)
local g_fNextHostCheck = 0;

-------------------------------------------------
-- Activated mods and active DLC of this machine
-------------------------------------------------
function ModdedMP.IsActive()
	return #Modding.GetActivatedMods() > 0;
end

local function NormalizeGuid(s)
	local hex = string.lower(tostring(s)):gsub("[^%x]", "");
	if #hex ~= 32 then
		return nil;
	end
	return hex;
end

local function FormatGuid(hex)
	return string.format("%s-%s-%s-%s-%s", hex:sub(1, 8), hex:sub(9, 12), hex:sub(13, 16), hex:sub(17, 20), hex:sub(21, 32));
end

local function LocalMods()
	local tMods = {};
	for _, v in ipairs(Modding.GetActivatedMods()) do
		local hex = NormalizeGuid(v.ID);
		if hex then
			local strName = Modding.GetModProperty(v.ID, v.Version, "Name") or "";
			table.insert(tMods, { ID = hex, Version = v.Version, Name = strName });
		end
	end
	table.sort(tMods, function(a, b) return a.ID < b.ID; end);
	return tMods;
end

local function LocalDLC()
	local tDLC = {};
	for _, id in ipairs(ContentManager.GetAllPackageIDs()) do
		local hex = NormalizeGuid(id);
		if hex and ContentManager.IsActive(id, ContentType.GAMEPLAY) then
			table.insert(tDLC, { ID = hex, PackageID = id });
		end
	end
	table.sort(tDLC, function(a, b) return a.ID < b.ID; end);
	return tDLC;
end

-- Two 31-bit sums, exact in Lua's doubles
local function Hash(s)
	local a, b = 5381, 0;
	for i = 1, #s do
		local c = s:byte(i);
		a = (a * 33 + c) % 2147483647;
		b = (b * 31 + c * 7 + 1) % 2147483629;
	end
	return string.format("%08x%08x", a, b);
end

local function ListHash(tMods, tDLC)
	local t = {};
	for _, m in ipairs(tMods) do
		table.insert(t, m.ID .. ":" .. m.Version);
	end
	table.insert(t, "|");
	for _, d in ipairs(tDLC) do
		table.insert(t, d.ID);
	end
	return Hash(table.concat(t, ";"));
end

-------------------------------------------------
-- PreGame game options
-------------------------------------------------
local function GetOption(strName)
	local iValue = PreGame.GetGameOption(strName);
	if iValue == nil or iValue < 0 then
		return nil;
	end
	return iValue;
end

local function SetGuid(strPrefix, hex)
	for i = 1, GUID_INTS do
		PreGame.SetGameOption(strPrefix .. i, tonumber(hex:sub(i * 6 - 5, i * 6), 16));
	end
end

local function GetGuid(strPrefix)
	local t = {};
	for i = 1, GUID_INTS do
		local iValue = GetOption(strPrefix .. i);
		if iValue == nil then
			return nil;
		end
		table.insert(t, string.format(i < GUID_INTS and "%06x" or "%02x", iValue));
	end
	return table.concat(t);
end

local function SetName(strPrefix, strName)
	strName = strName:gsub("%[.-%]", ""):sub(1, NAME_INTS * 3);
	for i = 1, NAME_INTS do
		local b1, b2, b3 = strName:byte(i * 3 - 2, i * 3);
		PreGame.SetGameOption(strPrefix .. i, (b1 or 0) * 65536 + (b2 or 0) * 256 + (b3 or 0));
	end
end

local function GetName(strPrefix)
	local t = {};
	for i = 1, NAME_INTS do
		local iValue = GetOption(strPrefix .. i) or 0;
		for _, b in ipairs({ math.floor(iValue / 65536) % 256, math.floor(iValue / 256) % 256, iValue % 256 }) do
			if b == 0 then
				return table.concat(t);
			end
			table.insert(t, string.char(b));
		end
	end
	-- drop a cut UTF-8 sequence at the end
	return table.concat(t):gsub("[\192-\255][\128-\191]*$", "");
end

-- The host's list, or nil while the host has published none
local function HostList()
	local iMods = GetOption("MODMP_MODS");
	local iDLCs = GetOption("MODMP_DLCS");
	if iMods == nil or iDLCs == nil then
		return nil;
	end
	local tMods, tDLC = {}, {};
	for i = 1, iMods do
		local hex = GetGuid("MODMP_M" .. i .. "_G");
		if hex == nil then
			return nil;
		end
		table.insert(tMods, { ID = hex, Version = GetOption("MODMP_M" .. i .. "_V") or 0, Name = GetName("MODMP_M" .. i .. "_N") });
	end
	for i = 1, iDLCs do
		local hex = GetGuid("MODMP_D" .. i .. "_G");
		if hex == nil then
			return nil;
		end
		table.insert(tDLC, { ID = hex });
	end
	return tMods, tDLC;
end

-------------------------------------------------
-- Room entry: keep the mods
-------------------------------------------------
-- Replaces Modding.ActivateAllowedDLC() in the room screens. With Mods-menu
-- mods active (the main menu's Multiplayer screen has already turned them off
-- otherwise), only makes PreGame allow every active DLC: a DLC change would
-- reload the game data without the mods.
function ModdedMP.ActivateAllowedDLC()
	if not ModdedMP.IsActive() then
		return Modding.ActivateAllowedDLC();
	end
	print("ModdedMP: " .. #Modding.GetActivatedMods() .. " mods active, DLC not changed");
	if Matchmaking.IsHost() or PreGame.IsHotSeatGame() then
		ModdedMP.AllowActiveDLC();
	end
	return false;
end

-- Host: PreGame allows exactly the active DLC. True if it changed anything.
function ModdedMP.AllowActiveDLC()
	local bChanged = false;
	local tActive = {};
	for _, d in ipairs(LocalDLC()) do
		tActive[d.ID] = true;
	end
	for _, id in ipairs(ContentManager.GetAllPackageIDs()) do
		local hex = NormalizeGuid(id);
		if hex then
			local bAllow = tActive[hex] == true;
			if PreGame.IsDLCAllowed(id) ~= bAllow then
				PreGame.SetDLCAllowed(id, bAllow);
				bChanged = true;
			end
		end
	end
	return bChanged;
end

-------------------------------------------------
-- Host
-------------------------------------------------
function ModdedMP.HostPublish()
	if not ModdedMP.IsActive() or not Matchmaking.IsHost() or PreGame.IsHotSeatGame() then
		return;
	end
	local tMods, tDLC = LocalMods(), LocalDLC();
	local tOldMods, tOldDLC = HostList();
	local bChanged = ModdedMP.AllowActiveDLC();
	if tOldMods == nil or ListHash(tOldMods, tOldDLC) ~= ListHash(tMods, tDLC) then
		for i, m in ipairs(tMods) do
			SetGuid("MODMP_M" .. i .. "_G", m.ID);
			PreGame.SetGameOption("MODMP_M" .. i .. "_V", m.Version);
			SetName("MODMP_M" .. i .. "_N", m.Name);
		end
		for i, d in ipairs(tDLC) do
			SetGuid("MODMP_D" .. i .. "_G", d.ID);
		end
		PreGame.SetGameOption("MODMP_MODS", #tMods);
		PreGame.SetGameOption("MODMP_DLCS", #tDLC);
		bChanged = true;
		print("ModdedMP: host published " .. #tMods .. " mods, " .. #tDLC .. " DLC, " .. ListHash(tMods, tDLC));
	end
	if bChanged then
		Network.BroadcastGameSettings();
		Network.SendChat(CHAT_TAG .. "?");
	end
end

-- The hash every player must send
local function HostHash()
	return ListHash(LocalMods(), LocalDLC());
end

-- Host: may the game start? Also the players it still waits for.
function ModdedMP.CanLaunch()
	if not ModdedMP.IsActive() or not Matchmaking.IsHost() or PreGame.IsHotSeatGame() then
		return true, {};
	end
	local strHash = HostHash();
	local tWaiting = {};
	for i = 0, GameDefines.MAX_MAJOR_CIVS - 1 do
		if i ~= Matchmaking.GetLocalID() and Network.IsPlayerConnected(i) then
			if g_tConfirmed[i] ~= strHash then
				table.insert(tWaiting, i);
			end
		end
	end
	return #tWaiting == 0, tWaiting;
end

function ModdedMP.OnPlayerDisconnected(playerID)
	g_tConfirmed[playerID] = nil;
	g_tWarned[playerID] = nil;
	g_tSeen[playerID] = nil;
	g_tDropAt[playerID] = nil;
end

local function PlayerName(playerID)
	for _, p in ipairs(Matchmaking.GetPlayerList() or {}) do
		if p.playerID == playerID then
			return p.playerName;
		end
	end
	return tostring(playerID);
end

-- Host, about once a second while the room is shown: a player that has sent
-- nothing (every player with this check confirms or leaves within seconds) is
-- told why in the room chat and removed, instead of holding the room.
local function HostTick()
	if not ModdedMP.IsActive() or not Matchmaking.IsHost() or PreGame.IsHotSeatGame()
		or PreGame.GameStarted() or ContextPtr:IsHidden() then
		return;
	end
	local fNow = os.clock();
	if fNow < g_fNextHostCheck then
		return;
	end
	g_fNextHostCheck = fNow + 1;
	for i = 0, GameDefines.MAX_MAJOR_CIVS - 1 do
		if i ~= Matchmaking.GetLocalID() and Network.IsPlayerConnected(i) and g_tConfirmed[i] == nil then
			g_tSeen[i] = g_tSeen[i] or fNow;
			if g_tDropAt[i] == nil and fNow - g_tSeen[i] > DROP_UNCHECKED then
				local strText = Locale.ConvertTextKey("TXT_KEY_MODMP_NO_CHECK", PlayerName(i));
				print("ModdedMP: player " .. i .. " sent no mod check in " .. DROP_UNCHECKED .. " s, removing: " .. strText);
				Network.SendChat(strText);
				g_tDropAt[i] = fNow + DROP_DELAY;
			elseif g_tDropAt[i] and fNow >= g_tDropAt[i] then
				g_tDropAt[i] = false;
				print("ModdedMP: player " .. i .. " removed (no mod check)");
				Matchmaking.KickPlayer(i);
			end
		end
	end
end

-- Host: name a player that has not confirmed once, not on every update
function ModdedMP.ShouldWarn(playerID)
	if g_tWarned[playerID] then
		return false;
	end
	g_tWarned[playerID] = true;
	print("ModdedMP: launch held, player " .. playerID .. " has not confirmed the host's mods and DLC");
	return true;
end

-------------------------------------------------
-- Player
-------------------------------------------------
local function Describe(tMine, tTheirs, bMods)
	local tLines = {};
	local tByID = {};
	for _, v in ipairs(tTheirs) do
		tByID[v.ID] = v;
	end
	local tMineByID = {};
	for _, v in ipairs(tMine) do
		tMineByID[v.ID] = v;
		local h = tByID[v.ID];
		if h == nil then
			table.insert(tLines, Locale.ConvertTextKey(bMods and "TXT_KEY_MODMP_EXTRA_MOD" or "TXT_KEY_MODMP_EXTRA_DLC",
				bMods and (v.Name ~= "" and v.Name or FormatGuid(v.ID)) or ContentManager.GetPackageDescription(v.PackageID), v.Version or 0));
		elseif bMods and h.Version ~= v.Version then
			table.insert(tLines, Locale.ConvertTextKey("TXT_KEY_MODMP_OTHER_VERSION", v.Name, h.Version, v.Version));
		end
	end
	for _, h in ipairs(tTheirs) do
		if tMineByID[h.ID] == nil then
			local strName;
			if bMods then
				strName = h.Name ~= "" and h.Name or FormatGuid(h.ID);
			else
				strName = FormatGuid(h.ID);
				for _, id in ipairs(ContentManager.GetAllPackageIDs()) do
					if NormalizeGuid(id) == h.ID then
						strName = ContentManager.GetPackageDescription(id);
					end
				end
			end
			table.insert(tLines, Locale.ConvertTextKey(bMods and "TXT_KEY_MODMP_MISSING_MOD" or "TXT_KEY_MODMP_MISSING_DLC", strName, h.Version or 0));
		end
	end
	return tLines;
end

-- The text for leaving because of the differences in tLines: as many lines as
-- the popup can show, then how many more there are.
local function MismatchText(tLines)
	local strText = Locale.ConvertTextKey("TXT_KEY_MODMP_MISMATCH") .. "[NEWLINE]";
	for i, strLine in ipairs(tLines) do
		local strMore = i < #tLines and "[NEWLINE]" .. Locale.ConvertTextKey("TXT_KEY_MODMP_MORE", #tLines - i) or "";
		if #strText + #"[NEWLINE]" + #strLine + #strMore > POPUP_MAX then
			return strText .. "[NEWLINE]" .. Locale.ConvertTextKey("TXT_KEY_MODMP_MORE", #tLines - i + 1);
		end
		strText = strText .. "[NEWLINE]" .. strLine;
	end
	return strText;
end

-- One per-frame handler for this screen: a pending leave (player) and HostTick
local function AddTick()
	if g_bTickAdded then
		return;
	end
	g_bTickAdded = true;
	Events.LocalMachineAppUpdate.Add(function()
		HostTick();
		if g_strLeaveText == nil then
			return;
		end
		local strLeave = g_strLeaveText;
		g_strLeaveText = nil;
		if g_fnExit then
			g_fnExit(); -- the room's own exit: leave the game and close the room
		else
			Matchmaking.LeaveMultiplayerGame();
		end
		Events.FrontEndPopup.CallImmediate(strLeave);
	end);
end

local function Leave(strText)
	if g_bLeaving then
		return;
	end
	g_bLeaving = true;
	print("ModdedMP: leaving: " .. strText);
	-- One frame later: the room may still be opening (JoiningRoom queues it and then closes itself),
	-- and closing it from inside that would bring the joining screen back, which re-enters the room.
	-- (Not ContextPtr:SetUpdate: the room's countdown code clears that.)
	g_strLeaveText = strText;
	AddTick();
end

-- Player (not host): compare with the host's list; leave on a difference.
function ModdedMP.CheckHost()
	if Matchmaking.IsHost() or PreGame.IsHotSeatGame() or g_bLeaving then
		return;
	end
	g_fRoomTime = g_fRoomTime or os.clock();
	local tHostMods, tHostDLC = HostList();
	if tHostMods == nil then
		if os.clock() - g_fRoomTime > WAIT_FOR_HOST then
			if ModdedMP.IsActive() then
				Leave(Locale.ConvertTextKey("TXT_KEY_MODMP_HOST_UNMODDED"));
			end
		end
		return;
	end
	local tMods, tDLC = LocalMods(), LocalDLC();
	local strHash = ListHash(tMods, tDLC);
	if strHash ~= ListHash(tHostMods, tHostDLC) then
		local tLines = Describe(tMods, tHostMods, true);
		for _, s in ipairs(Describe(tDLC, tHostDLC, false)) do
			table.insert(tLines, s);
		end
		print("ModdedMP: differences from the host: " .. table.concat(tLines, " "));
		Leave(MismatchText(tLines));
		return;
	end
	-- Not to a running game: its host is out of the room and would see the line in the game's chat.
	if g_strSentHash ~= strHash and not PreGame.GameStarted() then
		g_strSentHash = strHash;
		Network.SendChat(CHAT_TAG .. "OK " .. strHash);
		print("ModdedMP: same mods and DLC as the host, " .. strHash);
	end
end

-- True once this room has decided to leave (until it is shown again)
function ModdedMP.IsLeaving()
	return g_bLeaving;
end

-- Room shown; fnExit leaves the game and closes the room
function ModdedMP.OnRoomShown(fnExit)
	g_fnExit = fnExit;
	g_fRoomTime = os.clock();
	g_strSentHash = nil;
	g_bLeaving = false;
	g_tConfirmed = {};
	g_tWarned = {};
	g_tSeen = {};
	g_tDropAt = {};
	AddTick();
end

-------------------------------------------------
-- Chat: true if the line was ours (then it is not shown)
-------------------------------------------------
function ModdedMP.OnChat(fromPlayer, text)
	if type(text) ~= "string" or text:sub(1, #CHAT_TAG) ~= CHAT_TAG then
		return false;
	end
	local strBody = text:sub(#CHAT_TAG + 1);
	if strBody == "?" then
		if fromPlayer == Matchmaking.GetHostID() then
			g_strSentHash = nil;
			ModdedMP.CheckHost();
		end
	elseif Matchmaking.IsHost() then
		local strHash = strBody:match("^OK (%x+)$");
		if strHash then
			g_tConfirmed[fromPlayer] = strHash;
			print("ModdedMP: player " .. fromPlayer .. " confirmed " .. strHash .. (strHash == HostHash() and "" or " (differs)"));
		end
	end
	return true;
end

-------------------------------------------------
-- Game options summary: the mods the game runs
-------------------------------------------------
function ModdedMP.GetModsSummary()
	local tLines = {};
	for _, m in ipairs(LocalMods()) do
		table.insert(tLines, string.format("[ICON_BULLET] %s (v. %i)", m.Name, m.Version));
	end
	return tLines;
end
