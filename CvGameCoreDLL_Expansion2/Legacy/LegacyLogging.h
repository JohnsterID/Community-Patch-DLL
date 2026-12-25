#pragma once
#ifndef INCLUDED_LEGACY_LOGGING
#define INCLUDED_LEGACY_LOGGING

#include "VpEngineLogging.h"

// The log part of the legacy engine, on top of FirePlace's FILogFile.h (implemented by the exe)
void legacyLog(const char* channel, const char* text, int modifier);

namespace Legacy
{
	//! Writes a line with its place in the source to CustomMods.log and to the debugger (printf format).
	void logLine(const char* file, int line, const char* function, const char* format, ...);
}
// The bridge logs without the gamecore's logging classes: this replaces the CUSTOMLOG of CustomMods.h.
#undef CUSTOMLOG
#define CUSTOMLOG(...) Legacy::logLine(__FILE__, __LINE__, __FUNCTION__, __VA_ARGS__)

#endif
