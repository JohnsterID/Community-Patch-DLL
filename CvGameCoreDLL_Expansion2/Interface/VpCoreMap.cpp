#include "CvGameCoreDLLPCH.h"
#include "VpCoreImplementations.h"
#include "VpCoreMap.h"
#include "VpObjectHandles.h"

using VpInterface::int32;

namespace
{
	struct MapImplementation : IMap
	{
		virtual int32 getNumPlots() const { return GC.getMap().numPlots(); }
		virtual int32 getGridWidth() const { return GC.getMap().getGridWidth(); }
		virtual int32 getGridHeight() const { return GC.getMap().getGridHeight(); }
		virtual bool isWrapX() const { return GC.getMap().isWrapX(); }
		virtual bool isWrapY() const { return GC.getMap().isWrapY(); }
		virtual int32 getPlotIndex(int32 x, int32 y) const { return GC.getMap().plotNum(x, y); }
		virtual IPlot* getPlot(int32 index) const { return ObjectHandles::interfaceOf(GC.getMap().plotByIndex(index)); }
		virtual IPlot* getPlotAt(int32 x, int32 y) const { return ObjectHandles::interfaceOf(GC.getMap().plot(x, y)); }
		virtual IPlot* resolvePlot(VpInterface::uint64 uid) const { return ObjectHandles::interfaceOf(static_cast<CvPlot*>(ScriptingUID::fromRaw(uid).validObject(CvPlot::getTypeTag()))); }
		virtual void write(VpStreamBase* stream) const { VpStream saveTo(stream); GC.getMap().Write(saveTo); }
	};
}

static MapImplementation s_map;
IMap* getMapImplementation()
{
	return &s_map;
}
