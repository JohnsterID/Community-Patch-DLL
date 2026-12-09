#include "CvGameCoreDLLPCH.h"
#include "VpWorldBuilder.h"
#include "VpInterfaceGlobals.h"

//------------------------------------------------------------------------------
// Type descriptions
//------------------------------------------------------------------------------
void VpWorldBuilderMapTypeDesc::GetDesc(WbTypeDesc& kDesc, std::vector<const char*>& aszStorage) const {
	const TypeMap* apkFrom[] = {
		&m_kTerrainTypes, &m_kFeatures, &m_kNaturalWonders, &m_kResources, &m_kImprovements,
		&m_kUnits, &m_kBuildingTypes, &m_kTechs, &m_kPolicies, &m_kUnitPromotions
	};
	WbTypeDesc::TypeMap* apkTo[] = {
		&kDesc.m_kTerrainTypes, &kDesc.m_kFeatures, &kDesc.m_kNaturalWonders, &kDesc.m_kResources, &kDesc.m_kImprovements,
		&kDesc.m_kUnits, &kDesc.m_kBuildingTypes, &kDesc.m_kTechs, &kDesc.m_kPolicies, &kDesc.m_kUnitPromotions
	};
	const uint uiMapCount = sizeof(apkFrom) / sizeof(apkFrom[0]);

	// Reserve everything first, so the pointers into aszStorage stay valid
	size_t uiTotal = 0;
	for(uint i = 0; i < uiMapCount; ++i)
		uiTotal += apkFrom[i]->Size();
	aszStorage.clear();
	aszStorage.reserve(uiTotal);

	for(uint i = 0; i < uiMapCount; ++i) {
		const size_t uiStart = aszStorage.size();
		const uint uiSize = apkFrom[i]->Size();
		for(uint uiType = 0; uiType < uiSize; ++uiType)
			aszStorage.push_back(apkFrom[i]->Get(uiType));
		apkTo[i]->m_aszTypes = uiSize ? &aszStorage[uiStart] : NULL;
		apkTo[i]->m_uiCount = uiSize;
	}
}

//------------------------------------------------------------------------------
// Engine functions
//------------------------------------------------------------------------------
bool VpWorldBuilderMap::Load(const wchar_t* wszFilename, const VpWorldBuilderMapTypeDesc& kTypeDesc, bool bScenario) {
	WbTypeDesc kDesc;
	std::vector<const char*> aszStorage;
	kTypeDesc.GetDesc(kDesc, aszStorage);
	return gEngineSafe->loadWbMap(this, wszFilename, &kDesc, bScenario);
}

bool VpWorldBuilderMap::Save(const wchar_t* wszFilename, const VpWorldBuilderMapTypeDesc& kTypeDesc, bool bScenario) const {
	WbTypeDesc kDesc;
	std::vector<const char*> aszStorage;
	kTypeDesc.GetDesc(kDesc, aszStorage);
	return gEngineSafe->saveWbMap(this, wszFilename, &kDesc, bScenario);
}

uint VpWorldBuilderMap::PreviewPlayableCivCount(const wchar_t* wszFilename) {
	return gEngineSafe->previewWbMapPlayableCivCount(wszFilename);
}

//------------------------------------------------------------------------------
// Editing. These follow the legacy implementations (taken from CvWorldBuilderMapWin32.lib).
//------------------------------------------------------------------------------
void VpWorldBuilderMap::Resize(uint uiWidth, uint uiHeight) {
	if(uiWidth * uiHeight <= MaxMapSize && uiWidth != 0 && uiHeight != 0) {
		m_kMapDesc.uiWidth = uiWidth;
		m_kMapDesc.uiHeight = uiHeight;
	}
}

