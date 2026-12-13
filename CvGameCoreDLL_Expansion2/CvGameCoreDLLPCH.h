/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//!	 \file		CvGameCoreDLLPCH.h
//!  \brief     Precompiled header for GameCore DLL.
//!
//!		This includes all common header files and defines used by GameCore.
//!
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#pragma once
#ifndef CVGAMECOREDLLPCH_H
#define CVGAMECOREDLLPCH_H

// First: it configures the runtime (_SECURE_SCL), which must precede every runtime header
#include "Interface/VpRuntime.h"

#include <assert.h>

/// Displays a platform specific assertion related dialogue.
/// 
/// This is compiled to a no-op when `NDEBUG` is defined.
#ifndef NDEBUG
#if defined(_WIN32)
#define ASSERT_DIALOGUE(msg) _wassert(_CRT_WIDE(msg), _CRT_WIDE(__FILE__), __LINE__)
#else
#define ASSERT_DIALOGUE(msg) assert(!msg)
#endif // defined(_WIN32)
#else
#define ASSERT_DIALOGUE(msg) ((void)0)
#endif // NDEBUG

#if defined(__clang__)
#define CLOSED_ENUM __attribute__((enum_extensibility(closed)))
#define OPEN_ENUM __attribute__((enum_extensibility(open)))
#define FLAG_ENUM __attribute__((flag_enum))
#define BUILTIN_UNREACHABLE() __builtin_unreachable()
#define BUILTIN_TRAP() __builtin_trap()
#define BUILTIN_ASSUME(expr) __builtin_assume(expr)
#elif defined(_MSC_VER)
#include <intrin.h>
#define CLOSED_ENUM
#define OPEN_ENUM
#define FLAG_ENUM
#define BUILTIN_UNREACHABLE() __assume(0)
#define BUILTIN_TRAP() do { __ud2(); __assume(0); } while(0)
#define BUILTIN_ASSUME(expr) __assume(expr)
#else
#error Unrecognized compiler
#endif // defined(__clang__)

#if __cplusplus >= 201103L
#define ENUM_META_VALUE [[maybe_unused]]
#else
#define ENUM_META_VALUE
#endif // __cplusplus >= 201103L

#if __cplusplus >= 201703L
#define NODISCARD [[nodiscard]]
#else
#define NODISCARD
#endif // __cplusplus >= 201703L

/// Similar to `ASSERT` but with the option to disable the runtime overhead by defining `STRONG_ASSUMPTIONS`.
/// 
/// When `STRONG_ASSUMPTIONS` is defined, instead of trapping when the expression is `false`, the compiler is
/// instructed to assume that the given expression will _always_ be `true`. This means that depending on the
/// compiler configuration the expression may be elided so the side-effects of the expression should **never**
/// be depended upon. Additionally this means that programs where the assumption is not always `true` will be
/// ill-formed when `STRONG_ASSUMPTIONS` is defined. For this reason it's often far more desirable to use
/// `ASSERT` unless there is a considerable cost to evaluating the expression.
#ifdef STRONG_ASSUMPTIONS
#define ASSUME(expr) BUILTIN_ASSUME(expr)
#else
#define ASSUME(expr) ASSERT(expr)
#endif // STRONG_ASSUMPTIONS


/// Similar to `ASSERT`, calling PRECONDITION with an expression that is `false` will cause the game to crash.
// Depending on the project settings (see `CVASSERT_ENABLE` in CvAssert.h) a message dialog may be shown in both debug and release configurations.

#define PRECONDITION(expr, ...) if (!(expr)) {CvPreconditionFailedFormat(#expr, __FILE__, __LINE__, __VA_ARGS__);}
/// Indicates that some location is unreachable.
///
/// Reaching this location during execution will result in the program trapping.
/// 
/// This is similar to `ASSERT` its primary purpose is to trap when the program is entered but it does not require
/// that a conditional expression be provided and can more clearly represent what was meant when a code author
/// placed it at a location. This makes it primarily useful as a statement within a `switch` `case` or `else` branch
/// when it can be assumed that the location is unreachable.
/// 
#define UNREACHABLE() PRECONDITION(false, "UNREACHABLE")

/// Similar to `UNREACHABLE` but with the option to disable the runtime overhead by defining `STRONG_ASSUMPTIONS`.
///
/// When `STRONG_ASSUMPTIONS` is defined, instead of trapping when this location is reached, the compiler is
/// instructed to assume that this location will _never_ be reached. This means that depending on the compiler
/// configuration any state that would lead to this location being reached may be assumed to be impossible.
/// Additionally this means that programs where this location is actually reachable will be ill-formed when
/// `STRONG_ASSUMPTIONS` is defined. For this reason it's often far more desirable to use `UNREACHABLE` unless
/// there is a considerable performance benefit to hinting that this location is unreachable.
#ifdef STRONG_ASSUMPTIONS
#define UNREACHABLE_UNCHECKED() BUILTIN_UNREACHABLE()
#else
#define UNREACHABLE_UNCHECKED() UNREACHABLE PRECONDITION(false, "UNREACHABLE_UNCHECKED")
#endif // STRONG_ASSUMPTIONS

// Silences warnings about an unused variable.
#define UNUSED_VARIABLE(x) ((void)(x))

// Similar to UNUSED_VARIABLE, but implies that the variable IS used in debug builds.
#define DEBUG_VARIABLE(x) UNUSED_VARIABLE(x)

