//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//!	 \file		CvLuaScriptCall.cpp
//!  \brief     Calls into the gamecore's script functions from real Lua: the Lua
//!				implementation of ScriptCall (VpScripting.h).
//!
//!		Copy-in/copy-out: opaque values are host nodes owned by the call; their
//!		payload is the node's address. Lua is read when the call starts and
//!		written when it returns, never while the gamecore runs.
//!		 - Arguments are read once. Strings point into Lua's buffers (the
//!		   arguments stay on the Lua stack until the call returns).
//!		 - Gamecore objects are userdata holding their UID (ScriptType::UID).
//!		   Everything else the gamecore does not take (tables, functions,
//!		   other userdata, threads) arrives as ScriptType::Other and is passed
//!		   through: the node remembers the argument, which is pushed again if
//!		   the value is returned.
//!		 - ScriptType::AuxFunction is the UPVALUE_AUX upvalue of the called function.
//!		 - Strings, records, tables and lists the gamecore creates live only
//!		   in the nodes until they are returned. Fields keep their order, so
//!		   Lua tables are built in a deterministic order. Field and column
//!		   names are kept as pointers (valid until the call ends); a table's
//!		   column names are pushed once and shared by all its rows. Table cells
//!		   are written by the gamecore in place, so all values are checked when
//!		   they are converted.
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#include "CvGameCoreDLLPCH.h"
#include "CvLuaHost.h"

namespace LuaSupport {

	namespace {

		const int LOCAL_VALUES = 16;

		// The upvalues of a gamecore function's closure
		enum { UPVALUE_API = 1, UPVALUE_FUNCTION, UPVALUE_INFO, UPVALUE_AUX };

		//! Plain data (no constructor), so that pools of them cost nothing until used.
		struct StringNode {
			const char* text; // zero-terminated: into a Lua string, into small, or into an OwnedText
			size_t length;
			char small[24];   // short owned texts
		};

		//! Longer owned texts, freed when the call ends.
		struct OwnedText {
			OwnedText* next;
			char text[1];
		};

		//! A value passed through unread (ScriptType::Other): an argument.
		struct ForeignNode {
			int argIndex; // the argument's stack index
		};

		template<class T> T* nodeOf(const ScriptValue& v) { return reinterpret_cast<T*>(static_cast<size_t>(v.opaque)); }
		inline void setNode(ScriptValue& v, VpInterface::int32 type, const void* node) {
			v.type = type;
			v.tag = 0;
			v.opaque = static_cast<VpInterface::uint64>(reinterpret_cast<size_t>(node));
		}

		//! A record (names[i] = values[i]), a table (rows of columnCount values) or a list created in this call.
		struct StructNode {
			StructNode* next;
			int columnCount;
			const char* const* columns;     // table
			std::vector<const char*> names; // record
			std::vector<ScriptValue> values;
			StructNode() : next(NULL), columnCount(0), columns(NULL) {}
		};

		//! Nodes owned by one call (T: plain data, left uninitialized): the first N in place, then chunks of N.
		template<class T, int N>
		class NodePool {
			struct Chunk { Chunk* next; T items[N]; };
			T local[N];
			int used;
			Chunk* chunks;
			int chunkUsed;
			NodePool(const NodePool&);
			NodePool& operator=(const NodePool&);
		public:
			NodePool() : used(0), chunks(NULL), chunkUsed(N) {}
			~NodePool() { while(chunks) { Chunk* c = chunks; chunks = c->next; delete c; } }
			T* alloc() {
				if(used < N) return &local[used++];
				if(chunkUsed == N) {
					Chunk* c = new Chunk;
					c->next = chunks;
					chunks = c;
					chunkUsed = 0;
				}
				return &chunks->items[chunkUsed++];
			}
		};

		void pushPrimitive(lua_State* L, const ScriptValue& v) {
			switch(v.type) {
			case ScriptType::Boolean: lua_pushboolean(L, v.i != 0); break;
			case ScriptType::Integer: lua_pushnumber(L, (lua_Number)v.i); break;
			case ScriptType::Number:  lua_pushnumber(L, v.n); break;
			case ScriptType::UID:     PushObject(L, (uid_ttag_t)v.tag, v.uid); break;
			case ScriptType::AuxFunction: lua_pushvalue(L, lua_upvalueindex(UPVALUE_AUX)); break;
			default:                  lua_pushnil(L); break;
			}
		}

