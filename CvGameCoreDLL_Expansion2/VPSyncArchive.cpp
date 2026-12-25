#include "CvGameCoreDLLPCH.h"
#include "VPSyncTable.h"

// Data of a sync check: the table's signature (uint32), the number of members (uint16), then for each its index in the
// table (uint16) and its value, as in a save.

using VPInterface::uint8;
using VPInterface::uint16;
using VPInterface::uint32;

namespace
{
	class SyncDataWriter : public VPStreamBase
	{
	public:
		explicit SyncDataWriter(std::vector<uint8>& data) : m_data(data) {}

		virtual uint32 readBytes(uint32, void*) { return 0; }
		virtual uint32 writeBytes(uint32 byteCount, const void* buffer)
		{
			const uint8* pBytes = static_cast<const uint8*>(buffer);
			m_data.insert(m_data.end(), pBytes, pBytes + byteCount);
			return byteCount;
		}
		virtual bool atEnd() const { return true; }
		virtual uint32 getSizeLeft() const { return 0; }
		virtual void raiseError(const char*) const {}

	private:
		SyncDataWriter& operator=(const SyncDataWriter&);
		std::vector<uint8>& m_data;
	};

	//! Reads zeros after the end of the data.
	class SyncDataReader : public VPStreamBase
	{
	public:
		explicit SyncDataReader(const ConstArray<uint8>& data) : m_pData(data.data), m_uiSize(data.count), m_uiPos(0), m_bFailed(false) {}

		virtual uint32 readBytes(uint32 byteCount, void* buffer)
		{
			const uint32 uiRead = std::min(byteCount, m_uiSize - m_uiPos);
			if (uiRead > 0)
				memcpy(buffer, m_pData + m_uiPos, uiRead);
			if (uiRead < byteCount)
			{
				memset(static_cast<uint8*>(buffer) + uiRead, 0, byteCount - uiRead);
				m_bFailed = true;
			}
			m_uiPos += uiRead;
			return uiRead;
		}
		virtual uint32 writeBytes(uint32, const void*) { return 0; }
		virtual bool atEnd() const { return m_uiPos == m_uiSize; }
		virtual uint32 getSizeLeft() const { return m_uiSize - m_uiPos; }
		virtual void raiseError(const char*) const { m_bFailed = true; }
		bool failed() const { return m_bFailed; }

	private:
		const uint8* m_pData;
		uint32 m_uiSize;
		uint32 m_uiPos;
		mutable bool m_bFailed;
	};

	// Where the count of members is in the data
	const size_t COUNT_OFFSET = sizeof(uint32);

	// Every message is logged with this, so that the lines end up in net_message_debug.log next to the exe's
	void logSync(const std::string& message)
	{
		LogText("net_message_debug.log", message.c_str(), LOG_TIMESTAMP);
	}

	//! Reads the signature and the count. false: not readable by this gamecore.
	bool readHeader(VPStream& stream, const VPSyncTable& kTable, uint16& uiCount)
	{
		uint32 uiSignature = 0;
		uiCount = 0;
		stream >> uiSignature;
		stream >> uiCount;
		return uiSignature == kTable.uiSignature;
	}

