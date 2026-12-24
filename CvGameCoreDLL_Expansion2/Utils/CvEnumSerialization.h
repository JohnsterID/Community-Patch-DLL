#pragma once
#ifndef INCLUDED_CV_ENUM_SERIALIZATION_H
#define INCLUDED_CV_ENUM_SERIALIZATION_H

// The gamecore's copy of the legacy CvEnumSerialization.h (CvGameCoreDLLUtil), whose operators the legacy library
// implemented. Defines the legacy include guard too, so an include of the legacy header after this one does nothing.
#ifdef INCLUDED_CvEnumSerialization_H
#error "The legacy CvEnumSerialization.h was included before the gamecore's copy."
#endif
#define INCLUDED_CvEnumSerialization_H

// Stream operators of the engine's enums, with the library's format: the value as int32, except GameTypes, which is
// one byte (read back sign-extended).
// AITacticalMove and AIHomelandMove are only declared: the library lacks them, CvGameCoreEnumSerialization.cpp defines them.
#define CV_ENUM_SERIALIZATION_INT(EnumType) \
	inline VpStream& operator<<(VpStream& saveTo, const EnumType& readFrom) \
	{ \
		saveTo << static_cast<int>(readFrom); \
		return saveTo; \
	} \
	inline VpStream& operator>>(VpStream& loadFrom, EnumType& writeTo) \
	{ \
		int iValue = 0; \
		loadFrom >> iValue; \
		writeTo = static_cast<EnumType>(iValue); \
		return loadFrom; \
	}

#define CV_ENUM_SERIALIZATION_CHAR(EnumType) \
	inline VpStream& operator<<(VpStream& saveTo, const EnumType& readFrom) \
	{ \
		saveTo << static_cast<char>(readFrom); \
		return saveTo; \
	} \
	inline VpStream& operator>>(VpStream& loadFrom, EnumType& writeTo) \
	{ \
		char cValue = 0; \
		loadFrom >> cValue; \
		writeTo = static_cast<EnumType>(cValue); \
		return loadFrom; \
	}

