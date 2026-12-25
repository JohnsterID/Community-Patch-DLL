/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllScriptSystemUtility.h"
#include "CvDllContext.h"

#include "CvDllCity.h"
#include "CvDllDeal.h"
#include "CvDllPlot.h"
#include "CvDllUnit.h"

#include "Legacy/LegacyLuaSupport.h"
#include "Legacy/LegacyLuaHost.h"

#include "Legacy/LegacyStream.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyObjects.h"
#include "VpCoreCity.h"
#include "VpCorePlot.h"
#include "VpCoreUnit.h"

namespace
{
	//! Pushes a gamecore object, nil if it is gone (or NULL)
	template<class T> void pushObject(lua_State* L, const T* pObject)
	{
		LuaSupport::PushObject(L, pObject ? pObject->getUID() : 0);
	}
}
//////////////////////////////////////////////////////////////////////////
CvDllScriptSystemUtility::CvDllScriptSystemUtility()
{
}
//------------------------------------------------------------------------------
CvDllScriptSystemUtility::~CvDllScriptSystemUtility()
{
}
//------------------------------------------------------------------------------
void* CvDllScriptSystemUtility::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvScriptSystemUtility1::GetInterfaceId())
	{
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
void CvDllScriptSystemUtility::Destroy()
{
	//Do Nothing, object is managed externally.
}
//------------------------------------------------------------------------------
void CvDllScriptSystemUtility::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllScriptSystemUtility::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
void CvDllScriptSystemUtility::RegisterScriptLibraries(lua_State* L)
{
	LuaSupport::RegisterScriptData(L);
}
//------------------------------------------------------------------------------
void CvDllScriptSystemUtility::PushCvCityInstance(lua_State* L, ICvCity1* pkCity)
{
	if(NULL != L && NULL != pkCity)
	{
		pushObject(L, Legacy::game()->resolveCity(Legacy::unwrap(pkCity)));
	}
	else
	{
		lua_pushnil(L);
	}
}
//------------------------------------------------------------------------------
ICvCity1* CvDllScriptSystemUtility::GetCvCityInstance(lua_State* L, int index, bool bErrorOnFail)
{
	ICity* pkCity = Legacy::game()->resolveCity(CityHandle::fromUID(LuaSupport::ToUID(L, index)));
	if(pkCity == NULL && bErrorOnFail)
		LuaSupport::RaiseObjectError(L, index, "City");
	return Legacy::newWrapper(pkCity);
}
//------------------------------------------------------------------------------
void CvDllScriptSystemUtility::PushCvDealInstance(lua_State* L, ICvDeal1* pkDeal)
{
	if(NULL != L && NULL != pkDeal)
	{
		pushObject(L, Legacy::game()->resolveDeal(Legacy::unwrap(pkDeal)));
	}
	else
	{
		lua_pushnil(L);
	}
}
//------------------------------------------------------------------------------
ICvDeal1* CvDllScriptSystemUtility::GetCvDealInstance(lua_State* L, int index, bool bErrorOnFail)
{
	IDeal* pkDeal = Legacy::game()->resolveDeal(DealHandle::fromUID(LuaSupport::ToUID(L, index)));
	if(pkDeal == NULL && bErrorOnFail)
		LuaSupport::RaiseObjectError(L, index, "Deal");
	return Legacy::newWrapper(pkDeal);
}
//------------------------------------------------------------------------------
void CvDllScriptSystemUtility::PushCvPlotInstance(lua_State* L, ICvPlot1* pkPlot)
{
	if(NULL != L && NULL != pkPlot)
	{
		pushObject(L, Legacy::map()->getPlot(Legacy::unwrapPlot(pkPlot)));
	}
	else
	{
		lua_pushnil(L);
	}
}
//------------------------------------------------------------------------------
ICvPlot1* CvDllScriptSystemUtility::GetCvPlotInstance(lua_State* L, int index, bool bErrorOnFail)
{
	IPlot* pkPlot = Legacy::map()->resolvePlot(LuaSupport::ToUID(L, index));
	if(pkPlot == NULL && bErrorOnFail)
		LuaSupport::RaiseObjectError(L, index, "Plot");
	return Legacy::newWrapper(pkPlot);
}
//------------------------------------------------------------------------------
void CvDllScriptSystemUtility::PushCvUnitInstance(lua_State* L, ICvUnit1* pkUnit)
{
	if(NULL != L && NULL != pkUnit)
	{
		pushObject(L, Legacy::game()->resolveUnit(Legacy::unwrap(pkUnit)));
	}
	else
	{
		lua_pushnil(L);
	}
}
//------------------------------------------------------------------------------
ICvUnit1* CvDllScriptSystemUtility::GetCvUnitInstance(lua_State* L, int index, bool bErrorOnFail)
{
	IUnit* pkUnit = Legacy::game()->resolveUnit(UnitHandle::fromUID(LuaSupport::ToUID(L, index)));
	if(pkUnit == NULL && bErrorOnFail)
		LuaSupport::RaiseObjectError(L, index, "Unit");
	return Legacy::newWrapper(pkUnit);
}
//------------------------------------------------------------------------------
void CvDllScriptSystemUtility::PushReplayFromStream(lua_State* L, FStream_Type& legacyStream)
{
	// The exe drops the result again if it is nil
	Legacy::StreamScope kStreamScope(legacyStream);
	LuaSupport::PushReplay(L, kStreamScope.base());
}
