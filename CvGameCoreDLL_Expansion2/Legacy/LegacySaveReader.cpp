#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "Legacy/Exe/CvExeApi.h"
#include "Legacy/Exe/CvExeSymbols.h"
#include "LegacySaveReader.h"
#include "Legacy/LegacyLogging.h"

namespace
{
// The same block size as for writes (LegacyStream.cpp)
const unsigned int READ_BUFFER_SIZE = 64 * 1024;

Legacy::SaveReader* s_pActive = NULL;

// zlib 1.2.3's z_stream, as the game's zlib1.dll uses it.
struct ZStream
{
	const unsigned char* next_in;
	unsigned int avail_in;
	unsigned long total_in;
	unsigned char* next_out;
	unsigned int avail_out;
	unsigned long total_out;
	const char* msg;
	void* state;
	void* zalloc;
	void* zfree;
	void* opaque;
	int data_type;
	unsigned long adler;
	unsigned long reserved;
};

typedef int (__cdecl *InflateFn)(ZStream*, int);
typedef int (__cdecl *InflateInitFn)(ZStream*, const char*, int);
typedef int (__cdecl *InflateEndFn)(ZStream*);

const int Z_OK_ = 0;
const int Z_STREAM_END_ = 1;
const int Z_SYNC_FLUSH_ = 2;
const unsigned int SAVE_RECORD_MAX = 0x10000;

InflateFn s_pfnInflate = NULL;
InflateInitFn s_pfnInflateInit = NULL;
InflateEndFn s_pfnInflateEnd = NULL;
}

void Legacy::SaveReader::begin(FStream_Type& kSource)
{
	// A load that failed part way leaves its reader behind.
	end();
	s_pActive = new SaveReader(kSource);
	if (!s_pActive->attach())
		end();
}

Legacy::SaveReader* Legacy::SaveReader::get(const FStream_Type& kSource)
{
	return (s_pActive && &s_pActive->m_kSource == &kSource) ? s_pActive : NULL;
}

void Legacy::SaveReader::end()
{
	delete s_pActive;
	s_pActive = NULL;
}

Legacy::SaveReader::SaveReader(FStream_Type& kSource) :
	m_kSource(kSource),
	m_pZStream(NULL),
	m_pRaw(NULL),
	m_pInBuffer(NULL),
	m_pInflating(NULL),
	m_pHashContext(NULL),
	m_pBuffer(new char[READ_BUFFER_SIZE]),
	m_uiPos(0),
	m_uiEnd(0),
	m_bSourceEnded(false)
{
}

Legacy::SaveReader::~SaveReader()
{
	delete[] m_pBuffer;
}

bool Legacy::SaveReader::attach()
{
	const DWORD dwZLibVftable = ExeApi::CvZLibStream_vftable();
	const DWORD dwMemoryVftable = ExeApi::FMemoryStream_vftable();
	const DWORD dwSource = ExeApi::CvZLibStream_Source();
	const DWORD dwZStream = ExeApi::CvZLibStream_ZStream();
	const DWORD dwInBuffer = ExeApi::CvZLibStream_InBuffer();
	const DWORD dwInflating = ExeApi::CvZLibStream_Inflating();
	const DWORD dwReadable = ExeApi::CvZLibStream_Readable();
	const DWORD dwHashInput = ExeApi::CvZLibStream_HashInput();
	if (!dwZLibVftable || !dwMemoryVftable || !dwSource || !dwZStream || !dwInBuffer || !dwInflating || !dwReadable || !dwHashInput)
	{
		CUSTOMLOG("Legacy::SaveReader: save stream symbols not resolved; reading unbuffered");
		return false;
	}

	unsigned char* pObject = reinterpret_cast<unsigned char*>(&m_kSource);
	if (*reinterpret_cast<DWORD*>(pObject) != dwZLibVftable)
	{
		CUSTOMLOG("Legacy::SaveReader: source is not the save stream; reading unbuffered");
		return false;
	}

	FStream_Type* pRaw = *reinterpret_cast<FStream_Type**>(pObject + dwSource);
	if (pRaw == NULL || *reinterpret_cast<DWORD*>(pRaw) != dwMemoryVftable || pObject[dwReadable] == 0)
	{
		CUSTOMLOG("Legacy::SaveReader: save stream not in the expected state (raw %08X vftable %08X, expected %08X, readable %d, hashing %d); reading unbuffered",
			(unsigned int)pRaw, pRaw ? (unsigned int)*reinterpret_cast<DWORD*>(pRaw) : 0u, (unsigned int)dwMemoryVftable,
			(int)pObject[dwReadable], (int)pObject[dwHashInput]);
		return false;
	}

	if (s_pfnInflate == NULL)
	{
		HMODULE hZLib = GetModuleHandleA("zlib1.dll");
		if (hZLib)
		{
			s_pfnInflateInit = reinterpret_cast<InflateInitFn>(GetProcAddress(hZLib, "inflateInit_"));
			s_pfnInflateEnd = reinterpret_cast<InflateEndFn>(GetProcAddress(hZLib, "inflateEnd"));
			if (s_pfnInflateInit && s_pfnInflateEnd)
				s_pfnInflate = reinterpret_cast<InflateFn>(GetProcAddress(hZLib, "inflate"));
		}
		if (s_pfnInflate == NULL)
		{
			CUSTOMLOG("Legacy::SaveReader: zlib1.dll inflate not found; reading unbuffered");
			return false;
		}
	}

	// Loads hash each record as the stream reads it.
	if (pObject[dwHashInput] != 0)
	{
		if (!ExeApi::CvZLibStream_HashContext() || !ExeSymbols::IsResolved(EXE_CvZLibStream_HashUpdate))
		{
			CUSTOMLOG("Legacy::SaveReader: save stream hash not resolved; reading unbuffered");
			return false;
		}
		m_pHashContext = pObject + ExeApi::CvZLibStream_HashContext();
	}

	m_pRaw = pRaw;
	m_pZStream = pObject + dwZStream;
	m_pInBuffer = pObject + dwInBuffer;
	m_pInflating = pObject + dwInflating;

	// As the stream's first read does.
	if (*m_pInflating == 0)
	{
		ZStream& z = *static_cast<ZStream*>(m_pZStream);
		z.zalloc = NULL;
		z.zfree = NULL;
		z.opaque = NULL;
		z.next_in = NULL;
		z.next_out = NULL;
		z.avail_in = 0;
		z.avail_out = 0;
		s_pfnInflateInit(&z, "1.2.3", sizeof(ZStream));
		*m_pInflating = 1;
	}
	return true;
}