		//! Result slots after the first mOutCapacity: chunks in push order that never move.
		struct ReturnChunk {
			enum { SIZE = 32 };
			ReturnChunk* next;
			ScriptValue items[SIZE];
		};

		struct LuaScriptCall : ScriptCall {
			lua_State* L;
			ReturnChunk* returnFirst;
			ReturnChunk* returnLast;
			int returnLastUsed;
			std::string error;
			NodePool<StringNode, 8> strings;
			NodePool<ForeignNode, 4> foreigns;
			OwnedText* ownedTexts;
			StructNode* structs;

			LuaScriptCall(lua_State* L, const ScriptValue* args, int argc, ScriptValue* out, int outCapacity)
				: ScriptCall(args, argc, out, outCapacity), L(L), returnFirst(NULL), returnLast(NULL), returnLastUsed(ReturnChunk::SIZE)
				, ownedTexts(NULL), structs(NULL) {}
			~LuaScriptCall() {
				while(returnFirst) { ReturnChunk* c = returnFirst; returnFirst = c->next; delete c; }
				while(structs) { StructNode* t = structs; structs = t->next; delete t; }
				while(ownedTexts) { OwnedText* o = ownedTexts; ownedTexts = o->next; free(o); }
			}

			bool fail(const char* text) { setError(text); return false; }
			bool room(int n) { return lua_checkstack(L, n) != 0 || fail("Lua stack overflow"); }

			// ---------------------------------------------------------------------------------------------------------
			// Nodes

			ScriptValue makeString(const char* text, size_t length, bool copy) {
				StringNode* s = strings.alloc();
				if(!copy) {
					s->text = text;
				}
				else if(length < sizeof(s->small)) {
					memcpy(s->small, text, length);
					s->small[length] = 0;
					s->text = s->small;
				}
				else {
					OwnedText* o = static_cast<OwnedText*>(malloc(sizeof(OwnedText) + length));
					if(!o) throw std::bad_alloc();
					memcpy(o->text, text, length);
					o->text[length] = 0;
					o->next = ownedTexts;
					ownedTexts = o;
					s->text = o->text;
				}
				s->length = length;
				ScriptValue v;
				setNode(v, ScriptType::String, s);
				return v;
			}
			ScriptValue makeForeign(int argIndex) {
				ForeignNode* f = foreigns.alloc();
				f->argIndex = argIndex;
				ScriptValue v;
				setNode(v, ScriptType::Other, f);
				return v;
			}

			//! Reads argument idx (its stack index).
			void readArgument(int idx, ScriptValue& v) {
				v.tag = 0;
				v.i = 0;
				switch(lua_type(L, idx)) {
				case LUA_TNONE:
				case LUA_TNIL:
					v.type = ScriptType::Nil;
					break;
				case LUA_TBOOLEAN:
					v.type = ScriptType::Boolean;
					v.i = lua_toboolean(L, idx) ? 1 : 0;
					break;
				case LUA_TNUMBER: {
					const lua_Number d = lua_tonumber(L, idx);
					if(d >= -2147483648.0 && d <= 2147483647.0 && (lua_Number)(int)d == d) {
						v.type = ScriptType::Integer;
						v.i = (int)d;
					}
					else {
						v.type = ScriptType::Number;
						v.n = d;
					}
					break;
				}
				case LUA_TSTRING: {
					size_t len = 0;
					const char* text = lua_tolstring(L, idx, &len); // a string: no conversion, no allocation
					v = makeString(text, len, false);
					break;
				}
				case LUA_TUSERDATA:
					if(lua_objlen(L, idx) == sizeof(ScriptingUID)) { // a gamecore object
						v = ScriptValue::fromUID(*static_cast<const uid_uid_t*>(lua_touserdata(L, idx)));
						break;
					}
					// fall through: other userdata
				default: // tables, functions, other userdata, threads: not taken by the gamecore
					v = makeForeign(idx);
					break;
				}
			}

			// ---------------------------------------------------------------------------------------------------------
			// Going back to Lua

			static bool isStruct(VpInterface::int32 type) {
				return type == ScriptType::Record || type == ScriptType::Table || type == ScriptType::List;
			}

