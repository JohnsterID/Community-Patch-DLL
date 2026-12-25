/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */

#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllRandom.h"
#include "CvDllContext.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyRandom.h"
#include "Legacy/LegacyStream.h"

namespace
{
	//! The generator of a CvDllRandom, for one call. The game's own one is known only by its state: the call works on a
	//! copy, and commit puts the state back.
	class Generator
	{
	public:
		explicit Generator(Legacy::Random* pRandom) : m_kGameCopy("GameRng"), m_pRandom(pRandom)
		{
			if (m_pRandom)
				return;
			SyncRandomState kState;
			Legacy::networkResponses()->getSyncRandomState(&kState);
			m_kGameCopy.setState(kState);
		}

		Legacy::Random* operator->() { return m_pRandom ? m_pRandom : &m_kGameCopy; }

		void commit()
		{
			if (!m_pRandom)
				Legacy::networkResponses()->setSyncRandomState(&m_kGameCopy.getState());
		}

	private:
		Legacy::Random m_kGameCopy;
		Legacy::Random* m_pRandom;
	};
}

CvDllRandom::CvDllRandom(Legacy::Random* pRandom)
	: m_uiRefCount(1)
	, m_pRandom(pRandom)
{
}
//------------------------------------------------------------------------------
CvDllRandom::~CvDllRandom()
{
}
//------------------------------------------------------------------------------
void* CvDllRandom::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvRandom1::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllRandom::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllRandom::DecrementReference()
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
unsigned int CvDllRandom::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllRandom::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllRandom::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllRandom::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
SyncRandomState CvDllRandom::GetState() const
{
	return Generator(m_pRandom)->getState();
}
//------------------------------------------------------------------------------
void CvDllRandom::Init(unsigned long ulSeed)
{
	Generator kRandom(m_pRandom);
	kRandom->reset(ulSeed);
	kRandom.commit();
}
//------------------------------------------------------------------------------
void CvDllRandom::Reset(unsigned long ulSeed)
{
	Generator kRandom(m_pRandom);
	kRandom->reset(ulSeed);
	kRandom.commit();
}
//------------------------------------------------------------------------------
void CvDllRandom::CopyFrom(ICvRandom1* pOther)
{
	if (pOther == NULL)
		return;
	const SyncRandomState kState = static_cast<CvDllRandom*>(pOther)->GetState();
	Generator kRandom(m_pRandom);
	kRandom->setState(kState);
	kRandom.commit();
}
//------------------------------------------------------------------------------
unsigned short CvDllRandom::Get(unsigned short usNum, const char* pszLog)
{
	Generator kRandom(m_pRandom);
	const unsigned short usResult = kRandom->get(usNum, pszLog) & USHRT_MAX;
	kRandom.commit();
	return usResult;
}
//------------------------------------------------------------------------------
float CvDllRandom::GetFloat()
{
	Generator kRandom(m_pRandom);
	const float fResult = kRandom->getFloat();
	kRandom.commit();
	return fResult;
}
//------------------------------------------------------------------------------
unsigned long long CvDllRandom::GetSeed() const
{
	return GetState().seed;
}
//------------------------------------------------------------------------------
void CvDllRandom::Read(FStream_Type& legacyStream)
{
	Legacy::StreamScope kStream(legacyStream);
	Generator kRandom(m_pRandom);
	kRandom->read(kStream.base());
	kRandom.commit();
}
//------------------------------------------------------------------------------
void CvDllRandom::Write(FStream_Type& legacyStream) const
{
	Legacy::StreamScope kStream(legacyStream);
	Generator(m_pRandom)->write(kStream.base());
}
//------------------------------------------------------------------------------