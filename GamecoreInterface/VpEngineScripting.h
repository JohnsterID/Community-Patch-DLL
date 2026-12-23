#pragma once
#ifndef INCLUDED_VP_ENGINE_SCRIPTING
#define INCLUDED_VP_ENGINE_SCRIPTING

#include "!VpBasicTypes.h"
#include "!VpScripting.h"

// Script states the gamecore drives itself (map scripts, the World Builder map loader), as opposed to the script
// contexts that call into the gamecore (!VpScripting.h). Not meant for frequent calls: every runCommand compiles its
// code.

//! A Lua state of the engine, created by IEngine::createRemoteLuaState, or one the engine passed in for the duration of
//! a call. Errors in the scripts are reported by the engine (its script log); the functions return whether they
//! succeeded. Names and code are UTF-8.
struct IRemoteLuaState {
	//! Compiles and runs code as a chunk. false if it does not compile or raises an error.
	virtual bool runCommand(const char* code) = 0;
	//! Runs a script file found through the engine's file system (like include). false if it is not found, does not
	//! compile or raises an error.
	virtual bool runScript(const char* filename) = 0;
	//! Sets the global name to a function that calls function through IScriptApi::execute: IScriptApiTable::addFunction
	//! on the state's global table. To remove it again: runCommand("name = nil").
	virtual void setGlobalFunction(const char* name, ScriptFunction function, VpInterface::uint32 info = 0) = 0;
	//! Ends the gamecore's use of the state. The object is invalid afterwards.
	virtual void release() = 0;

protected:
	~IRemoteLuaState() {}
};

#endif
