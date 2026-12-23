#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
#define CV_WORLD_BUILDER_MAP_IN_GAME
#include <CvWorldBuilderMap.h>
#include <CvWorldBuilderMapTypeDesc.h>
#include "VpEngineWorldBuilder.h"
#include "LegacyWorldBuilder.h"

// Every operation runs on a scratch legacy map: the bridge makes it equal to the WbMap, runs the legacy function and
// copies the result back. That keeps the legacy semantics exactly, including whatever a load leaves untouched.
//
// The fixed-size data is copied as two blocks: WbMapData mirrors the layout of the legacy class there (checked below and
// in checkLegacyLayout). The pools and type groups go through their legacy serialization, which is a plain copy of
// their memory. Mod data is decoded and re-encoded through the legacy API.

// The element types have the legacy layout
VP_STATIC_ASSERT(sizeof(::CvWorldBuilderMap::PlotMapData) == sizeof(WbPlotMapData), wb_plot_map_data_layout);
VP_STATIC_ASSERT(sizeof(::CvWorldBuilderMap::PlotScenarioData) == sizeof(WbPlotScenarioData), wb_plot_scenario_data_layout);
VP_STATIC_ASSERT(sizeof(::CvWorldBuilderMap::UnitName) == sizeof(WbUnitName), wb_unit_name_layout);
VP_STATIC_ASSERT(sizeof(::CvWorldBuilderMap::Unit) == sizeof(WbUnit), wb_unit_layout);
VP_STATIC_ASSERT(sizeof(::CvWorldBuilderMap::City) == sizeof(WbCity), wb_city_layout);
VP_STATIC_ASSERT(sizeof(::CvWorldBuilderMap::Team) == sizeof(WbTeam), wb_team_layout);
VP_STATIC_ASSERT(sizeof(::CvWorldBuilderMap::Player) == sizeof(WbPlayer), wb_player_layout);
VP_STATIC_ASSERT(sizeof(FRelationshipBitset< ::CvWorldBuilderMap::MaxTeams, true>) == sizeof(WbRelationshipBitset<true>), wb_relationship_layout);

namespace {
	const size_t kRelationBytes = 5 * sizeof(WbRelationshipBitset<true>);

	size_t tailBytes() {
		return offsetof(WbMapData, m_kErrorPlotMapData) - offsetof(WbMapData, m_aiCityStateInfluence);
	}

	//! The legacy blocks have the sizes of the WbMapData blocks: the relations are contiguous, and the tail runs from
	//! m_aiCityStateInfluence to the end of the object.
	bool checkLegacyLayout(const ::CvWorldBuilderMap& legacy) {
		const char* pBase = reinterpret_cast<const char*>(&legacy);
		const char* pRelations = reinterpret_cast<const char*>(&legacy.m_kTeamsInContact);
		const char* pRelationsEnd = reinterpret_cast<const char*>(&legacy.m_kTeamsSharingDefensivePacts + 1);
		const char* pTail = reinterpret_cast<const char*>(&legacy.m_aiCityStateInfluence);
		return pRelationsEnd - pRelations == (ptrdiff_t)kRelationBytes &&
		       pBase + sizeof(legacy) - pTail == (ptrdiff_t)tailBytes();
	}

	::CvWorldBuilderMap& scratchMap() {
		static ::CvWorldBuilderMap s_kMap;
		static const bool s_bLayoutOk = checkLegacyLayout(s_kMap);
		PRECONDITION(s_bLayoutOk, "WbMapData does not mirror the legacy CvWorldBuilderMap layout");
		return s_kMap;
	}

	::CvWorldBuilderMapTypeDesc& scratchTypeDesc() {
		static ::CvWorldBuilderMapTypeDesc s_kTypeDesc;
		return s_kTypeDesc;
	}

	//--------------------------------------------------------------------------
	// Type descriptions
	//--------------------------------------------------------------------------
	void typeMapToLegacy(const WbTypeDesc::TypeMap& kFrom, ::CvWorldBuilderMapTypeDesc::TypeMap& kTo) {
		kTo.Clear();
		for(uint i = 0; i < kFrom.m_uiCount; ++i)
			kTo.Add(kFrom.m_aszTypes[i]);
	}