void VpWorldBuilderMap::ClearScenarioData(bool bPreserveImprovements) {
	PlotScenarioData kDefault;
	kDefault.Reset();
	uint uiPlotCount = GetPlotCount();
	if(uiPlotCount > MaxMapSize)
		uiPlotCount = MaxMapSize;
	for(uint i = 0; i < uiPlotCount; ++i) {
		const byte byImprovement = m_akScenarioData[i].m_byImprovement;
		m_akScenarioData[i] = kDefault;
		if(bPreserveImprovements)
			m_akScenarioData[i].m_byImprovement = byImprovement;
	}

	m_kGameDesc.szDefaultSpeed[0] = 0;
	m_kGameDesc.uiStartingTurn = 0;
	m_kGameDesc.uiMaxTurns = 0;
	m_kGameDesc.uiTargetScore = 0;
	m_kGameDesc.iStartYear = -4000;
	m_kGameDesc.byPlayerCount = 0;
	m_kGameDesc.byCityStateCount = 0;
	m_kGameDesc.byTeamCount = 0;

	resizeUnits(0);
	m_kUnits.m_iFreeList = -1;
	resizeUnitNames(0);
	m_kUnitNames.m_iFreeList = -1;
	resizeCities(0);
	m_kCities.m_iFreeList = -1;

	setTypeGroup(WB_TYPE_GROUP_VICTORY_TYPES, NULL, 0);
	setTypeGroup(WB_TYPE_GROUP_GAME_OPTIONS, NULL, 0);

	m_kVisibility.Reset();
	memset(m_aiCityStateInfluence, 0, sizeof(m_aiCityStateInfluence));
}

static void SwapOwner(byte& byOwner, byte byPlayer1, byte byPlayer2) {
	if(byOwner == byPlayer1)
		byOwner = byPlayer2;
	else if(byOwner == byPlayer2)
		byOwner = byPlayer1;
}

void VpWorldBuilderMap::SwapPlayers(byte byPlayer1, byte byPlayer2) {
	const byte byPlayerCount = m_kGameDesc.byPlayerCount;
	if(byPlayer1 >= byPlayerCount || byPlayer2 >= byPlayerCount || byPlayer1 == byPlayer2)
		return;

	std::swap(m_akPlayers[byPlayer1], m_akPlayers[byPlayer2]);

	const uint uiPlotCount = GetPlotCount();
	for(uint i = 0; i < uiPlotCount; ++i) {
		PlotScenarioData& kPlot = GetPlotScenarioData(i);
		SwapOwner(kPlot.m_byCulture, byPlayer1, byPlayer2);
		SwapOwner(kPlot.m_byRouteOwner, byPlayer1, byPlayer2);

		City* pkCity = m_kCities[kPlot.m_hCity];
		if(pkCity != NULL)
			SwapOwner(pkCity->m_byOwner, byPlayer1, byPlayer2);

		for(Unit* pkUnit = m_kUnits[kPlot.m_hUnitStack]; pkUnit != NULL; pkUnit = m_kUnits[pkUnit->m_hStackedUnit])
			SwapOwner(pkUnit->m_byOwner, byPlayer1, byPlayer2);
	}

	for(byte byCityState = 0; byCityState < m_kGameDesc.byCityStateCount; ++byCityState)
		std::swap(m_aiCityStateInfluence[byPlayer1][byCityState], m_aiCityStateInfluence[byPlayer2][byCityState]);
}

//------------------------------------------------------------------------------
// WbMap storage
//------------------------------------------------------------------------------
template<class T>
static T* ResizePool(std::vector<T>& akStorage, WbElementPool<T>& kPool, VpInterface::uint32 uiCount) {
	T kZero;
	memset(&kZero, 0, sizeof(kZero));
	akStorage.resize(uiCount, kZero);
	kPool.m_aData = uiCount ? &akStorage[0] : NULL;
	kPool.m_uiSize = uiCount;
	return kPool.m_aData;
}

WbUnit* VpWorldBuilderMap::resizeUnits(VpInterface::uint32 count) {
	return ResizePool(m_akUnits, m_kUnits, count);
}

WbUnitName* VpWorldBuilderMap::resizeUnitNames(VpInterface::uint32 count) {
	return ResizePool(m_akUnitNames, m_kUnitNames, count);
}

WbCity* VpWorldBuilderMap::resizeCities(VpInterface::uint32 count) {
	return ResizePool(m_akCities, m_kCities, count);
}

void VpWorldBuilderMap::setTypeGroup(VpInterface::int32 group, const char* buffer, VpInterface::uint32 size) {
	const bool bGameOptions = group == WB_TYPE_GROUP_GAME_OPTIONS;
	std::vector<char>& aStorage = bGameOptions ? m_aGameOptions : m_aVictoryTypes;
	WbTypeGroup& kGroup = bGameOptions ? m_kGameOptions : m_kVictoryTypes;
	if(buffer != NULL && size > 0)
		aStorage.assign(buffer, buffer + size);
	else
		aStorage.clear();
	kGroup.m_szBuffer = aStorage.empty() ? NULL : &aStorage[0];
	kGroup.m_uiBufferSize = (VpInterface::uint32)aStorage.size();
}

