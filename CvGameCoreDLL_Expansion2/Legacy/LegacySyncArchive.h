#pragma once
#ifndef INCLUDED_LEGACY_SYNC_ARCHIVE
#define INCLUDED_LEGACY_SYNC_ARCHIVE

// Inbound shim: ICvCity1, ICvPlayer1, ICvPlot1 and ICvUnit1 hand the exe each object's sync archive. The sync vars are
// dropped for now (see CvSerialize.h), so all of them hand out the same empty archive.
class FAutoArchive;

FAutoArchive& legacyEmptySyncArchive();

#endif
