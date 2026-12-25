#pragma once
#ifndef VP_SCRIPTING_SUPPORT
#define VP_SCRIPTING_SUPPORT

#include "!CvScriptingUID.h"
#include "!VPScripting.h"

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

class ScriptingContextHandle;

class ScriptingContext {
public:
	virtual void notifyDatabaseCached() = 0; // Gamecore scripting api might have changed!
	virtual void notifyGameCoreDllUnload(bool processExit) = 0;
protected:
	~ScriptingContext() {} // contexts are never deleted through this interface
};

namespace ScriptingSupport {
	ScriptingContextHandle* registerContext( ScriptingContext* context );
	void unregisterContext( ScriptingContextHandle* handle );
	void registerApi( IScriptApiCollector* collector );

	//! The gamecore's implementation of IScriptApi (ScriptingSupport.cpp)
	IScriptApi* getScriptApi();
	//! Runs a function written against the Lua API mirror (!CvLuaApiBase.cpp)
	VPInterface::int32 executeLuaApi(ScriptFunction function, ScriptCall* call, bool bWriting);
#if defined(VPDEBUG)
	//! "Table.Function" of a registered function, for diagnostics; NULL if unknown.
	const char* debugFunctionName(ScriptFunction function);
#endif
}


/*
class VirtualLuaState {
	virtual bool runScript( const char* file ) ;
	virtual bool callGlobal( const char* obj ) ;
	
	void push
}

namespace Client {
	VirtualLuaState* newClientsideLuaState( const char* name ) ;
	void releaseClientsideLuaState( VirtualLuaState* state ) ;
	bool runScriptFromVFS( lua_State* L, const char* name ) ;
}




*/

#endif