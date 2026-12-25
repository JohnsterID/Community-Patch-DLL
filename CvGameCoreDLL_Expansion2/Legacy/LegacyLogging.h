#pragma once
#ifndef INCLUDED_LEGACY_LOGGING
#define INCLUDED_LEGACY_LOGGING

#include "VpEngineLogging.h"

// The log part of the legacy engine, on top of FirePlace's FILogFile.h (implemented by the exe)
void legacyLog(const char* channel, const char* text, int modifier);

namespace Legacy
{
	//! A source path without what comes before Legacy, the folder of the bridge
	const char* shortPath(const char* file);
	//! Writes a line with its place in the source to CustomMods.log and to the debugger (printf format).
	void logLine(const char* file, int line, const char* function, const char* format, ...);
}
//! The gamecore has one of the same name on its own logging classes (CustomMods.h).
#define CUSTOMLOG(...) Legacy::logLine(__FILE__, __LINE__, __FUNCTION__, __VA_ARGS__)

#endif
