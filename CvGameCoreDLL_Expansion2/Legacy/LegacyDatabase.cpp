#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
#include <CvGameDatabase.h>
#include "LegacyDatabase.h"

// The PCH makes INTERFACE_MIGRATION_HELPER::Database visible too, so the legacy namespace is always written as
// ::Database here.

namespace {
	class LegacyDbResults : public IDbResults {
	public:
		LegacyDbResults(const char* columns, bool single)
			: m_pResults(single ? new ::Database::SingleResult(columns) : new ::Database::Results(columns)) {}
		~LegacyDbResults() { delete m_pResults; }

		::Database::Results& legacy() { return *m_pResults; }

		void release() { delete this; }

		bool execute() { return m_pResults->Execute(); }
		bool tryExecute() { return m_pResults->TryExecute(); }
		bool step() { return m_pResults->Step(); }
		bool reset() { return m_pResults->Reset(); }
		bool tryReset() { return m_pResults->TryReset(); }
		void releaseStatement() { m_pResults->Release(); }

		bool bindText(int index, const char* text, int length, bool copy) { return m_pResults->Bind(index, text, length, copy); }
		bool bindInt(int index, int value) { return m_pResults->Bind(index, value); }
		bool bindFloat(int index, float value) { return m_pResults->Bind(index, value); }
		bool bindDouble(int index, double value) { return m_pResults->Bind(index, value); }
		bool bindNull(int index) { return m_pResults->BindNULL(index); }

		int columnCount() { return m_pResults->ColumnCount(); }
		const char* columnName(int column) { return m_pResults->ColumnName(column); }
		DbColumnType columnType(int column) { return static_cast<DbColumnType>(m_pResults->ColumnType(column)); }
		bool hasColumn(const char* columnName) { return m_pResults->HasColumn(columnName); }
		int columnPosition(const char* columnName) { return m_pResults->ColumnPosition(columnName); }

		const char* getText(int column) { return m_pResults->GetText(column); }
		bool getBool(int column) { return m_pResults->GetBool(column); }
		int getInt(int column) { return m_pResults->GetInt(column); }
		float getFloat(int column) { return m_pResults->GetFloat(column); }
		double getDouble(int column) { return m_pResults->GetDouble(column); }

		const char* getTextByName(const char* columnName) { return m_pResults->GetText(columnName); }
		bool getBoolByName(const char* columnName) { return m_pResults->GetBool(columnName); }
		int getIntByName(const char* columnName) { return m_pResults->GetInt(columnName); }
		float getFloatByName(const char* columnName) { return m_pResults->GetFloat(columnName); }
		double getDoubleByName(const char* columnName) { return m_pResults->GetDouble(columnName); }

	private:
		LegacyDbResults(const LegacyDbResults&);
		LegacyDbResults& operator=(const LegacyDbResults&);

		::Database::Results* m_pResults;
	};

	::Database::Results& legacyResults(IDbResults* results) {
		return static_cast<LegacyDbResults*>(results)->legacy();
	}

	class LegacyDbConnection : public IDbConnection {
	public:
		LegacyDbConnection() : m_pConnection(new ::Database::Connection()), m_bOwned(true) {}
		//! For a connection the exe owns; release has no effect.
		explicit LegacyDbConnection(::Database::Connection* connection) : m_pConnection(connection), m_bOwned(false) {}
		~LegacyDbConnection() { if (m_bOwned) delete m_pConnection; }

		void release() { if (m_bOwned) delete this; }

		::Database::Connection* legacy() const { return m_pConnection; }
		//! Only for a connection the exe owns
		void setLegacy(::Database::Connection* connection) { m_pConnection = connection; }

		bool open(const char* filename, int flags) { return m_pConnection->Open(filename, flags); }
		void close() { m_pConnection->Close(); }

		void beginTransaction() { m_pConnection->BeginTransaction(); }
		void endTransaction() { m_pConnection->EndTransaction(); }
		void commitTransaction() { m_pConnection->CommitTransaction(); }

		int count(const char* tableName, bool cache) { return m_pConnection->Count(tableName, cache); }
		void clearCountCache() { m_pConnection->ClearCountCache(); }

		bool selectAtRow(IDbResults* results, const char* tableName, int rowId) {
			return m_pConnection->SelectAt(legacyResults(results), tableName, rowId);
		}
		bool selectAtText(IDbResults* results, const char* tableName, const char* columnName, const char* value) {
			return m_pConnection->SelectAt(legacyResults(results), tableName, columnName, value);
		}
		bool selectAtInt(IDbResults* results, const char* tableName, const char* columnName, int value) {
			return m_pConnection->SelectAt(legacyResults(results), tableName, columnName, value);
		}
		bool selectAll(IDbResults* results, const char* tableName) {
			return m_pConnection->SelectAll(legacyResults(results), tableName);
		}
		bool selectWhere(IDbResults* results, const char* tableName, const char* condition) {
			return m_pConnection->SelectWhere(legacyResults(results), tableName, condition);
		}

		bool prepare(IDbResults* results, const char* sql, int length) const {
			return m_pConnection->Execute(legacyResults(results), sql, length);
		}
		bool execute(const char* sql, int length) const { return m_pConnection->Execute(sql, length); }

		void analyze() const { m_pConnection->Analyze(); }

		void logMessage(const char* message) const { m_pConnection->LogMessage(message); }
		void logError(const char* error) const { m_pConnection->LogError(error); }
		const char* calculateMemoryStats() { return m_pConnection->CalculateMemoryStats(); }
		const char* errorMessage() const { return m_pConnection->ErrorMessage(); }

	private:
		LegacyDbConnection(const LegacyDbConnection&);
		LegacyDbConnection& operator=(const LegacyDbConnection&);

		::Database::Connection* m_pConnection;
		bool m_bOwned;
	};

	LegacyDbConnection s_gameDatabase(NULL);
}

IDbConnection* legacyNewDbConnection() {
	return new LegacyDbConnection();
}

IDbResults* legacyNewDbResults(const char* columns, bool single) {
	return new LegacyDbResults(columns, single);
}

void legacySetGameDatabase(LegacyDatabaseConnection* connection) {
	// The exe's object is a ::Database::Connection; the ABI headers only name it opaquely.
	s_gameDatabase.setLegacy(reinterpret_cast< ::Database::Connection*>(connection));
}

IDbConnection* legacyGetGameDatabase() {
	return s_gameDatabase.legacy() ? &s_gameDatabase : NULL;
}

::Database::Connection* legacyGameDatabase() {
	return s_gameDatabase.legacy();
}
