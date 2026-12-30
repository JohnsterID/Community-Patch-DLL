/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#pragma once

#include "ICvDLLDatabaseUtility.h"

// Shim: the exe loads the game data in three steps (flush, post process, cache) and also asks for the cache when it may
// be there already. The gamecore does it all in one (IGameCore::cacheGameData), each time it is asked. This class keeps
// track of whether that is needed.
class CvDllDatabaseUtility: public ICvDLLDatabaseUtility1
{
public:
	CvDllDatabaseUtility();
	virtual ~CvDllDatabaseUtility();

	void* DLLCALL QueryInterface(GUID guidInterface);

	unsigned int IncrementReference();
	unsigned int DecrementReference();
	unsigned int GetReferenceCount() const;

	static void operator delete(void* p);
	static void* operator new(size_t bytes);

	//! Loads the game data unless it is loaded and the exe has not announced a change since.
	bool DLLCALL CacheGameDatabaseData();

	//! The exe is about to change the database, or has done so.
	bool DLLCALL FlushGameDatabaseData();

	//! The exe has applied all mods. Loads the game data right here, as the caller may count on the completed database
	//! when this returns (the headless host stores it). CacheGameDatabaseData then finds the data loaded.
	bool DLLCALL PerformDatabasePostProcessing();

private:
	void DLLCALL Destroy();

	bool LoadIfNeeded();

	//! Whether the database may have changed since the game data was loaded from it
	bool m_bGameDatabaseNeedsCaching;

	//! Whether the scripts still have to hear of the loaded data; only in CacheGameDatabaseData, as before
	bool m_bNotifyDatabaseCached;

	//! Reference counting
	unsigned int m_uiRefCount;
};