	void typeDescToLegacy(const WbTypeDesc& kFrom, ::CvWorldBuilderMapTypeDesc& kTo) {
		typeMapToLegacy(kFrom.m_kTerrainTypes, kTo.m_kTerrainTypes);
		typeMapToLegacy(kFrom.m_kFeatures, kTo.m_kFeatures);
		typeMapToLegacy(kFrom.m_kNaturalWonders, kTo.m_kNaturalWonders);
		typeMapToLegacy(kFrom.m_kResources, kTo.m_kResources);
		typeMapToLegacy(kFrom.m_kImprovements, kTo.m_kImprovements);
		typeMapToLegacy(kFrom.m_kUnits, kTo.m_kUnits);
		typeMapToLegacy(kFrom.m_kBuildingTypes, kTo.m_kBuildingTypes);
		typeMapToLegacy(kFrom.m_kTechs, kTo.m_kTechs);
		typeMapToLegacy(kFrom.m_kPolicies, kTo.m_kPolicies);
		typeMapToLegacy(kFrom.m_kUnitPromotions, kTo.m_kUnitPromotions);
	}

	//--------------------------------------------------------------------------
	// Element pools: the legacy serialization is the free list head followed by the elements
	//--------------------------------------------------------------------------
	template<class T, class TLegacyPool>
	void poolToLegacy(const WbElementPool<T>& kPool, TLegacyPool& kLegacy) {
		if(kPool.m_uiSize == 0) {
			kLegacy.Release();
			return;
		}
		std::vector<char> aBuffer(sizeof(VpInterface::int32) + kPool.m_uiSize * sizeof(T));
		memcpy(&aBuffer[0], &kPool.m_iFreeList, sizeof(VpInterface::int32));
		memcpy(&aBuffer[sizeof(VpInterface::int32)], kPool.m_aData, kPool.m_uiSize * sizeof(T));
		kLegacy.Deserialize(&aBuffer[0], (uint)aBuffer.size());
	}

	template<class T, class TLegacyPool>
	void poolFromLegacy(const TLegacyPool& kLegacy, WbMap& kMap, WbElementPool<T>& kPool, T* (WbMap::*pResize)(VpInterface::uint32)) {
		const uint uiSize = kLegacy.GetSerializedSize();
		if(uiSize <= sizeof(VpInterface::int32)) {
			(kMap.*pResize)(0);
			kPool.m_iFreeList = -1;
			return;
		}
		std::vector<char> aBuffer(uiSize);
		kLegacy.Serialize(&aBuffer[0]);
		const uint uiDataBytes = uiSize - sizeof(VpInterface::int32);
		ASSERT(uiDataBytes % sizeof(T) == 0, "Legacy pool element size differs");
		const uint uiCount = uiDataBytes / sizeof(T);
		T* aData = (kMap.*pResize)(uiCount);
		memcpy(&kPool.m_iFreeList, &aBuffer[0], sizeof(VpInterface::int32));
		memcpy(aData, &aBuffer[sizeof(VpInterface::int32)], uiCount * sizeof(T));
	}

	//--------------------------------------------------------------------------
	// Type groups: the legacy serialization is the buffer
	//--------------------------------------------------------------------------
	void groupToLegacy(const WbTypeGroup& kGroup, ::CvWorldBuilderMapTypeGroup& kLegacy) {
		kLegacy.Clear();
		if(kGroup.m_uiBufferSize > 0)
			kLegacy.Deserialize(kGroup.m_szBuffer, kGroup.m_uiBufferSize);
	}