const char* VpWorldBuilderMap::ModStorage::Store(const char* sz) {
	if(sz == NULL) return NULL;
	asStrings.push_back(sz);
	return asStrings.back().c_str();
}

void VpWorldBuilderMap::ModStorage::CopyType(const WbModType* pkFrom, std::vector<WbModField>& akTo) {
	const uint uiCount = pkFrom ? pkFrom->m_uiFieldCount : 0;
	akTo.resize(uiCount);
	for(uint i = 0; i < uiCount; ++i) {
		WbModField kField = pkFrom->m_akFields[i];
		kField.m_szName = Store(kField.m_szName);
		if(kField.m_eType == WbModType::TYPE_STRING)
			kField.m_kDefault.szValue = Store(kField.m_kDefault.szValue ? kField.m_kDefault.szValue : "");
		if(kField.m_eType == WbModType::TYPE_ENUM) {
			aaszEnumMembers.push_back(std::vector<const char*>());
			std::vector<const char*>& aszMembers = aaszEnumMembers.back();
			for(uint uiMember = 0; uiMember < kField.m_kEnum.m_uiMemberCount; ++uiMember)
				aszMembers.push_back(Store(kField.m_kEnum.m_aszMembers[uiMember]));
			kField.m_kEnum.m_aszMembers = aszMembers.empty() ? NULL : &aszMembers[0];
		} else {
			kField.m_kEnum.m_aszMembers = NULL;
			kField.m_kEnum.m_uiMemberCount = 0;
		}
		akTo[i] = kField;
	}
}

void VpWorldBuilderMap::ModStorage::CopyValues(const std::vector<WbModField>& akFields, const WbModValue* akFrom, uint uiEntries, std::vector<WbModValue>& akTo) {
	const uint uiFieldCount = (uint)akFields.size();
	WbModValue kZero;
	memset(&kZero, 0, sizeof(kZero));
	akTo.assign(uiFieldCount * uiEntries, kZero);
	for(uint uiEntry = 0; uiEntry < uiEntries; ++uiEntry) {
		for(uint i = 0; i < uiFieldCount; ++i) {
			WbModValue& kValue = akTo[uiEntry * uiFieldCount + i];
			if(akFrom != NULL)
				kValue = akFrom[uiEntry * uiFieldCount + i];
			if(akFields[i].m_eType == WbModType::TYPE_STRING)
				kValue.szValue = Store(akFrom != NULL && kValue.szValue != NULL ? kValue.szValue : "");
		}
	}
}

void VpWorldBuilderMap::ModStorage::Swap(ModStorage& kOther) {
	asStrings.swap(kOther.asStrings);
	aaszEnumMembers.swap(kOther.aaszEnumMembers);
	akMapFields.swap(kOther.akMapFields);
	akPlotFields.swap(kOther.akPlotFields);
	akMapValues.swap(kOther.akMapValues);
	akPlotValues.swap(kOther.akPlotValues);
}

void VpWorldBuilderMap::setModData(const WbModType* mapType, const WbModValue* mapFields,
                                   const WbModType* plotType, const WbModValue* plotFields, VpInterface::uint32 plotCount) {
	// Build the copy first: the arguments may point into the current storage
	ModStorage kNew;
	kNew.CopyType(mapType, kNew.akMapFields);
	kNew.CopyType(plotType, kNew.akPlotFields);
	kNew.CopyValues(kNew.akMapFields, mapFields, 1, kNew.akMapValues);
	kNew.CopyValues(kNew.akPlotFields, plotFields, plotCount, kNew.akPlotValues);
	m_kModStorage.Swap(kNew);

	m_kModData.m_kMapModData.m_akFields = m_kModStorage.akMapFields.empty() ? NULL : &m_kModStorage.akMapFields[0];
	m_kModData.m_kMapModData.m_uiFieldCount = (VpInterface::uint32)m_kModStorage.akMapFields.size();
	m_kModData.m_kPlotModData.m_akFields = m_kModStorage.akPlotFields.empty() ? NULL : &m_kModStorage.akPlotFields[0];
	m_kModData.m_kPlotModData.m_uiFieldCount = (VpInterface::uint32)m_kModStorage.akPlotFields.size();
	m_kModData.m_akMapFields = m_kModStorage.akMapValues.empty() ? NULL : &m_kModStorage.akMapValues[0];
	m_kModData.m_akPlotFields = m_kModStorage.akPlotValues.empty() ? NULL : &m_kModStorage.akPlotValues[0];
	m_kModData.m_uiPlotCount = plotCount;
}
