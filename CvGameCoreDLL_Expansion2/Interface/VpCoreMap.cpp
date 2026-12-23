#include "CvGameCoreDLLPCH.h"
#include "VpCoreImplementations.h"
#include "VpCoreMap.h"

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
		virtual IPlot* getPlot(int32) const { ASSERT(false, "TODO: IPlot is not implemented yet"); return NULL; }
		virtual IPlot* getPlotAt(int32, int32) const { ASSERT(false, "TODO: IPlot is not implemented yet"); return NULL; }
		virtual void write(VpStreamBase* stream) const { VpStream saveTo(stream); GC.getMap().Write(saveTo); }
	};
}

static MapImplementation s_map;
IMap* getMapImplementation()
{
	return &s_map;
}
