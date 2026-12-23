/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
#pragma once
#include "CvDllInterfaces.h"
#include "VpCoreDeal.h"

class CvDllDeal : public ICvDeal1
{
public:
	explicit CvDllDeal(IDeal* pDeal);
	virtual ~CvDllDeal();

	void* DLLCALL QueryInterface(GUID guidInterface);

	unsigned int IncrementReference();
	unsigned int DecrementReference();
	unsigned int GetReferenceCount() const;

	static void operator delete(void* p);
	static void* operator new(size_t bytes);

	//! Also good after the object is gone.
	DealHandle GetHandle() const { return m_handle; }

	PlayerTypes DLLCALL GetOtherPlayer(PlayerTypes eFromPlayer);
	PlayerTypes DLLCALL GetToPlayer();
	PlayerTypes DLLCALL GetFromPlayer();
	unsigned int DLLCALL GetStartTurn();
	unsigned int DLLCALL GetDuration();
	unsigned int DLLCALL GetEndTurn();
	void DLLCALL CopyFrom(ICvDeal1* pOtherDeal);
	void DLLCALL Read(FStream_Type& kStream);
	void DLLCALL Write(FStream_Type& kStream);

private:
	void DLLCALL Destroy();

	unsigned int m_uiRefCount;
	IDeal* m_pDeal;
	DealHandle m_handle;
};