	void groupFromLegacy(const ::CvWorldBuilderMapTypeGroup& kLegacy, WbMap& kMap, WbTypeGroupId eGroup) {
		const uint uiSize = kLegacy.GetSerializedSize();
		if(uiSize == 0) {
			kMap.setTypeGroup(eGroup, NULL, 0);
			return;
		}
		std::vector<char> aBuffer(uiSize);
		kLegacy.Serialize(&aBuffer[0]);
		kMap.setTypeGroup(eGroup, &aBuffer[0], uiSize);
	}

	//--------------------------------------------------------------------------
	// Mod data
	//--------------------------------------------------------------------------
	//! A decoded field description. The strings point into the legacy map; they are copied by WbMap::setModData.
	struct DecodedModType {
		std::vector<WbModField> aFields;
		std::vector<std::vector<const char*> > aEnumMembers;
		WbModType kType;
	};

	void decodeModType(const ::ModType& kLegacy, DecodedModType& kOut) {
		const uint uiCount = kLegacy.GetFieldCount();
		kOut.aFields.resize(uiCount);
		kOut.aEnumMembers.resize(uiCount);
		for(uint i = 0; i < uiCount; ++i) {
			WbModField& kField = kOut.aFields[i];
			memset(&kField, 0, sizeof(kField));
			kField.m_szName = kLegacy.GetFieldName(i);
			kField.m_eType = kLegacy.GetFieldType(i);
			switch(kField.m_eType) {
			case ::ModType::TYPE_BOOL:
				kField.m_kDefault.iValue = kLegacy.GetFieldDefaultAsBool(i) ? 1 : 0;
				break;
			case ::ModType::TYPE_FLOAT:
				kField.m_kDefault.fValue = kLegacy.GetFieldDefaultAsFloat(i);
				break;
			case ::ModType::TYPE_STRING: {
				const char* szDefault = kLegacy.GetFieldDefaultAsString(i);
				kField.m_kDefault.szValue = szDefault ? szDefault : "";
				break;
			}
			case ::ModType::TYPE_ENUM: {
				kField.m_kDefault.iValue = kLegacy.GetFieldDefaultAsInt(i);
				const ::ModEnum* pkEnum = kLegacy.GetFieldEnumType(i);
				std::vector<const char*>& aMembers = kOut.aEnumMembers[i];
				if(pkEnum != NULL) {
					for(uint uiMember = 0; uiMember < pkEnum->GetMemberCount(); ++uiMember)
						aMembers.push_back(pkEnum->GetMember(uiMember));
				}
				kField.m_kEnum.m_aszMembers = aMembers.empty() ? NULL : &aMembers[0];
				kField.m_kEnum.m_uiMemberCount = (VpInterface::uint32)aMembers.size();
				break;
			}
			default:
				break;
			}
		}
		kOut.kType.m_akFields = uiCount ? &kOut.aFields[0] : NULL;
		kOut.kType.m_uiFieldCount = uiCount;
	}

	void decodeModEntry(const ::ModDataEntry& kLegacy, const DecodedModType& kType, WbModValue* akOut) {
		for(uint i = 0; i < kType.aFields.size(); ++i) {
			WbModValue& kValue = akOut[i];
			memset(&kValue, 0, sizeof(kValue));
			switch(kType.aFields[i].m_eType) {
			case ::ModType::TYPE_BOOL:
				kValue.iValue = kLegacy.GetFieldAsBool(i) ? 1 : 0;
				break;
			case ::ModType::TYPE_FLOAT:
				kValue.fValue = kLegacy.GetFieldAsFloat(i);
				break;
			case ::ModType::TYPE_STRING: {
				const char* szValue = kLegacy.GetFieldAsString(i);
				kValue.szValue = szValue ? szValue : "";
				break;
			}
			default:
				kValue.iValue = kLegacy.GetFieldAsInt(i);
				break;
			}
		}
	}

