#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "LegacyStream.h"
#include "LegacySaveReader.h"

namespace
{
	// 64 KB: the exe's compressor gets most of its speed-up by then, and one buffer of this size per call is small next
	// to the game's memory use.
	const unsigned int WRITE_BUFFER_SIZE = 64 * 1024;

	class LegacyStreamAdapter : public VpStreamBase
	{
	public:
		LegacyStreamAdapter(FStream_Type& kTarget, Legacy::SaveReader* pReader) : m_kTarget(kTarget), m_pReader(pReader), m_pBuffer(NULL), m_uiUsed(0) {}
		~LegacyStreamAdapter() { delete[] m_pBuffer; }

		virtual unsigned int readBytes(unsigned int byteCount, void* buffer)
		{
			if (m_pReader)
				return m_pReader->read(byteCount, buffer);
			Flush();
			return m_kTarget.ReadIt(byteCount, buffer);
		}

		virtual unsigned int writeBytes(unsigned int byteCount, const void* buffer)
		{
			if (m_uiUsed + byteCount > WRITE_BUFFER_SIZE)
			{
				Flush();
				if (byteCount >= WRITE_BUFFER_SIZE)
					return m_kTarget.WriteIt(byteCount, buffer);
			}
			if (!m_pBuffer)
				m_pBuffer = new char[WRITE_BUFFER_SIZE];
			memcpy(m_pBuffer + m_uiUsed, buffer, byteCount);
			m_uiUsed += byteCount;
			return byteCount;
		}

		virtual bool atEnd() const { return m_pReader ? m_pReader->atEnd() : m_kTarget.AtEnd(); }
		// Also right with a reader that has read ahead: the save stream's value does not depend on what was read.
		virtual unsigned int getSizeLeft() const { return m_kTarget.GetSizeLeft(); }
		virtual void raiseError(const char* message) const
		{
			std::runtime_error kError(message);
			m_kTarget.RaiseException(kError);
		}

		void Flush()
		{
			if (m_uiUsed > 0)
			{
				m_kTarget.WriteIt(m_uiUsed, m_pBuffer);
				m_uiUsed = 0;
			}
		}

	private:
		FStream_Type& m_kTarget;
		Legacy::SaveReader* const m_pReader; // while a save is loaded, else NULL
		char* m_pBuffer; // allocated on the first write: most streams are only read
		unsigned int m_uiUsed;
	};
}

VpStreamBase* Legacy::AllocStream(FStream_Type& legacyStream, SaveReader* pReader)
{
	return new LegacyStreamAdapter(legacyStream, pReader);
}

void Legacy::ReleaseStream(VpStreamBase* stream)
{
	LegacyStreamAdapter* pAdapter = static_cast<LegacyStreamAdapter*>(stream);
	// Not while an exception unwinds (StreamScope): the bytes belong to a save that failed part way, and a write that
	// throws now would terminate the game.
	if (!std::uncaught_exception())
		pAdapter->Flush();
	delete pAdapter;
}
