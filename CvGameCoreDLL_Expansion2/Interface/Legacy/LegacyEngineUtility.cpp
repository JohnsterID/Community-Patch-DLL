#include "CvGameCoreDLLPCH.h"
#define I_NEED_LEGACY_ACCESS
#include <FireWorks/FFastVector.h>

// TEMPORARY (interface migration): DLL-side helpers for the exe's ICvEngineUtility1 interface (gDLL). They keep
// legacy types out of the gamecore until the calls move behind the new interface.

// The exe's plot index list. Declared (incomplete) in ICvDLLUtility.h, defined only here. Derives from the vector
// without adding anything, so a reference to it is a reference to the FFastVector the exe expects.
class CvPlotIndexVector : public FFastVector<int, true, c_eMPoolTypeGame>
{
};

void ICvEngineUtility1::TEMP_GameplayUnitMoved(_In_ ICvUnit1* pThisUnit, const std::vector<CvPlot*>& kPlots)
{
	CvPlotIndexVector kPlotArray;
	kPlotArray.reserve(kPlots.size());
	for(std::vector<CvPlot*>::const_iterator itr = kPlots.begin(); itr != kPlots.end(); ++itr)
	{
		kPlotArray.push_back((*itr)->GetPlotIndex());
	}
	GameplayUnitMoved(pThisUnit, kPlotArray);
}
