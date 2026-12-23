#pragma once
#ifndef INCLUDED_VP_GAME_OBJECTS
#define INCLUDED_VP_GAME_OBJECTS

// DRAFT for review.
//
// How the outbound interfaces refer to game objects. The engine never receives a pointer into the gamecore.
//  - Players and teams: their id (PlayerTypes, TeamTypes).
//  - Plots: the plot index (y * map width + x); -1 for none. A parameter that is a position rather than a plot (a
//    message's flash position, a minimap click) stays a pair of coordinates.
//  - Units, cities and deals, which can die: an ObjectHandle with the object's UID (layout: ScriptUID in
//    !VpScripting.h). A handle may outlive its object; resolving a stale handle gives nothing.
//  - Ids inside network commands stay plain ids (unit id, city id): they are packet contents, resolved by the
//    receiving client.
//  - Enums of the game (CvEnums.h) cross as int32; the parameter name says which enum.

#include "!VpBasicTypes.h"

// The future inbound object interfaces. Only used as tags here.
struct IUnit;
struct ICity;
struct IDeal;

//! A game object that may die, by UID.
//! The one struct the interfaces pass by value: a trivial aggregate of one uint64, which every target passes exactly
//! like a uint64. It is never returned by value, though: MSVC returns any class type from a member function through
//! a hidden pointer, unlike a plain uint64, so getters write it to an out parameter instead.
template<class T>
struct ObjectHandle {
	VpInterface::uint64 uid; //!< 0: none

	static ObjectHandle none() { ObjectHandle h; h.uid = 0; return h; }
	static ObjectHandle fromUID(VpInterface::uint64 uid) { ObjectHandle h; h.uid = uid; return h; }
	bool isNone() const { return uid == 0; }
};

typedef ObjectHandle<IUnit> UnitHandle;
typedef ObjectHandle<ICity> CityHandle;
typedef ObjectHandle<IDeal> DealHandle;

VP_ASSERT_SIZE(UnitHandle, 8, 8);
VP_ASSERT_SIZE(CityHandle, 8, 8);
VP_ASSERT_SIZE(DealHandle, 8, 8);

#endif
