#pragma once
#ifndef INCLUDED_VP_SCRIPTING
#define INCLUDED_VP_SCRIPTING

#include "!VpBasicTypes.h"
#include "!VpGameObjects.h"
#include <string.h> // strlen

// The scripting interface between the gamecore and a script host. The host owns the script language; the gamecore only
// sees values and frames.
//
// Calling convention:
//  - The gamecore registers its API through IScriptApi::registerApi. Each function comes as a ScriptFunction and an
//    info word (ScriptFunctionInfo), which the host hands back to IScriptApi::execute unchanged.
//  - To call a function the host constructs its ScriptCall and calls IScriptApi::execute; 0 means success.
//  - Primitives (nil, boolean, integer, number, string, UID, aux function) are read and written inline. Everything
//    else (records, tables, lists, foreign values) is opaque: the payload belongs to the host and the gamecore reaches it
//    only through the virtual functions of ScriptCall.
//
// In this order: values, calls, the scripting API of the gamecore (IScriptApi), script events, and the script states the
// gamecore drives itself (IRemoteLuaState).

// ---------------------------------------------------------------------------------------------------------------------
// Values

namespace ScriptType {
	enum Type {
		// Primitives: the gamecore reads and writes the payload directly
		Nil         = 0,
		Boolean     = 1, // payload i: 0 or 1
		Integer     = 2, // payload i
		Number      = 3, // payload n
		UID         = 4, // payload uid: a gamecore object's UID (see ObjectUID); tag: its type tag (bits 24-31 of uid)
		AuxFunction = 5, // no payload: the aux function of the called function (IScriptApiTable::addFunctionWithAux);
		                 // output only
		String      = 6, // payload text: UTF-8, zero-terminated; tag: its length in bytes (without the terminator).
		                 // Whoever makes the value keeps the text valid for as long as the value is (see ScriptCall and
		                 // IEngine::fireScriptEvent); the value never owns it.

		// Opaque: payload and tag belong to the host
		FirstOpaque = 16,
		Other       = 17, // anything the gamecore does not take (tables, functions, other userdata, threads, ...):
		                  // input only, can be passed through
		Record      = 18, // a record the gamecore created in this call (see "Records, tables and lists")
		Table       = 19, // a table (rows of records) the gamecore created in this call
		List        = 20  // a list the gamecore created in this call
	};
	inline bool isOpaque(VpInterface::int32 type) { return type >= FirstOpaque; }
}

//! A value on a call's stacks. Plain data: copying, moving or dropping the 16 bytes is always fine. An opaque value is
//! a reference to host data (copying it copies the reference); it stays valid until the ScriptCall it came from ends.
struct ScriptValue {
	VpInterface::int32 type; // ScriptType::Type
	VpInterface::int32 tag;  // UID: its type tag. String: its length. Opaque: host-defined. Otherwise 0.
	union {
		VpInterface::int64 i;
		double n;
		VpInterface::uint64 uid;
		VpInterface::uint64 opaque;
		const char* text; // ScriptType::String
	};

	//! The nil value. Constant-initialized (ScriptValue is an aggregate): no initialization guard, thread-safe.
	static const ScriptValue& nil() { static const ScriptValue v = { ScriptType::Nil, 0, { 0 } }; return v; }
	static ScriptValue boolean(bool b) { ScriptValue v; v.type = ScriptType::Boolean; v.tag = 0; v.i = b ? 1 : 0; return v; }
	static ScriptValue integer(VpInterface::int64 i) { ScriptValue v; v.type = ScriptType::Integer; v.tag = 0; v.i = i; return v; }
	static ScriptValue number(double n) { ScriptValue v; v.type = ScriptType::Number; v.tag = 0; v.n = n; return v; }
	static ScriptValue fromUID(VpInterface::uint64 uid) { ScriptValue v; v.type = ScriptType::UID; v.tag = ObjectUID::tag(uid); v.uid = uid; return v; }
	//! A string referring to text (not copied: see ScriptType::String). NULL gives nil.
	static ScriptValue fromString(const char* text, VpInterface::uint32 length) {
		if(!text) return nil();
		ScriptValue v; v.type = ScriptType::String; v.tag = (VpInterface::int32)length; v.i = 0; v.text = text; return v;
	}
	static ScriptValue fromString(const char* text) { return fromString(text, text ? (VpInterface::uint32)strlen(text) : 0); }
	static ScriptValue auxFunction() { ScriptValue v; v.type = ScriptType::AuxFunction; v.tag = 0; v.i = 0; return v; }
};
VP_ASSERT_SIZE(ScriptValue, 16, 16);

