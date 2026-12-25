#include "CvGameCoreDLLPCH.h"
#include "VpCoreImplementations.h"
#include "VpCoreGameSetup.h"

using VpInterface::int32;

namespace
{
	CvPlayerAI& playerOf(int32 player) { return GET_PLAYER((PlayerTypes)player); }
	CvTeam& teamOf(int32 team) { return GET_TEAM((TeamTypes)team); }

	struct GameSetupImplementation : IGameSetup
	{
		// New game
		virtual void initGame(int32 handicap) { GC.getGame().init((HandicapTypes)handicap); }
		virtual bool initPlayersAndMap() { return GC.getGame().init2(); }
		virtual void laterInitPlayer(int32 player) { playerOf(player).gameStartInit(); }

		// Loaded game
		virtual void readGame(VpStreamBase* stream) { VpStream loadFrom(stream); GC.getGame().Read(loadFrom); }
		virtual void readMap(VpStreamBase* stream) { VpStream loadFrom(stream); GC.getMap().Read(loadFrom); }
		virtual void readTeam(int32 team, VpStreamBase* stream) { VpStream loadFrom(stream); teamOf(team).Read(loadFrom); }
		virtual void readPlayer(int32 player, VpStreamBase* stream)
		{
			VpStream loadFrom(stream);
			playerOf(player).Read(loadFrom);
		}
		virtual void recalculateLandmasses() { GC.getMap().recalculateLandmasses(); }
		virtual void readSupportingClassData(VpStreamBase* stream)
		{
			VpStream loadFrom(stream);
			GC.getGame().ReadSupportingClassData(loadFrom);
		}
		virtual int32 validateMap() { return GC.getMap().Validate(); }
		virtual void initScoreCalculation() { GC.getGame().initScoreCalculation(); }
		virtual void setFinalInitialized(bool finalInitialized) { GC.getGame().setFinalInitialized(finalInitialized); }

		// Start
		virtual void setupPlayerGraphical(int32 player) { playerOf(player).setupGraphical(); }
		virtual void doGameStarted() { GC.getGame().DoGameStarted(); }

		virtual void initMap(int32 width, int32 height, int32 topLatitude, int32 bottomLatitude, bool wrapX, bool wrapY)
		{
			MapInitData kData(width, height, topLatitude, bottomLatitude, wrapX, wrapY);
			GC.getMap().init(&kData);
		}
		virtual void initMapFromPregame() { GC.getMap().init(); }

		// End
		virtual void uninitGame() { GC.getGame().uninit(); }
		virtual void uninitMap() { GC.getMap().uninit(); }
		virtual void uninitTeam(int32 team) { teamOf(team).uninit(); }
		virtual void uninitPlayer(int32 player) { playerOf(player).uninit(); }
	};
}

static GameSetupImplementation s_gameSetup;
IGameSetup* getGameSetupImplementation()
{
	return &s_gameSetup;
}
