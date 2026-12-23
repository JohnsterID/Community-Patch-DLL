/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */

#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "CvDllNetInitInfo.h"
#include "CvDllContext.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyStream.h"

CvDllNetInitInfo::CvDllNetInitInfo()
	: m_uiRefCount(1)
	, m_pSnapshot(Legacy::pregame()->newSettingsSnapshot())
{
}
//------------------------------------------------------------------------------
CvDllNetInitInfo::~CvDllNetInitInfo()
{
	m_pSnapshot->release();
}
//------------------------------------------------------------------------------
void* CvDllNetInitInfo::QueryInterface(GUID guidInterface)
{
	if(guidInterface == ICvUnknown::GetInterfaceId() ||
	        guidInterface == ICvNetInitInfo1::GetInterfaceId())
	{
		IncrementReference();
		return this;
	}

	return NULL;
}
//------------------------------------------------------------------------------
unsigned int CvDllNetInitInfo::IncrementReference()
{
	++m_uiRefCount;
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
unsigned int CvDllNetInitInfo::DecrementReference()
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
unsigned int CvDllNetInitInfo::GetReferenceCount() const
{
	return m_uiRefCount;
}
//------------------------------------------------------------------------------
void CvDllNetInitInfo::Destroy()
{
	DecrementReference();
}
//------------------------------------------------------------------------------
void CvDllNetInitInfo::operator delete(void* p)
{
	CvDllGameContext::Free(p);
}
//------------------------------------------------------------------------------
void* CvDllNetInitInfo::operator new(size_t bytes)
{
	return CvDllGameContext::Allocate(bytes);
}
//------------------------------------------------------------------------------
const char* CvDllNetInitInfo::GetDebugString()
{
	return m_pSnapshot->getDebugString();
}
//------------------------------------------------------------------------------
bool CvDllNetInitInfo::Read(FStream_Type& legacyStream)
{
	Legacy::StreamScope kStream(legacyStream);
	return m_pSnapshot->read(kStream.base());
}
//------------------------------------------------------------------------------
bool CvDllNetInitInfo::Write(FStream_Type& legacyStream)
{
	Legacy::StreamScope kStream(legacyStream);
	return m_pSnapshot->write(kStream.base());
}
//------------------------------------------------------------------------------
bool CvDllNetInitInfo::Commit()
{
	return m_pSnapshot->apply();
}