// ---------------------------------------------------------------------------------------------------------------------
// Calls

//! One call from the host into a gamecore function. The host derives from it (usually on its stack), constructs it
//! with the arguments and the first result slots, and passes it to IScriptApi::execute. Valid for the duration of the call;
//! a host may reset an object for another call once the previous one has ended.
//!
//! Lifetime: every opaque value the call receives or creates, the text of every string it receives or creates with
//! newString, and every text returned by toString stay valid until the call ends, wherever the ScriptValue is kept:
//! the host guarantees it. Values of one call are invalid in any other call. A string the gamecore makes itself
//! (ScriptValue::fromString) must refer to text that stays valid until the call ends (in practice a literal); anything
//! else goes through newString, which copies.
//!
//! Records, tables and lists: the only structured values, and output only. A table passed by the script arrives as
//! ScriptType::Other (it can be passed through, but not read).
//!  - A record is a set of named fields. In the script it is a table with string keys.
//!  - A table is a sequence of records (rows) with the same fields (columns), named once when the table is created.
//!    In the script it is a sequence (1..n) of such records.
//!  - A list is a sequence of values. In the script it is a sequence (1..n).
//!  - Fields, cells and items are primitives (strings included) or values passed through; never records, tables or lists. A nil
//!    field or cell is left out.
//!  - Names (fields, columns, and the column array itself) must stay valid until the call ends: the host may keep the
//!    pointers instead of copying (in practice they are string literals).
//!  - They cannot be read back. Misuse (a value that is not a record/table/list of this call, a nested one) sets the
//!    call's error, at the latest when the results are converted: the call fails.
//!  - The builders below (Record, Table<N>, List) are the intended way to create them.
//!
//! Data (protected: set by the host, read by the gamecore through the inline accessors, written only by push()):
//!  - mArgs/mArgCount: the arguments. Immutable during the call; the only values the gamecore reads.
//!  - mOut/mOutCapacity/mOutCount: the results. Every value pushed is a result, in push order; nothing is popped or
//!    read back. mOutCount counts all of them: the first min(mOutCount, mOutCapacity) are mOut[0..], the rest are
//!    slots the host handed out through newReturnSlot. The host provides the memory and never moves it during the
//!    call, so a slot returned by push() stays valid until the call ends.
//!
//! Result: IScriptApi::execute returns 0 on success (the results are returned). Otherwise the call failed; the host discards
//! the results and raises a script error with the message it was given through setError (or its own, if a host
//! operation failed).
//!
//! Virtual functions: the host's side of everything that is not a primitive. Functions that produce a value write it
//! into a slot (a result slot or a local). Functions that return bool return false on a script error; the host keeps
//! the message and the gamecore aborts the call: execute returns nonzero.
//!
//! ABI: a virtual class with data. The data members are one block after the vtable pointer, in declaration order, with
//! no padding between them (no 8-byte members), so that MSVC and Itanium layouts agree. The host's own members follow
//! them, so new data members cannot be appended in a minor version; new virtual functions can.
struct ScriptCall {
	// -----------------------------------------------------------------------------------------------------------------
	// Primitive operations (inline)

