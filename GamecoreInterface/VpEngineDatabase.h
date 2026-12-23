#pragma once
#ifndef INCLUDED_VP_ENGINE_DATABASE
#define INCLUDED_VP_ENGINE_DATABASE

// The database part of the engine: SQLite connections and statements (prepared queries and their rows).
// Mirrors what the gamecore uses of the legacy Database API (CvGameDatabase).

//! Column types, as ColumnType returns them (the legacy values).
enum DbColumnType {
	DB_COLTYPE_INT   = 1,
	DB_COLTYPE_FLOAT = 2,
	DB_COLTYPE_TEXT  = 3,
	DB_COLTYPE_NULL  = 5,
	DB_COLTYPE_BOOL  = 6
};

//! Flags for IDbConnection::open (the legacy values, which are SQLite's).
enum DbOpenFlags {
	DB_OPEN_READONLY  = 0x00000001,
	DB_OPEN_READWRITE = 0x00000002,
	DB_OPEN_CREATE    = 0x00000004,
	DB_OPEN_NOMUTEX   = 0x00008000,
	DB_OPEN_FULLMUTEX = 0x00010000
};

//! A statement and its current row. A connection's select and execute methods attach a statement to it; step moves
//! to the next row. Text a getter returns is valid until the next step, reset or release.
struct IDbResults {
	virtual void release() = 0;

	//! Runs a statement that returns no rows.
	virtual bool execute() = 0;
	//! Like execute, but a constraint failure is no error (for "insert or abort").
	virtual bool tryExecute() = 0;
	//! Moves to the next row; false when there is none.
	virtual bool step() = 0;
	//! Resets the statement and clears its bound arguments.
	virtual bool reset() = 0;
	virtual bool tryReset() = 0;
	//! Releases the statement (the results can be used for another one).
	virtual void releaseStatement() = 0;

	// Arguments (index from 1). length -1: up to the terminating NUL. copy: the statement keeps its own copy.
	virtual bool bindText(int index, const char* text, int length, bool copy) = 0;
	virtual bool bindInt(int index, int value) = 0;
	virtual bool bindFloat(int index, float value) = 0;
	virtual bool bindDouble(int index, double value) = 0;
	virtual bool bindNull(int index) = 0;

	// Columns of the current row (index from 0)
	virtual int columnCount() = 0;
	virtual const char* columnName(int column) = 0;
	virtual DbColumnType columnType(int column) = 0;
	virtual bool hasColumn(const char* columnName) = 0;
	virtual int columnPosition(const char* columnName) = 0;

	virtual const char* getText(int column) = 0;
	virtual bool getBool(int column) = 0;
	virtual int getInt(int column) = 0;
	virtual float getFloat(int column) = 0;
	virtual double getDouble(int column) = 0;

	// The same by column name
	virtual const char* getTextByName(const char* columnName) = 0;
	virtual bool getBoolByName(const char* columnName) = 0;
	virtual int getIntByName(const char* columnName) = 0;
	virtual float getFloatByName(const char* columnName) = 0;
	virtual double getDoubleByName(const char* columnName) = 0;
};

//! A database connection: one the engine provides (the game database) or one opened with open.
//! The results passed in must come from the same engine.
struct IDbConnection {
	//! Releases this handle. Closes the database only if it was opened through this handle. No effect on the game
	//! database (IEngine::getGameDatabase).
	virtual void release() = 0;

	virtual bool open(const char* filename, int flags) = 0;
	virtual void close() = 0;

	virtual void beginTransaction() = 0;
	virtual void endTransaction() = 0;
	virtual void commitTransaction() = 0;

	//! Rows in tableName; cache: keep the count (see clearCountCache).
	virtual int count(const char* tableName, bool cache) = 0;
	virtual void clearCountCache() = 0;

	virtual bool selectAtRow(IDbResults* results, const char* tableName, int rowId) = 0;
	virtual bool selectAtText(IDbResults* results, const char* tableName, const char* columnName, const char* value) = 0;
	virtual bool selectAtInt(IDbResults* results, const char* tableName, const char* columnName, int value) = 0;
	virtual bool selectAll(IDbResults* results, const char* tableName) = 0;
	virtual bool selectWhere(IDbResults* results, const char* tableName, const char* condition) = 0;

	//! Prepares sql (length -1: up to the terminating NUL) into results, to bind and step.
	virtual bool prepare(IDbResults* results, const char* sql, int length) const = 0;
	//! Runs sql right away.
	virtual bool execute(const char* sql, int length) const = 0;

	virtual void analyze() const = 0;

	// Database.log
	virtual void logMessage(const char* message) const = 0;
	virtual void logError(const char* error) const = 0;
	virtual const char* calculateMemoryStats() = 0;
	virtual const char* errorMessage() const = 0;
};

#endif
