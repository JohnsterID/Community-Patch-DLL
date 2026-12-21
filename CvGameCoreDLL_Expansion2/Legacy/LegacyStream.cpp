#include "CvGameCoreDLLPCH.h"
#include "LegacyStream.h"

namespace
{
	// 64 KB: the exe's compressor gets most of its speed-up by then, and one buffer of this size per call is small next
	// to the game's memory use.
	const unsigned int WRITE_BUFFER_SIZE = 64 * 1024;

	class LegacyStreamAdapter : public VpStream
	{
	public:
		explicit LegacyStreamAdapter(FStream_Type& kTarget) : m_kTarget(kTarget), m_pBuffer(NULL), m_uiUsed(0) {}
		virtual ~LegacyStreamAdapter() { delete[] m_pBuffer; }

		virtual unsigned int ReadIt(unsigned int byteCount, void* buffer)
		{
			Flush();
			return m_kTarget.ReadIt(byteCount, buffer);
		}

		virtual unsigned int WriteIt(unsigned int byteCount, const void* buffer)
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

		virtual bool AtEnd() const { return m_kTarget.AtEnd(); }
		virtual unsigned int GetSizeLeft() const { return m_kTarget.GetSizeLeft(); }
		virtual void RaiseException(std::exception& kException) const { m_kTarget.RaiseException(kException); }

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
		char* m_pBuffer; // allocated on the first write: most streams are only read
		unsigned int m_uiUsed;
	};
}

VpStream* Legacy::AllocStream(FStream_Type& legacyStream)
{
	return new LegacyStreamAdapter(legacyStream);
}

void Legacy::ReleaseStream(VpStream* stream)
{
	LegacyStreamAdapter* pAdapter = static_cast<LegacyStreamAdapter*>(stream);
	// Not while an exception unwinds (StreamScope): the bytes belong to a save that failed part way, and a write that
	// throws now would terminate the game.
	if (!std::uncaught_exception())
		pAdapter->Flush();
	delete pAdapter;
}