	VpInterface::int32 argCount() const { return mArgCount; }
	//! The argument at index (0-based); nil outside the arguments. The arguments never move, so the reference stays
	//! valid for the whole call.
	const ScriptValue& arg(VpInterface::int32 index) const {
		return index >= 0 && index < mArgCount ? mArgs[index] : ScriptValue::nil();
	}
	//! The number of results pushed so far.
	VpInterface::int32 outCount() const { return mOutCount; }

	// Argument readers: the argument at index (0-based) converted like the script language does; a missing argument
	// is nil
	bool argIsNil(VpInterface::int32 index) const { return arg(index).type == ScriptType::Nil; }
	//! A number, or a string the language converts to one
	bool argIsNumber(VpInterface::int32 index) {
		const ScriptValue& v = arg(index);
		if(v.type == ScriptType::Integer || v.type == ScriptType::Number) return true;
		double ignored;
		return v.type == ScriptType::String && toNumber(v, &ignored);
	}
	//! The truth value: false for nil and false, true for everything else
	bool argBoolean(VpInterface::int32 index) const {
		const ScriptValue& v = arg(index);
		return v.type == ScriptType::Boolean ? v.i != 0 : v.type != ScriptType::Nil;
	}
	//! An integer; 0 for nil and values the language does not convert
	VpInterface::int64 argInteger(VpInterface::int32 index) {
		const ScriptValue& v = arg(index);
		if(v.type == ScriptType::Integer) return v.i;
		VpInterface::int64 result = 0;
		if(v.type != ScriptType::Nil && !toInteger(v, &result)) result = 0;
		return result;
	}
	//! A number; 0 for nil and values the language does not convert
	double argNumber(VpInterface::int32 index) {
		const ScriptValue& v = arg(index);
		if(v.type == ScriptType::Number) return v.n;
		if(v.type == ScriptType::Integer) return (double)v.i;
		double result = 0;
		if(v.type != ScriptType::Nil && !toNumber(v, &result)) result = 0;
		return result;
	}
	//! A string (numbers convert); NULL for nil, booleans and other values without text. Valid until the call returns.
	const char* argString(VpInterface::int32 index, VpInterface::uint32* length = 0) {
		const ScriptValue& v = arg(index);
		if(v.type == ScriptType::String) {
			if(length) *length = (VpInterface::uint32)v.tag;
			return v.text;
		}
		if(v.type != ScriptType::Integer && v.type != ScriptType::Number) {
			if(length) *length = 0;
			return 0;
		}
		return toString(v, length);
	}

	//! A new nil slot for the next result. It stays valid until the call ends.
	ScriptValue& push() {
		ScriptValue& v = mOutCount < mOutCapacity ? mOut[mOutCount] : newReturnSlot();
		++mOutCount;
		v.type = ScriptType::Nil; v.tag = 0; v.i = 0;
		return v;
	}
	void pushBoolean(bool b) { ScriptValue& v = push(); v.type = ScriptType::Boolean; v.i = b ? 1 : 0; }
	void pushInteger(VpInterface::int64 i) { ScriptValue& v = push(); v.type = ScriptType::Integer; v.i = i; }
	void pushNumber(double n) { ScriptValue& v = push(); v.type = ScriptType::Number; v.n = n; }
	void pushUID(VpInterface::uint64 uid) { push() = ScriptValue::fromUID(uid); }
	//! Pushes the aux function of the called function (IScriptApiTable::addFunctionWithAux).
	void pushAuxFunction() { push() = ScriptValue::auxFunction(); }
	void pushValue(const ScriptValue& value) { push() = value; }

	// -----------------------------------------------------------------------------------------------------------------
	// Host operations

	//! The message of a failed call (UTF-8). The host copies it. The first message wins.
	virtual void setError(const char* text) = 0;

