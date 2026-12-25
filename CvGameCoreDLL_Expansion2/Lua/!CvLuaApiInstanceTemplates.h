#pragma once
#ifndef CVLUAINSTANCETEMPLATES
#define CVLUAINSTANCETEMPLATES

#include "!CvLuaApiExec.h"
#include "!CvScriptingUID.h"
#include "!VPScriptingSupport.h"

// The UID layout promised by the scripting interface (ScriptUID)
VP_STATIC_ASSERT(UIDSystem::INDEX_BITS == ScriptUID::IndexBits, uid_index_bits);
VP_STATIC_ASSERT(UIDSystem::TYPEID_OFFSET == ScriptUID::TagShift && UIDSystem::TYPEID_BITS == ScriptUID::TagBits, uid_tag_bits);
VP_STATIC_ASSERT(UIDSystem::SERIAL_OFFSET == ScriptUID::SerialShift, uid_serial_offset);

// Bindings of gamecore classes to script object types. They work on the ScriptCall directly, not through the Lua API
// mirror. idx is a Lua-style stack index into the arguments: 1-based, negative from the last one.

namespace ScriptObjects {

	//! The argument at stack index idx (see above); nil outside the arguments.
	inline const ScriptValue& stackValue(const ScriptCall* call, int idx) {
		return call->arg(idx < 0 ? call->argCount() + idx : idx - 1);
	}

	//! The gamecore object of type tag behind value; NULL with a message in *errmsg if there is none.
	inline void* fromValue(const ScriptValue& value, uid_ttag_t tag, const char** errmsg) {
		const char* ignored = NULL; if(!errmsg) errmsg = &ignored;

		if( value.type != ScriptType::UID ) { *errmsg = "Invalid type!(lua)"; return NULL; }

		const ScriptingUID uid = ScriptingUID::fromRaw(value.uid);

		if( void* obj = uid.validObject(tag) ) { return obj; }

		if( uid.isInvalidRecord() ) { *errmsg = "Invalid userdata!"; return NULL; }

		if( uid.isObjectDeleted() ) { *errmsg = "Object deleted!"; return NULL; }

		if( !uid.matchesExternalTag(tag) ) { *errmsg = "Wrong object type!(dll)"; return NULL; }

		if( uid.hasWrongTypeTag() ) { *errmsg = "Corrupted userdata!"; return NULL; }

		return NULL;
	}
}

template<class Impl, class T>
class CvLuaDynamicInstance {
public:
	//! Entry point for REGISTER_SCRIPTING_LIBRARY: adds T as a gamecore type and hands its object to
	//! Impl::Register(IScriptApiTable&), which registers the instance (and legacy static) functions.
	static void RegisterType(IScriptApiCollector* coll) {
		Impl::Register(*coll->addGameCoreType(T::getTypeName(), T::getTypeTag()));
	}

	//! p as an object value (nil for NULL).
	static ScriptValue Value(T* p) {
		const UIDSystem::UID uid(p);
		if( !uid.index() ) return ScriptValue::nil();
		return ScriptValue::fromUID(uid.raw());
	}

	//! Pushes p as an object (nil for NULL).
	static void Push(ScriptCall* call, T* p) { call->pushValue(Value(p)); }

	static T* TryGetInstance(ScriptCall* call, int idx, const char** errmsg=NULL) {
		return (T*)ScriptObjects::fromValue(ScriptObjects::stackValue(call, idx), T::getTypeTag(), errmsg);
	}

	static T* GetInstance(ScriptCall* call, int idx=1, bool raise_error=true) {
		const char* errmsg = "Something went wrong in a completely unimaginable way. Sorry.";
		T* ptr = Impl::TryGetInstance(call,idx,&errmsg);
		if(!ptr) {
			ptr = Impl::HandleMissingInstance(call,idx);
			if( raise_error && !ptr ) { ScriptingSupport::throwError("%s", errmsg); }
		}
		return ptr;
	}

	//! Customization point: called when the value at idx is not a valid instance of T.
	//! Return an instance to accept the argument anyway (e.g. future auto-conversion), or NULL to fail.
	static T* HandleMissingInstance(ScriptCall*, int) { return NULL; }
};

template<class Impl,class T>
class CvLuaStaticInstance {
public:
	//! Entry point for REGISTER_SCRIPTING_LIBRARY: adds T as a gamecore utility (a plain function table,
	//! called with '.') and hands its object to Impl::Register(IScriptApiTable&).
	static void RegisterType(IScriptApiCollector* coll) {
		Impl::Register(*coll->addGameCoreUtility(T::getTypeName()));
	}

	static T* GetInstance(ScriptCall* =NULL,int=0,bool=true) { return Impl::GetStaticInstance(); }
};

#endif
