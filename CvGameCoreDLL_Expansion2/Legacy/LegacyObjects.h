#pragma once
#ifndef INCLUDED_LEGACY_OBJECTS
#define INCLUDED_LEGACY_OBJECTS

// The object references of the outbound interfaces (!VpGameObjects.h) as the gamecore objects behind them, and as the
// exe's wrappers of those (ICvUnit1 and the others). For the bridge sources only: they include the whole gamecore
// through the PCH.

#include "Interface/VpObjectHandles.h"

namespace Legacy
{
	using ObjectHandles::unit;
	using ObjectHandles::city;
	using ObjectHandles::deal;
	using ObjectHandles::handle;
	using ObjectHandles::interfaceOf;

	//! The plot of a plot index; NULL for -1 (or any index off the map).
	inline CvPlot* plot(VpInterface::int32 index) { return GC.getMap().plotByIndex(index); }

	// New wrappers for the exe, which has to destroy them; NULL for NULL.
	ICvUnit1* newWrapper(IUnit* p);
	ICvCity1* newWrapper(ICity* p);
	ICvDeal1* newWrapper(IDeal* p);
	ICvPlot1* newWrapper(IPlot* p);
	//! The wrapper of a plot index; NULL for -1.
	ICvPlot1* newPlotWrapper(VpInterface::int32 index);

	// What an exe's wrapper stands for, as the interfaces refer to it; none for NULL.
	UnitHandle unwrap(ICvUnit1* p);
	CityHandle unwrap(ICvCity1* p);
	DealHandle unwrap(ICvDeal1* p);
	VpInterface::int32 unwrapPlot(ICvPlot1* p);

	// The exe's wrappers. Each holds a reference: keep it for as long as the exe may use the pointer (the call).
	CvInterfacePtr<ICvUnit1> wrap(UnitHandle h);
	CvInterfacePtr<ICvCity1> wrap(CityHandle h);
	CvInterfacePtr<ICvDeal1> wrap(DealHandle h);
	CvInterfacePtr<ICvPlot1> wrapPlot(VpInterface::int32 index);
}

#endif
