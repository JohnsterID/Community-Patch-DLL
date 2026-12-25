//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//!	 \file		ScriptingSupport.cpp
//!  \brief     The gamecore side of the scripting interface (!VPScripting.h).
//!
//!		Collects the scripting libraries (REGISTER_SCRIPTING_LIBRARY) and hands them to a
//!		host's IScriptApiCollector. Knows nothing about the host's script language.
//!
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#include "CvGameCoreDLLPCH.h"
#include "!VPScriptingSupport.h"
#include "Interface/VPCoreImplementations.h"

namespace ScriptingSupport {

	ScriptingRegistryEntryCookie* gNext;

	ScriptingRegistryEntryCookie::ScriptingRegistryEntryCookie(const char* name,RegisterFunction func) : name(name), func(func), next(gNext) {
		gNext = this;
	}
	void registerApi(IScriptApiCollector* coll) {
		for(ScriptingRegistryEntryCookie* it = gNext; it; it=it->next)
			it->func(coll);
	}

	namespace {

#if defined(VPDEBUG)
		// Debug only: remembers "Table.Function" for every registered function (debugFunctionName), by passing the
		// registration through to the host's collector.
		std::map<ScriptFunction, std::string> gFunctionNames;
		void noteFunctionName(const char* table, const char* name, ScriptFunction function) {
			std::string& s = gFunctionNames[function];
			if(s.empty()) s = std::string(table) + "." + name;
		}

		struct NamingTable : IScriptApiTable {
			IScriptApiTable* table;
			const char* tableName;
			NamingTable(IScriptApiTable* table, const char* tableName) : table(table), tableName(tableName) {}

			virtual void addFunction(const char* name, ScriptFunction function, VPInterface::uint32 info) {
				noteFunctionName(tableName, name, function);
				table->addFunction(name, function, info);
			}
			virtual void addFunctionWithAux(const char* name, ScriptFunction function, ScriptFunction aux, VPInterface::uint32 info, VPInterface::uint32 auxInfo) {
				noteFunctionName(tableName, name, function);
				noteFunctionName(tableName, (std::string(name) + " (aux)").c_str(), aux);
				table->addFunctionWithAux(name, function, aux, info, auxInfo);
			}
			virtual void addInteger(const char* name, VPInterface::int32 value) { table->addInteger(name, value); }
			virtual void addBoolean(const char* name, bool value) { table->addBoolean(name, value); }
			virtual void addString(const char* name, const char* value) { table->addString(name, value); }
		};

		struct NamingCollector : IScriptApiCollector {
			IScriptApiCollector* host;
			std::list<NamingTable> tables; // std::list: pointers stay valid
			explicit NamingCollector(IScriptApiCollector* host) : host(host) {}

			IScriptApiTable* wrap(IScriptApiTable* table, const char* name) { tables.push_back(NamingTable(table, name)); return &tables.back(); }

			virtual IScriptApiTable* addUtility(const char* name) { return wrap(host->addUtility(name), name); }
			virtual IScriptApiTable* addGameCoreUtility(const char* name) { return wrap(host->addGameCoreUtility(name), name); }
			virtual IScriptApiTable* addGameCoreType(const char* name, VPInterface::int32 typeTag) { return wrap(host->addGameCoreType(name, typeTag), name); }
			virtual IScriptApiArray* addGameCoreArray(const char* name, VPInterface::int32 rowsHint) { return host->addGameCoreArray(name, rowsHint); }
		};
#endif

		struct GameCoreScriptApi : IScriptApi {
			virtual void registerApi(IScriptApiCollector* collector) {
#if defined(VPDEBUG)
				NamingCollector naming(collector);
				ScriptingSupport::registerApi(&naming);
#else
				ScriptingSupport::registerApi(collector);
#endif
			}
			virtual VPInterface::int32 execute(ScriptCall* call, ScriptFunction function, VPInterface::uint32 info) {
				return executeLuaApi(function, call, (info & ScriptFunctionInfo::ReadOnly) == 0);
			}
			virtual VPInterface::int32 readReplay(ScriptCall* call, VPStreamBase* stream) { return ::readReplay(call, stream); }
		} gScriptApi;
	}

	IScriptApi* getScriptApi() { return &gScriptApi; }

#if defined(VPDEBUG)
	const char* debugFunctionName(ScriptFunction function) {
		std::map<ScriptFunction, std::string>::const_iterator it = gFunctionNames.find(function);
		return it == gFunctionNames.end() ? NULL : it->second.c_str();
	}
#endif
}
