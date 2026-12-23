/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */

#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllDeal.h"
#include "CvDllContext.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyObjects.h"
#include "Legacy/LegacyStream.h"

CvDllDeal::CvDllDeal(IDeal* pDeal)
	: m_uiRefCount(1)
	, m_pDeal(pDeal)
	, m_handle(pDeal->getHandle())
{
}
//------------------------------------------------------------------------------
CvDllDeal::~CvDllDeal()
{
}
//------------------------------------------------------------------------------
void* CvDllDeal::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvDeal1::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllDeal::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllDeal::DecrementReference()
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
unsigned int CvDllDeal::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllDeal::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllDeal::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllDeal::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
PlayerTypes CvDllDeal::GetOtherPlayer(PlayerTypes eFromPlayer)
{
	return (PlayerTypes)m_pDeal->getOtherPlayer(eFromPlayer);
}
//------------------------------------------------------------------------------
PlayerTypes CvDllDeal::GetToPlayer()
{
	LEGACY_UNUSED_FUNCTION();
	return NO_PLAYER;
}
//------------------------------------------------------------------------------
PlayerTypes CvDllDeal::GetFromPlayer()
{
	LEGACY_UNUSED_FUNCTION();
	return NO_PLAYER;
}
//------------------------------------------------------------------------------
unsigned int CvDllDeal::GetStartTurn()
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
unsigned int CvDllDeal::GetDuration()
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
unsigned int CvDllDeal::GetEndTurn()
{
	LEGACY_UNUSED_FUNCTION();
	return 0;
}
//------------------------------------------------------------------------------
void CvDllDeal::CopyFrom(ICvDeal1* pOtherDeal)
{
	Legacy::gameUnsafe()->copyDeal(m_handle, Legacy::unwrap(pOtherDeal));
}
//------------------------------------------------------------------------------
void CvDllDeal::Read(FStream_Type& legacyStream)
{
	Legacy::StreamScope kStream(legacyStream);
	Legacy::gameUnsafe()->readDeal(m_handle, kStream.base());
}
//------------------------------------------------------------------------------
void CvDllDeal::Write(FStream_Type& legacyStream)
{
	Legacy::StreamScope kStream(legacyStream);
	m_pDeal->write(kStream.base());
}
//------------------------------------------------------------------------------