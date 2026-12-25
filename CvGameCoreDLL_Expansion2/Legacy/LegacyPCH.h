#pragma once
#ifndef INCLUDED_LEGACY_PCH
#define INCLUDED_LEGACY_PCH

// The precompiled header of the bridge. The bridge is built from the legacy headers and GamecoreInterface/ alone: no
// header of the gamecore is on its include path. It stays C++03, on the VC9 runtime of the exe.

//------------------------------------------------------------------------------
// C++ runtime configuration: before every runtime header. These settings change the layout of the STL types, some of
// which the exe passes. They are those of the exe and the legacy libraries.
//------------------------------------------------------------------------------
#if !defined(_SECURE_SCL)
#define _SECURE_SCL 0
#endif
#if !defined(_HAS_ITERATOR_DEBUGGING)
#define _HAS_ITERATOR_DEBUGGING 0
#endif
#if _SECURE_SCL != 0 || _HAS_ITERATOR_DEBUGGING != 0
#error "The exe and the legacy libraries are built without checked iterators."
#endif

// Using a local variable before it is set is an error
#if defined(__clang__)
#pragma clang diagnostic error "-Wuninitialized"
#pragma clang diagnostic error "-Wsometimes-uninitialized"
#elif defined(_MSC_VER)
#pragma warning(1 : 4701)
#pragma warning(error : 4701)
#endif

#include "CvGameCoreDLLUtil_Win32Headers.h"
#include <MMSystem.h>

#include <assert.h>
#include <math.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <tchar.h>
#include <algorithm>
#include <bitset>
#include <limits>
#include <list>
#include <map>
#include <set>
#include <string>
#include <vector>

//------------------------------------------------------------------------------
// Assertions: the legacy macros on the bridge's own implementation (LegacyAssert.cpp)
//------------------------------------------------------------------------------
// The names are switched while the bridge and the gamecore are linked into one dll: the gamecore has functions of the
// same names. Goes away with the split.
#define CvAssertFailedFormat LegacyAssertFailedFormat
#define CvPreconditionFailedFormat LegacyPreconditionFailedFormat
#include "CvAssert.h"
//! Ends the game if expr is false.
#define PRECONDITION(expr, ...) if (!(expr)) {CvPreconditionFailedFormat(#expr, __FILE__, __LINE__, __VA_ARGS__);}

// Used by the FirePlace and World Builder headers
#ifndef NDEBUG
#define ASSERT_DIALOGUE(msg) _wassert(_CRT_WIDE(msg), _CRT_WIDE(__FILE__), __LINE__)
#else
#define ASSERT_DIALOGUE(msg) ((void)0)
#endif
#if defined(__clang__)
#define BUILTIN_TRAP() __builtin_trap()
#else
#include <intrin.h>
#define BUILTIN_TRAP() do { __ud2(); __assume(0); } while(0)
#endif
#define MIN(a, b) std::min(a, b)
#define MAX(a, b) std::max(a, b)

//------------------------------------------------------------------------------
// The legacy interfaces: the ICv* classes the bridge implements and the services the exe provides
//------------------------------------------------------------------------------
#include <FireWorks/FFireTypes.h>
// The enums and limits are the interface's, so that the 43 civ switch and the lists exist only once. They are copies of
// the legacy CvEnums.h and CvDLLUtilDefines.h.
#include "!VpConstants.h"
#include "!VpEnums.h"
#include "CvString.h"
#include "CvStructs.h"
#include "ICvDLLUtility.h"
#include "ICvDLLUserInterface.h"
#include "ICvDLLScriptSystem.h"

#endif
