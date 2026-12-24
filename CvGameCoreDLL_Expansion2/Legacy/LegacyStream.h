#pragma once
#ifndef INCLUDED_LEGACY_STREAM
#define INCLUDED_LEGACY_STREAM

// TEMPORARY (interface migration): the inbound calls that save, load or send over the network (the Read and Write
// functions of the ICv* classes) receive the exe's stream, FStream_Type (see LegacyInterfaces.h). The gamecore
// serializes through VpStream, so these calls wrap the exe's stream for their duration.
namespace Legacy
{
	class SaveReader;

	//! A VpStreamBase over the exe's stream. Reads go straight through, or through pReader if there is one. Writes
	//! are collected and passed on in blocks of 64 KB, because the exe's save stream compresses every write on its own
	//! (the gamecore writes a few bytes at a time).
	VpStreamBase* AllocStream(FStream_Type& legacyStream, SaveReader* pReader = NULL);
	//! Passes on the writes still collected (unless an exception is unwinding), then frees the stream.
	void ReleaseStream(VpStreamBase* stream);

	//! AllocStream and ReleaseStream for the scope of an inbound call, with the gamecore's VpStream on top.
	class StreamScope
	{
	public:
		explicit StreamScope(FStream_Type& legacyStream) : m_pBase(AllocStream(legacyStream)), m_stream(m_pBase) {}
		//! For the calls that load a save: reads through the reader of the running load (LegacySaveReader.h), if any.
		StreamScope(FStream_Type& legacyStream, SaveReader* pReader) : m_pBase(AllocStream(legacyStream, pReader)), m_stream(m_pBase) {}
		~StreamScope() { ReleaseStream(m_pBase); }

		VpStream& stream() { return m_stream; }
		VpStreamBase* base() { return m_pBase; }

	private:
		StreamScope(const StreamScope&);
		StreamScope& operator=(const StreamScope&);

		VpStreamBase* m_pBase;
		VpStream m_stream;
	};
}

#endif
