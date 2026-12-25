#pragma once
#ifndef INCLUDED_LEGACY_FILES
#define INCLUDED_LEGACY_FILES

#include "VpEngineFiles.h"
#include <string>

// The file part of the legacy engine: paths from the exe (gDLL) and the shell, the file test from FirePlace's
// FIFile.h (implemented by the exe)
const char* legacyGetPath(EnginePath path);
bool legacyFileExists(const char* name);
std::string legacyToUtf8(const wchar_t* text);
std::wstring legacyToWide(const char* text);

#endif
