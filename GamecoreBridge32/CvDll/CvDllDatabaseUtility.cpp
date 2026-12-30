/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "LegacyPCH.h"
#include "LegacyInfoData.h"
#include "CvDllDatabaseUtility.h"
#include "CvDllContext.h"
#include "LegacyLuaSupport.h"
#include "LegacyCore.h"
#include "LegacyContentPackages.h"

CvDllDatabaseUtility::CvDllDatabaseUtility()
	: m_bGameDatabaseNeedsCaching(true)
	, m_bNotifyDatabaseCached(true)
	, m_uiRefCount(1)
{
}
//------------------------------------------------------------------------------
CvDllDatabaseUtility::~CvDllDatabaseUtility()
{
}
//------------------------------------------------------------------------------
void* CvDllDatabaseUtility::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvDLLDatabaseUtility1::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllDatabaseUtility::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllDatabaseUtility::DecrementReference()
{
	if(m_uiRefCount == 1)
	{
		delete this;
		return 0;
	}
	else
	{
		--m_uiRefCount;
		return m_uiRefCount;
	}
}
//------------------------------------------------------------------------------
unsigned int CvDllDatabaseUtility::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllDatabaseUtility::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllDatabaseUtility::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllDatabaseUtility::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
bool CvDllDatabaseUtility::CacheGameDatabaseData()
{
	const bool bSuccess = LoadIfNeeded();

	if(m_bNotifyDatabaseCached)
	{
		LuaSupport::NotifyDatabaseCached();
		m_bNotifyDatabaseCached = !bSuccess;
	}

	return bSuccess;
}
//------------------------------------------------------------------------------
bool CvDllDatabaseUtility::FlushGameDatabaseData()
{
	m_bGameDatabaseNeedsCaching = true;
	m_bNotifyDatabaseCached = true;
	return true;
}
//------------------------------------------------------------------------------
bool CvDllDatabaseUtility::PerformDatabasePostProcessing()
{
	FlushGameDatabaseData();
	return LoadIfNeeded();
}
//------------------------------------------------------------------------------
bool CvDllDatabaseUtility::LoadIfNeeded()
{
	if(m_bGameDatabaseNeedsCaching)
	{
		Legacy::logContentPackages();
		m_bGameDatabaseNeedsCaching = !getGameCore()->cacheGameData();
		Legacy::cacheInfoData();
	}
	return !m_bGameDatabaseNeedsCaching;
}