	void modDataFromLegacy(::CvWorldBuilderMap& kLegacy, WbMap& kMap) {
		::CvWorldBuilderMapModData& kModData = kLegacy.m_kModData;

		DecodedModType kMapType;
		decodeModType(kModData.m_kMapModData, kMapType);
		std::vector<WbModValue> akMapFields(kMapType.aFields.size());
		if(!akMapFields.empty())
			decodeModEntry(kModData.GetMapDataEntry(), kMapType, &akMapFields[0]);

		// The legacy plot entries exist for the plots of the loaded map
		DecodedModType kPlotType;
		decodeModType(kModData.m_kPlotModData, kPlotType);
		const uint uiFieldCount = (uint)kPlotType.aFields.size();
		const uint uiPlotCount = uiFieldCount ? kLegacy.GetPlotCount() : 0;
		std::vector<WbModValue> akPlotFields(uiPlotCount * uiFieldCount);
		for(uint uiPlot = 0; uiPlot < uiPlotCount; ++uiPlot)
			decodeModEntry(kModData.GetPlotDataEntry(uiPlot), kPlotType, &akPlotFields[uiPlot * uiFieldCount]);

		kMap.setModData(&kMapType.kType, akMapFields.empty() ? NULL : &akMapFields[0],
		                &kPlotType.kType, akPlotFields.empty() ? NULL : &akPlotFields[0], uiPlotCount);
	}

	void encodeModType(const WbModType& kFrom, ::ModType& kTo) {
		for(uint i = 0; i < kFrom.m_uiFieldCount; ++i) {
			const WbModField& kField = kFrom.m_akFields[i];
			const char* szName = kField.m_szName ? kField.m_szName : "";
			switch(kField.m_eType) {
			case WbModType::TYPE_BOOL:
				kTo.AddField(szName, kField.m_kDefault.iValue != 0);
				break;
			case WbModType::TYPE_FLOAT:
				kTo.AddField(szName, kField.m_kDefault.fValue);
				break;
			case WbModType::TYPE_STRING:
				kTo.AddField(szName, (const char*)(kField.m_kDefault.szValue ? kField.m_kDefault.szValue : ""));
				break;
			case WbModType::TYPE_ENUM: {
				::ModEnum& kEnum = kTo.AddEnumField(szName, kField.m_kDefault.iValue);
				for(uint uiMember = 0; uiMember < kField.m_kEnum.m_uiMemberCount; ++uiMember)
					kEnum.AddMember(kField.m_kEnum.m_aszMembers[uiMember]);
				break;
			}
			default:
				ASSERT(false, "Invalid mod data field type");
				break;
			}
		}
	}

	//! Fields at their default keep the legacy default value (a string field's default string ID).
	void encodeModEntry(const WbModDataEntry& kFrom, ::ModDataEntry kTo) {
		if(kFrom.m_akFields == NULL) return;
		for(uint i = 0; i < kFrom.m_pkModType->m_uiFieldCount; ++i) {
			if(kFrom.IsFieldDefaultValue(i)) {
				kTo.SetFieldToDefault(i);
				continue;
			}
			switch(kFrom.m_pkModType->GetFieldType(i)) {
			case WbModType::TYPE_BOOL:
				kTo.SetField(i, kFrom.GetFieldAsBool(i));
				break;
			case WbModType::TYPE_FLOAT:
				kTo.SetField(i, kFrom.GetFieldAsFloat(i));
				break;
			case WbModType::TYPE_STRING:
				kTo.SetField(i, kFrom.GetFieldAsString(i));
				break;
			default:
				kTo.SetField(i, kFrom.GetFieldAsInt(i));
				break;
			}
		}
	}

	void modDataToLegacy(const WbMap& kMap, ::CvWorldBuilderMap& kLegacy) {
		::CvWorldBuilderMapModData& kModData = kLegacy.m_kModData;
		kModData.ResetTypes();
		encodeModType(kMap.m_kModData.m_kMapModData, kModData.m_kMapModData);
		encodeModType(kMap.m_kModData.m_kPlotModData, kModData.m_kPlotModData);
		kModData.InitDataEntries(kMap.m_kModData.m_uiPlotCount);
		encodeModEntry(kMap.m_kModData.GetMapDataEntry(), kModData.GetMapDataEntry());
		for(uint uiPlot = 0; uiPlot < kMap.m_kModData.m_uiPlotCount; ++uiPlot)
			encodeModEntry(kMap.m_kModData.GetPlotDataEntry(uiPlot), kModData.GetPlotDataEntry(uiPlot));
	}

