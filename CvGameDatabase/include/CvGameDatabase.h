
#pragma once
#if defined(RESTRICT_LEGACY_INTERFACE) && !defined(I_NEED_LEGACY_ACCESS)
#error "CvGameDatabase.h is legacy and only for the legacy bridge. The gamecore uses Interface/VpDatabase.h."
#endif

#ifndef CvGameDatabaseAPI
#define CvGameDatabaseAPI __declspec(dllimport)
#endif

#include "Database.h"
#include "DatabaseResults.h"
#include "ResultsCache.h"
#include "DatabaseIO.h"
#include "XmlSerializer.h"


