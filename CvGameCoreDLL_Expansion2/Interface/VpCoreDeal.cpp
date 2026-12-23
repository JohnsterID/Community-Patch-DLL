#include "CvGameCoreDLLPCH.h"
#include "VpCoreImplementations.h"
#include "VpObjectHandles.h"

// IDeal: every function forwards to its CvDeal, m_object.

using VpInterface::int32;
using VpInterface::uint64;
using ObjectHandles::handle;

uint64 DealImplementation::getUID() const { return handle(m_object).uid; }
int32 DealImplementation::getOtherPlayer(int32 player) const { return m_object->GetOtherPlayer((PlayerTypes)player); }
void DealImplementation::write(VpStreamBase* stream) const
{
	VpStream saveTo(stream);
	saveTo << *m_object;
}