	//! Logs a member that differs and marks the game as desynced. Only the first time per member and turn.
	void logDesync(const VPSyncTable& kTable, const VPSyncVar& kVar, const void* pObject, const std::string& remoteText)
	{
		static std::map<std::string, int> s_countThisTurn;
		static std::string s_firstVarThisTurn;
		static int s_iLastTurn = -1;

		CvGame& kGame = GC.getGame();
		const int iTurn = kGame.getGameTurn();
		if (iTurn != s_iLastTurn)
		{
			s_countThisTurn.clear();
			s_firstVarThisTurn.clear();
			s_iLastTurn = iTurn;
		}

		const std::string name = kVar.szName;
		const int iCount = s_countThisTurn[name]++;
		if (iCount == 0)
		{
			std::ostringstream message;
			const bool bFirst = s_firstVarThisTurn.empty();
			if (bFirst)
				s_firstVarThisTurn = name;
			message << "[DESYNC_DETECTED - " << (bFirst ? "FIRST" : "CASCADE")
				<< "] Variable=" << name
				<< " | Turn=" << iTurn
				<< " | Player=" << kGame.getActivePlayer()
				<< " | Host=" << (gNetwork->isHost() ? "YES" : "NO")
				<< " | Local=" << kVar.pOps->text(static_cast<const char*>(pObject) + kVar.uiOffset)
				<< " | Remote=" << remoteText;
			const std::string context = kTable.debugDump(pObject, name);
			if (!context.empty())
				message << " | Context=" << context;
			if (!bFirst && s_firstVarThisTurn != name)
				message << " | First desync: " << s_firstVarThisTurn;
			logSync(message.str());
			kGame.setDesynced(true);
		}
		else if (iCount == 1)
		{
			std::ostringstream message;
			message << "[DESYNC_REPEATED] Variable=" << name << " | Turn=" << iTurn << " (suppressing further duplicates this turn)";
			logSync(message.str());
		}
	}
}

//--------------------------------------------------------------------------------------------------------------------
VPSyncTableBuilder::VPSyncTableBuilder(VPSyncTable& kTable, VPSyncVar* pVars, const void* pObject)
	: m_kTable(kTable)
	, m_pVars(pVars)
	, m_pObject(static_cast<const char*>(pObject))
{
	m_kTable.pVars = pVars;
	m_kTable.uiSentSize = 0;
	m_kTable.uiSignature = 2166136261u;
}

void VPSyncTableBuilder::add(size_t uiIndex, const char* szName, const char* szType, const VPSyncTypeOps& kOps, size_t uiOffset, bool bApply)
{
	ASSERT(uiIndex <= 0xFFFF, "too many sync vars for their 16 bit index");
	VPSyncVar& kVar = m_pVars[uiIndex];
	kVar.szName = szName;
	kVar.pOps = &kOps;
	kVar.uiOffset = uiOffset;
	kVar.uiSentOffset = (m_kTable.uiSentSize + kOps.uiAlignment - 1) / kOps.uiAlignment * kOps.uiAlignment;
	kVar.bApply = bApply;
	m_kTable.uiSentSize = kVar.uiSentOffset + kOps.uiSize;

	// FNV-1a over the entry; the terminators separate the strings
	const char* aszParts[] = { szName, szType, bApply ? "1" : "0" };
	for (int i = 0; i < 3; ++i)
	{
		const char* sz = aszParts[i];
		do
			m_kTable.uiSignature = (m_kTable.uiSignature ^ static_cast<unsigned char>(*sz)) * 16777619u;
		while (*sz++);
	}
}

//--------------------------------------------------------------------------------------------------------------------
VPSyncArchive::VPSyncArchive()
	: m_pObject(NULL)
	, m_pTable(NULL)
	, m_pSentValues(NULL)
{
}

VPSyncArchive::~VPSyncArchive()
{
	stop();
}

void VPSyncArchive::attach(void* pObject, const VPSyncTable& kTable)
{
	m_pObject = pObject;
	m_pTable = &kTable;
}

void VPSyncArchive::startFromDefaults()
{
	stop();
	m_pSentValues = new char[m_pTable->uiSentSize];
	const VPSyncVar* vars = m_pTable->pVars;
	for (size_t i = 0; i < m_pTable->uiNumVars; ++i)
		vars[i].pOps->create(m_pSentValues + vars[i].uiSentOffset);
}

void VPSyncArchive::startFromCurrentValues()
{
	startFromDefaults();
	const VPSyncVar* vars = m_pTable->pVars;
	for (size_t i = 0; i < m_pTable->uiNumVars; ++i)
		vars[i].pOps->assign(m_pSentValues + vars[i].uiSentOffset, static_cast<const char*>(m_pObject) + vars[i].uiOffset);
}

