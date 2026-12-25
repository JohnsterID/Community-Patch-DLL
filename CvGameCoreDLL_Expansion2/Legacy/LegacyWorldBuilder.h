#pragma once
#ifndef INCLUDED_LEGACY_WORLD_BUILDER
#define INCLUDED_LEGACY_WORLD_BUILDER

#include "!VPBasicTypes.h"

struct WbMap;
struct WbTypeDesc;

// The World Builder map part of the legacy engine, on top of CvWorldBuilderMap.h
bool legacyLoadWbMap(WbMap* map, const wchar_t* filename, const WbTypeDesc* typeDesc, bool scenario);
bool legacySaveWbMap(const WbMap* map, const wchar_t* filename, const WbTypeDesc* typeDesc, bool scenario);
VPInterface::uint32 legacyPreviewWbMapPlayableCivCount(const wchar_t* filename);

#endif
