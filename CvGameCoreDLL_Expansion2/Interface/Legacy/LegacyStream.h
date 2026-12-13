#pragma once
#ifndef INCLUDED_LEGACY_STREAM
#define INCLUDED_LEGACY_STREAM

// TEMPORARY (interface migration): the inbound calls that save, load or send over the network (the Read and Write
// functions of the ICv* classes) receive the exe's stream, FStream_Type (see LegacyInterfaces.h). The gamecore
// serializes through VpStream, so these calls wrap the exe's stream for their duration.
namespace Legacy
{
	//! A VpStream over the exe's stream. Reads go straight through; writes are collected and passed on in blocks of
	//! 64 KB, because the exe's save stream compresses every write on its own (the gamecore writes a few bytes at a time).
	VpStream* AllocStream(FStream_Type& legacyStream);
	//! Passes on the writes still collected (unless an exception is unwinding), then frees the stream.
	void ReleaseStream(VpStream* stream);

	//! AllocStream and ReleaseStream for the scope of an inbound call.
	class StreamScope
	{
	public:
		explicit StreamScope(FStream_Type& legacyStream) : m_pStream(AllocStream(legacyStream)) {}
		~StreamScope() { ReleaseStream(m_pStream); }

		VpStream& stream() { return *m_pStream; }

	private:
		StreamScope(const StreamScope&);
		StreamScope& operator=(const StreamScope&);

		VpStream* m_pStream;
	};
}

#endif
