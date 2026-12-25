#include "CvGameCoreDLLPCH.h"
#include "VPContentPackages.h"

using VPInterface::int32;

namespace
{
	// Indexed by FiraxisPackage::Type
	const char* const s_packageGUIDs[] = {
		"293C1EE3-1176-44f6-AC1F-59663826DE74", // DLC_01
		"B685D5DE-7CCA-4e75-81B4-2F60754E6330", // DLC_02
		"ECF7C605-BA11-4CAC-8D80-D71306AAC471", // DLC_03
		"B3030D39-C0D8-4bc7-91B1-7AD1CAF585AB", // DLC_04
		"112C22B2-5308-42b6-B734-171CCAB3037B", // DLC_05
		"BBB0D085-A0B1-4475-B007-3E549CF3ADC3", // DLC_06
		"EA67AED5-5859-4875-BF3A-360FE9E55D1B", // DLC_07
		"7459BA32-5764-44ae-8E95-01AD0E0EFD48", // DLC_DELUXE
		"3F49DF54-68B6-44d1-A930-A168628FAA59", // DLC_SP_MAPS
		"46EAEFFC-7B1D-443d-BFC8-F825DFEFB094", // DLC_SP_MAPS_2
		"4255F5F7-D3AB-4e55-ACEE-4670082040ED", // DLC_SP_MAPS_3
		"0E3751A1-F840-4e1b-9706-519BF484E59D", // EXPANSION_1
		"6DA07636-4123-4018-B643-6575B4EC336B", // EXPANSION_2
		"8871E748-29A4-4910-8C57-8C99E32D0167", // SHARED
		"CBE91AF6-0683-4326-BC77-58BB489E509F", // TABLET
	};
	VP_STATIC_ASSERT(sizeof(s_packageGUIDs) / sizeof(s_packageGUIDs[0]) == FiraxisPackage::COUNT, one_GUID_per_package);
}

int32 ContentPackages::fromGUID(const GUID& id)
{
	for (int32 i = 0; i < FiraxisPackage::COUNT; ++i)
	{
		GUID packageId;
		if (toGUID(i, packageId) && memcmp(&packageId, &id, sizeof(GUID)) == 0)
			return i;
	}
	return -1;
}

bool ContentPackages::toGUID(int32 package, GUID& id)
{
	if (package >= 0 && package < FiraxisPackage::COUNT && ExtractGUID(s_packageGUIDs[package], id))
		return true;
	memset(&id, 0, sizeof(GUID));
	return false;
}
