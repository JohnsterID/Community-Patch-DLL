#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "LegacyRandom.h"
#include "LegacyCore.h"
#include "LegacyLogging.h"

using VpInterface::uint32;
using VpInterface::uint64;

namespace
{
	const uint32 MAX_VALUE = 0xffffffff;
	const char* const LOG_CHANNEL = "RandCalls.csv";
}

namespace Legacy
{
	Random::Random(const std::string& name) : m_name(name)
	{
		m_state.seed = 0;
		m_state.callCount = 0;
		m_state.resetCount = 0;
	}

	void Random::reset(uint64 seed)
	{
		if (seed != m_state.seed)
		{
			if (getGamecore()->getSettings()->randLogging)
			{
				char szOut[1024] = { 0 };
				sprintf_s(szOut, "%s reseeding: old seed seed %I64u, new seed %I64u, reseed count %u, call count %u\n",
					m_name.c_str(), m_state.seed, seed, m_state.resetCount, m_state.callCount);
				legacyLog(LOG_CHANNEL, szOut, 0);
			}
			++m_state.resetCount;
			m_state.seed = seed;
		}
		m_state.callCount = 0;
	}

	uint32 Random::get(uint32 num, const char* log)
	{
		if (!getGamecore()->isUpdateThread() && getGamecore()->isUpdating())
		{
			OutputDebugStringA("Warning: GUI is accessing the synchronous random number generator while the game core is running.");
			ASSERT(false, "Invalid thread access to synchronous RNG");
		}

		if (num < 2)
			return 0;

		++m_state.callCount;
		m_state.seed = 1103515245 * m_state.seed + 12345;
		const uint32 result = (uint32)((((m_state.seed >> 16) & MAX_VALUE) * num) >> 32);

		const CoreSettings& kSettings = *getGamecore()->getSettings();
		if (kSettings.logging && kSettings.randLogging > 0
			&& (pregame()->isGameStarted() || (kSettings.randLogging & RAND_LOGGING_PREGAME_FLAG) != 0))
		{
			char szOut[1024] = { 0 };
			sprintf_s(szOut, "%s, %d, max %u, res %u, seed %I64u, cc %u, rc %u, sync, %s\n", m_name.c_str(),
				game()->getGameTurn(), num, result, m_state.seed, m_state.callCount, m_state.resetCount, log ? log : "Unknown");
			legacyLog(LOG_CHANNEL, szOut, 0);
		}
		return result;
	}

	float Random::getFloat()
	{
		return (float)get(MAX_VALUE) / (float)MAX_VALUE;
	}

	void Random::read(VpStreamBase* stream)
	{
		stream->readBytes(sizeof(m_state.seed), &m_state.seed);
		stream->readBytes(sizeof(m_state.callCount), &m_state.callCount);
		stream->readBytes(sizeof(m_state.resetCount), &m_state.resetCount);
	}

	void Random::write(VpStreamBase* stream) const
	{
		stream->writeBytes(sizeof(m_state.seed), &m_state.seed);
		stream->writeBytes(sizeof(m_state.callCount), &m_state.callCount);
		stream->writeBytes(sizeof(m_state.resetCount), &m_state.resetCount);
	}
}
