#pragma once
#ifndef INCLUDED_VP_RUNTIME
#define INCLUDED_VP_RUNTIME

// What the gamecore needs from the compiler, the C runtime and the platform, collected in one place, and stand-ins for
// legacy macros it still uses (so that it does not depend on the legacy headers for them). Included first by the PCH,
// before any runtime header.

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

#include <string>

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
// Memory
//------------------------------------------------------------------------------
// FirePlace FDefNew.h. The memory pool and tag arguments are ignored, as they are by FirePlace without its memory
// tracker. Spelled exactly like FirePlace's definition: FDefNew.h still arrives through the legacy headers
// (FDataStream.h -> FFastVector.h -> FMemHooks.h), and an identical redefinition is allowed and silent.
#define	FNEW( type, mpool, tag ) new type

// Aligned heap memory (the VC9 runtime has no C11 aligned_alloc). Free with FREEALIGNED only.
#include <malloc.h>
#define MALLOCALIGNED(size, alignment) _aligned_malloc((size), (alignment))
#define FREEALIGNED(ptr) _aligned_free(ptr)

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
