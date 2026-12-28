#pragma once
#ifndef VP_SCRIPTING_SUPPORT
#define VP_SCRIPTING_SUPPORT

#include "!CvScriptingUID.h"
#include "!VpScripting.h"

namespace ScriptingSupport {
	//! Fails the running script function with a formatted message (printf format). The executor catches it.
	__declspec(noreturn) void throwError(const char* fmt, ...);
	//! Fails the running script function after the host reported an error (ScriptCall functions that returned false).
	__declspec(noreturn) void throwAbort();

	struct ScriptingRegistryEntryCookie {
		typedef void(*RegisterFunction)(IScriptApiCollector*);
		ScriptingRegistryEntryCookie(const char* libname,RegisterFunction entrypoint);
		const char* name;
		RegisterFunction func;
		ScriptingRegistryEntryCookie* next;
	};
}
using namespace ScriptingSupport;

#define REGISTER_SCRIPTING_LIBRARY(NAME,ENTRYPOINT) static ScriptingRegistryEntryCookie SCRIPT_LIB_ENTRY_##NAME(#NAME,&ENTRYPOINT)

namespace ScriptingSupport {
	void registerApi( IScriptApiCollector* collector );

	//! The gamecore's implementation of IScriptApi (ScriptingSupport.cpp)
	IScriptApi* getScriptApi();
	//! Runs a function written against the Lua API mirror (!CvLuaApiBase.cpp)
	VpInterface::int32 executeLuaApi(ScriptFunction function, ScriptCall* call, bool bWriting);
#if defined(VPDEBUG)
	//! "Table.Function" of a registered function, for diagnostics; NULL if unknown.
	const char* debugFunctionName(ScriptFunction function);
#endif
}

#endif