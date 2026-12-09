#pragma once
#ifndef INCLUDED_VP_ENGINE
#define INCLUDED_VP_ENGINE

#include "VpEngineLocalization.h"
#include "VpEngineDatabase.h"

struct IEngine {
	// Localization
	//! A new string with text as its base text (not looked up). NULL gives an empty string.
	virtual ILocString* newLocString(const char* text) = 0;
	//! A new string with the text of textKey in the current language.
	virtual ILocString* lookupLocString(const char* textKey) = 0;

	// Database
	//! A new connection, not open yet (IDbConnection::open).
	virtual IDbConnection* newDbConnection() = 0;
	//! New results. columns: the columns a select returns (NULL: all); kept as a pointer, so it must outlive the
	//! results. single: a query that is stepped once (the legacy SingleResult).
	virtual IDbResults* newDbResults(const char* columns, bool single) = 0;
};


#endif
