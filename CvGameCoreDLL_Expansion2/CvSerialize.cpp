#include "CvGameCoreDLLPCH.h"
#include "CvSerialize.h"
#include "CvGameCoreUtils.h"

void VpSyncText<fraction>::write(std::ostream& out, const fraction& value)
{
	out << value.getNum() << "/" << value.getDen();
}
