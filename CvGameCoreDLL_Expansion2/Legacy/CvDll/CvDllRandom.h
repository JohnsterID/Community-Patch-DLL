/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#pragma once
#include "CvDllInterfaces.h"
#include "VpCoreNetwork.h"

namespace Legacy { class Random; }

class CvDllRandom : public ICvRandom1
{
public:
	//! pRandom: NULL for the generator of the game
	explicit CvDllRandom(Legacy::Random* pRandom);
	virtual ~CvDllRandom();

	void* DLLCALL QueryInterface(GUID guidInterface);

	unsigned int IncrementReference();
	unsigned int DecrementReference();
	unsigned int GetReferenceCount() const;

	static void operator delete(void* p);
	static void* operator new(size_t bytes);

	SyncRandomState GetState() const;

	void DLLCALL Init(unsigned long ulSeed);
	void DLLCALL Reset(unsigned long ulSeed = 0);

	void DLLCALL CopyFrom(ICvRandom1* pOther);

	unsigned short DLLCALL Get(unsigned short usNum, const char* pszLog = NULL);  //  Returns value from 0 to num-1 inclusive.
	float DLLCALL GetFloat();

	unsigned long long DLLCALL GetSeed() const;

	void DLLCALL Read(FStream_Type& kStream);
	void DLLCALL Write(FStream_Type& kStream) const;

private:
	void DLLCALL Destroy();

	unsigned int m_uiRefCount;
	Legacy::Random* m_pRandom;
};