			//! Pushes a field, cell or item value (no records, tables or lists). The caller makes room.
			bool pushPlain(const ScriptValue& v) {
				switch(v.type) {
				case ScriptType::String: {
					const StringNode* s = nodeOf<StringNode>(v);
					lua_pushlstring(L, s->text, s->length);
					return true;
				}
				case ScriptType::Other:
					lua_pushvalue(L, nodeOf<ForeignNode>(v)->argIndex);
					return true;
				default:
					if(isStruct(v.type)) return fail("Records, tables and lists cannot contain records, tables or lists");
					pushPrimitive(L, v);
					return true;
				}
			}

			//! Pushes v as a Lua value: records, tables and lists become new Lua tables. The caller makes room for the
			//! value. false: an error (the stack may hold partial results; the caller fails the call).
			bool pushResult(const ScriptValue& v) {
				if(v.type == ScriptType::Record) {
					const StructNode* r = nodeOf<StructNode>(v);
					if(!room(3)) return false;
					lua_createtable(L, 0, (int)r->names.size());
					for(size_t i = 0; i < r->names.size(); ++i) {
						if(r->values[i].type == ScriptType::Nil) continue;
						if(!pushPlain(r->values[i])) return false;
						lua_setfield(L, -2, r->names[i]);
					}
					return true;
				}
				if(v.type == ScriptType::Table) {
					const StructNode* a = nodeOf<StructNode>(v);
					const int columns = a->columnCount;
					const int rows = columns > 0 ? (int)(a->values.size() / columns) : 0;
					if(!room(columns + 4)) return false;
					const int names = lua_gettop(L) + 1;
					for(int c = 0; c < columns; ++c) lua_pushstring(L, a->columns[c]); // once for all rows
					lua_createtable(L, rows, 0);
					const ScriptValue* cell = a->values.empty() ? NULL : &a->values[0];
					for(int r = 0; r < rows; ++r) {
						lua_createtable(L, 0, columns);
						for(int c = 0; c < columns; ++c, ++cell) {
							if(cell->type == ScriptType::Nil) continue;
							lua_pushvalue(L, names + c);
							if(!pushPlain(*cell)) return false;
							lua_rawset(L, -3);
						}
						lua_rawseti(L, -2, r + 1);
					}
					lua_insert(L, names);
					lua_settop(L, names);
					return true;
				}
				if(v.type == ScriptType::List) {
					const StructNode* l = nodeOf<StructNode>(v);
					if(!room(2)) return false;
					lua_createtable(L, (int)l->values.size(), 0);
					for(size_t i = 0; i < l->values.size(); ++i) {
						if(!pushPlain(l->values[i])) return false;
						lua_rawseti(L, -2, (int)i + 1);
					}
					return true;
				}
				return pushPlain(v);
			}

			//! Pushes the results (everything pushed, in order). Returns their number, or -1 with the error message on top
			//! of the stack.
			int copyOut() {
				if(!lua_checkstack(L, mOutCount + 1)) { setError("Lua stack overflow"); return errorOnTop(); }
				const int inPlace = mOutCount < mOutCapacity ? mOutCount : mOutCapacity;
				for(int k = 0; k < inPlace; ++k) {
					if(!pushResult(mOut[k])) return errorOnTop();
				}
				int rest = mOutCount - inPlace;
				for(const ReturnChunk* c = returnFirst; c && rest > 0; c = c->next) {
					for(int k = 0; k < ReturnChunk::SIZE && rest > 0; ++k, --rest) {
						if(!pushResult(c->items[k])) return errorOnTop();
					}
				}
				return mOutCount;
			}
			int errorOnTop() {
				lua_pushstring(L, error.empty() ? "A gamecore function failed!" : error.c_str());
				return -1;
			}

			// ---------------------------------------------------------------------------------------------------------
			// Records, tables and lists

			StructNode* structOf(const ScriptValue& v, VpInterface::int32 type) {
				if(v.type == type) return nodeOf<StructNode>(v);
				setError(type == ScriptType::Record ? "record expected" : type == ScriptType::Table ? "table expected" : "list expected");
				return NULL;
			}
			StructNode* newStruct(ScriptValue& slot, VpInterface::int32 type) {
				StructNode* t = new StructNode();
				t->next = structs;
				structs = t;
				setNode(slot, type, t);
				return t;
			}

			// ---------------------------------------------------------------------------------------------------------
			// ScriptCall

