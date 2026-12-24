/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllTeam.h"
#include "CvDllContext.h"
#include "CvGameCoreUtils.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyObjects.h"
#include "Legacy/LegacyStream.h"
#include "Legacy/LegacySaveReader.h"

CvDllTeam::CvDllTeam(TeamTypes eTeam)
	: m_uiRefCount(1)
	, m_eTeam(eTeam)
	, m_pTeam(Legacy::game()->getTeam(eTeam))
{
}
//------------------------------------------------------------------------------
CvDllTeam::~CvDllTeam()
{
}
//------------------------------------------------------------------------------
void* CvDllTeam::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvTeam1::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllTeam::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllTeam::DecrementReference()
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
unsigned int CvDllTeam::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllTeam::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllTeam::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllTeam::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
bool CvDllTeam::CanEmbarkAllWaterPassage() const
{
	return m_pTeam->canEmbarkAllWaterPassage();
}
//------------------------------------------------------------------------------
int CvDllTeam::GetAtWarCount(bool bIgnoreMinors) const
{
	return m_pTeam->getAtWarCount(bIgnoreMinors);
}
//------------------------------------------------------------------------------
EraTypes CvDllTeam::GetCurrentEra() const
{
	return (EraTypes)m_pTeam->getCurrentEra();
}
//------------------------------------------------------------------------------
PlayerTypes CvDllTeam::GetLeaderID() const
{
	return (PlayerTypes)m_pTeam->getLeaderId();
}
//------------------------------------------------------------------------------
int CvDllTeam::GetProjectCount(ProjectTypes eIndex) const
{
	return m_pTeam->getProjectCount(eIndex);
}
//------------------------------------------------------------------------------
int CvDllTeam::GetTotalSecuredVotes() const
{
	return 0; // DEPRECATED
}
//------------------------------------------------------------------------------
void CvDllTeam::Init(TeamTypes eID)
{
	LEGACY_UNUSED_FUNCTION();
}
//------------------------------------------------------------------------------
bool CvDllTeam::IsAlive() const
{
	return m_pTeam->isAlive();
}
//------------------------------------------------------------------------------
bool CvDllTeam::IsAtWar(TeamTypes eIndex) const
{
	return m_pTeam->isAtWar(eIndex);
}
//------------------------------------------------------------------------------
bool CvDllTeam::IsBarbarian() const
{
	return m_pTeam->isBarbarian();
}
//------------------------------------------------------------------------------
bool CvDllTeam::IsBridgeBuilding() const
{
	return m_pTeam->isBridgeBuilding();
}
//------------------------------------------------------------------------------
bool CvDllTeam::IsHasMet(TeamTypes eIndex) const
{
	return m_pTeam->isHasMet(eIndex);
}
//------------------------------------------------------------------------------
bool CvDllTeam::IsHomeOfUnitedNations() const
{
	return false; // DEPRECATED
}
//------------------------------------------------------------------------------
void CvDllTeam::Uninit()
{
	Legacy::gameSetup()->uninitTeam(m_eTeam);
}
//------------------------------------------------------------------------------
void CvDllTeam::Read(FStream_Type& legacyStream)
{
	Legacy::StreamScope kStream(legacyStream, Legacy::SaveReader::get(legacyStream));
	Legacy::gameSetup()->readTeam(m_eTeam, kStream.base());
}
//------------------------------------------------------------------------------
void CvDllTeam::Write(FStream_Type& legacyStream) const
{
	Legacy::StreamScope kStream(legacyStream);
	m_pTeam->write(kStream.base());
}
//------------------------------------------------------------------------------
int CvDllTeam::GetTechCount() const
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
int CvDllTeam::GetTechs(TechTypes* pkTechArray, uint uiArraySize) const
{
	return m_pTeam->getTechs(Array<VpInterface::int32>::make((VpInterface::int32*)pkTechArray, uiArraySize));
}
//------------------------------------------------------------------------------