CV_ENUM_SERIALIZATION_INT(UnitCombatTypes) // was in the legacy CvEnums.h
CV_ENUM_SERIALIZATION_INT(PlayerColorTypes)
CV_ENUM_SERIALIZATION_INT(PlayerOptionTypes)
CV_ENUM_SERIALIZATION_INT(ClimateTypes)
CV_ENUM_SERIALIZATION_INT(SeaLevelTypes)
CV_ENUM_SERIALIZATION_INT(WorldSizeTypes)
CV_ENUM_SERIALIZATION_INT(HandicapTypes)
CV_ENUM_SERIALIZATION_INT(GameSpeedTypes)
CV_ENUM_SERIALIZATION_INT(TurnTimerTypes)
CV_ENUM_SERIALIZATION_INT(EraTypes)
CV_ENUM_SERIALIZATION_INT(CivilizationTypes)
CV_ENUM_SERIALIZATION_INT(LeaderHeadTypes)
CV_ENUM_SERIALIZATION_INT(ChatTargetTypes)
CV_ENUM_SERIALIZATION_INT(TeamTypes)
CV_ENUM_SERIALIZATION_INT(PlayerTypes)
CV_ENUM_SERIALIZATION_INT(ReligionTypes)
CV_ENUM_SERIALIZATION_INT(PlayerVoteTypes)
CV_ENUM_SERIALIZATION_INT(OrderTypes)
CV_ENUM_SERIALIZATION_INT(TaskTypes)
CV_ENUM_SERIALIZATION_INT(CalendarTypes)
CV_ENUM_SERIALIZATION_INT(MissionTypes)
CV_ENUM_SERIALIZATION_INT(CommandTypes)
CV_ENUM_SERIALIZATION_INT(TechTypes)
CV_ENUM_SERIALIZATION_INT(PolicyTypes)
CV_ENUM_SERIALIZATION_INT(NetContactTypes)
CV_ENUM_SERIALIZATION_INT(SaveGameTypes)
CV_ENUM_SERIALIZATION_CHAR(GameTypes)
CV_ENUM_SERIALIZATION_INT(GameMapTypes)
CV_ENUM_SERIALIZATION_INT(GameMode)
CV_ENUM_SERIALIZATION_INT(SlotClaim)
CV_ENUM_SERIALIZATION_INT(SlotStatus)
CV_ENUM_SERIALIZATION_INT(CivLoginStates)
CV_ENUM_SERIALIZATION_INT(VersionTypes)
CV_ENUM_SERIALIZATION_INT(BandwidthType)
CV_ENUM_SERIALIZATION_INT(VictoryTypes)
CV_ENUM_SERIALIZATION_INT(SmallAwardTypes)
CV_ENUM_SERIALIZATION_INT(AdvancedStartActionTypes)
CV_ENUM_SERIALIZATION_INT(UnitAITypes)
CV_ENUM_SERIALIZATION_INT(VoteSourceTypes)
CV_ENUM_SERIALIZATION_INT(VoteTypes)
CV_ENUM_SERIALIZATION_INT(BuildingClassTypes)
CV_ENUM_SERIALIZATION_INT(ColorTypes)
CV_ENUM_SERIALIZATION_INT(InterfaceMessageTypes)
CV_ENUM_SERIALIZATION_INT(DirectionTypes)
CV_ENUM_SERIALIZATION_INT(UnitTypes)
CV_ENUM_SERIALIZATION_INT(BuildingTypes)
CV_ENUM_SERIALIZATION_INT(ReplayMessageTypes)
CV_ENUM_SERIALIZATION_INT(ResourceTypes)
CV_ENUM_SERIALIZATION_INT(MissionAITypes)
CV_ENUM_SERIALIZATION_INT(ActivityTypes)
CV_ENUM_SERIALIZATION_INT(AutomateTypes)
CV_ENUM_SERIALIZATION_INT(GameOptionTypes)
CV_ENUM_SERIALIZATION_INT(ButtonPopupTypes)
CV_ENUM_SERIALIZATION_INT(UnitClassTypes)
CV_ENUM_SERIALIZATION_INT(MinorCivTypes)
CV_ENUM_SERIALIZATION_INT(ArtStyleTypes)
CV_ENUM_SERIALIZATION_INT(DiploCommentTypes)
CV_ENUM_SERIALIZATION_INT(GameStateTypes)
CV_ENUM_SERIALIZATION_INT(BuildTypes)
CV_ENUM_SERIALIZATION_INT(CultureLevelTypes)
VpStream& operator<<(VpStream& saveTo, const AITacticalMove& readFrom);
VpStream& operator>>(VpStream& loadFrom, AITacticalMove& writeTo);
VpStream& operator<<(VpStream& saveTo, const AIHomelandMove& readFrom);
VpStream& operator>>(VpStream& loadFrom, AIHomelandMove& writeTo);
CV_ENUM_SERIALIZATION_INT(CitySpecializationTypes)
CV_ENUM_SERIALIZATION_INT(InvisibleTypes)
CV_ENUM_SERIALIZATION_INT(PolicyBranchTypes)
CV_ENUM_SERIALIZATION_INT(EndTurnBlockingTypes)
CV_ENUM_SERIALIZATION_INT(NotificationTypes)
CV_ENUM_SERIALIZATION_INT(FromUIDiploEventTypes)
CV_ENUM_SERIALIZATION_INT(RouteTypes)
CV_ENUM_SERIALIZATION_INT(ImprovementTypes)
CV_ENUM_SERIALIZATION_INT(CityAIFocusTypes)
CV_ENUM_SERIALIZATION_INT(GreatPeopleDirectiveTypes)
CV_ENUM_SERIALIZATION_INT(DiploUIStateTypes)
CV_ENUM_SERIALIZATION_INT(LeaderheadAnimationTypes)
CV_ENUM_SERIALIZATION_INT(GameExecutableTypes)
CV_ENUM_SERIALIZATION_INT(BeliefTypes)
CV_ENUM_SERIALIZATION_INT(StorageLocation)
CV_ENUM_SERIALIZATION_INT(LeagueTypes)
CV_ENUM_SERIALIZATION_INT(LeagueSpecialSessionTypes)
CV_ENUM_SERIALIZATION_INT(LeagueNameTypes)
CV_ENUM_SERIALIZATION_INT(LeagueProjectTypes)
CV_ENUM_SERIALIZATION_INT(ResolutionTypes)
CV_ENUM_SERIALIZATION_INT(ResolutionDecisionTypes)

#undef CV_ENUM_SERIALIZATION_INT
#undef CV_ENUM_SERIALIZATION_CHAR

#endif
