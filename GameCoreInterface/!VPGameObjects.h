#pragma once
#ifndef INCLUDED_VP_GAME_OBJECTS
#define INCLUDED_VP_GAME_OBJECTS

// How the interfaces refer to game objects, and the rules for the object interfaces: IGame (VPCoreGame.h), IMap, IPlot,
// IPlayer, ITeam, IUnit, ICity, IDeal and IGameDeals. They only read. IGameUnsafe (VPCoreGameUnsafe.h) and
// INetworkResponses (VPCoreNetwork.h) change the game; IGameSetup (VPCoreGameSetup.h) creates, loads and ends one.
//
// Referring to objects. The rule, for units, cities, deals and plots:
//  - From the gamecore to the engine (arguments of the engine's functions, return values of the gamecore's):
//     - a reference to the interface (IUnit&) if there always is an object,
//     - a handle (UnitHandle) if there may be none.
//    One exception: a return value of the gamecore's functions that may be none is a pointer (IUnit*, NULL: none).
//    With a handle, the caller would have to ask for the object again, and resolve*() has to return it somehow.
//  - From the engine to the gamecore (arguments of the gamecore's functions, return values of the engine's): always a
//    handle, never a reference or pointer. So the gamecore never has to trust an object that the engine kept.
//  - Structs with several objects (CombatInfo) hold handles in either direction.
//
// Handles
//  - Units, cities and deals, which can die: an ObjectHandle. It holds the object's UID (layout: ObjectUID).
//    getHandle() gives it, IGame::resolve*() turns it back into a pointer, or NULL if the object is gone. The engine also
//    uses it to remember an object. Handles are only good for the running session: saves and network commands name a
//    unit or city by its owner and id.
//  - Plots: the plot index (y * map width + x); -1 for none. Lists of plots hold indices, too. A parameter that is a
//    position rather than a plot (a message's flash position, a minimap click) stays a pair of coordinates.
//  - Players and teams: always their id (PlayerTypes, TeamTypes), in both directions. IGame::getPlayer and getTeam give
//    the object.
//  - Ids inside network commands stay plain ids (unit id, city id): they are packet contents, resolved by the
//    receiving client.
//  - Enums of the game (!VPEnums.h) cross as int32; the comment or the parameter name says which enum. -1: none.
//
// Using objects
//  - Reading needs the read lock whenever another thread could change the game (IGameCore::acquireReadLock). The object
//    interfaces do not check this. Exceptions are marked.
//  - A pointer the engine is given in a call is valid during that call. A pointer it asked for is valid until it
//    releases its lock or calls something that changes the game. The same goes for texts (UTF-8) that are returned.
//    IGame, IMap, IGameDeals, IPlayer, ITeam and IPlot objects do not die like units do, but plots go with their map.
//  - Every object is made by the gamecore. The engine never implements these interfaces and never deletes an object.
//  - Pointer arguments must not be NULL, and ids and plots must be valid, unless noted.
//  - A function that gets the handle of an object that is gone, or none, does nothing and returns false, or -1 for an
//    enum.

#include "!VPBasicTypes.h"

struct IGame;
struct IGameUnsafe;
struct IGameSetup;
struct IGameDeals;
struct IMap;
struct IPlot;
struct IPlayer;
struct ITeam;
struct IUnit;
struct ICity;
struct IDeal;

//! The layout of a UID (ObjectHandle::uid, and ScriptType::UID in !VPScripting.h). The gamecore identifies its objects by UID, never by pointer.
//!  - Index (bits 0-23): 1 or more; 0 means no object. No two live objects share an index, and an index is never
//!    higher than the largest number of UID objects that were alive in the gamecore at the same time (freed indices
//!    are reused first). A host can keep its script-side handles in a single array indexed by it.
//!  - Type tag (bits 24-31): nonzero; the same for all objects of a type.
//!  - Serial (bits 32-63): new for every object, so the full UID tells whether a handle cached at an index still
//!    belongs to the same object.
//! A UID may refer to an object that was deleted in the meantime; the gamecore checks the UIDs it receives.
namespace ObjectUID {
	enum {
		IndexBits = 24,
		TagShift  = 24,
		TagBits   = 8,
		SerialShift = 32
	};
	inline vp_uint32 index(vp_uint64 uid) { return (vp_uint32)(uid & ((1u << IndexBits) - 1)); }
	inline vp_int32 tag(vp_uint64 uid) { return (vp_int32)((uid >> TagShift) & ((1u << TagBits) - 1)); }
}

//! A game object that may die, by UID.
//! The one struct the interfaces pass by value: a trivial aggregate of one uint64, which every target passes exactly
//! like a uint64. It is never returned by value, though: MSVC returns any class type from a member function through
//! a hidden pointer, unlike a plain uint64, so getters write it to an out parameter instead.
template<class T>
struct ObjectHandle {
	vp_uint64 uid; //!< 0: none

	static ObjectHandle none() { ObjectHandle h; h.uid = 0; return h; }
	static ObjectHandle fromUID(vp_uint64 uid) { ObjectHandle h; h.uid = uid; return h; }
	bool isNone() const { return uid == 0; }
};

typedef ObjectHandle<IUnit> UnitHandle;
typedef ObjectHandle<ICity> CityHandle;
typedef ObjectHandle<IDeal> DealHandle;

VP_ASSERT_SIZE(UnitHandle, 8, 8);
VP_ASSERT_SIZE(CityHandle, 8, 8);
VP_ASSERT_SIZE(DealHandle, 8, 8);

#endif
