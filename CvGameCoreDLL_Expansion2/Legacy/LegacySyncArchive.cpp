#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
#undef FDataStream // these headers name FirePlace's stream (see Interface/VpStream.h)
#include <FireWorks/FAutoArchive.h>
#include <FireWorks/FAutoVariableBase.h>
#include "LegacySyncArchive.h"

// SyncArchive passes itself to its variable, which only stores it in its constructor
#pragma warning(disable : 4355)

using VpInterface::uint8;

namespace
{
	//! The archive's only variable. It adds itself to the archive when it is constructed.
	class SyncVariable : public FAutoVariableBase
	{
	public:
		SyncVariable(FAutoArchive& kOwner, ISyncArchive* pArchive)
			: FAutoVariableBase("syncArchive", kOwner)
			, m_pArchive(pArchive)
			, m_name("syncArchive")
		{
		}
		virtual ~SyncVariable() {}

		// Received sync checks: the exe calls compare, then loadDelta if it returned false. Both read the same message.
		virtual bool compare(FDataStream& stream) const
		{
			std::vector<uint8> data;
			return !readData(stream, data) || m_pArchive->compare(ConstArray<uint8>::make(&data[0], data.size()));
		}
		virtual void loadDelta(FDataStream& stream)
		{
			std::vector<uint8> data;
			if (readData(stream, data))
				m_pArchive->apply(ConstArray<uint8>::make(&data[0], data.size()));
		}

		// The exe looks for a unit's position variables by name, to move the unit. The gamecore does that in apply.
		virtual const std::string& name() const { return m_name; }
		// The text in the exe's log
		virtual std::string debugDump(const std::vector<std::pair<std::string, std::string> >&) const
		{
			return "(the variables are in the lines before)";
		}
		virtual std::string toString() const { return std::string(); }

		// The exe does not use these: the gamecore collects the changes and writes the messages (writeSyncCheck).
		virtual void load(FDataStream&) {}
		virtual void save(FDataStream&) const {}
		virtual void saveDelta(FDataStream&) const {}
		virtual void clearDelta() {}
		virtual void reset() {}
		virtual void setStackTraceRemark() {}

	private:
		bool readData(FDataStream& stream, std::vector<uint8>& data) const
		{
			unsigned int uiSize = 0;
			if (stream.ReadIt(sizeof(uiSize), &uiSize) != sizeof(uiSize) || uiSize == 0 || uiSize > stream.GetSizeLeft())
			{
				ASSERT(false, "Received a sync check that this DLL did not write");
				return false;
			}
			data.resize(uiSize);
			return stream.ReadIt(uiSize, &data[0]) == uiSize;
		}

		ISyncArchive* const m_pArchive;
		const std::string m_name;
	};

	class SyncArchive : public FAutoArchive
	{
	public:
		explicit SyncArchive(ISyncArchive* pArchive) : m_variable(*this, pArchive) {}
		virtual ~SyncArchive() {}

		virtual const std::string* getVariableName(const FAutoVariableBase&) const { return NULL; }
		virtual void setVariableName(const FAutoVariableBase&, const std::string&) const {}
		virtual std::string debugDump(const FAutoVariableBase&) const { return std::string(); }
		virtual std::string stackTraceRemark(const FAutoVariableBase&) const { return std::string(); }

	private:
		SyncVariable m_variable;
	};
}

Legacy::SyncArchiveHolder::~SyncArchiveHolder()
{
	delete m_pArchive;
}

FAutoArchive& Legacy::SyncArchiveHolder::get(ISyncArchive* pArchive)
{
	if (!m_pArchive)
		m_pArchive = new SyncArchive(pArchive);
	return *m_pArchive;
}

void Legacy::writeSyncCheck(FMemoryStream& stream, const ConstArray<uint8>& data)
{
	const unsigned int auiHeader[] = { 1, 0, data.count };
	stream.WriteIt(sizeof(auiHeader), auiHeader);
	stream.WriteIt(data.count, data.data);
}