	// Conversions of values that are not of the requested primitive type, with the semantics of the script language
	// (e.g. numeric strings, numbers outside the gamecore's integer range). false: not convertible.
	virtual bool toInteger(const ScriptValue& value, VpInterface::int64* result) = 0;
	virtual bool toNumber(const ScriptValue& value, double* result) = 0;
	//! The text of a value the language converts to a string (numbers; a string gives its own text). NULL if there is
	//! none. Valid until the call returns. length (optional) receives the length in bytes; the text is also
	//! zero-terminated.
	virtual const char* toString(const ScriptValue& value, VpInterface::uint32* length) = 0;
	//! The language's length operator (strings: their length).
	virtual VpInterface::uint32 length(const ScriptValue& value) = 0;

	//! A new string in slot (any ScriptValue: a slot of the output stack or a local): a ScriptType::String whose text
	//! is a copy owned by the host, valid until the call ends.
	virtual void newString(ScriptValue& slot, const char* text, VpInterface::uint32 length) = 0;

	// Records, tables and lists (see above). Names are UTF-8.
	virtual void newRecord(ScriptValue& slot, VpInterface::int32 fieldHint) = 0;
	//! Sets a field. Set each field at most once per record (the host need not check; the result is unspecified).
	virtual void setField(const ScriptValue& record, const char* name, const ScriptValue& value) = 0;
	virtual void newTable(ScriptValue& slot, const char* const* columns, VpInterface::int32 columnCount, VpInterface::int32 rowHint) = 0;
	//! Appends a row and returns its cells (one per column, nil), for the gamecore to fill in. They stay valid until the
	//! next addRow on this table; the host reads them when the call returns. NULL (and the error set) on misuse.
	virtual ScriptValue* addRow(const ScriptValue& table) = 0;
	virtual void newList(ScriptValue& slot, VpInterface::int32 itemHint) = 0;
	virtual void addItem(const ScriptValue& list, const ScriptValue& value) = 0;

	//! A new string (nil for NULL).
	ScriptValue string(const char* text) {
		ScriptValue v = ScriptValue::nil();
		if(text) newString(v, text, (VpInterface::uint32)strlen(text));
		return v;
	}

	// -----------------------------------------------------------------------------------------------------------------
	// Builders (inline, not part of the ABI)
	//
	// pushCreateRecord/Table/List push a new record/table/list onto the output stack and return a builder for it, by
	// value (a small handle; it stays usable after further pushes). The builders take bool, int (and enums), int64,
	// double, const char* (a new string; NULL: nil) and ScriptValue (UIDs, strings, values passed through). Other
	// pointers do not compile (an object pointer would otherwise turn into a boolean), and neither do types that would
	// convert ambiguously (unsigned, long, ...): cast them.
	// A nonzero size given at creation is a limit: going beyond it sets the call's error. 0: unlimited.

	ScriptValue valueOf(bool b) { return ScriptValue::boolean(b); }
	ScriptValue valueOf(int i) { return ScriptValue::integer(i); }
	ScriptValue valueOf(VpInterface::int64 i) { return ScriptValue::integer(i); }
	ScriptValue valueOf(double n) { return ScriptValue::number(n); }
	ScriptValue valueOf(const char* text) { return string(text); }
	ScriptValue valueOf(char* text) { return string(text); }
	ScriptValue valueOf(const ScriptValue& value) { return value; }
	template<class T> ScriptValue valueOf(T*) {
		VP_STATIC_ASSERT(sizeof(T) == 0, pointers_are_no_script_values); // dependent: fails only when used
		return ScriptValue::nil();
	}

	//! A record: setField(name, value).
	class Record {
	public:
		template<class T> void setField(const char* name, const T& value) {
			if(limit && count >= limit) { call->setError("More fields than the record was created with"); return; }
			++count;
			call->setField(handle, name, call->valueOf(value));
		}
	private:
		friend struct ScriptCall;
		Record(ScriptCall* c, const ScriptValue& h, VpInterface::int32 l) : call(c), handle(h), count(0), limit(l) {}
		ScriptCall* call;
		ScriptValue handle;
		VpInterface::int32 count, limit;
	};

