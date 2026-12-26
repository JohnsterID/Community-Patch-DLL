#pragma once
#ifndef INCLUDED_VP_CONSTANTS
#define INCLUDED_VP_CONSTANTS

// Limits and other constants. Copied from the legacy CvDLLUtilDefines.h, which stays for old build setups and must not
// be included together with this header.
//
// They are Firaxis' own, from the header of the definitions the exe and the dll share: the exe was compiled with these
// values. So they are part of the contract, also where neither the interface nor the bridge uses the name. A different
// value still compiles, but then the two sides disagree. MAX_MAJOR_CIVS is the one exception (see there).

#ifdef MAX_PLAYERS
#error "The legacy CvDLLUtilDefines.h was included before !VpConstants.h."
#endif

#include <limits.h>

// ---- Build setting. scripts/release.py switches the 43 civ line on and off.

// Edit this to change the number of available major civs
// Valid values are 2 to 62, 34 seems to be the accepted "improved" value
// For the default value of 22, just comment the line out
// #define MOD_GLOBAL_MAX_MAJOR_CIVS (34)
// #define MOD_GLOBAL_MAX_MAJOR_CIVS (43)
// #define MOD_GLOBAL_MAX_MAJOR_CIVS (62)

// ---- Players and teams

// Fixed by the exe. Firaxis: "do not change this or have MAX_PLAYERS exceed it - this will require the engine to be
// rebuilt"
#define REALLY_MAX_PLAYERS (80)
#define REALLY_MAX_TEAMS (80)

// Fixed by the exe: 63 slots for major and minor civs, and the barbarians in the slot after them.
#define MAX_CIV_PLAYERS (63)
#define MAX_CIV_TEAMS (MAX_CIV_PLAYERS)

// Not fixed: how the slots are divided between major and minor civs. The exe was compiled with 22; more is a mod
// feature (the 43 civ version), at the expense of the minor civs.
#if defined(MOD_GLOBAL_MAX_MAJOR_CIVS)
#define MAX_MAJOR_CIVS MOD_GLOBAL_MAX_MAJOR_CIVS
#else
#define MAX_MAJOR_CIVS (22)
#endif
#define MAX_MINOR_CIVS (MAX_CIV_PLAYERS - MAX_MAJOR_CIVS)

#define MAX_PLAYERS (MAX_CIV_PLAYERS + 1)
#define MAX_TEAMS (MAX_PLAYERS)

// The barbarians: fixed by the exe. These need PlayerTypes and TeamTypes where they are used.
#define BARBARIAN_PLAYER ((PlayerTypes)MAX_CIV_PLAYERS)
#define BARBARIAN_TEAM ((TeamTypes)MAX_CIV_TEAMS)
// The team of observers, by Firaxis' convention the last slot of a major civ. This only works because observer mode is
// multiplayer/debug only and multiplayer only supports 12 max players (due to map player restrictions).
#define OBSERVER_TEAM ((TeamTypes)(MAX_MAJOR_CIVS-1))

// ---- Plots

// A coordinate that is none, in x or y. Shared with the exe. Not -1, since that is a valid wrap coordinate.
#define INVALID_PLOT_COORD (-(INT_MAX))

// ---- Other

// Fixed by the exe: the most units and cities it shows as damaged by one area attack (CombatInfo::damageMembers).
#define MAX_DAMAGE_MEMBER_COUNT 32
// The version of the exe's save header (CvSavedGameHeader) from which on the pregame data has a version of its own. Not
// used at present.
#define CVHEADER_VERSIONING_STARTED 7

#endif
