#pragma once
#ifndef VPSYNCTABLE_H
#define VPSYNCTABLE_H

// The table of a class's sync vars (see VPSyncArchive.h). Included only by the .cpp files that attach an archive:
// building the table compiles the stream operators of every synced type.

#include "CvSerialize.h"
#include "VPSyncArchive.h"

//--------------------------------------------------------------------------------------------------------------------
// What the archive does with a value, once per type (about 50) instead of once per sync var (about 1300).

struct VPSyncTypeOps
{
	size_t uiSize;
	size_t uiAlignment;
	void (*create)(void* pValue); // with the type's default value: 0, empty
	void (*destroy)(void* pValue);
	bool (*equal)(const void* pA, const void* pB);
	void (*assign)(void* pTo, const void* pFrom);
	void (*save)(VPStream& stream, const void* pValue);
	//! Reads a value from the stream and compares it. If they differ, remoteText is the value read.
	bool (*compare)(VPStream& stream, const void* pValue, std::string& remoteText);
	//! Reads a value from the stream into pValue; NULL: only skips it.
	void (*load)(VPStream& stream, void* pValue);
	std::string (*text)(const void* pValue);
};

template<typename T>
struct VPSyncTypeOpsOf
{
	static void create(void* pValue) { new(pValue) T(); }
	static void destroy(void* pValue) { static_cast<T*>(pValue)->~T(); (void)pValue; }
	static bool equal(const void* pA, const void* pB) { return *static_cast<const T*>(pA) == *static_cast<const T*>(pB); }
	static void assign(void* pTo, const void* pFrom) { *static_cast<T*>(pTo) = *static_cast<const T*>(pFrom); }
	static void save(VPStream& stream, const void* pValue) { stream << *static_cast<const T*>(pValue); }
	static bool compare(VPStream& stream, const void* pValue, std::string& remoteText)
	{
		T remote = T();
		stream >> remote;
		if (remote == *static_cast<const T*>(pValue))
			return true;
		remoteText = text(&remote);
		return false;
	}
	static void load(VPStream& stream, void* pValue)
	{
		T value = T();
		stream >> value;
		if (pValue)
			*static_cast<T*>(pValue) = value;
	}
	static std::string text(const void* pValue)
	{
		std::ostringstream out;
		VPSyncText<T>::write(out, *static_cast<const T*>(pValue));
		return out.str();
	}

	static const VPSyncTypeOps ops;
};
template<typename T>
const VPSyncTypeOps VPSyncTypeOpsOf<T>::ops = {
	sizeof(T), std::tr1::alignment_of<T>::value, &create, &destroy, &equal, &assign, &save, &compare, &load, &text
};

//--------------------------------------------------------------------------------------------------------------------

struct VPSyncVar
{
	const char* szName;
	const VPSyncTypeOps* pOps;
	size_t uiOffset;     // in the object
	size_t uiSentOffset; // in VPSyncArchive::m_pSentValues
	bool bApply;         // false: a received value is only compared
};

//! The sync vars of one class. Plain static data (see getSyncTable): nothing to free when the DLL is unloaded, and still
//! valid for the objects that are destroyed that late.
struct VPSyncTable
{
	bool bInitialized;
	const VPSyncVar* pVars;
	size_t uiNumVars;
	size_t uiSentSize; // of VPSyncArchive::m_pSentValues
	VPInterface::uint32 uiSignature; // the same for two gamecores only if they have the same list of sync vars
	//! The object's CvPlayer::debugDump etc.: a description of the object, with details that may matter for that member
	std::string (*debugDump)(const void* pObject, const std::string& varName);
	void (*apply)(void* pObject, VPSyncArchive& archive, const ConstArray<VPInterface::uint8>& data); // customApply
};

//! Fills a class's table from its SYNC_ARCHIVE_* list.
class VPSyncTableBuilder
{
public:
	VPSyncTableBuilder(VPSyncTable& kTable, VPSyncVar* pVars, const void* pObject);

	template<typename T>
	void var(size_t uiIndex, const char* szName, const char* szType, const T* pMember, bool bApply)
	{
		add(uiIndex, szName, szType, VPSyncTypeOpsOf<T>::ops, reinterpret_cast<const char*>(pMember) - m_pObject, bApply);
	}

private:
	VPSyncTableBuilder& operator=(const VPSyncTableBuilder&);
	void add(size_t uiIndex, const char* szName, const char* szType, const VPSyncTypeOps& kOps, size_t uiOffset, bool bApply);

	VPSyncTable& m_kTable;
	VPSyncVar* m_pVars;
	const char* m_pObject;
};

template<typename Container>
inline void customApply(Container&, VPSyncArchive& archive, const ConstArray<VPInterface::uint8>& data)
{
	archive.applyValues(data);
}

template<typename Container>
std::string VPSyncDebugDump(const void* pObject, const std::string& varName)
{
	return static_cast<const Container*>(pObject)->debugDump(varName);
}
template<typename Container>
void VPSyncApply(void* pObject, VPSyncArchive& archive, const ConstArray<VPInterface::uint8>& data)
{
	customApply<Container>(*static_cast<Container*>(pObject), archive, data);
}

//! The table of a class. kObject: any object of it, only used to find the members.
//! Filled by the first object, while no other thread can have one. Call it only in the .cpp file of the class: this
//! compiles the stream operators of every synced type.
template<typename Container>
const VPSyncTable& getSyncTable(const Container& kObject)
{
	static VPSyncVar s_aVars[VPSyncVarList<Container>::NUM_VARS];
	static VPSyncTable s_table;
	if (!s_table.bInitialized)
	{
		VPSyncTableBuilder kBuilder(s_table, s_aVars, &kObject);
		VPSyncVarList<Container>::visit(kObject, kBuilder);
		s_table.uiNumVars = VPSyncVarList<Container>::NUM_VARS;
		s_table.debugDump = &VPSyncDebugDump<Container>;
		s_table.apply = &VPSyncApply<Container>;
		s_table.bInitialized = true;
	}
	return s_table;
}

#endif // VPSYNCTABLE_H
