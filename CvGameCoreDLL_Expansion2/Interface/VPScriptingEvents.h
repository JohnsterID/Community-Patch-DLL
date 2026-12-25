#pragma once
#ifndef INCLUDED_VP_SCRIPTING_EVENTS
#define INCLUDED_VP_SCRIPTING_EVENTS

// The gamecore side of script events (GameCoreInterface/!VPScriptEvents.h): typed events, declared once in
// VPScriptingEventList.h and fired as
//
//     ScriptingEvents.CityTrained.Hook(getOwner(), this, pUnit, false, false);
//     if (!ScriptingEvents.CityCanTrain.TestAll(getOwner(), this, eUnit)) return false;
//     int iTurns = ScriptingEvents.GetContractDuration.Accumulate(ePlayer, eContract);
//
// Every event registers itself in the registry (IGameCore::getScriptEvents) when it is constructed. All events are
// members of one object (ScriptingEventList), so they are constructed in declaration order: the ids are the same on
// every machine and in every run.
//
// Arguments: every argument is one script value.
//  - integers and enums: Integer
//  - bool: Boolean
//  - float, double: Number
//  - const char*: String (NULL: nil), referring to the caller's text
//  - CvCity, CvUnit, CvPlayer, CvTeam: declared by class, passed as a pointer (NULL allowed), sent as its GetID()
//    (-1 for NULL). Other classes and other pointers do not compile.
//
// Results:
//  - Hook: void
//  - TestAll, TestAny: bool
//  - Accumulate: int
// If no listener runs (none registered, no script system, Lua hooks disabled), TestAll, TestAny and Accumulate return
// the event's "no listener" value, given in its declaration.

#include "!VPScriptEvents.h"

class CvCity;
class CvUnit;
class CvPlayer;
class CvTeam;

namespace ScriptEventSupport
{
	// ---------------------------------------------------------------------------------------------------------------
	// Arguments: Arg<T>::param is the parameter type, Arg<T>::type the ScriptType, Arg<T>::make the value

	//! Integers and enums
	template<class T> struct Arg {
		typedef T param;
		enum { type = ScriptType::Integer };
		static ScriptValue make(T value) { return ScriptValue::integer((VPInterface::int64)value); }
	};
	template<> struct Arg<bool> {
		typedef bool param;
		enum { type = ScriptType::Boolean };
		static ScriptValue make(bool value) { return ScriptValue::boolean(value); }
	};
	template<> struct Arg<float> {
		typedef float param;
		enum { type = ScriptType::Number };
		static ScriptValue make(float value) { return ScriptValue::number(value); }
	};
	template<> struct Arg<double> {
		typedef double param;
		enum { type = ScriptType::Number };
		static ScriptValue make(double value) { return ScriptValue::number(value); }
	};
	template<> struct Arg<const char*> {
		typedef const char* param;
		enum { type = ScriptType::String };
		static ScriptValue make(const char* value) { return ScriptValue::fromString(value); }
	};
	//! Other pointers: declare the class instead (see ObjectArg), or pass the id
	template<class T> struct Arg<T*> {
		VP_STATIC_ASSERT(sizeof(T) == 0, pointers_are_no_script_event_arguments);
	};

	//! Gamecore objects: sent as their id. The body is only compiled where the event is fired, where the class is
	//! complete.
	template<class C> struct ObjectArg {
		typedef const C* param;
		enum { type = ScriptType::Integer };
		static ScriptValue make(const C* object) { return ScriptValue::integer(object ? (VPInterface::int64)object->GetID() : -1); }
	};
	template<> struct Arg<CvCity> : ObjectArg<CvCity> {};
	template<> struct Arg<CvUnit> : ObjectArg<CvUnit> {};
	template<> struct Arg<CvPlayer> : ObjectArg<CvPlayer> {};
	template<> struct Arg<CvTeam> : ObjectArg<CvTeam> {};

	// ---------------------------------------------------------------------------------------------------------------
	// Events

	class EventBase {
	public:
		VPInterface::uint32 id() const { return m_id; }

	protected:
		EventBase(const char* name, ScriptEventKind::Kind kind, VPInterface::int32 argCount,
			const VPInterface::int32* argTypes, const char* argNames);
		//! Fires the event. Returns whether a listener ran (result is set only then).
		bool fire(const ScriptValue* args, VPInterface::int32 argCount, ScriptValue* result) const;

