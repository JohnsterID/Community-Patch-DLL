#pragma once
#ifndef INCLUDED_VP_DATABASE
#define INCLUDED_VP_DATABASE

#include <stddef.h> // NULL
#include "VpEngineDatabase.h"
#include "VpInterfaceGlobals.h"

// Header-local: the engine provides the database service for now
#define dbService gEngineSafe

// Mirrors the part of the legacy Database API (CvGameDatabase.h) that the gamecore uses, so the call sites stay
// unchanged. Results and Connection each own one handle from the engine, created on first use: objects that exist
// before the engine is set (CvGlobals members, statics) need no engine until they are used.
namespace INTERFACE_MIGRATION_HELPER {
	namespace Database {
		enum ColumnTypes {
			COLTYPE_NULL  = DB_COLTYPE_NULL,
			COLTYPE_INT   = DB_COLTYPE_INT,
			COLTYPE_FLOAT = DB_COLTYPE_FLOAT,
			COLTYPE_TEXT  = DB_COLTYPE_TEXT,
			COLTYPE_BOOL  = DB_COLTYPE_BOOL
		};

		enum OpenFlags {
			OPEN_READONLY  = DB_OPEN_READONLY,
			OPEN_READWRITE = DB_OPEN_READWRITE,
			OPEN_CREATE    = DB_OPEN_CREATE,
			OPEN_NOMUTEX   = DB_OPEN_NOMUTEX,
			OPEN_FULLMUTEX = DB_OPEN_FULLMUTEX
		};

		class Connection;

		class Results {
		public:
			//! szColumns: the columns a select returns (NULL: all). Kept as a pointer, as the legacy class does.
			Results(const char* szColumns = NULL) : handle(NULL), columns(szColumns), single(false) {}
			virtual ~Results() { if (handle) handle->release(); }

			bool Execute() { return get()->execute(); }
			bool TryExecute() { return get()->tryExecute(); }
			bool Step() { return get()->step(); }
			bool Reset() { return get()->reset(); }
			bool TryReset() { return get()->tryReset(); }
			//! Releases the statement; nothing to do if there never was one.
			void Release() { if (handle) handle->releaseStatement(); }

			bool Bind(int idx, const char* szValue, int lenValue, bool bMakeCopy = true) { return get()->bindText(idx, szValue, lenValue, bMakeCopy); }
			bool Bind(int idx, const char* szValue, bool bMakeCopy = true) { return get()->bindText(idx, szValue, -1, bMakeCopy); }
			bool Bind(int idx, double dValue) { return get()->bindDouble(idx, dValue); }
			bool Bind(int idx, float fValue) { return get()->bindFloat(idx, fValue); }
			bool Bind(int idx, int iValue) { return get()->bindInt(idx, iValue); }
			bool BindNULL(int idx) { return get()->bindNull(idx); }

			int ColumnCount() { return get()->columnCount(); }
			const char* ColumnName(int iColumn) { return get()->columnName(iColumn); }
			ColumnTypes ColumnType(int iColumn) { return static_cast<ColumnTypes>(get()->columnType(iColumn)); }
			bool HasColumn(const char* szColumnName) { return get()->hasColumn(szColumnName); }
			int ColumnPosition(const char* szColumnName) { return get()->columnPosition(szColumnName); }

			const char* GetText(int iColumn) { return get()->getText(iColumn); }
			bool GetBool(int iColumn) { return get()->getBool(iColumn); }
			int GetInt(int iColumn) { return get()->getInt(iColumn); }
			float GetFloat(int iColumn) { return get()->getFloat(iColumn); }
			double GetDouble(int iColumn) { return get()->getDouble(iColumn); }

			const char* GetText(const char* szColumn) { return get()->getTextByName(szColumn); }
			bool GetBool(const char* szColumn) { return get()->getBoolByName(szColumn); }
			int GetInt(const char* szColumn) { return get()->getIntByName(szColumn); }
			float GetFloat(const char* szColumn) { return get()->getFloatByName(szColumn); }
			double GetDouble(const char* szColumn) { return get()->getDoubleByName(szColumn); }

