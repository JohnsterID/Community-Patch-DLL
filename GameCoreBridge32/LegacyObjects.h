#pragma once
#ifndef INCLUDED_LEGACY_OBJECTS
#define INCLUDED_LEGACY_OBJECTS

// The object references of the outbound interfaces (!VPGameObjects.h) as the exe's wrappers (ICvUnit1 and the others),
// and back. For the bridge sources only.

#include "!VPGameObjects.h"

namespace Legacy
{
	// New wrappers for the exe, which has to destroy them; NULL for NULL.
	ICvUnit1* newWrapper(IUnit* p);
	ICvCity1* newWrapper(ICity* p);
	ICvDeal1* newWrapper(IDeal* p);
	ICvPlot1* newWrapper(IPlot* p);
	//! The wrapper of a plot index; NULL for -1.
	ICvPlot1* newPlotWrapper(vp_int32 index);

	// What an exe's wrapper stands for, as the interfaces refer to it; none for NULL.
	UnitHandle unwrap(ICvUnit1* p);
	CityHandle unwrap(ICvCity1* p);
	DealHandle unwrap(ICvDeal1* p);
	vp_int32 unwrapPlot(ICvPlot1* p);

	// The exe's wrappers. Each holds a reference: keep it for as long as the exe may use the pointer (the call).
	CvInterfacePtr<ICvUnit1> wrap(IUnit& unit);
	CvInterfacePtr<ICvCity1> wrap(ICity& city);
	CvInterfacePtr<ICvPlot1> wrap(IPlot& plot);
	CvInterfacePtr<ICvUnit1> wrap(UnitHandle h);
	CvInterfacePtr<ICvCity1> wrap(CityHandle h);
	CvInterfacePtr<ICvDeal1> wrap(DealHandle h);
	CvInterfacePtr<ICvPlot1> wrapPlot(vp_int32 index);
}

#endif