	private:
		EventBase(const EventBase&);
		EventBase& operator=(const EventBase&);

		VPInterface::uint32 m_id; //!< index into the registry
	};

	class HookBase : public EventBase {
	protected:
		HookBase(const char* name, VPInterface::int32 argCount, const VPInterface::int32* argTypes, const char* argNames, int /*noListener*/)
			: EventBase(name, ScriptEventKind::Hook, argCount, argTypes, argNames) {}
		void call(const ScriptValue* args, VPInterface::int32 argCount) const { fire(args, argCount, NULL); }
	};

	class TestAllBase : public EventBase {
	protected:
		TestAllBase(const char* name, VPInterface::int32 argCount, const VPInterface::int32* argTypes, const char* argNames, bool noListener)
			: EventBase(name, ScriptEventKind::TestAll, argCount, argTypes, argNames), m_noListener(noListener) {}
		bool call(const ScriptValue* args, VPInterface::int32 argCount) const {
			ScriptValue result = ScriptValue::boolean(m_noListener);
			return fire(args, argCount, &result) ? result.i != 0 : m_noListener;
		}
	private:
		bool m_noListener;
	};

	class TestAnyBase : public EventBase {
	protected:
		TestAnyBase(const char* name, VPInterface::int32 argCount, const VPInterface::int32* argTypes, const char* argNames, bool noListener)
			: EventBase(name, ScriptEventKind::TestAny, argCount, argTypes, argNames), m_noListener(noListener) {}
		bool call(const ScriptValue* args, VPInterface::int32 argCount) const {
			ScriptValue result = ScriptValue::boolean(m_noListener);
			return fire(args, argCount, &result) ? result.i != 0 : m_noListener;
		}
	private:
		bool m_noListener;
	};

	class AccumulateBase : public EventBase {
	protected:
		AccumulateBase(const char* name, VPInterface::int32 argCount, const VPInterface::int32* argTypes, const char* argNames, int noListener)
			: EventBase(name, ScriptEventKind::Accumulate, argCount, argTypes, argNames), m_noListener(noListener) {}
		int call(const ScriptValue* args, VPInterface::int32 argCount) const {
			ScriptValue result = ScriptValue::integer(0);
			return fire(args, argCount, &result) ? (int)result.i : m_noListener;
		}
	private:
		int m_noListener;
	};

	//! The registry (IGameCore::getScriptEvents)
	const ScriptEventDesc* getRegistry(VPInterface::uint32* count);
}

// ---------------------------------------------------------------------------------------------------------------------
// Declaration macros (used in VPScriptingEventList.h only)
//
//   SCRIPT_HOOK_<n>(Name, Type1, name1, ..., Typen, namen)
//   SCRIPT_EVENT_<n>(Kind, NoListener, Name, Type1, name1, ..., Typen, namen)
//   SCRIPT_HOOK_VARIANT_<n>(Member, Name, ...), SCRIPT_EVENT_VARIANT_<n>(Kind, NoListener, Member, Name, ...)
//
// n is the number of arguments (0 to 15). Kind is TestAll, TestAny or Accumulate; NoListener is what the event
// returns when no listener runs. Name is the script-visible name and, unless the _VARIANT form gives a different one,
// the member name. A variant fires the same script event with a different signature; each variant is its own registry
// entry, all variants of a name have the same kind. The argument names go into the registry and are the parameter
// names of the fire function.

#define VPSE_UNPAREN(...) __VA_ARGS__
#define VPSE_P(T, n) ScriptEventSupport::Arg<T>::param n
#define VPSE_V(T, n) ScriptEventSupport::Arg<T>::make(n)
#define VPSE_T(T) (VPInterface::int32)ScriptEventSupport::Arg<T>::type

#define VPSE_RETURN_Hook       void
#define VPSE_RETURN_TestAll    bool
#define VPSE_RETURN_TestAny    bool
#define VPSE_RETURN_Accumulate int

#define VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, N, PARAMS, VALUES, TYPES, NAMES) \
	struct MEMBER##_Event : ScriptEventSupport::KIND##Base { \
		MEMBER##_Event() : ScriptEventSupport::KIND##Base(#NAME, N, argTypes(), NAMES, NOLISTENER) {} \
		static const VPInterface::int32* argTypes() { static const VPInterface::int32 vpseTypes[] = { VPSE_UNPAREN TYPES }; return vpseTypes; } \
		VPSE_RETURN_##KIND KIND PARAMS const { const ScriptValue vpseArgs[] = { VPSE_UNPAREN VALUES }; return call(vpseArgs, N); } \
	} MEMBER;

