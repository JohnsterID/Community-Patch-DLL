#pragma once
#ifndef INCLUDED_VP_RUNTIME
#define INCLUDED_VP_RUNTIME

// What the gamecore needs from the compiler, the C runtime and the platform, collected in one place. Included first by
// the PCH, before any runtime header. Temporary migration shims live in MigrationWorkarounds.h.

//------------------------------------------------------------------------------
// C++ runtime configuration. Must precede every runtime header: these settings change the layout of the STL types.
//------------------------------------------------------------------------------
// Iterator security checks and iterator debugging are off.
#if (defined(_MSC_VER) && (_MSC_VER >= 1300))
#  if !defined(_SECURE_SCL)
#    define _SECURE_SCL 0
#  endif
#  if !defined(_HAS_ITERATOR_DEBUGGING)
#    define _HAS_ITERATOR_DEBUGGING 0
#  endif

// Safety check. If _SECURE_SCL is off, and _HAS_ITERATOR_DEBUGGING is on, you will crash.
#  if (_SECURE_SCL == 0) && (_HAS_ITERATOR_DEBUGGING == 1 )
#    error "_SECURE_SCL == 0 and _HAS_ITERATOR_DEBUGGING == 1. This combination settings can cause crashes."
#  endif
#endif

// "byte" is the gamecore's own type (below), not std::byte
#define _HAS_STD_BYTE 0

#include <string>

// For the newer libraries of Visual C++ (_CPPLIB_VER: 503 in 2008 SP1, 650 in 2022). As C++17 and later they have the parts of
// std::tr1 in std only, and their <hash_map> does not compile as C++20. The gamecore uses the old names in about 80 lines.
// Other libraries never had these names.
#if !defined(_CPPLIB_VER) || _CPPLIB_VER >= 650
#define VP_NEWER_STD_LIBRARY
#include <array>
#include <functional>
#include <memory>
#include <tuple>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
namespace std { namespace tr1 { using namespace ::std; } }
namespace stdext { template<typename KeyType, typename ElementType> using hash_map = std::unordered_map<KeyType, ElementType>; }
#endif

//------------------------------------------------------------------------------
// Compiler
//------------------------------------------------------------------------------
// Using a local variable before it is set is an error: uninitialized values desync multiplayer games.
// Not covered by either compiler: class members that a constructor leaves unset.
#if defined(__clang__)
#pragma clang diagnostic error "-Wuninitialized"
#pragma clang diagnostic error "-Wsometimes-uninitialized"
#elif defined(_MSC_VER)
#pragma warning(1 : 4701)
#pragma warning(error : 4701)
#endif

//------------------------------------------------------------------------------
// Basic types
//------------------------------------------------------------------------------
// The interface's fixed-width types (GamecoreInterface/!VpBasicTypes.h, which also checks the sizes) under the global
// names the gamecore uses, and a few short names. None is spelled with long, so each has the same size on ILP32, LLP64
// and LP64.
#include "!VpBasicTypes.h"
typedef VpInterface::int8 int8;
typedef VpInterface::uint8 uint8;
typedef VpInterface::int16 int16;
typedef VpInterface::uint16 uint16;
typedef VpInterface::int32 int32;
typedef VpInterface::uint32 uint32;
typedef VpInterface::int64 int64;
typedef VpInterface::uint64 uint64;
typedef unsigned int uint;
typedef unsigned char byte;
typedef wchar_t wchar;

// Windows' names, used widely by the gamecore. Defined here so that the gamecore needs no windows.h for them; the
// types are windows.h's own (it may still be included: repeating a typedef with the same type is allowed). DWORD is
// therefore unsigned long, the one long in this list: 4 bytes on Win32 and Win64, like windows.h's. On Linux long has 8
// bytes in a 64-bit build, so it is unsigned int there.
typedef unsigned short WORD;
#if defined(_WIN32)
typedef unsigned long DWORD;
#else
typedef unsigned int DWORD;
#endif
typedef uint64 QWORD;

// Limits of the basic types
#define MAX_SHORT                           (0x7fff)
#define MAX_INT                             (0x7fffffff)
#define MIN_INT                             (-2147483647 - 1)
#define MAX_UNSIGNED_INT                    (0xffffffff)

//------------------------------------------------------------------------------
// Memory
//------------------------------------------------------------------------------
// Aligned heap memory (the VC9 runtime has no C11 aligned_alloc). Free with FREEALIGNED only.
#include <malloc.h>
#define MALLOCALIGNED(size, alignment) _aligned_malloc((size), (alignment))
#define FREEALIGNED(ptr) _aligned_free(ptr)

// Delete or free, then set the pointer to NULL.
#include <stdlib.h> // free, NULL
template<class T> inline void SAFE_DELETE(T*& pObject)
{
	delete pObject;
	pObject = NULL;
}
template<class T> inline void SAFE_DELETE_ARRAY(T*& pArray)
{
	delete[] pArray;
	pArray = NULL;
}
template<class T> inline void SAFE_FREE(T** ppMemory)
{
	free(*ppMemory);
	*ppMemory = NULL;
}

//------------------------------------------------------------------------------
// Clock
//------------------------------------------------------------------------------
// Monotonic high-resolution clock for measuring durations. Ticks have no fixed epoch; only differences are meaningful.
long long VpClockTicks();
double VpClockSecondsPerTick();

//------------------------------------------------------------------------------
// Text encoding
//------------------------------------------------------------------------------
// UTF-8 <-> UTF-16 (wchar_t). Invalid input is converted as the platform converts it (replacement characters on
// Windows); an empty result on failure.
std::wstring Utf8ToUtf16(const char* szUtf8);
std::wstring Utf8ToUtf16(const std::string& strUtf8);
std::string Utf16ToUtf8(const wchar_t* wszUtf16);
std::string Utf16ToUtf8(const std::wstring& strUtf16);

#endif