			// The value of a column into a variable, as the getters above give it
			void GetValue(int iColumn, bool& bValue) { bValue = GetBool(iColumn); }
			void GetValue(int iColumn, int& iValue) { iValue = GetInt(iColumn); }
			void GetValue(int iColumn, float& fValue) { fValue = GetFloat(iColumn); }
			void GetValue(int iColumn, double& dValue) { dValue = GetDouble(iColumn); }
			void GetValue(int iColumn, const char*& szValue) { szValue = GetText(iColumn); }
			void GetValue(const char* szColumn, bool& bValue) { bValue = GetBool(szColumn); }
			void GetValue(const char* szColumn, int& iValue) { iValue = GetInt(szColumn); }
			void GetValue(const char* szColumn, float& fValue) { fValue = GetFloat(szColumn); }
			void GetValue(const char* szColumn, double& dValue) { dValue = GetDouble(szColumn); }
			void GetValue(const char* szColumn, const char*& szValue) { szValue = GetText(szColumn); }

		protected:
			Results(const char* szColumns, bool bSingle) : handle(NULL), columns(szColumns), single(bSingle) {}

		private:
			friend class Connection;
			// Not copyable: the gamecore never copies results.
			Results(const Results&);
			Results& operator=(const Results&);

			IDbResults* get() {
				if (!handle) handle = dbService->newDbResults(columns, single);
				return handle;
			}

			IDbResults* handle;
			const char* columns;
			bool single;
		};

		//! Results of a query that is stepped once.
		class SingleResult : public Results {
		public:
			SingleResult(const char* szColumns = NULL) : Results(szColumns, true) {}
		};

		class Connection {
		public:
			//! A connection of its own; Open opens it.
			Connection() : handle(NULL) {}
			//! Takes over a handle from the engine (the game database).
			explicit Connection(IDbConnection* adopted) : handle(adopted) {}
			~Connection() { if (handle) handle->release(); }

			bool Open(const char* filename, int flags = 0) { return get()->open(filename, flags); }
			void Close() { if (handle) handle->close(); }

			void BeginTransaction() { get()->beginTransaction(); }
			void EndTransaction() { get()->endTransaction(); }
			void CommitTransaction() { get()->commitTransaction(); }

			int Count(const char* tableName, bool bCache = true) { return get()->count(tableName, bCache); }
			void ClearCountCache() { get()->clearCountCache(); }

			bool SelectAt(Results& kResults, const char* tableName, int rowID) { return get()->selectAtRow(kResults.get(), tableName, rowID); }
			bool SelectAt(Results& kResults, const char* tableName, const char* columnName, const char* value) { return get()->selectAtText(kResults.get(), tableName, columnName, value); }
			bool SelectAt(Results& kResults, const char* tableName, const char* columnName, int value) { return get()->selectAtInt(kResults.get(), tableName, columnName, value); }
			bool SelectAll(Results& kResults, const char* tableName) { return get()->selectAll(kResults.get(), tableName); }
			bool SelectWhere(Results& kResults, const char* tableName, const char* condition) { return get()->selectWhere(kResults.get(), tableName, condition); }

			//! Prepares szCommand into kResults (bind, then Step or Execute).
			bool Execute(Results& kResults, const char* szCommand, int lenCommand = -1) const { return get()->prepare(kResults.get(), szCommand, lenCommand); }
			//! Runs szCommand right away.
			bool Execute(const char* szCommand, int lenCommand = -1) const { return get()->execute(szCommand, lenCommand); }

			void Analyze() const { get()->analyze(); }

			void LogMessage(const char* szMessage) const { get()->logMessage(szMessage); }
			void LogError(const char* szError) const { get()->logError(szError); }
			const char* CalculateMemoryStats() { return get()->calculateMemoryStats(); }
			const char* ErrorMessage() const { return get()->errorMessage(); }

		private:
			Connection(const Connection&);
			Connection& operator=(const Connection&);

			IDbConnection* get() const {
				if (!handle) handle = dbService->newDbConnection();
				return handle;
			}

			mutable IDbConnection* handle;
		};
	}
}
using namespace INTERFACE_MIGRATION_HELPER;

#undef dbService

#endif
