#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
#include "LegacyExe.h"
#include "LegacyServices.h"

using VpInterface::int32;

namespace
{
	struct LegacySession : IEngineSession
	{
		// Turn processing
		void doTurn() { Legacy::exe()->DoTurn(); }
		bool canAdvanceTurn() { return Legacy::exe()->CanAdvanceTurn(); }
		float getSecsPerTurn() { return Legacy::exe()->getSecsPerTurn(); }
		int32 getTurnsPerMinute() { return Legacy::exe()->getTurnsPerMinute(); }
		void publishNewGameTurn(int32 gameTurn) { Legacy::exe()->PublishNewGameTurn(gameTurn); }
		void publishActivePlayer(int32 player, int32 oldPlayer) { Legacy::exe()->PublishActivePlayer((PlayerTypes)player, (PlayerTypes)oldPlayer); }
		bool getAutorun() { return Legacy::exe()->GetAutorun(); }

		// Turn completion
		void sendTurnComplete() { Legacy::exe()->sendTurnComplete(); }
		bool sendTurnUnready() { return Legacy::exe()->sendTurnUnready(); }
		void sendAutoMoves() { Legacy::exe()->sendAutoMoves(); }
		bool hasSentTurnComplete() { return Legacy::exe()->HasSentTurnComplete(); }
		bool hasReceivedTurnComplete(int32 player) { return Legacy::exe()->HasReceivedTurnComplete((PlayerTypes)player); }
		bool hasReceivedTurnAllComplete(int32 player) { return Legacy::exe()->HasReceivedTurnAllComplete((PlayerTypes)player); }
		bool hasReceivedTurnAllCompleteFromAllPlayers() { return Legacy::exe()->HasReceivedTurnAllCompleteFromAllPlayers(); }

		// AI turn processing
		void sendPlayerInitialAIProcessed() { Legacy::exe()->sendPlayerInitialAIProcessed(); }
		bool allAICivsProcessedThisTurn() { return Legacy::exe()->allAICivsProcessedThisTurn(); }
		void sendAICivsProcessed() { Legacy::exe()->SendAICivsProcessed(); }

		// Reminders
		void sendTurnReminder(int32 toPlayer) { Legacy::exe()->sendTurnReminder((PlayerTypes)toPlayer); }
		void flushTurnReminders() { Legacy::exe()->FlushTurnReminders(); }
		void sendPbemTurn(int32 player) { Legacy::exe()->sendPbemTurn((PlayerTypes)player); }

		// Map
		void doMapSetup(int32 plotCount) { Legacy::exe()->DoMapSetup(plotCount); }

		// Saving and loading. The legacy engine keeps the loaded flag on its user interface.
		bool isLoadedGame() { return Legacy::exeUI()->IsLoadedGame(); }
		void saveGame(int32 saveGameType) { Legacy::exe()->SaveGame((SaveGameTypes)saveGameType); }
		void loadGame() { Legacy::exe()->LoadGame(); }
		void autoSave(bool initial, bool postTurn) { Legacy::exe()->AutoSave(initial, postTurn); }
		void quickSave() { Legacy::exe()->QuickSave(); }
		void quickLoad() { Legacy::exe()->QuickLoad(); }
		bool saveReplay() { return Legacy::exe()->saveReplay(); }
		void restartGame() { Legacy::exe()->RestartGame(); }
	};
}

IEngineSession* legacySession()
{
	static LegacySession s_session; // function-local: constructed on the first query, also during static init
	return &s_session;
}
