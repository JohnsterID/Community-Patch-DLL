#pragma once
#ifndef INCLUDED_VP_ENGINE_LOGGING
#define INCLUDED_VP_ENGINE_LOGGING

// DRAFT for review: names are placeholders.
//
// Logging: IEngine::log. A channel is a file name (not a path) in the engine's log folder. The modifier is a level in
// the low byte combined with flags in the higher bits; 0 is a plain message.
//
// Every sequence of calls is valid. The first message to a channel after the engine starts, or after a LOG_CLOSE,
// starts the file anew. LOG_CLOSE on a channel that is not open (never written to, or closed already) does nothing: it
// does not create or empty the file. A channel the engine writes itself as well is never closed by the gamecore's
// flags.

namespace Logging {
	//! The level of a message (the low byte of the modifier)
	enum Level {
		LOG_LEVEL_MESSAGE = 0,
		LOG_LEVEL_DEBUG = 1,
		LOG_LEVEL_WARNING = 2,
		LOG_LEVEL_MASK = 0xFF,
	};

	//! Flags of the modifier
	enum Flags {
		//! The engine puts a timestamp before the message. With or without it, a message of the levels debug and warning
		//! gets "DBG: " or "WRN: " in front, and the engine ends the line if the text does not.
		LOG_TIMESTAMP = 0x100,
		//! The message need not reach the disk right away (a hint for logs that write a lot).
		LOG_DONT_FLUSH = 0x200,
		//! Closes the channel after the message (text may be NULL): the file is complete, the engine frees what it
		//! holds for it, and the next message starts the file anew.
		LOG_CLOSE = 0x400,
	};

	//! C++20 warns about | between two different enums, C++26 forbids it.
	inline int operator|(Level level, Flags flag) { return static_cast<int>(level) | static_cast<int>(flag); }
}

#endif
