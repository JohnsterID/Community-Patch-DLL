#include "CvGameCoreDLLPCH.h"
#include "VPCoreImplementations.h"
#include "VPObjectHandles.h"
#include "CvMinorCivAI.h"
#include "CvNotifications.h"

// IPlayer: every function forwards to its CvPlayer, m_object.

using VPInterface::int32;
using ObjectHandles::interfaceOf;
using ObjectHandles::plotIndex;

int32 PlayerImplementation::getId() const { return m_object->GetID(); }
int32 PlayerImplementation::getTeam() const { return m_object->getTeam(); }
const char* PlayerImplementation::getName() const { return m_object->getName(); }
const char* PlayerImplementation::getNickName() const { return m_object->getNickName(); }
int32 PlayerImplementation::getCivilizationType() const { return m_object->getCivilizationType(); }
int32 PlayerImplementation::getMinorCivType() const
{
	const CvMinorCivAI* pAI = m_object->GetMinorCivAI();
	return pAI ? pAI->GetMinorCivType() : NO_MINORCIV;
}
int32 PlayerImplementation::getLeaderType() const { return m_object->getLeaderType(); }
const char* PlayerImplementation::getLeaderTypeKey() const { return m_object->getLeaderTypeKey(); }
int32 PlayerImplementation::getPlayerColor() const { return m_object->getPlayerColor(); }
int32 PlayerImplementation::getArtStyleType() const { return m_object->getArtStyleType(); }
const char* PlayerImplementation::getEmbarkedGraphicOverride() const
{
	return m_object->GetEmbarkedGraphicOverride().c_str();
}
bool PlayerImplementation::isHuman() const { return m_object->isHuman(); }
bool PlayerImplementation::isMinorCiv() const { return m_object->isMinorCiv(); }
bool PlayerImplementation::isBarbarian() const { return m_object->isBarbarian(); }
bool PlayerImplementation::isAlive() const { return m_object->isAlive(); }
bool PlayerImplementation::isEverAlive() const { return m_object->isEverAlive(); }
bool PlayerImplementation::isOption(int32 playerOption) const
{
	return m_object->isOption((PlayerOptionTypes)playerOption);
}
bool PlayerImplementation::isTurnActive() const { return m_object->isTurnActive(); }
bool PlayerImplementation::isSimultaneousTurns() const { return m_object->isSimultaneousTurns(); }
bool PlayerImplementation::hasBusyUnit() const { return m_object->hasBusyUnit(); }
bool PlayerImplementation::hasBusyUnitOrCity() const { return m_object->hasBusyUnitOrCity(); }
bool PlayerImplementation::hasUnitsThatNeedAIUpdate() const { return m_object->hasUnitsThatNeedAIUpdate(); }
int32 PlayerImplementation::getScore(bool final, bool victory) const { return m_object->GetScore(final, victory); }
int32 PlayerImplementation::getCurrentEra() const { return m_object->GetCurrentEra(); }
int32 PlayerImplementation::getGold() const { return m_object->GetTreasury()->GetGold(); }
int32 PlayerImplementation::calculateBaseNetGold() const { return m_object->GetTreasury()->CalculateBaseNetGold(); }
int32 PlayerImplementation::getNumPolicyBranchesFinished() const
{
	return m_object->GetPlayerPolicies()->GetNumPolicyBranchesFinished();
}
bool PlayerImplementation::mayNotAnnex() const { return m_object->GetPlayerTraits()->IsNoAnnexing(); }
int32 PlayerImplementation::getNumCities() const { return m_object->getNumCities(); }
ICity* PlayerImplementation::getCityByIndex(int32 index) const { return interfaceOf(m_object->getCityByIndex(index)); }
ICity* PlayerImplementation::getCity(int32 id) const { return interfaceOf(m_object->getCity(id)); }
ICity* PlayerImplementation::getCapitalCity() const { return interfaceOf(m_object->getCapitalCity()); }
bool PlayerImplementation::hasLostCapital() const { return m_object->IsHasLostCapital(); }
int32 PlayerImplementation::getStartingPlot() const { return plotIndex(m_object->getStartingPlot()); }
int32 PlayerImplementation::getCityDistanceHighwaterMark() const { return m_object->GetCityDistanceHighwaterMark(); }
int32 PlayerImplementation::getNumUnits() const { return m_object->getNumUnits(); }
IUnit* PlayerImplementation::getUnitByIndex(int32 index) const { return interfaceOf(m_object->getUnitByIndex(index)); }
IUnit* PlayerImplementation::getUnit(int32 id) const { return interfaceOf(m_object->getUnit(id)); }
IUnit* PlayerImplementation::getFirstReadyUnit() const { return interfaceOf(m_object->GetFirstReadyUnit()); }
bool PlayerImplementation::mayUserDismissNotification(int32 notification) const
{
	return m_object->GetNotifications()->MayUserDismiss(notification);
}
void PlayerImplementation::write(VPStreamBase* stream) const
{
	VPStream saveTo(stream);
	m_object->Write(saveTo);
}
ISyncArchive* PlayerImplementation::getSyncArchive() const { return &m_object->getSyncArchive(); }