void VPSyncArchive::restart()
{
	if (m_pSentValues)
		startFromDefaults();
}

void VPSyncArchive::stop()
{
	if (!m_pSentValues)
		return;
	const VPSyncVar* vars = m_pTable->pVars;
	for (size_t i = 0; i < m_pTable->uiNumVars; ++i)
		vars[i].pOps->destroy(m_pSentValues + vars[i].uiSentOffset);
	delete[] m_pSentValues;
	m_pSentValues = NULL;
}

bool VPSyncArchive::collectChanges(std::vector<uint8>& data)
{
	data.clear();
	if (!m_pSentValues)
		return false;

	SyncDataWriter kWriter(data);
	VPStream stream(&kWriter);
	uint16 uiCount = 0;
	const VPSyncVar* vars = m_pTable->pVars;
	for (size_t i = 0; i < m_pTable->uiNumVars; ++i)
	{
		const VPSyncVar& kVar = vars[i];
		const void* pValue = static_cast<const char*>(m_pObject) + kVar.uiOffset;
		void* pSent = m_pSentValues + kVar.uiSentOffset;
		if (kVar.pOps->equal(pSent, pValue))
			continue;

		if (uiCount == 0)
		{
			stream << m_pTable->uiSignature;
			stream << uiCount; // set below
		}
		stream << static_cast<uint16>(i);
		kVar.pOps->save(stream, pValue);
		kVar.pOps->assign(pSent, pValue);
		++uiCount;
	}

	if (uiCount == 0)
		return false;
	memcpy(&data[COUNT_OFFSET], &uiCount, sizeof(uiCount));
	return true;
}

bool VPSyncArchive::compare(const ConstArray<uint8>& data) const
{
	SyncDataReader kReader(data);
	VPStream stream(&kReader);
	uint16 uiCount = 0;
	if (!readHeader(stream, *m_pTable, uiCount))
	{
		logSync("[SYNC_CHECK_UNREADABLE] The sender uses another version of the DLL. " + m_pTable->debugDump(m_pObject, std::string()));
		return true;
	}

	const VPSyncVar* vars = m_pTable->pVars;
	std::string different;
	for (uint16 i = 0; i < uiCount; ++i)
	{
		uint16 uiVar = 0;
		stream >> uiVar;
		if (uiVar >= m_pTable->uiNumVars || kReader.failed())
		{
			logSync("[SYNC_CHECK_UNREADABLE] The data is damaged. " + m_pTable->debugDump(m_pObject, std::string()));
			return true;
		}
		const VPSyncVar& kVar = vars[uiVar];
		std::string remoteText;
		// Place a conditional breakpoint here to help debug sync errors.
		if (kVar.pOps->compare(stream, static_cast<const char*>(m_pObject) + kVar.uiOffset, remoteText))
			continue;
		logDesync(*m_pTable, kVar, m_pObject, remoteText);
		different += different.empty() ? "" : ", ";
		different += kVar.szName;
	}

	if (different.empty())
		return true;
	logSync("[DESYNC_OBJECT] " + m_pTable->debugDump(m_pObject, std::string()) + " | Variables: " + different);
	return false;
}

void VPSyncArchive::apply(const ConstArray<uint8>& data)
{
	m_pTable->apply(m_pObject, *this, data);
}

void VPSyncArchive::applyValues(const ConstArray<uint8>& data)
{
	SyncDataReader kReader(data);
	VPStream stream(&kReader);
	uint16 uiCount = 0;
	if (!readHeader(stream, *m_pTable, uiCount))
		return;

	const VPSyncVar* vars = m_pTable->pVars;
	for (uint16 i = 0; i < uiCount; ++i)
	{
		uint16 uiVar = 0;
		stream >> uiVar;
		if (uiVar >= m_pTable->uiNumVars || kReader.failed())
			return;
		const VPSyncVar& kVar = vars[uiVar];
		kVar.pOps->load(stream, kVar.bApply ? static_cast<char*>(m_pObject) + kVar.uiOffset : NULL);
	}
}
