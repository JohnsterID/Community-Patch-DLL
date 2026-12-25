#include "CvGameCoreDLLPCH.h"
#include "VPInterfaceGlobals.h"

namespace ScriptEventSupport
{
	namespace
	{
		enum { MaxEvents = 512 };

		// Zero-initialized before any constructor runs, so the events can register during static initialization in
		// any order relative to other files.
		ScriptEventDesc s_registry[MaxEvents];
		VPInterface::uint32 s_count;
	}

	EventBase::EventBase(const char* name, ScriptEventKind::Kind kind, VPInterface::int32 argCount,
		const VPInterface::int32* argTypes, const char* argNames)
	{
		ASSERT(s_count < MaxEvents, "Too many script events: raise MaxEvents");
#if defined(VPDEBUG)
		// Variants share a name, and must share the kind
		for(VPInterface::uint32 i = 0; i < s_count; ++i)
			ASSERT(strcmp(s_registry[i].name, name) != 0 || s_registry[i].kind == kind, "Script event variants of different kinds");
#endif
		m_id = s_count < MaxEvents ? s_count : MaxEvents - 1;
		ScriptEventDesc& desc = s_registry[m_id];
		desc.name = name;
		desc.argNames = argNames;
		desc.argTypes = argTypes;
		desc.kind = kind;
		desc.argCount = argCount;
		if(s_count < MaxEvents)
			++s_count;
	}

	bool EventBase::fire(const ScriptValue* args, VPInterface::int32 argCount, ScriptValue* result) const
	{
		if(MOD_API_DISABLE_LUA_HOOKS)
			return false;
		IEngine* engine = getEngine();
		if(engine == NULL)
			return false;
		// Must hold no lock: another thread can be inside a script, holding the scripting system's lock, and wait for ours
		Threading::LiftScope kLiftScope;
		return engine->fireScriptEvent(m_id, args, argCount, result);
	}

	const ScriptEventDesc* getRegistry(VPInterface::uint32* count)
	{
		if(count)
			*count = s_count;
		return s_registry;
	}
}

const ScriptingEventList gScriptingEvents;
