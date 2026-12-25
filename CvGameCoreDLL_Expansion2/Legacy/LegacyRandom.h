#pragma once
#ifndef INCLUDED_LEGACY_RANDOM
#define INCLUDED_LEGACY_RANDOM

#include <string>
#include "!VpStreamBase.h"
#include "VpCoreNetwork.h"

namespace Legacy
{
	//! A random number generator for the exe (ICvRandom1), with the same numbers and the same saved form as the
	//! gamecore's CvRandom. The exe's own generators live here; the game's is reached by its state (SyncRandomState).
	class Random
	{
	public:
		explicit Random(const std::string& name);

		//! Starts over with a seed.
		void reset(VpInterface::uint64 seed);
		//! 0 to num - 1
		VpInterface::uint32 get(VpInterface::uint32 num, const char* log = NULL);
		//! 0 to 1
		float getFloat();

		const SyncRandomState& getState() const { return m_state; }
		void setState(const SyncRandomState& state) { m_state = state; }

		void read(VpStreamBase* stream);
		void write(VpStreamBase* stream) const;

	private:
		Random(const Random&);
		Random& operator=(const Random&);

		std::string m_name; // for the log
		SyncRandomState m_state;
	};
}

#endif
