#pragma once
#ifndef INCLUDED_LEGACY_SYNC_ARCHIVE
#define INCLUDED_LEGACY_SYNC_ARCHIVE

#include "VpCoreSyncArchive.h"

// The exe handles received sync checks itself, on an FAutoArchive of the object (ICvUnit1::GetSyncArchive etc.): it calls
// compare on every variable the message names, logs those that differ, and then calls loadDelta. To the exe, every
// object has an archive with exactly one variable, whose value is the whole message of the gamecore (ISyncArchive).
//
// The message in the exe's stream, an FAutoArchive delta: the number of variables (1), the index of the variable (0), and
// what the variable writes: the number of bytes, then the bytes.

class FAutoArchive;
class FMemoryStream;

namespace Legacy
{
	//! The exe's view of an object's archive, a member of the object's wrapper (CvDllUnit etc.). Created on first use: most
	//! wrappers never need it. The exe keeps the wrapper until it is done with the archive.
	class SyncArchiveHolder
	{
	public:
		SyncArchiveHolder() : m_pArchive(NULL) {}
		~SyncArchiveHolder();
		FAutoArchive& get(ISyncArchive* pArchive);

	private:
		SyncArchiveHolder(const SyncArchiveHolder&);
		SyncArchiveHolder& operator=(const SyncArchiveHolder&);

		FAutoArchive* m_pArchive;
	};

	//! Writes the gamecore's data as the delta above, for the exe's send*SyncCheck.
	void writeSyncCheck(FMemoryStream& stream, const ConstArray<VpInterface::uint8>& data);
}

#endif