	//--------------------------------------------------------------------------
	// The whole map
	//--------------------------------------------------------------------------
	void copyToLegacy(const WbMap& kMap, ::CvWorldBuilderMap& kLegacy) {
		memcpy(&kLegacy.m_kTeamsInContact, &kMap.m_kTeamsInContact, kRelationBytes);
		memcpy(&kLegacy.m_aiCityStateInfluence, &kMap.m_aiCityStateInfluence, tailBytes());

		poolToLegacy(kMap.m_kUnits, kLegacy.m_kUnits);
		poolToLegacy(kMap.m_kUnitNames, kLegacy.m_kUnitNames);
		poolToLegacy(kMap.m_kCities, kLegacy.m_kCities);

		kLegacy.m_sMapName = kMap.getMapName();
		kLegacy.m_sMapDescription = kMap.getMapDescription();

		groupToLegacy(kMap.m_kVictoryTypes, kLegacy.m_kVictoryTypes);
		groupToLegacy(kMap.m_kGameOptions, kLegacy.m_kGameOptions);

		modDataToLegacy(kMap, kLegacy);
	}

	void copyFromLegacy(::CvWorldBuilderMap& kLegacy, WbMap& kMap) {
		memcpy(&kMap.m_kTeamsInContact, &kLegacy.m_kTeamsInContact, kRelationBytes);
		memcpy(&kMap.m_aiCityStateInfluence, &kLegacy.m_aiCityStateInfluence, tailBytes());

		poolFromLegacy(kLegacy.m_kUnits, kMap, kMap.m_kUnits, &WbMap::resizeUnits);
		poolFromLegacy(kLegacy.m_kUnitNames, kMap, kMap.m_kUnitNames, &WbMap::resizeUnitNames);
		poolFromLegacy(kLegacy.m_kCities, kMap, kMap.m_kCities, &WbMap::resizeCities);

		kMap.setMapName(kLegacy.m_sMapName.c_str());
		kMap.setMapDescription(kLegacy.m_sMapDescription.c_str());

		groupFromLegacy(kLegacy.m_kVictoryTypes, kMap, WB_TYPE_GROUP_VICTORY_TYPES);
		groupFromLegacy(kLegacy.m_kGameOptions, kMap, WB_TYPE_GROUP_GAME_OPTIONS);

		modDataFromLegacy(kLegacy, kMap);
	}
}

bool legacyLoadWbMap(WbMap* map, const wchar_t* filename, const WbTypeDesc* typeDesc, bool scenario) {
	if(map == NULL || filename == NULL || typeDesc == NULL) return false;

	::CvWorldBuilderMap& kLegacy = scratchMap();
	::CvWorldBuilderMapTypeDesc& kTypeDesc = scratchTypeDesc();
	typeDescToLegacy(*typeDesc, kTypeDesc);

	copyToLegacy(*map, kLegacy);
	const bool bResult = kLegacy.Load(filename, kTypeDesc, scenario);
	copyFromLegacy(kLegacy, *map);
	return bResult;
}

bool legacySaveWbMap(const WbMap* map, const wchar_t* filename, const WbTypeDesc* typeDesc, bool scenario) {
	if(map == NULL || filename == NULL || typeDesc == NULL) return false;

	::CvWorldBuilderMap& kLegacy = scratchMap();
	::CvWorldBuilderMapTypeDesc& kTypeDesc = scratchTypeDesc();
	typeDescToLegacy(*typeDesc, kTypeDesc);

	copyToLegacy(*map, kLegacy);
	return kLegacy.Save(filename, kTypeDesc, scenario);
}

VpInterface::uint32 legacyPreviewWbMapPlayableCivCount(const wchar_t* filename) {
	return filename ? ::CvWorldBuilderMap::PreviewPlayableCivCount(filename) : 0;
}