#define SCRIPT_EVENT_VARIANT_0(KIND, NOLISTENER, MEMBER, NAME) \
	struct MEMBER##_Event : ScriptEventSupport::KIND##Base { \
		MEMBER##_Event() : ScriptEventSupport::KIND##Base(#NAME, 0, NULL, "", NOLISTENER) {} \
		VPSE_RETURN_##KIND KIND() const { return call(NULL, 0); } \
	} MEMBER;
#define SCRIPT_EVENT_VARIANT_1(KIND, NOLISTENER, MEMBER, NAME, T1, n1) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 1, \
		(VPSE_P(T1, n1)), \
		(VPSE_V(T1, n1)), \
		(VPSE_T(T1)), \
		#n1)
#define SCRIPT_EVENT_VARIANT_2(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 2, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2)), \
		(VPSE_T(T1), VPSE_T(T2)), \
		#n1 "," #n2)
#define SCRIPT_EVENT_VARIANT_3(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 3, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3)), \
		#n1 "," #n2 "," #n3)
#define SCRIPT_EVENT_VARIANT_4(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 4, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4)), \
		#n1 "," #n2 "," #n3 "," #n4)
#define SCRIPT_EVENT_VARIANT_5(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 5, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4), VPSE_P(T5, n5)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4), VPSE_V(T5, n5)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4), VPSE_T(T5)), \
		#n1 "," #n2 "," #n3 "," #n4 "," #n5)
#define SCRIPT_EVENT_VARIANT_6(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 6, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4), VPSE_P(T5, n5), VPSE_P(T6, n6)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4), VPSE_V(T5, n5), VPSE_V(T6, n6)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4), VPSE_T(T5), VPSE_T(T6)), \
		#n1 "," #n2 "," #n3 "," #n4 "," #n5 "," #n6)
#define SCRIPT_EVENT_VARIANT_7(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 7, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4), VPSE_P(T5, n5), VPSE_P(T6, n6), VPSE_P(T7, n7)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4), VPSE_V(T5, n5), VPSE_V(T6, n6), VPSE_V(T7, n7)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4), VPSE_T(T5), VPSE_T(T6), VPSE_T(T7)), \
		#n1 "," #n2 "," #n3 "," #n4 "," #n5 "," #n6 "," #n7)
#define SCRIPT_EVENT_VARIANT_8(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 8, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4), VPSE_P(T5, n5), VPSE_P(T6, n6), VPSE_P(T7, n7), VPSE_P(T8, n8)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4), VPSE_V(T5, n5), VPSE_V(T6, n6), VPSE_V(T7, n7), VPSE_V(T8, n8)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4), VPSE_T(T5), VPSE_T(T6), VPSE_T(T7), VPSE_T(T8)), \
		#n1 "," #n2 "," #n3 "," #n4 "," #n5 "," #n6 "," #n7 "," #n8)
#define SCRIPT_EVENT_VARIANT_9(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 9, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4), VPSE_P(T5, n5), VPSE_P(T6, n6), VPSE_P(T7, n7), VPSE_P(T8, n8), VPSE_P(T9, n9)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4), VPSE_V(T5, n5), VPSE_V(T6, n6), VPSE_V(T7, n7), VPSE_V(T8, n8), VPSE_V(T9, n9)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4), VPSE_T(T5), VPSE_T(T6), VPSE_T(T7), VPSE_T(T8), VPSE_T(T9)), \
		#n1 "," #n2 "," #n3 "," #n4 "," #n5 "," #n6 "," #n7 "," #n8 "," #n9)
#define SCRIPT_EVENT_VARIANT_10(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 10, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4), VPSE_P(T5, n5), VPSE_P(T6, n6), VPSE_P(T7, n7), VPSE_P(T8, n8), VPSE_P(T9, n9), VPSE_P(T10, n10)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4), VPSE_V(T5, n5), VPSE_V(T6, n6), VPSE_V(T7, n7), VPSE_V(T8, n8), VPSE_V(T9, n9), VPSE_V(T10, n10)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4), VPSE_T(T5), VPSE_T(T6), VPSE_T(T7), VPSE_T(T8), VPSE_T(T9), VPSE_T(T10)), \
		#n1 "," #n2 "," #n3 "," #n4 "," #n5 "," #n6 "," #n7 "," #n8 "," #n9 "," #n10)
