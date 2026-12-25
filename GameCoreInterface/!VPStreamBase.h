#pragma once
#ifndef INCLUDED_VP_STREAM_BASE
#define INCLUDED_VP_STREAM_BASE

// DRAFT for review.
//
// A stream of bytes, for saves and network messages. Either side can implement it and pass it to the other, which keeps
// the pointer only for the duration of the call. The gamecore puts its serialization on top (its own class VPStream).
//
// Expect many calls of a few bytes each, so an implementation should buffer. One thread at a time.

#include "!VPBasicTypes.h"

struct VPStreamBase {
	//! Reads byteCount bytes into buffer; returns the number read.
	virtual VPInterface::uint32 readBytes(VPInterface::uint32 byteCount, void* buffer) = 0;
	//! Writes byteCount bytes from buffer; returns the number written.
	virtual VPInterface::uint32 writeBytes(VPInterface::uint32 byteCount, const void* buffer) = 0;
	//! True when nothing is left to read.
	virtual bool atEnd() const = 0;
	//! The number of bytes left to read.
	virtual VPInterface::uint32 getSizeLeft() const = 0;
	//! The reader found data that it cannot read (a string longer than the data left). May throw; if it returns, the
	//! value is left empty and reading goes on.
	virtual void raiseError(const char* message) const = 0;
};

#endif
