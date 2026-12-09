#pragma once
#ifndef INCLUDED_LEGACY_LOCALIZATION
#define INCLUDED_LEGACY_LOCALIZATION

#include "VpEngineLocalization.h"

// The localization part of the legacy engine, on top of CvLocalization.h
ILocString* legacyNewLocString(const char* text);
ILocString* legacyLookupLocString(const char* textKey);

#endif