#define SCRIPT_EVENT_VARIANT_11(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 11, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4), VPSE_P(T5, n5), VPSE_P(T6, n6), VPSE_P(T7, n7), VPSE_P(T8, n8), VPSE_P(T9, n9), VPSE_P(T10, n10), VPSE_P(T11, n11)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4), VPSE_V(T5, n5), VPSE_V(T6, n6), VPSE_V(T7, n7), VPSE_V(T8, n8), VPSE_V(T9, n9), VPSE_V(T10, n10), VPSE_V(T11, n11)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4), VPSE_T(T5), VPSE_T(T6), VPSE_T(T7), VPSE_T(T8), VPSE_T(T9), VPSE_T(T10), VPSE_T(T11)), \
		#n1 "," #n2 "," #n3 "," #n4 "," #n5 "," #n6 "," #n7 "," #n8 "," #n9 "," #n10 "," #n11)
#define SCRIPT_EVENT_VARIANT_12(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 12, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4), VPSE_P(T5, n5), VPSE_P(T6, n6), VPSE_P(T7, n7), VPSE_P(T8, n8), VPSE_P(T9, n9), VPSE_P(T10, n10), VPSE_P(T11, n11), VPSE_P(T12, n12)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4), VPSE_V(T5, n5), VPSE_V(T6, n6), VPSE_V(T7, n7), VPSE_V(T8, n8), VPSE_V(T9, n9), VPSE_V(T10, n10), VPSE_V(T11, n11), VPSE_V(T12, n12)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4), VPSE_T(T5), VPSE_T(T6), VPSE_T(T7), VPSE_T(T8), VPSE_T(T9), VPSE_T(T10), VPSE_T(T11), VPSE_T(T12)), \
		#n1 "," #n2 "," #n3 "," #n4 "," #n5 "," #n6 "," #n7 "," #n8 "," #n9 "," #n10 "," #n11 "," #n12)
#define SCRIPT_EVENT_VARIANT_13(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 13, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4), VPSE_P(T5, n5), VPSE_P(T6, n6), VPSE_P(T7, n7), VPSE_P(T8, n8), VPSE_P(T9, n9), VPSE_P(T10, n10), VPSE_P(T11, n11), VPSE_P(T12, n12), VPSE_P(T13, n13)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4), VPSE_V(T5, n5), VPSE_V(T6, n6), VPSE_V(T7, n7), VPSE_V(T8, n8), VPSE_V(T9, n9), VPSE_V(T10, n10), VPSE_V(T11, n11), VPSE_V(T12, n12), VPSE_V(T13, n13)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4), VPSE_T(T5), VPSE_T(T6), VPSE_T(T7), VPSE_T(T8), VPSE_T(T9), VPSE_T(T10), VPSE_T(T11), VPSE_T(T12), VPSE_T(T13)), \
		#n1 "," #n2 "," #n3 "," #n4 "," #n5 "," #n6 "," #n7 "," #n8 "," #n9 "," #n10 "," #n11 "," #n12 "," #n13)
#define SCRIPT_EVENT_VARIANT_14(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 14, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4), VPSE_P(T5, n5), VPSE_P(T6, n6), VPSE_P(T7, n7), VPSE_P(T8, n8), VPSE_P(T9, n9), VPSE_P(T10, n10), VPSE_P(T11, n11), VPSE_P(T12, n12), VPSE_P(T13, n13), VPSE_P(T14, n14)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4), VPSE_V(T5, n5), VPSE_V(T6, n6), VPSE_V(T7, n7), VPSE_V(T8, n8), VPSE_V(T9, n9), VPSE_V(T10, n10), VPSE_V(T11, n11), VPSE_V(T12, n12), VPSE_V(T13, n13), VPSE_V(T14, n14)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4), VPSE_T(T5), VPSE_T(T6), VPSE_T(T7), VPSE_T(T8), VPSE_T(T9), VPSE_T(T10), VPSE_T(T11), VPSE_T(T12), VPSE_T(T13), VPSE_T(T14)), \
		#n1 "," #n2 "," #n3 "," #n4 "," #n5 "," #n6 "," #n7 "," #n8 "," #n9 "," #n10 "," #n11 "," #n12 "," #n13 "," #n14)