	//! A table of N columns: beginNextRow() before each row (the first one too), then set<column>(value) for its cells.
	//! Cells not set stay nil. A column out of range does not compile.
	template<size_t N>
	class Table {
	public:
		void beginNextRow() {
			cells = NULL;
			if(limit && rows >= limit) call->setError("More rows than the table was created with");
			else cells = call->addRow(handle);
			++rows;
		}
		template<size_t C, class T> void set(const T& value) {
			VP_STATIC_ASSERT(C < N, column_out_of_range);
			const ScriptValue v = call->valueOf(value);
			if(cells) cells[C] = v;
			else if(!rows) call->setError("Table: set before beginNextRow");
		}
	private:
		friend struct ScriptCall;
		Table(ScriptCall* c, const ScriptValue& h, VpInterface::int32 l) : call(c), handle(h), cells(NULL), rows(0), limit(l) {}
		ScriptCall* call;
		ScriptValue handle;
		ScriptValue* cells; // the current row (host memory); NULL before the first row and after an error
		VpInterface::int32 rows, limit;
	};

	//! A list: add(value).
	class List {
	public:
		template<class T> void add(const T& value) {
			if(limit && count >= limit) { call->setError("More items than the list was created with"); return; }
			++count;
			call->addItem(handle, call->valueOf(value));
		}
	private:
		friend struct ScriptCall;
		List(ScriptCall* c, const ScriptValue& h, VpInterface::int32 l) : call(c), handle(h), count(0), limit(l) {}
		ScriptCall* call;
		ScriptValue handle;
		VpInterface::int32 count, limit;
	};

	Record pushCreateRecord(VpInterface::int32 fields = 0) {
		ScriptValue& slot = push();
		newRecord(slot, fields);
		return Record(this, slot, fields);
	}
	template<size_t N>
	Table<N> pushCreateTable(const char* const (&columns)[N], VpInterface::int32 rows = 0) {
		ScriptValue& slot = push();
		newTable(slot, columns, (VpInterface::int32)N, rows);
		return Table<N>(this, slot, rows);
	}
	List pushCreateList(VpInterface::int32 items = 0) {
		ScriptValue& slot = push();
		newList(slot, items);
		return List(this, slot, items);
	}

protected:
	ScriptCall(const ScriptValue* args, VpInterface::int32 argCount, ScriptValue* out, VpInterface::int32 outCapacity)
		: mArgs(args), mArgCount(argCount), mOutCapacity(outCapacity), mOut(out), mOutCount(0) {}
	~ScriptCall() {}

	//! A slot for the result after the first mOutCapacity ones (push() asks for it). The host keeps these slots in
	//! order after mOut and must not move them until the call ends.
	virtual ScriptValue& newReturnSlot() = 0;

	// Data (see above); one block, in this order
	const ScriptValue* mArgs;
	VpInterface::int32 mArgCount;
	VpInterface::int32 mOutCapacity;
	ScriptValue* mOut;
	VpInterface::int32 mOutCount;
};
VP_ASSERT_SIZE(ScriptCall, 24, 40);

// ---------------------------------------------------------------------------------------------------------------------
// Registration

//! A gamecore function. The host never calls it directly: it passes it to IScriptApi::execute, which also catches
//! errors (a ScriptFunction may throw) and takes the locks.
typedef VpInterface::int32 (*ScriptFunction)(ScriptCall* call);

//! The info word of a function: a combination of these bits. 0 is a function that may change gamecore state and
//! cannot be batched, the safe choice for a function nobody has reviewed. Bits not defined here are 0.
namespace ScriptFunctionInfo {
	static const VpInterface::uint32 ReadOnly  = 1u << 0; //!< does not change gamecore state
	static const VpInterface::uint32 Batchable = 1u << 1; //!< returns nothing, fires no events and calls no scripts:
	                                                      //!< calls may be deferred and run back to back in their
	                                                      //!< original order
}

