#include "CvGameCoreDLLPCH.h"
#include "VPCoreImplementations.h"
#include "VPObjectHandles.h"

// IDeal: every function forwards to its CvDeal, m_object.

using VPInterface::int32;
using VPInterface::uint64;
using ObjectHandles::handle;

uint64 DealImplementation::getUID() const { return handle(m_object).uid; }
int32 DealImplementation::getOtherPlayer(int32 player) const { return m_object->GetOtherPlayer((PlayerTypes)player); }
void DealImplementation::write(VPStreamBase* stream) const
{
	VPStream saveTo(stream);
	saveTo << *m_object;
}