#define SCRIPT_EVENT_VARIANT_15(KIND, NOLISTENER, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14, T15, n15) \
	VPSE_DEFINE(KIND, NOLISTENER, MEMBER, NAME, 15, \
		(VPSE_P(T1, n1), VPSE_P(T2, n2), VPSE_P(T3, n3), VPSE_P(T4, n4), VPSE_P(T5, n5), VPSE_P(T6, n6), VPSE_P(T7, n7), VPSE_P(T8, n8), VPSE_P(T9, n9), VPSE_P(T10, n10), VPSE_P(T11, n11), VPSE_P(T12, n12), VPSE_P(T13, n13), VPSE_P(T14, n14), VPSE_P(T15, n15)), \
		(VPSE_V(T1, n1), VPSE_V(T2, n2), VPSE_V(T3, n3), VPSE_V(T4, n4), VPSE_V(T5, n5), VPSE_V(T6, n6), VPSE_V(T7, n7), VPSE_V(T8, n8), VPSE_V(T9, n9), VPSE_V(T10, n10), VPSE_V(T11, n11), VPSE_V(T12, n12), VPSE_V(T13, n13), VPSE_V(T14, n14), VPSE_V(T15, n15)), \
		(VPSE_T(T1), VPSE_T(T2), VPSE_T(T3), VPSE_T(T4), VPSE_T(T5), VPSE_T(T6), VPSE_T(T7), VPSE_T(T8), VPSE_T(T9), VPSE_T(T10), VPSE_T(T11), VPSE_T(T12), VPSE_T(T13), VPSE_T(T14), VPSE_T(T15)), \
		#n1 "," #n2 "," #n3 "," #n4 "," #n5 "," #n6 "," #n7 "," #n8 "," #n9 "," #n10 "," #n11 "," #n12 "," #n13 "," #n14 "," #n15)

#define SCRIPT_EVENT_0(KIND, NOLISTENER, NAME) SCRIPT_EVENT_VARIANT_0(KIND, NOLISTENER, NAME, NAME)
#define SCRIPT_EVENT_1(KIND, NOLISTENER, NAME, T1, n1) SCRIPT_EVENT_VARIANT_1(KIND, NOLISTENER, NAME, NAME, T1, n1)
#define SCRIPT_EVENT_2(KIND, NOLISTENER, NAME, T1, n1, T2, n2) SCRIPT_EVENT_VARIANT_2(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2)
#define SCRIPT_EVENT_3(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3) SCRIPT_EVENT_VARIANT_3(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3)
#define SCRIPT_EVENT_4(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4) SCRIPT_EVENT_VARIANT_4(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4)
#define SCRIPT_EVENT_5(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5) SCRIPT_EVENT_VARIANT_5(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5)
#define SCRIPT_EVENT_6(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6) SCRIPT_EVENT_VARIANT_6(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6)
#define SCRIPT_EVENT_7(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7) SCRIPT_EVENT_VARIANT_7(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7)
#define SCRIPT_EVENT_8(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8) SCRIPT_EVENT_VARIANT_8(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8)
#define SCRIPT_EVENT_9(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9) SCRIPT_EVENT_VARIANT_9(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9)
#define SCRIPT_EVENT_10(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10) SCRIPT_EVENT_VARIANT_10(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10)
#define SCRIPT_EVENT_11(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11) SCRIPT_EVENT_VARIANT_11(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11)
#define SCRIPT_EVENT_12(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12) SCRIPT_EVENT_VARIANT_12(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12)
#define SCRIPT_EVENT_13(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13) SCRIPT_EVENT_VARIANT_13(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13)
#define SCRIPT_EVENT_14(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14) SCRIPT_EVENT_VARIANT_14(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14)
#define SCRIPT_EVENT_15(KIND, NOLISTENER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14, T15, n15) SCRIPT_EVENT_VARIANT_15(KIND, NOLISTENER, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14, T15, n15)

#define SCRIPT_HOOK_0(NAME) SCRIPT_EVENT_VARIANT_0(Hook, 0, NAME, NAME)
#define SCRIPT_HOOK_1(NAME, T1, n1) SCRIPT_EVENT_VARIANT_1(Hook, 0, NAME, NAME, T1, n1)
#define SCRIPT_HOOK_2(NAME, T1, n1, T2, n2) SCRIPT_EVENT_VARIANT_2(Hook, 0, NAME, NAME, T1, n1, T2, n2)
#define SCRIPT_HOOK_3(NAME, T1, n1, T2, n2, T3, n3) SCRIPT_EVENT_VARIANT_3(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3)
#define SCRIPT_HOOK_4(NAME, T1, n1, T2, n2, T3, n3, T4, n4) SCRIPT_EVENT_VARIANT_4(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4)
#define SCRIPT_HOOK_5(NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5) SCRIPT_EVENT_VARIANT_5(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5)
#define SCRIPT_HOOK_6(NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6) SCRIPT_EVENT_VARIANT_6(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6)
#define SCRIPT_HOOK_7(NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7) SCRIPT_EVENT_VARIANT_7(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7)
#define SCRIPT_HOOK_8(NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8) SCRIPT_EVENT_VARIANT_8(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8)
#define SCRIPT_HOOK_9(NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9) SCRIPT_EVENT_VARIANT_9(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9)
#define SCRIPT_HOOK_10(NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10) SCRIPT_EVENT_VARIANT_10(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10)
#define SCRIPT_HOOK_11(NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11) SCRIPT_EVENT_VARIANT_11(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11)
#define SCRIPT_HOOK_12(NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12) SCRIPT_EVENT_VARIANT_12(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12)
#define SCRIPT_HOOK_13(NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13) SCRIPT_EVENT_VARIANT_13(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13)
#define SCRIPT_HOOK_14(NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14) SCRIPT_EVENT_VARIANT_14(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14)
#define SCRIPT_HOOK_15(NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14, T15, n15) SCRIPT_EVENT_VARIANT_15(Hook, 0, NAME, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14, T15, n15)
#define SCRIPT_HOOK_VARIANT_0(MEMBER, NAME) SCRIPT_EVENT_VARIANT_0(Hook, 0, MEMBER, NAME)
#define SCRIPT_HOOK_VARIANT_1(MEMBER, NAME, T1, n1) SCRIPT_EVENT_VARIANT_1(Hook, 0, MEMBER, NAME, T1, n1)
#define SCRIPT_HOOK_VARIANT_2(MEMBER, NAME, T1, n1, T2, n2) SCRIPT_EVENT_VARIANT_2(Hook, 0, MEMBER, NAME, T1, n1, T2, n2)
#define SCRIPT_HOOK_VARIANT_3(MEMBER, NAME, T1, n1, T2, n2, T3, n3) SCRIPT_EVENT_VARIANT_3(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3)
#define SCRIPT_HOOK_VARIANT_4(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4) SCRIPT_EVENT_VARIANT_4(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4)
#define SCRIPT_HOOK_VARIANT_5(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5) SCRIPT_EVENT_VARIANT_5(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5)
#define SCRIPT_HOOK_VARIANT_6(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6) SCRIPT_EVENT_VARIANT_6(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6)
#define SCRIPT_HOOK_VARIANT_7(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7) SCRIPT_EVENT_VARIANT_7(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7)
#define SCRIPT_HOOK_VARIANT_8(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8) SCRIPT_EVENT_VARIANT_8(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8)
#define SCRIPT_HOOK_VARIANT_9(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9) SCRIPT_EVENT_VARIANT_9(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9)
#define SCRIPT_HOOK_VARIANT_10(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10) SCRIPT_EVENT_VARIANT_10(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10)
#define SCRIPT_HOOK_VARIANT_11(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11) SCRIPT_EVENT_VARIANT_11(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11)
#define SCRIPT_HOOK_VARIANT_12(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12) SCRIPT_EVENT_VARIANT_12(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12)
#define SCRIPT_HOOK_VARIANT_13(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13) SCRIPT_EVENT_VARIANT_13(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13)
#define SCRIPT_HOOK_VARIANT_14(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14) SCRIPT_EVENT_VARIANT_14(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14)
#define SCRIPT_HOOK_VARIANT_15(MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14, T15, n15) SCRIPT_EVENT_VARIANT_15(Hook, 0, MEMBER, NAME, T1, n1, T2, n2, T3, n3, T4, n4, T5, n5, T6, n6, T7, n7, T8, n8, T9, n9, T10, n10, T11, n11, T12, n12, T13, n13, T14, n14, T15, n15)

#include "VPScriptingEventList.h"

#endif
