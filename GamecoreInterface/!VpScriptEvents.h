#pragma once
#ifndef INCLUDED_VP_SCRIPT_EVENTS
#define INCLUDED_VP_SCRIPT_EVENTS

#include "!VpBasicTypes.h"
#include "!VpScripting.h"

// DRAFT for review.
//
// Script events: the gamecore notifies or asks scripts (GameEvents.<Name> in Lua). The gamecore declares every event it
// fires in a registry; the host gets it through IGamecore::getScriptEvents and fires by id (IEngine::fireScriptEvent).
//
// Ids are indices into the registry. They are stable for the lifetime of the dll, but not across versions: hosts and
// scripts must never store them. The name is the stable key.

//! How the listeners' results are combined.
namespace ScriptEventKind {
	enum Kind {
		Hook       = 0, //!< all listeners run, results are ignored
		TestAll    = 1, //!< result (Boolean): true if every listener returned true
		TestAny    = 2, //!< result (Boolean): true if at least one listener returned true
		Accumulate = 3  //!< result (Integer): the sum of the listeners' results, starting from 0
	};
}

//! One registry entry. Plain data, owned by the gamecore and valid until the dll is unloaded.
struct ScriptEventDesc {
	const char* name;                 //!< the script-visible name (UTF-8); the variants of an event share it
	const char* argNames;             //!< the arguments' names, comma-separated, without spaces ("" for none)
	const VpInterface::int32* argTypes; //!< argCount ScriptType values: Integer, Number, Boolean or String
	VpInterface::int32 kind;          //!< ScriptEventKind::Kind
	VpInterface::int32 argCount;
};
VP_ASSERT_SIZE(ScriptEventDesc, 20, 32);

// Arguments of an event are ScriptValues of the primitive types Integer, Number, Boolean and String. The text of a
// String is the gamecore's and stays valid until fireScriptEvent returns.

#endif
