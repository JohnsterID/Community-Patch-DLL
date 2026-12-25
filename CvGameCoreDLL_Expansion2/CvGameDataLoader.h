/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
//
//  FILE:    CvGameDataLoader.h
//
//  PURPOSE: Loads the game data from the game database into the gamecore (IGamecore::cacheGameData)
//
#pragma once

#include "CvInfos.h"
#include "CvGlobals.h"
#include "cvStopWatch.h"

class CvGameDataLoader
{
public:
	//! Drops the data of an earlier load, completes the database and loads everything from it.
	bool CacheGameData();

private:
	//! Perform any post processing on the database, after all mods have been applied. Running it again on a database
	//! it has already completed changes nothing.
	bool PerformDatabasePostProcessing();

	//! Prefetch the game data into local arrays.
	bool PrefetchGameData();

	void DatabaseRemapper();

	//! Validation routines
	bool ValidateGameDatabase();
	bool ValidatePrefetchProcess();
	void LogStrategicViewIconLimits();

	bool UpdatePlayableCivilizationCounts();

	// loads global defines
	bool LoadGlobalDefines();

	template<class T>
	void ReleaseCollection(std::vector<T*>& kCollection);

	template<class T>
	bool PrefetchCollection(std::vector<T*>& kCollection, const char* tableName);

	//
	// special cases of set class info which don't use the template because of extra code they have
	//
	bool SetGlobalActionInfo();

	template <class T>
	void orderHotkeyInfo(int** ppiSortedIndex, T* pHotkeyInfos, int iLength);
	void orderHotkeyInfo(int** ppiSortedIndex, int* pHotkeyIndex, int iLength);

	void LogMsg(const char* format, ...) const;
};

//
/////////////////////////// inlines / templates
//////////////////////////////////////////////////////////////////////////
template<class T>
void CvGameDataLoader::ReleaseCollection(std::vector<T*>& kCollection)
{
	for(typename std::vector<T*>::iterator it = kCollection.begin(); it != kCollection.end(); ++it)
	{
		T* pkItem = (*it);
		delete pkItem;
	}
	kCollection.clear();
}
//////////////////////////////////////////////////////////////////////////
template<class T>
bool CvGameDataLoader::PrefetchCollection(std::vector<T*>& kCollection, const char* tableName)
{
	cvStopWatch kPerfTest(tableName, "xml-perf.log");

	//First release any previous data in the collection.
	ReleaseCollection(kCollection);

	//Repopulate!
	size_t index = 0;
	Database::Results kResults;
	CvDatabaseUtility kUtility;

	if(DB.SelectWhere(kResults, tableName, "ID > -1 ORDER BY ID"))
	{
		while(kResults.Step())
		{
			size_t Id = kResults.GetInt("ID");
			ASSERT(index <= Id, "This should never happen!")

			while(Id > index)
			{
				kCollection.push_back(NULL);
				index++;
			}

			T* pkItem = FNEW(T, c_eCiv5GameplayDLL, 0);
			pkItem->CacheResults(kResults, kUtility);
			kCollection.push_back(pkItem);
			index++;
		}
	}
	else
	{
		char szErrorMsg[512];
		sprintf_s(szErrorMsg, "PrefetchCollection: Cannot find table '%s'.  Error - %s", tableName, DB.ErrorMessage());
		ASSERT(false, szErrorMsg);

	}

	return true;
}
