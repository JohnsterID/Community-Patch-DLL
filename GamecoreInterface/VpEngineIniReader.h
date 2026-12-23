#pragma once
#ifndef INCLUDED_VP_ENGINE_INI_READER
#define INCLUDED_VP_ENGINE_INI_READER

// DRAFT for review: names (file, interface, methods) are placeholders.
//
// Read access to the engine's game ini file (config.ini), given to the gamecore for the duration of one call
// (pregame: load the setup from the ini). Do not keep the reference.
//
// A key that is missing is added to the ini with its description and default value; the default is then returned.
// Reads do not change the reader, even when they add a missing key.
//
// Text a getter returns is valid until the reader is released (for this reader: the end of the call it was given to).
struct IIniReader {
	//! The value of szKey in szGroup.
	virtual const char* getString(const char* szGroup, const char* szKey, const char* szDescription, const char* szDefault) = 0;
	virtual int getInt(const char* szGroup, const char* szKey, const char* szDescription, int iDefault) = 0;

protected:
	~IIniReader() {}
};

#endif