// The save stream's read loop (records of [u32 length][deflate data] from the raw stream, inflated with
// Z_SYNC_FLUSH), except that it stops at the end of the raw data instead of asking it for another record.
// A record the stream would refuse (too long, or data inflate rejects) ends it here too: the raw stream is
// put back where that record starts, and read() hands every later read to the stream itself, which then
// refuses it the way it always has.
unsigned int Legacy::SaveReader::inflate(char* pOut, unsigned int uiSize)
{
	ZStream& z = *static_cast<ZStream*>(m_pZStream);
	z.next_out = reinterpret_cast<unsigned char*>(pOut);
	z.avail_out = uiSize;
	while (z.avail_out > 0)
	{
		// The last record is in: only output inflate still holds back can follow.
		bool bLast = false;
		if (z.avail_in == 0)
		{
			if (m_pRaw->GetSizeLeft() == 0)
			{
				bLast = true;
			}
			else
			{
				const unsigned int uiRecordStart = m_pRaw->GetPosition();
				unsigned int uiLength = 0;
				if (m_pRaw->ReadIt(sizeof(uiLength), &uiLength) != sizeof(uiLength) || uiLength > SAVE_RECORD_MAX
					|| m_pRaw->ReadIt(uiLength, m_pInBuffer) != uiLength)
				{
					m_pRaw->SetPosition(uiRecordStart);
					m_bSourceEnded = true;
					break;
				}
				if (m_pHashContext)
					ExeApi::CvZLibStream_HashUpdate(m_pHashContext, m_pInBuffer, uiLength);
				z.next_in = m_pInBuffer;
				z.avail_in = uiLength;
			}
		}

		const unsigned int uiOutBefore = z.avail_out;
		const int iResult = s_pfnInflate(&z, Z_SYNC_FLUSH_);
		if (iResult == Z_STREAM_END_)
		{
			// As the stream does at the end of the deflate data (the game's saves never have one).
			*m_pInflating = 0;
			s_pfnInflateEnd(&z);
			m_bSourceEnded = true;
			break;
		}
		if (bLast)
		{
			if (iResult == Z_OK_ && z.avail_out < uiOutBefore)
				continue;
			m_bSourceEnded = true;
			break;
		}
		if (iResult != Z_OK_)
		{
			m_bSourceEnded = true;
			break;
		}
	}
	return uiSize - z.avail_out;
}

unsigned int Legacy::SaveReader::read(unsigned int byteCount, void* buffer)
{
	char* pDest = static_cast<char*>(buffer);
	unsigned int uiDone = 0;
	while (uiDone < byteCount)
	{
		if (m_uiPos == m_uiEnd)
		{
			// Everything in the save has been read: hand the rest to the stream itself, which then fails
			// as it always has when asked for more than the save holds.
			if (m_bSourceEnded)
				return uiDone + m_kSource.ReadIt(byteCount - uiDone, pDest + uiDone);
			const unsigned int uiLeft = byteCount - uiDone;
			if (uiLeft >= READ_BUFFER_SIZE)
			{
				uiDone += inflate(pDest + uiDone, uiLeft);
			}
			else
			{
				m_uiPos = 0;
				m_uiEnd = inflate(m_pBuffer, READ_BUFFER_SIZE);
			}
			continue;
		}
		const unsigned int uiCopy = std::min(byteCount - uiDone, m_uiEnd - m_uiPos);
		memcpy(pDest + uiDone, m_pBuffer + m_uiPos, uiCopy);
		m_uiPos += uiCopy;
		uiDone += uiCopy;
	}
	return uiDone;
}

bool Legacy::SaveReader::atEnd() const
{
	return m_uiPos == m_uiEnd && m_bSourceEnded;
}
