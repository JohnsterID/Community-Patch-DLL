#pragma once
#ifndef INCLUDED_LEGACY_STREAM
#define INCLUDED_LEGACY_STREAM

#include "!VpStreamBase.h"

// TEMPORARY (interface migration): the inbound calls that save, load or send over the network (the Read and Write
// functions of the ICv* classes) receive the exe's stream, FirePlace's FDataStream. The
// gamecore serializes through a VpStreamBase, so these calls wrap the exe's stream for their duration.
namespace Legacy
{
	class SaveReader;

	//! A VpStreamBase over the exe's stream. Reads go straight through, or through pReader if there is one. Writes
	//! are collected and passed on in blocks of 64 KB, because the exe's save stream compresses every write on its own
	//! (the gamecore writes a few bytes at a time).
	VpStreamBase* AllocStream(FDataStream& legacyStream, SaveReader* pReader = NULL);
	//! Passes on the writes still collected (unless an exception is unwinding), then frees the stream.
	void ReleaseStream(VpStreamBase* stream);

	//! AllocStream and ReleaseStream for the scope of an inbound call.
	class StreamScope
	{
	public:
		explicit StreamScope(FDataStream& legacyStream) : m_pBase(AllocStream(legacyStream)) {}
		//! For the calls that load a save: reads through the reader of the running load (LegacySaveReader.h), if any.
		StreamScope(FDataStream& legacyStream, SaveReader* pReader) : m_pBase(AllocStream(legacyStream, pReader)) {}
		~StreamScope() { ReleaseStream(m_pBase); }

		VpStreamBase* base() { return m_pBase; }

	private:
		StreamScope(const StreamScope&);
		StreamScope& operator=(const StreamScope&);

		VpStreamBase* m_pBase;
	};
}

#endif
