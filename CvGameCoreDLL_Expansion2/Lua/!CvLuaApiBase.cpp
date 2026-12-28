//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//!	 \file		!CvLuaApiBase.cpp
//!  \brief     The Lua API mirror (!CvLuaApiBase.h): errors and the executors that run
//!				the gamecore's script functions on a ScriptCall.
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#include "CvGameCoreDLLPCH.h"
#include "!CvLuaApiBase.h"
#include "!VpScriptingSupport.h"
#include <stdarg.h>
#include <stdio.h>

namespace CvLuaApiBase {

	const ScriptValue NilValue = ScriptValue();

	namespace {
		struct ScriptError { char text[512]; };
		struct ScriptAbort {};

		__declspec(noreturn) void throwFormatted(const char* fmt, va_list args) {
			ScriptError e;
			_vsnprintf(e.text, sizeof(e.text) - 1, fmt ? fmt : "", args);
			e.text[sizeof(e.text) - 1] = 0;
			throw e;
		}

		const char* typeName(int t) {
			switch(t) {
			case LUA_TNONE:          return "no value";
			case LUA_TNIL:           return "nil";
			case LUA_TBOOLEAN:       return "boolean";
			case LUA_TLIGHTUSERDATA: return "userdata";
			case LUA_TNUMBER:        return "number";
			case LUA_TSTRING:        return "string";
			case LUA_TTABLE:         return "table";
			case LUA_TFUNCTION:      return "function";
			case LUA_TUSERDATA:      return "userdata";
			case LUA_TTHREAD:        return "thread";
			default:                 return "unsupported value";
			}
		}
	}

#pragma warning(push)
#pragma warning(disable: 4646) // noreturn function with a return type: luaL_error is declared like that in Lua too
	int throwError_L(lua_State*, const char* fmt, ...) {
		va_list args;
		va_start(args, fmt);
		throwFormatted(fmt, args);
	}
#pragma warning(pop)

	void throwTypeError(lua_State* L, int narg, int expectedType) {
		ScriptingSupport::throwError("bad argument #%d (%s expected, got %s)", narg, typeName(expectedType), typeName(lua_type(L, narg)));
	}

	namespace {
#if defined(VPDEBUG)
		//! The results are everything the function pushed; its return value has no meaning any more. Logs (once per
		//! function) the functions whose return value does not match what they pushed.
		void checkResultCount(ScriptFunction function, int returned, int pushed) {
			if(returned == pushed) return;
			static std::set<ScriptFunction> reported;
			if(!reported.insert(function).second) return;
			const char* name = ScriptingSupport::debugFunctionName(function);
			CUSTOMLOG("Script function %s returned %d but pushed %d", name ? name : "(unknown)", returned, pushed);
		}
#endif

		VpInterface::int32 fail(ScriptCall* c, const char* text) {
			if(text) c->setError(text);
			return 1;
		}

		VpInterface::int32 execute(ScriptFunction function, ScriptCall* c, bool bWriting) {
			// TODO: with bWriting, take or check the writing lock (once the locks exist)
			(void)bWriting;
			try {
				const int n = function(c);
#if defined(VPDEBUG)
				checkResultCount(function, n, c->outCount());
#else
				(void)n;
#endif
				return 0;
			}
			catch(ScriptError& e) { return fail(c, e.text); }
			catch(ScriptAbort&) { return fail(c, NULL); }
			catch(std::exception& e) { return fail(c, e.what()); }
			catch(...) { return fail(c, "A C++ exception was raised while executing a gamecore function!"); }
		}
	}
}

void ScriptingSupport::throwError(const char* fmt, ...) {
	va_list args;
	va_start(args, fmt);
	CvLuaApiBase::throwFormatted(fmt, args);
}

void ScriptingSupport::throwAbort() { throw CvLuaApiBase::ScriptAbort(); }

VpInterface::int32 ScriptingSupport::executeLuaApi(ScriptFunction function, ScriptCall* call, bool bWriting) {
	return CvLuaApiBase::execute(function, call, bWriting);
}
