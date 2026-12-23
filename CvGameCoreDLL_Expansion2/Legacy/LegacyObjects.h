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

	//! The plot of a plot index; NULL for -1 (or any index off the map).
	inline CvPlot* plot(VpInterface::int32 index) { return GC.getMap().plotByIndex(index); }

	// The exe's wrappers. Each holds a reference: keep it for as long as the exe may use the pointer (the call).
	inline CvInterfacePtr<ICvUnit1> wrap(UnitHandle h) { return GC.WrapUnitPointer(unit(h)); }
	inline CvInterfacePtr<ICvCity1> wrap(CityHandle h) { return GC.WrapCityPointer(city(h)); }
	inline CvInterfacePtr<ICvDeal1> wrap(DealHandle h) { return GC.WrapDealPointer(deal(h)); }
	inline CvInterfacePtr<ICvPlot1> wrapPlot(VpInterface::int32 index) { return GC.WrapPlotPointer(plot(index)); }
}

#endif
