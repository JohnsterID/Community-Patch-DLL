#pragma once
#ifndef INCLUDED_LEGACY_LOGGING
#define INCLUDED_LEGACY_LOGGING

#include "VpEngineLogging.h"

// The log part of the legacy engine, on top of FirePlace's FILogFile.h (implemented by the exe)
void legacyLog(const char* channel, const char* text, int modifier);

#endif