			virtual ScriptValue& newReturnSlot() {
				if(returnLastUsed == ReturnChunk::SIZE) {
					ReturnChunk* c = new ReturnChunk;
					c->next = NULL;
					if(returnLast) returnLast->next = c; else returnFirst = c;
					returnLast = c;
					returnLastUsed = 0;
				}
				return returnLast->items[returnLastUsed++];
			}
			virtual void setError(const char* text) { if(error.empty()) error = (text && *text) ? text : "error"; }

			//! Pushes a string or a primitive for a conversion with Lua's semantics. false: nothing pushed.
			bool pushConvertible(const ScriptValue& value) {
				if(!room(1)) return false;
				if(value.type == ScriptType::String) {
					const StringNode* s = nodeOf<StringNode>(value);
					lua_pushlstring(L, s->text, s->length);
					return true;
				}
				if(ScriptType::isOpaque(value.type)) return false;
				pushPrimitive(L, value);
				return true;
			}
			virtual bool toInteger(const ScriptValue& value, VpInterface::int64* result) {
				*result = 0;
				if(!pushConvertible(value)) return false;
				const lua_Integer r = lua_tointeger(L, -1);
				const bool ok = r != 0 || lua_isnumber(L, -1);
				lua_pop(L, 1);
				*result = r;
				return ok;
			}
			virtual bool toNumber(const ScriptValue& value, double* result) {
				*result = 0;
				if(!pushConvertible(value)) return false;
				const bool ok = lua_isnumber(L, -1) != 0;
				*result = lua_tonumber(L, -1);
				lua_pop(L, 1);
				return ok;
			}
			virtual const char* toString(const ScriptValue& value, VpInterface::uint32* length) {
				const StringNode* s = NULL;
				if(value.type == ScriptType::String) {
					s = nodeOf<StringNode>(value);
				}
				else if((value.type == ScriptType::Integer || value.type == ScriptType::Number) && room(1)) {
					pushPrimitive(L, value);
					size_t len = 0;
					const char* text = lua_tolstring(L, -1, &len);
					s = nodeOf<StringNode>(makeString(text, len, true));
					lua_pop(L, 1);
				}
				if(length) *length = s ? (VpInterface::uint32)s->length : 0;
				return s ? s->text : NULL;
			}
			virtual VpInterface::uint32 length(const ScriptValue& value) {
				switch(value.type) {
				case ScriptType::String:
					return (VpInterface::uint32)nodeOf<StringNode>(value)->length;
				case ScriptType::Integer:
				case ScriptType::Number: {
					VpInterface::uint32 len = 0;
					toString(value, &len);
					return len;
				}
				default:
					return 0;
				}
			}

			virtual void newString(ScriptValue& slot, const char* text, VpInterface::uint32 length) {
				slot = makeString(text, length, true);
			}

			virtual void newRecord(ScriptValue& slot, VpInterface::int32 fieldHint) {
				StructNode* r = newStruct(slot, ScriptType::Record);
				if(fieldHint > 0) { r->names.reserve(fieldHint); r->values.reserve(fieldHint); }
			}
			virtual void setField(const ScriptValue& record, const char* name, const ScriptValue& value) {
				StructNode* r = structOf(record, ScriptType::Record);
				if(!r) return;
				if(!name) { setError("field name is NULL"); return; }
				r->names.push_back(name);
				r->values.push_back(value);
			}
			virtual void newTable(ScriptValue& slot, const char* const* columns, VpInterface::int32 columnCount, VpInterface::int32 rowHint) {
				StructNode* a = newStruct(slot, ScriptType::Table);
				for(int c = 0; c < columnCount; ++c) {
					if(!columns[c]) { setError("column name is NULL"); return; }
				}
				a->columnCount = columnCount > 0 ? columnCount : 0;
				a->columns = columns;
				if(rowHint > 0) a->values.reserve((size_t)rowHint * a->columnCount);
			}
			virtual ScriptValue* addRow(const ScriptValue& table) {
				StructNode* a = structOf(table, ScriptType::Table);
				if(!a || a->columnCount == 0) return NULL;
				const size_t at = a->values.size();
				a->values.resize(at + a->columnCount, ScriptValue::nil());
				return &a->values[at];
			}
			virtual void newList(ScriptValue& slot, VpInterface::int32 itemHint) {
				StructNode* l = newStruct(slot, ScriptType::List);
				if(itemHint > 0) l->values.reserve(itemHint);
			}
			virtual void addItem(const ScriptValue& list, const ScriptValue& value) {
				StructNode* l = structOf(list, ScriptType::List);
				if(l) l->values.push_back(value);
			}
		};

