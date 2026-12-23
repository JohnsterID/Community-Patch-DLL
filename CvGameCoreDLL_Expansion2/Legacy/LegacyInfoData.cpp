#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "Legacy/LegacyExe.h"
#include "Legacy/LegacyInfoData.h"

namespace
{
	std::vector<int> s_soundscapes[Legacy::NUM_SOUNDSCAPE_TABLES];
	const char* const s_tables[Legacy::NUM_SOUNDSCAPE_TABLES] = { "Terrains", "Features", "Improvements" };

	std::vector<CvColorA> s_colors;

	const int NUM_MOVE_RATES = 12;
	struct MoveRates
	{
		UnitMoveRate rates[NUM_MOVE_RATES];
	};
	std::vector<MoveRates> s_moveRates; // by unit type

	void cacheSoundscapes()
	{
		for (int i = 0; i < Legacy::NUM_SOUNDSCAPE_TABLES; ++i)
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
				ids[id] = Legacy::exe()->GetAudioTagIndex(szScript, AUDIOTAG_SOUNDSCAPE);
			}
		}
	}

	void cacheColors()
	{
		s_colors.clear();
		Database::Results kResults("ID, Red, Green, Blue, Alpha");
		if (!DB.SelectAll(kResults, "Colors"))
			return;
		while (kResults.Step())
		{
			const int id = kResults.GetInt(0);
			if (id < 0)
				continue;
			if ((size_t)id >= s_colors.size())
				s_colors.resize(id + 1);
			s_colors[id] = CvColorA(kResults.GetFloat(1), kResults.GetFloat(2), kResults.GetFloat(3), kResults.GetFloat(4));
		}
	}

	void cacheMoveRates()
	{
		s_moveRates.clear();
		Database::Results kResults;
		if (!DB.Execute(kResults,
			"SELECT Units.ID, NumHexes, TotalTime, EaseIn, EaseOut, IndividualOffset, RowOffset, CurveRoll, PathSubdivision "
			"FROM Units INNER JOIN MovementRates ON MovementRates.Type = Units.MoveRate ORDER BY Units.ID, NumHexes"))
			return;
		while (kResults.Step())
		{
			const int id = kResults.GetInt(0);
			const int index = kResults.GetInt(1) - 1;
			if (id < 0 || index < 0 || index >= NUM_MOVE_RATES)
				continue;
			if ((size_t)id >= s_moveRates.size())
				s_moveRates.resize(id + 1);
			UnitMoveRate& rate = s_moveRates[id].rates[index];
			rate.m_fTotalMoveRate = kResults.GetFloat(2);
			rate.m_fEaseIn = kResults.GetFloat(3);
			rate.m_fEaseOut = kResults.GetFloat(4);
			rate.m_fIndividualOffset = kResults.GetFloat(5);
			rate.m_fRowOffset = kResults.GetFloat(6);
			rate.m_fCurveRoll = kResults.GetFloat(7);
			rate.m_iPathSubdivision = kResults.GetInt(8);
		}
	}
}

namespace Legacy
{
	void cacheInfoData()
	{
		cacheSoundscapes();
		cacheColors();
		cacheMoveRates();
	}

	int soundscape(SoundscapeTable table, int id)
	{
		const std::vector<int>& ids = s_soundscapes[table];
		return id >= 0 && (size_t)id < ids.size() ? ids[id] : -1;
	}

	const CvColorA& color(int id)
	{
		static const CvColorA s_none;
		return id >= 0 && (size_t)id < s_colors.size() ? s_colors[id] : s_none;
	}

	UnitMoveRate moveRate(int unitType, int numHexes)
	{
		if (unitType < 0 || (size_t)unitType >= s_moveRates.size())
			return UnitMoveRate();
		return s_moveRates[unitType].rates[std::max(0, std::min(numHexes, NUM_MOVE_RATES - 1))];
	}
}