#include "CvGameCoreDLLUtil_Win32Headers.h"
#include <MMSystem.h>

#include <algorithm>
#include <vector>
#include <list>
#include <math.h>
#include <tchar.h>
#include <assert.h>
#include <map>
#define _SILENCE_STDEXT_HASH_DEPRECATION_WARNINGS
#include <hash_map>
#include <limits>
#include <unordered_set>

#define DllExport   __declspec( dllexport )

typedef unsigned char    byte;
typedef unsigned int     uint;
typedef wchar_t          wchar;

#define LIMIT_RANGE(low, value, high) value = ((value) < (low) ? (low) : ((value) > (high) ? (high) : (value)));
#define M_PI       3.14159265358979323846
#define fM_PI		3.141592654f		//!< Pi (float)

#define STDEXT stdext
#define MAX(a, b) std::max(a, b)
#define MIN(a, b) std::min(a, b)

#if !defined(FINAL_RELEASE) || defined(VPDEBUG)
#define AI_PERF_LOGGING
#define AI_PERF(perfFileName, baseStringName) cvStopWatch kPerfTimer(baseStringName, perfFileName, FILogFile::kDontTimeStamp, !GC.getAIPerfLogging(), true)
#define AI_PERF_FORMAT(perfFileName, FormatValue) CvString szPerfString; szPerfString.Format##FormatValue; cvStopWatch kPerfTimer(szPerfString, perfFileName, FILogFile::kDontTimeStamp, !GC.getAIPerfLogging(), true)
#define AI_PERF_FORMAT_NESTED(perfFileName, FormatValue) CvString szPerfString2; szPerfString2.Format##FormatValue; cvStopWatch kPerfTimer2(szPerfString2, perfFileName, FILogFile::kDontTimeStamp, !GC.getAIPerfLogging(), true)
#else
#define AI_PERF(perfFileName, baseStringName) ((void)0)
#define AI_PERF_FORMAT(perfFileName, FormatValue) ((void)0)
#define AI_PERF_FORMAT_NESTED(perfFileName, FormatValue) ((void)0)
#endif

// Ensure clang throws errors regarding improper `NULL` usage.
#if __cplusplus >= 201103L
#ifdef NULL
#undef NULL
#endif // NULL
#define NULL nullptr
#endif // __cplusplus >= 201103L

#include "Interface/VpLogging.h"
// Still used by the gamecore (CvWeightedVector, and the memory pool tags of FNEW and CvEnums.h); came with FDataStream.h
#include <FireWorks/FFastVector.h>
#include "Interface/VpStream.h"

#include "TContainer.h"
#include "CustomMods.h"
#include "HHMods.h"

// Standard headers that came with the legacy CvGameDatabase.h, which the gamecore relies on
#include <fstream>
#include <list>
#include <string>
#include <unordered_map>
#include <hash_map>
#include "Interface/VpDatabase.h"
// What the legacy CvGameCoreDLLUtil.h provided
#include <limits>
#include "CvDLLUtilDefines.h"
#include "CvEnums.h"
#include "Utils/CvAssert.h"
#include "Utils/CvString.h"
#include "CvStructs.h"
#include "Interface/MigrationWorkarounds.h"
#include "CvDefines.h"
#include "CvGameCoreEnums.h"
#include "Utils/CvEnumSerialization.h"
#include "CvGameCoreStructs.h"
#include "Interface/Legacy/LegacyInterfaces.h"
#include "Lua/CvLuaSupport.h"

#include "CvPlayerAI.h"
#include "CvTreasury.h"
#include "CvMap.h"
#include "CvSiteEvaluationClasses.h"
#include "CvPlot.h"
#include "CvTacticalAnalysisMap.h"
#include "CvTacticalAI.h"
#include "CvHomelandAI.h"
#include "CvUnit.h"
#include "CvGlobals.h"
#include "CvCity.h"
#include "CvPlotInfo.h"
#include "CvGreatPersonInfo.h"
#include "CvInfos.h"
#include "CvTeam.h"
#include "CvRandom.h"
#include "CvArea.h"
#include "CvDealClasses.h"
#include "CvCityAI.h"
#include "CvFlavorManager.h"
#include "CvTechClasses.h"
#include "CvPolicyClasses.h"
#include "CvBuildingClasses.h"
#include "CvUnitClasses.h"
#include "CvProjectClasses.h"
#include "CvPromotionClasses.h"
#include "CvImprovementClasses.h"
#include "CvEmphasisClasses.h"
#include "CvTraitClasses.h"
#include "CvBeliefClasses.h"
#include "CvReligionClasses.h"
#include "CvEspionageClasses.h"
#include "CvTradeClasses.h"
#include "CvVotingClasses.h"
#include "CvCultureClasses.h"
#include "CvNotificationClasses.h"
#include "CvBuildingProductionAI.h"
#include "CvUnitProductionAI.h"
#include "CvProjectProductionAI.h"
#include "CvProcessProductionAI.h"
#include "CvCityStrategyAI.h"
#include "CvCityCitizens.h"
#include "CvGame.h"
#include "CvAStar.h"
#include "CvBuilderTaskingAI.h"
#include "CvNotifications.h"
#include "CvEventLog.h"
#include "CvCityConnections.h"
#include "CvAdvisorCounsel.h"
#include "CvAdvisorRecommender.h"
#include "CvAchievementInfo.h"
#include "CvCorporationClasses.h"
#include "CvContractClasses.h"

#endif	// CVGAMECOREDLLPCH_H