//! A table of functions and named values. The host copies everything it is given.
struct IScriptApiTable {
	//! info: ScriptFunctionInfo bits.
	virtual void addFunction(const char* name, ScriptFunction function, VpInterface::uint32 info = 0) = 0;
	//! aux is not visible by name; function can return it as ScriptType::AuxFunction (iterators).
	virtual void addFunctionWithAux(const char* name, ScriptFunction function, ScriptFunction aux,
		VpInterface::uint32 info = 0, VpInterface::uint32 auxInfo = 0) = 0;
	virtual void addInteger(const char* name, VpInterface::int32 value) = 0;
	virtual void addBoolean(const char* name, bool value) = 0;
	virtual void addString(const char* name, const char* value) = 0;
};

//! An array of records (row-indexed tables).
struct IScriptApiArray {
	virtual void setInteger(VpInterface::uint32 row, const char* column, VpInterface::int32 value) = 0;
	virtual void setBoolean(VpInterface::uint32 row, const char* column, bool value) = 0;
	virtual void setString(VpInterface::uint32 row, const char* column, const char* value) = 0;
};

//! Implemented by the host; receives the gamecore's API. The returned objects stay valid until registerApi returns.
struct IScriptApiCollector {
	//! A plain table of functions and values.
	virtual IScriptApiTable* addUtility(const char* name) = 0;
	//! A plain table that belongs to the gamecore (invalidated with the gamecore).
	virtual IScriptApiTable* addGamecoreUtility(const char* name) = 0;
	//! The methods of a gamecore object type: object values with this type tag get these functions.
	virtual IScriptApiTable* addGamecoreType(const char* name, VpInterface::int32 typeTag) = 0;
	virtual IScriptApiArray* addGamecoreArray(const char* name, VpInterface::int32 rowsHint) = 0;
};

//! Implemented by the gamecore (IGamecore::getScriptApi).
struct IScriptApi {
	//! Hands the whole gamecore API to collector. Called for every new script context.
	virtual void registerApi(IScriptApiCollector* collector) = 0;
	//! Runs a registered function with its info word on call. Returns 0 on success, nonzero if the call failed. Never
	//! throws.
	virtual VpInterface::int32 execute(ScriptCall* call, ScriptFunction function, VpInterface::uint32 info) = 0;
	//! Reads a replay that IGameUnsafe::writeReplay wrote, for the replay viewer. It needs no game and changes none, but
	//! the game data must be loaded. The arguments of call are ignored. Returns 0 on success, nonzero if the call failed,
	//! e.g. because the data is damaged. Never throws. The results:
	//!  1. The replay, a record: MapScriptName, ActivePlayer (from 0), WorldSize, Climate, SeaLevel, Era, GameSpeed,
	//!     VictoryType, GameType, InitialTurn, FinalTurn, StartYear, FinalDate, Calendar, NormalizedScore, MapHeight,
	//!     MapWidth
	//!  2. Its players, a table: Civilization, Leader, PlayerColor, Difficulty, LeaderName, CivDescription,
	//!     CivShortDescription, CivAdjective
	//!  3. Their scores, a table: Player (row in 2), Turn, DataSet (its name), Value; ordered by player and turn
	//!  4. The messages, a table: Turn, Type, Player (row in 2, or -1), Text
	//!  5. The plots of the messages, a table: Message (row in 4), X, Y; ordered by message
	//!  6. The states of the map's plots, a table: Plot (plot index + 1), Turn, PlotType, TerrainType, FeatureType,
	//!     NEOfRiver, WOfRiver, NWOfRiver (0 or 1); ordered by plot and turn
	//! The columns come in this order. Turns outside of InitialTurn to FinalTurn are left out.
	virtual VpInterface::int32 readReplay(ScriptCall* call, VpStreamBase* stream) = 0;
};

// ---------------------------------------------------------------------------------------------------------------------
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

// ---------------------------------------------------------------------------------------------------------------------
// Script states the gamecore drives itself (map scripts, the World Builder map loader), as opposed to the script
// contexts that call into the gamecore. Not meant for frequent calls: every runCommand compiles its code.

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
