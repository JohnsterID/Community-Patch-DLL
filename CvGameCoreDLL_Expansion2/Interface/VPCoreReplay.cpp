#include "CvGameCoreDLLPCH.h"
#include "!VPScripting.h"
#include "VPCoreImplementations.h"
#include "CvReplayInfo.h"
#include "CvReplayMessage.h"

// IScriptApi::readReplay. The results and their columns are described there.

namespace
{
	void pushReplay(ScriptCall* call, const CvReplayInfo& replay)
	{
		ScriptCall::Record record = call->pushCreateRecord();
		record.setField("MapScriptName", replay.getMapScriptName().c_str());
		record.setField("ActivePlayer", replay.getActivePlayer());
		record.setField("WorldSize", replay.getWorldSize());
		record.setField("Climate", replay.getClimate());
		record.setField("SeaLevel", replay.getSeaLevel());
		record.setField("Era", replay.getEra());
		record.setField("GameSpeed", replay.getGameSpeed());
		record.setField("VictoryType", replay.getVictoryType());
		record.setField("GameType", replay.getGameType());
		record.setField("InitialTurn", replay.getInitialTurn());
		record.setField("FinalTurn", replay.getFinalTurn());
		record.setField("StartYear", replay.getStartYear());
		record.setField("FinalDate", replay.getFinalDate());
		record.setField("Calendar", replay.getCalendar());
		record.setField("NormalizedScore", replay.getNormalizedScore());
		record.setField("MapHeight", replay.getMapHeight());
		record.setField("MapWidth", replay.getMapWidth());
	}

	void pushPlayers(ScriptCall* call, const CvReplayInfo& replay)
	{
		static const char* const COLUMNS[] = { "Civilization", "Leader", "PlayerColor", "Difficulty", "LeaderName",
			"CivDescription", "CivShortDescription", "CivAdjective" };
		ScriptCall::Table<8> players = call->pushCreateTable(COLUMNS, replay.getNumPlayers());
		for (int i = 0; i < replay.getNumPlayers(); ++i)
		{
			players.beginNextRow();
			players.set<0>(replay.getPlayerCivilization(i));
			players.set<1>(replay.getPlayerLeader(i));
			players.set<2>(replay.getPlayerColor(i));
			players.set<3>(replay.getPlayerDifficulty(i));
			players.set<4>(replay.getPlayerLeaderName(i));
			players.set<5>(replay.getPlayerCivDescription(i));
			players.set<6>(replay.getPlayerShortCivDescription(i));
			players.set<7>(replay.getPlayerCivAdjective(i));
		}
	}

	void pushScores(ScriptCall* call, const CvReplayInfo& replay)
	{
		static const char* const COLUMNS[] = { "Player", "Turn", "DataSet", "Value" };
		ScriptCall::Table<4> scores = call->pushCreateTable(COLUMNS);

		// The names are the same in many rows: one string each
		std::vector<ScriptValue> dataSets;
		for (unsigned int i = 0; i < replay.getNumPlayerDataSets(); ++i)
			dataSets.push_back(call->string(replay.getPlayerDataSetName(i)));

		for (int player = 0; player < replay.getNumPlayers(); ++player)
		{
			for (int turn = replay.getInitialTurn(); turn <= replay.getFinalTurn(); ++turn)
			{
				for (size_t i = 0; i < dataSets.size(); ++i)
				{
					int value = 0;
					if (!replay.getPlayerDataSetValue(player, i, turn, value))
						continue;
					scores.beginNextRow();
					scores.set<0>(player + 1);
					scores.set<1>(turn);
					scores.set<2>(dataSets[i]);
					scores.set<3>(value);
				}
			}
		}
	}

	void pushMessages(ScriptCall* call, const CvReplayInfo& replay)
	{
		static const char* const COLUMNS[] = { "Turn", "Type", "Player", "Text" };
		static const char* const PLOT_COLUMNS[] = { "Message", "X", "Y" };
		const int count = (int)replay.getNumReplayMessages();
		ScriptCall::Table<4> messages = call->pushCreateTable(COLUMNS, count);
		ScriptCall::Table<3> plots = call->pushCreateTable(PLOT_COLUMNS);
		for (int i = 0; i < count; ++i)
		{
			const CvReplayMessage& message = *replay.getReplayMessage(i);
			const int player = message.getPlayer();
			messages.beginNextRow();
			messages.set<0>(message.getTurn());
			messages.set<1>(message.getType());
			messages.set<2>(player > -1 ? player + 1 : player);
			messages.set<3>(message.getText().c_str());

			int x = 0;
			int y = 0;
			for (unsigned int plot = 0; message.getPlot(plot, x, y); ++plot)
			{
				plots.beginNextRow();
				plots.set<0>(i + 1);
				plots.set<1>(x);
				plots.set<2>(y);
			}
		}
	}

	void pushPlots(ScriptCall* call, const CvReplayInfo& replay)
	{
		static const char* const COLUMNS[] = { "Plot", "Turn", "PlotType", "TerrainType", "FeatureType", "NEOfRiver",
			"WOfRiver", "NWOfRiver" };
		ScriptCall::Table<8> plots = call->pushCreateTable(COLUMNS);
		for (int y = 0; y < replay.getMapHeight(); ++y)
		{
			for (int x = 0; x < replay.getMapWidth(); ++x)
			{
				for (int turn = replay.getInitialTurn(); turn <= replay.getFinalTurn(); ++turn)
				{
					CvReplayInfo::PlotState state;
					if (!replay.getPlotState(x, y, turn, state))
						continue;
					plots.beginNextRow();
					plots.set<0>(y * replay.getMapWidth() + x + 1);
					plots.set<1>(turn);
					plots.set<2>(state.m_ePlotType);
					plots.set<3>(state.m_eTerrain);
					plots.set<4>(state.m_eFeature);
					plots.set<5>(state.m_bNEOfRiver ? 1 : 0);
					plots.set<6>(state.m_bWOfRiver ? 1 : 0);
					plots.set<7>(state.m_bNWOfRiver ? 1 : 0);
				}
			}
		}
	}
}

VPInterface::int32 readReplay(ScriptCall* call, VPStreamBase* stream)
{
	try
	{
		CvReplayInfo replay;
		VPStream loadFrom(stream);
		if (!replay.read(loadFrom))
		{
			call->setError("The replay could not be read");
			return 1;
		}
		pushReplay(call, replay);
		pushPlayers(call, replay);
		pushScores(call, replay);
		pushMessages(call, replay);
		pushPlots(call, replay);
		return 0;
	}
	catch (std::exception& e)
	{
		call->setError(e.what());
	}
	catch (...)
	{
		call->setError("A C++ exception was raised while reading a replay");
	}
	return 1;
}
