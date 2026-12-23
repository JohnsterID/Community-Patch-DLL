/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#pragma once
#include "CvDllInterfaces.h"

struct IPregameSnapshot;

class CvDllNetLoadGameInfo : public ICvNetLoadGameInfo1
{
public:
	CvDllNetLoadGameInfo();
	virtual ~CvDllNetLoadGameInfo();

	void* DLLCALL QueryInterface(GUID guidInterface);

	unsigned int IncrementReference();
	unsigned int DecrementReference();
	unsigned int GetReferenceCount() const;

	static void operator delete(void* p);
	static void* operator new(size_t bytes);

	bool DLLCALL Read(FStream_Type& kStream);
	bool DLLCALL Write(FStream_Type& kStream);
	bool DLLCALL Commit();

private:
	void DLLCALL Destroy();
	CvDllNetLoadGameInfo(const CvDllNetLoadGameInfo&);
	CvDllNetLoadGameInfo& operator=(const CvDllNetLoadGameInfo&);

	unsigned int m_uiRefCount;
	IPregameSnapshot* m_pSnapshot;
};
