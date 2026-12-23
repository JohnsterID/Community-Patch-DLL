#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "Legacy/LegacyCore.h"
#include "Legacy/LegacyObjects.h"
#include "Legacy/CvDll/CvDllCity.h"
#include "Legacy/CvDll/CvDllContext.h"
#include "Legacy/CvDll/CvDllDeal.h"
#include "Legacy/CvDll/CvDllPlot.h"
#include "Legacy/CvDll/CvDllUnit.h"

namespace Legacy
{
	ICvUnit1* newWrapper(IUnit* p) { return p ? new CvDllUnit(p) : NULL; }
	ICvCity1* newWrapper(ICity* p) { return p ? new CvDllCity(p) : NULL; }
	ICvDeal1* newWrapper(IDeal* p) { return p ? new CvDllDeal(p) : NULL; }
	ICvPlot1* newWrapper(IPlot* p) { return p ? new CvDllPlot(p) : NULL; }
	ICvPlot1* newPlotWrapper(VpInterface::int32 index) { return index >= 0 ? newWrapper(map()->getPlot(index)) : NULL; }

	UnitHandle unwrap(ICvUnit1* p) { return p ? static_cast<CvDllUnit*>(p)->GetHandle() : UnitHandle::none(); }
	CityHandle unwrap(ICvCity1* p) { return p ? static_cast<CvDllCity*>(p)->GetHandle() : CityHandle::none(); }
	DealHandle unwrap(ICvDeal1* p) { return p ? static_cast<CvDllDeal*>(p)->GetHandle() : DealHandle::none(); }
	VpInterface::int32 unwrapPlot(ICvPlot1* p) { return p ? static_cast<CvDllPlot*>(p)->GetPlotIndex() : -1; }

	CvInterfacePtr<ICvUnit1> wrap(UnitHandle h) { return CvInterfacePtr<ICvUnit1>(newWrapper(game()->resolveUnit(h))); }
	CvInterfacePtr<ICvCity1> wrap(CityHandle h) { return CvInterfacePtr<ICvCity1>(newWrapper(game()->resolveCity(h))); }
	CvInterfacePtr<ICvDeal1> wrap(DealHandle h) { return CvInterfacePtr<ICvDeal1>(newWrapper(game()->resolveDeal(h))); }
	CvInterfacePtr<ICvPlot1> wrapPlot(VpInterface::int32 index) { return CvInterfacePtr<ICvPlot1>(newPlotWrapper(index)); }
}
