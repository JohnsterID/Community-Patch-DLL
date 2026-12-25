/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */

#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllContext.h"
#include "CvDllMap.h"
#include "CvDllPlot.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyObjects.h"
#include "Legacy/LegacyStream.h"
#include "Legacy/LegacySaveReader.h"

CvDllMap::CvDllMap()
	: m_uiRefCount(1)
{
}
//------------------------------------------------------------------------------
CvDllMap::~CvDllMap()
{
}
//------------------------------------------------------------------------------
void* CvDllMap::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvMap1::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllMap::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllMap::DecrementReference()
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
unsigned int CvDllMap::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllMap::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllMap::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllMap::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
void CvDllMap::Init(CvMapInitData* pInitData)
{
	if(pInitData == NULL)
		Legacy::gameSetup()->initMapFromPregame();
	else
		Legacy::gameSetup()->initMap(pInitData->m_iGridW, pInitData->m_iGridH, pInitData->m_iTopLatitude,
			pInitData->m_iBottomLatitude, pInitData->m_bWrapX, pInitData->m_bWrapY);
}
//------------------------------------------------------------------------------
void CvDllMap::Uninit()
{
	Legacy::gameSetup()->uninitMap();
}
//------------------------------------------------------------------------------
void CvDllMap::UpdateSymbolVisibility()
{
	// Unused
}
//------------------------------------------------------------------------------
void CvDllMap::UpdateLayout(bool bDebug)
{
	Legacy::gameUnsafe()->updateMapLayout(bDebug);
}
//------------------------------------------------------------------------------
void CvDllMap::UpdateDeferredFog()
{
	Legacy::gameUnsafe()->updateDeferredFog();
}
//------------------------------------------------------------------------------
ICvCity1* CvDllMap::FindCity(int iX,
                             int iY,
                             PlayerTypes eOwner,
                             TeamTypes eTeam ,
                             bool bSameArea ,
                             bool bCoastalOnly,
                             TeamTypes eTeamAtWarWith,
                             DirectionTypes eDirection,
                             ICvCity1* pSkipCity)
{
	LEGACY_UNUSED_FUNCTION();
	return NULL;
}
//------------------------------------------------------------------------------
int CvDllMap::NumPlots() const
{
	return Legacy::map()->getNumPlots();
}
//------------------------------------------------------------------------------
int CvDllMap::PlotNum(int iX, int iY) const
{
	return Legacy::map()->getPlotIndex(iX, iY);
}
//------------------------------------------------------------------------------
int CvDllMap::GetGridWidth() const
{
	return Legacy::map()->getGridWidth();
}
//------------------------------------------------------------------------------
int CvDllMap::GetGridHeight() const
{
	return Legacy::map()->getGridHeight();
}
//------------------------------------------------------------------------------
bool CvDllMap::IsWrapX() const
{
	return Legacy::map()->isWrapX();
}
//------------------------------------------------------------------------------
bool CvDllMap::IsWrapY() const
{
	return Legacy::map()->isWrapY();
}
//------------------------------------------------------------------------------
ICvPlot1* CvDllMap::GetPlotByIndex(int iIndex) const
{
	return Legacy::map()->getNumPlots() != 0 ? Legacy::newWrapper(Legacy::map()->getPlot(iIndex)) : NULL;
}
//------------------------------------------------------------------------------
ICvPlot1* CvDllMap::GetPlot(int iX, int iY) const
{
	return Legacy::map()->getNumPlots() != 0 ? Legacy::newWrapper(Legacy::map()->getPlotAt(iX, iY)) : NULL;
}
//------------------------------------------------------------------------------
void CvDllMap::RecalculateLandmasses()
{
	Legacy::gameSetup()->recalculateLandmasses();
}
//------------------------------------------------------------------------------
void CvDllMap::Read(FStream_Type& legacyStream)
{
	Legacy::StreamScope kStream(legacyStream, Legacy::SaveReader::get(legacyStream));
	Legacy::gameSetup()->readMap(kStream.base());
}
//------------------------------------------------------------------------------
void CvDllMap::Write(FStream_Type& legacyStream) const
{
	Legacy::StreamScope kStream(legacyStream);
	Legacy::map()->write(kStream.base());
}
//------------------------------------------------------------------------------
int CvDllMap::Validate()
{
	return Legacy::gameSetup()->validateMap();
}
//------------------------------------------------------------------------------