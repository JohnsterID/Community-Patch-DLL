#include "CvGameCoreDLLPCH.h"
#include "VPCoreImplementations.h"
#include "VPObjectHandles.h"

// ITeam: every function forwards to its CvTeam, m_object.

using VPInterface::int32;
using VPInterface::uint32;

int32 TeamImplementation::getId() const { return m_object->GetID(); }
int32 TeamImplementation::getLeaderId() const { return m_object->getLeaderID(); }
bool TeamImplementation::isAlive() const { return m_object->isAlive(); }
bool TeamImplementation::isBarbarian() const { return m_object->isBarbarian(); }
bool TeamImplementation::isHasMet(int32 team) const { return m_object->isHasMet((TeamTypes)team); }
bool TeamImplementation::isAtWar(int32 team) const { return m_object->isAtWar((TeamTypes)team); }
int32 TeamImplementation::getAtWarCount(bool ignoreMinors) const { return m_object->getAtWarCount(ignoreMinors); }
int32 TeamImplementation::getCurrentEra() const { return m_object->GetCurrentEra(); }
int32 TeamImplementation::getProjectCount(int32 project) const
{
	return m_object->getProjectCount((ProjectTypes)project);
}
bool TeamImplementation::isBridgeBuilding() const { return m_object->isBridgeBuilding(); }
bool TeamImplementation::canEmbarkAllWaterPassage() const { return m_object->canEmbarkAllWaterPassage(); }
uint32 TeamImplementation::getTechs(const Array<int32>& techs) const
{
	const CvTeamTechs* pTeamTechs = m_object->GetTeamTechs();
	uint32 count = 0;
	for (int i = 0; pTeamTechs && i < GC.getNumTechInfos() && count < techs.count; ++i)
		if (pTeamTechs->HasTech((TechTypes)i) || pTeamTechs->GetTechCount((TechTypes)i) > 0)
			techs[count++] = i;
	return count;
}
void TeamImplementation::write(VPStreamBase* stream) const
{
	VPStream saveTo(stream);
	m_object->Write(saveTo);
}