		//! Runs the call. Returns the number of results, or -1 with the error message on top of the stack.
		//! Everything with a destructor lives here, so that lua_error in the caller skips nothing.
		int callGamecore(lua_State* L, IScriptApi* api, ScriptFunction function, VpInterface::uint32 info) {
			const int argc = lua_gettop(L);

			ScriptValue argsLocal[LOCAL_VALUES];
			std::vector<ScriptValue> argsHeap;
			ScriptValue* args = argsLocal;
			if(argc > LOCAL_VALUES) { argsHeap.resize(argc); args = &argsHeap[0]; }

			ScriptValue outLocal[LOCAL_VALUES];
			LuaScriptCall call(L, args, argc, outLocal, LOCAL_VALUES);
			for(int i = 0; i < argc; ++i) call.readArgument(i + 1, args[i]);

			const VpInterface::int32 status = api->execute(&call, function, info);

			if(status != 0 || !call.error.empty()) return call.errorOnTop();
			return call.copyOut();
		}

		int callTrampoline(lua_State* L) {
			IScriptApi* api = static_cast<IScriptApi*>(lua_touserdata(L, lua_upvalueindex(UPVALUE_API)));
			const ScriptFunction function = reinterpret_cast<ScriptFunction>(lua_touserdata(L, lua_upvalueindex(UPVALUE_FUNCTION)));
			const VpInterface::uint32 info = (VpInterface::uint32)lua_tonumber(L, lua_upvalueindex(UPVALUE_INFO));
			const int n = callGamecore(L, api, function, info);
			return n < 0 ? lua_error(L) : n;
		}

		void pushUpvalues(lua_State* L, IScriptApi* api, ScriptFunction function, VpInterface::uint32 info) {
			lua_pushlightuserdata(L, api);
			lua_pushlightuserdata(L, reinterpret_cast<void*>(function));
			lua_pushnumber(L, (lua_Number)info);
		}
	}

	void PushFunction(lua_State* L, IScriptApi* api, ScriptFunction function, VpInterface::uint32 info) {
		pushUpvalues(L, api, function, info);
		lua_pushcclosure(L, callTrampoline, UPVALUE_INFO);
	}

	void PushFunctionWithAux(lua_State* L, IScriptApi* api, ScriptFunction function, VpInterface::uint32 info, ScriptFunction aux, VpInterface::uint32 auxInfo) {
		pushUpvalues(L, api, function, info);
		PushFunction(L, api, aux, auxInfo);
		lua_pushcclosure(L, callTrampoline, UPVALUE_AUX);
	}

	void PushObject(lua_State* L, uid_ttag_t typeTag, uid_uid_t uid) {
		const uid_index_t index = (uid_index_t)(uid & UIDSystem::INDEX_BITMASK);
		if(!index) { lua_pushnil(L); return; }
		if(void* ud = LuaVp::luaVp_tryPushUIDObject(L, index)) {
			if(lua_objlen(L, -1) == sizeof(ScriptingUID) && *static_cast<uid_uid_t*>(ud) == uid) return;
			lua_pop(L, 1);
		}
		void* ud = LuaVp::luaVp_pushCreateUIDObject(L, sizeof(ScriptingUID), index, typeTag);
		*static_cast<uid_uid_t*>(ud) = uid;
	}

	void* ToObject(lua_State* L, int idx, uid_ttag_t typeTag, bool bErrorOnFail) {
		const char* errmsg = NULL;
		void* obj = NULL;
		if(lua_type(L, idx) != LUA_TUSERDATA) errmsg = "Invalid type!(lua)";
		else if(lua_objlen(L, idx) != sizeof(ScriptingUID)) errmsg = "Invalid userdata!";
		else {
			const ScriptingUID uid = ScriptingUID::fromRaw(*static_cast<const uid_uid_t*>(lua_touserdata(L, idx)));
			obj = uid.validObject(typeTag);
			if(obj) return obj;
			if(uid.isInvalidRecord()) errmsg = "Invalid userdata!";
			else if(uid.isObjectDeleted()) errmsg = "Object deleted!";
			else if(!uid.matchesExternalTag(typeTag)) errmsg = "Wrong object type!(dll)";
			else errmsg = "Corrupted userdata!";
		}
		if(bErrorOnFail) luaL_error(L, errmsg);
		return NULL;
	}
}
