/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */

#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllCity.h"
#include "CvDllContext.h"
#include "CvDllPlot.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyObjects.h"

namespace
{
	// Rows of the Yields table (YieldTypes in the gamecore)
	const int FOOD = 0;
	const int CULTURE = 4;
}

CvDllCity::CvDllCity(ICity* pCity)
	: m_uiRefCount(1)
	, m_pCity(pCity)
	, m_handle(pCity->getHandle())
{
}
//------------------------------------------------------------------------------
CvDllCity::~CvDllCity()
{
}
//------------------------------------------------------------------------------
void* CvDllCity::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvCity1::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllCity::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllCity::DecrementReference()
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
unsigned int CvDllCity::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllCity::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllCity::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllCity::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
int CvDllCity::GetID() const
{
	return m_pCity->getId();
}
//------------------------------------------------------------------------------
PlayerTypes CvDllCity::GetOwner() const
{
	return (PlayerTypes)m_pCity->getOwner();
}
//------------------------------------------------------------------------------
int CvDllCity::GetMaxHitPoints() const
{
	return m_pCity->getMaxHitPoints();
}
//------------------------------------------------------------------------------
void CvDllCity::GetPosition(int& iX, int& iY) const
{
	iX = m_pCity->getX();
	iY = m_pCity->getY();
}
//------------------------------------------------------------------------------
ICvPlot1* CvDllCity::Plot() const
{
	return Legacy::newPlotWrapper(m_pCity->getPlotIndex());
}
//------------------------------------------------------------------------------
int CvDllCity::GetPopulation() const
{
	return m_pCity->getPopulation();
}
//------------------------------------------------------------------------------
const char* CvDllCity::GetName() const
{
	return m_pCity->getNameKey();
}
//------------------------------------------------------------------------------
bool CvDllCity::CanBuyPlot(int iPlotX, int iPlotY, bool bIgnoreCost)
{
	const IPlot* pPlot = Legacy::map()->getPlotAt(iPlotX, iPlotY);
	return pPlot != NULL && m_pCity->canBuyPlot(pPlot->getPlotIndex(), bIgnoreCost);
}
//------------------------------------------------------------------------------
CitySizeTypes CvDllCity::GetCitySizeType() const
{
	return (CitySizeTypes)m_pCity->getCitySizeType();
}
//------------------------------------------------------------------------------
const char* CvDllCity::GetCityBombardEffectTag() const
{
	return m_pCity->getCityBombardEffectTag();
}
//------------------------------------------------------------------------------
TeamTypes CvDllCity::GetTeam() const
{
	return (TeamTypes)m_pCity->getTeam();
}
//------------------------------------------------------------------------------
bool CvDllCity::IsPuppet() const
{
	return m_pCity->isPuppet();
}
//------------------------------------------------------------------------------
int CvDllCity::GetX() const
{
	return m_pCity->getX();
}
//------------------------------------------------------------------------------
int CvDllCity::GetY() const
{
	return m_pCity->getY();
}
//------------------------------------------------------------------------------
int CvDllCity::GetStrengthValue(bool bForRangeStrike) const
{
	return m_pCity->getStrengthValue(bForRangeStrike);
}
//------------------------------------------------------------------------------
int CvDllCity::FoodDifference(bool) const
{
	return m_pCity->getYieldRate(FOOD);
}
//------------------------------------------------------------------------------
int CvDllCity::GetFoodTurnsLeft() const
{
	return m_pCity->getFoodTurnsLeft();
}
//------------------------------------------------------------------------------
int CvDllCity::GetYieldRate(int eIndex) const
{
	return m_pCity->getYieldRate(eIndex);
}
//------------------------------------------------------------------------------
int CvDllCity::GetJONSCulturePerTurn() const
{
	return m_pCity->getYieldRate(CULTURE);
}
//------------------------------------------------------------------------------
IDInfo CvDllCity::GetIDInfo() const
{
	return IDInfo((PlayerTypes)m_pCity->getOwner(), m_pCity->getId());
}
//------------------------------------------------------------------------------
bool CvDllCity::IsWorkingPlot(ICvPlot1* pPlot) const
{
	return pPlot != NULL && m_pCity->isWorkingPlot(Legacy::unwrapPlot(pPlot));
}
//------------------------------------------------------------------------------
bool CvDllCity::CanWork(ICvPlot1* pPlot) const
{
	return pPlot != NULL && m_pCity->canWork(Legacy::unwrapPlot(pPlot));
}
//------------------------------------------------------------------------------
ICvPlot1* CvDllCity::GetCityPlotFromIndex(int iIndex) const
{
	return Legacy::newPlotWrapper(m_pCity->getCityPlot(iIndex));
}
//------------------------------------------------------------------------------
FAutoArchive& CvDllCity::GetSyncArchive()
{
	return m_syncArchive.get(m_pCity->getSyncArchive());
}
//------------------------------------------------------------------------------