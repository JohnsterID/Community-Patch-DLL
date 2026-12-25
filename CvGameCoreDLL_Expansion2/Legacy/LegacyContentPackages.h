#pragma once
#ifndef INCLUDED_LEGACY_CONTENT_PACKAGES
#define INCLUDED_LEGACY_CONTENT_PACKAGES

//! IEngine::getSuspectContentPackages.
const char* legacyGetSuspectContentPackages();

namespace Legacy
{
	//! Logs the content packages below the game's Assets folder that can replace this mod's tables, for the database
	//! error report.
	void logContentPackages();
}

#endif
