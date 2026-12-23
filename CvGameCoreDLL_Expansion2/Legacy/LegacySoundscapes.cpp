#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "Legacy/LegacyExe.h"
#include "Legacy/LegacySoundscapes.h"

namespace
{
	std::vector<int> s_soundscapes[Legacy::NUM_SOUNDSCAPE_TABLES];
	const char* const s_tables[Legacy::NUM_SOUNDSCAPE_TABLES] = { "Terrains", "Features", "Improvements" };
}

namespace Legacy
{
	void cacheSoundscapes()
	{
		for (int i = 0; i < NUM_SOUNDSCAPE_TABLES; ++i)
		{
			std::vector<int>& ids = s_soundscapes[i];
			ids.clear();
			Database::Results kResults("ID, WorldSoundscapeAudioScript");
			if (!DB.SelectAll(kResults, s_tables[i]))
				continue;
			while (kResults.Step())
			{
				const int id = kResults.GetInt(0);
				const char* szScript = kResults.GetText(1);
				if (id < 0 || szScript == NULL)
					continue;
				if ((size_t)id >= ids.size())
					ids.resize(id + 1, -1);
				ids[id] = exe()->GetAudioTagIndex(szScript, AUDIOTAG_SOUNDSCAPE);
			}
		}
	}

	int soundscape(SoundscapeTable table, int id)
	{
		const std::vector<int>& ids = s_soundscapes[table];
		return id >= 0 && (size_t)id < ids.size() ? ids[id] : -1;
	}
}
