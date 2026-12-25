#pragma once
#ifndef INCLUDED_LEGACY_DATABASE
#define INCLUDED_LEGACY_DATABASE

#include "VpEngineDatabase.h"

// The database part of the legacy engine, on top of CvGameDatabase.h
IDbConnection* legacyNewDbConnection();
IDbResults* legacyNewDbResults(const char* columns, bool single);

// Inbound shim: the exe hands the game database to the DLL as a legacy Database::Connection, which the ABI headers
// declare as the opaque LegacyDatabaseConnection (CvDllInterfaces.h).
struct LegacyDatabaseConnection;
namespace Database { class Connection; }

//! The connection the exe hands over as the game database. It stays the exe's.
void legacySetGameDatabase(LegacyDatabaseConnection* connection);
//! IEngine::getGameDatabase: always the same handle, for the connection set last. NULL if there is none yet.
IDbConnection* legacyGetGameDatabase();
//! The exe's connection itself, for the bridge's own queries. NULL if there is none yet.
::Database::Connection* legacyGameDatabase();

#endif
