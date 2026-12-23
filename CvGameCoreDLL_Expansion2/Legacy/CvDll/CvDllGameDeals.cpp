/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */

#include "CvGameCoreDLLPCH.h"
#include "CvDllGameDeals.h"
#include "CvDllDeal.h"
#include "CvDllContext.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyObjects.h"

CvDllGameDeals::CvDllGameDeals(CvGameDeals* pGameDeals)
	: m_uiRefCount(1)
	, m_pGameDeals(pGameDeals)
{
}
//------------------------------------------------------------------------------
CvDllGameDeals::~CvDllGameDeals()
{
}
//------------------------------------------------------------------------------
void* CvDllGameDeals::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvGameDeals1::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllGameDeals::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllGameDeals::DecrementReference()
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
unsigned int CvDllGameDeals::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllGameDeals::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllGameDeals::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllGameDeals::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
CvGameDeals* CvDllGameDeals::GetInstance()
{
	return m_pGameDeals;
}
//------------------------------------------------------------------------------
void CvDllGameDeals::AddProposedDeal(ICvDeal1* pDeal)
{
	Legacy::gameUnsafe()->addProposedDeal(Legacy::unwrap(pDeal));
}
//------------------------------------------------------------------------------
bool CvDllGameDeals::FinalizeDeal(PlayerTypes eFromPlayer, PlayerTypes eToPlayer, bool bAccepted)
{
	return Legacy::gameUnsafe()->finalizeDeal(eFromPlayer, eToPlayer, bAccepted);
}
//------------------------------------------------------------------------------
ICvDeal1* CvDllGameDeals::GetTempDeal()
{
	CvDeal* pDeal = m_pGameDeals->GetTempDeal();
	return (NULL != pDeal)? new CvDllDeal(pDeal) : NULL;
}
//------------------------------------------------------------------------------
void CvDllGameDeals::SetTempDeal(ICvDeal1* pDeal)
{
	Legacy::gameUnsafe()->setTempDeal(Legacy::unwrap(pDeal));
}
//------------------------------------------------------------------------------
PlayerTypes CvDllGameDeals::HasMadeProposal(PlayerTypes eFromPlayer)
{
	return (PlayerTypes)Legacy::gameDeals()->hasMadeProposal(eFromPlayer);
}
//------------------------------------------------------------------------------
bool CvDllGameDeals::ProposedDealExists(PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
{
	return Legacy::gameDeals()->proposedDealExists(eFromPlayer, eToPlayer);
}
//------------------------------------------------------------------------------
ICvDeal1* CvDllGameDeals::GetProposedDeal(PlayerTypes eFromPlayer, PlayerTypes eToPlayer)
{
	CvDeal* pDeal = NULL;
	if ((!GET_PLAYER(eFromPlayer).isHuman(ISHUMAN_AI_DIPLOMACY) || !GET_PLAYER(eToPlayer).isHuman(ISHUMAN_AI_DIPLOMACY)) && GC.getGame().isReallyNetworkMultiPlayer() && MOD_ACTIVE_DIPLOMACY)
	{
		pDeal = m_pGameDeals->GetProposedMPDeal(eFromPlayer, eToPlayer, false);
	}
	else
	{
		pDeal = m_pGameDeals->GetProposedDeal(eFromPlayer, eToPlayer);
	}

	return pDeal ? new CvDllDeal(pDeal) : NULL;
}
//------------------------------------------------------------------------------

ICvDeal1* CvDllGameDeals::GetCurrentDeal(PlayerTypes ePlayer, unsigned int index)
{
	CvDeal* pDeal = m_pGameDeals->GetCurrentDeal(ePlayer, index);
	return (NULL != pDeal)? new CvDllDeal(pDeal) : NULL;
}
//------------------------------------------------------------------------------
ICvDeal1* CvDllGameDeals::GetHistoricDeal(PlayerTypes ePlayer, unsigned int indx)
{
	CvDeal* pDeal = m_pGameDeals->GetHistoricDeal(ePlayer, indx);
	return (NULL != pDeal)? new CvDllDeal(pDeal) : NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllGameDeals::GetNumCurrentDeals(PlayerTypes ePlayer)
{
	return Legacy::gameDeals()->getNumCurrentDeals(ePlayer);
}
//------------------------------------------------------------------------------
unsigned int CvDllGameDeals::GetNumHistoricDeals(PlayerTypes ePlayer)
{
	return Legacy::gameDeals()->getNumHistoricDeals(ePlayer);
}
//------------------------------------------------------------------------------
unsigned int CvDllGameDeals::CreateDeal()
{
	return Legacy::gameUnsafe()->createScratchDeal();
}
//------------------------------------------------------------------------------
ICvDeal1* CvDllGameDeals::GetDeal(unsigned int index)
{
	CvDeal* pDeal = m_pGameDeals->GetDeal(index);
	return (NULL != pDeal)? new CvDllDeal(pDeal) : NULL;
}
//------------------------------------------------------------------------------
void CvDllGameDeals::DestroyDeal(unsigned int index)
{
	Legacy::gameUnsafe()->destroyScratchDeal(index);
}
//------------------------------------------------------------------------------
