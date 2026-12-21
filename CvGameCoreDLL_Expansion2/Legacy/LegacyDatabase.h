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

//! A handle for a connection the exe owns. Releasing the handle leaves the connection open.
IDbConnection* legacyAdoptDbConnection(LegacyDatabaseConnection* connection);

#endif
