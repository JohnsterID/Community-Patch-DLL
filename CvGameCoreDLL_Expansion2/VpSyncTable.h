#pragma once
#ifndef VPSYNCTABLE_H
#define VPSYNCTABLE_H

// The table of a class's sync vars (see VpSyncArchive.h). Included only by the .cpp files that attach an archive:
// building the table compiles the stream operators of every synced type.

#include "CvSerialize.h"
#include "VpSyncArchive.h"

//--------------------------------------------------------------------------------------------------------------------
// What the archive does with a value, once per type (about 50) instead of once per sync var (about 1300).

struct VpSyncTypeOps
{
	size_t uiSize;
	size_t uiAlignment;
	void (*create)(void* pValue); // with the type's default value: 0, empty
	void (*destroy)(void* pValue);
	bool (*equal)(const void* pA, const void* pB);
	void (*assign)(void* pTo, const void* pFrom);
	void (*save)(VpStream& stream, const void* pValue);
	//! Reads a value from the stream and compares it. If they differ, remoteText is the value read.
	bool (*compare)(VpStream& stream, const void* pValue, std::string& remoteText);
	//! Reads a value from the stream into pValue; NULL: only skips it.
	void (*load)(VpStream& stream, void* pValue);
	std::string (*text)(const void* pValue);
};

template<typename T>
struct VpSyncTypeOpsOf
{
	static void create(void* pValue) { new(pValue) T(); }
	static void destroy(void* pValue) { static_cast<T*>(pValue)->~T(); (void)pValue; }
	static bool equal(const void* pA, const void* pB) { return *static_cast<const T*>(pA) == *static_cast<const T*>(pB); }
	static void assign(void* pTo, const void* pFrom) { *static_cast<T*>(pTo) = *static_cast<const T*>(pFrom); }
	static void save(VpStream& stream, const void* pValue) { stream << *static_cast<const T*>(pValue); }
	static bool compare(VpStream& stream, const void* pValue, std::string& remoteText)
	{
		T remote = T();
		stream >> remote;
		if (remote == *static_cast<const T*>(pValue))
			return true;
		remoteText = text(&remote);
		return false;
	}
	static void load(VpStream& stream, void* pValue)
	{
		T value = T();
		stream >> value;
		if (pValue)
			*static_cast<T*>(pValue) = value;
	}
	static std::string text(const void* pValue)
	{
		std::ostringstream out;
		VpSyncText<T>::write(out, *static_cast<const T*>(pValue));
		return out.str();
	}

	static const VpSyncTypeOps ops;
};
template<typename T>
const VpSyncTypeOps VpSyncTypeOpsOf<T>::ops = {
	sizeof(T), std::tr1::alignment_of<T>::value, &create, &destroy, &equal, &assign, &save, &compare, &load, &text
};

//--------------------------------------------------------------------------------------------------------------------

struct VpSyncVar
{
	const char* szName;
	const VpSyncTypeOps* pOps;
	size_t uiOffset;     // in the object
	size_t uiSentOffset; // in VpSyncArchive::m_pSentValues
	bool bApply;         // false: a received value is only compared
};

//! The sync vars of one class. Plain static data (see getSyncTable): nothing to free when the DLL is unloaded, and still
//! valid for the objects that are destroyed that late.
struct VpSyncTable
{
	bool bInitialized;
	const VpSyncVar* pVars;
	size_t uiNumVars;
	size_t uiSentSize; // of VpSyncArchive::m_pSentValues
	VpInterface::uint32 uiSignature; // the same for two gamecores only if they have the same list of sync vars
	//! The object's CvPlayer::debugDump etc.: a description of the object, with details that may matter for that member
	std::string (*debugDump)(const void* pObject, const std::string& varName);
	void (*apply)(void* pObject, VpSyncArchive& archive, const ConstArray<VpInterface::uint8>& data); // customApply
};

//! Fills a class's table from its SYNC_ARCHIVE_* list.
class VpSyncTableBuilder
{
public:
	VpSyncTableBuilder(VpSyncTable& kTable, VpSyncVar* pVars, const void* pObject);

	template<typename T>
	void var(size_t uiIndex, const char* szName, const char* szType, const T* pMember, bool bApply)
	{
		add(uiIndex, szName, szType, VpSyncTypeOpsOf<T>::ops, reinterpret_cast<const char*>(pMember) - m_pObject, bApply);
	}

private:
	VpSyncTableBuilder& operator=(const VpSyncTableBuilder&);
	void add(size_t uiIndex, const char* szName, const char* szType, const VpSyncTypeOps& kOps, size_t uiOffset, bool bApply);

	VpSyncTable& m_kTable;
	VpSyncVar* m_pVars;
	const char* m_pObject;
};

template<typename Container>
inline void customApply(Container&, VpSyncArchive& archive, const ConstArray<VpInterface::uint8>& data)
{
	archive.applyValues(data);
}

template<typename Container>
std::string VpSyncDebugDump(const void* pObject, const std::string& varName)
{
	return static_cast<const Container*>(pObject)->debugDump(varName);
}
template<typename Container>
void VpSyncApply(void* pObject, VpSyncArchive& archive, const ConstArray<VpInterface::uint8>& data)
{
	customApply<Container>(*static_cast<Container*>(pObject), archive, data);
}

//! The table of a class. kObject: any object of it, only used to find the members.
//! Filled by the first object, while no other thread can have one. Call it only in the .cpp file of the class: this
//! compiles the stream operators of every synced type.
template<typename Container>
const VpSyncTable& getSyncTable(const Container& kObject)
{
	static VpSyncVar s_aVars[VpSyncVarList<Container>::NUM_VARS];
	static VpSyncTable s_table;
	if (!s_table.bInitialized)
	{
		VpSyncTableBuilder kBuilder(s_table, s_aVars, &kObject);
		VpSyncVarList<Container>::visit(kObject, kBuilder);
		s_table.uiNumVars = VpSyncVarList<Container>::NUM_VARS;
		s_table.debugDump = &VpSyncDebugDump<Container>;
		s_table.apply = &VpSyncApply<Container>;
		s_table.bInitialized = true;
	}
	return s_table;
}

#endif // VPSYNCTABLE_H
