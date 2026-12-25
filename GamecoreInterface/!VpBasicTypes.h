#pragma once
#ifndef INCLUDED_VP_BASIC_TYPES
#define INCLUDED_VP_BASIC_TYPES

// DRAFT for review: names (file, namespace, macros) are placeholders.
//
// Pins down the basic types that interface signatures may use. Windows is LLP64, so every type below has the same size
// in the 32-bit and the 64-bit build; with these checks in place, a signature made of these plain types is compatible
// across both and needs no further checks. Only the few data structs that cross the boundary by layout get explicit
// size checks (VP_ASSERT_SIZE).
//
// size_t, ptrdiff_t and pointers are the exceptions: 4 bytes on Win32, 8 on x64. size_t is fine for array counts in
// the interface, but it must never reach a savegame; write uint32 there.
//
// Enums cross the boundary as int32: an interface enum is declared as usual, but a signature takes or returns int32.
//
// No standard library types cross the boundary (VC9's STL ABI is what ties the DLL to C++03).
//
// Must compile as C++03 with MSVC 2008 and with clang-cl, and must not include any legacy header.

#include <stddef.h> // size_t, ptrdiff_t

// ---------------------------------------------------------------------------------------------------------------------
// Compile-time assertion (C++03 has no static_assert)

#define VP_JOIN_IMPL(a, b) a##b
#define VP_JOIN(a, b) VP_JOIN_IMPL(a, b)

#if defined(__cpp_static_assert)
#define VP_STATIC_ASSERT(cond, msg) static_assert(cond, #msg)
#else
// msg must be a valid identifier; it shows up in the error message of the negative array size
#define VP_STATIC_ASSERT(cond, msg) typedef char VP_JOIN(VP_JOIN(vp_static_assert_, msg), __LINE__)[(cond) ? 1 : -1]
#endif

// _WIN64 on Windows, __LP64__ elsewhere
#if defined(_WIN64) || defined(__LP64__)
#define VP_64_BIT 1
#else
#define VP_64_BIT 0
#endif

// Size of a struct whose layout crosses the boundary, in the 32-bit and the 64-bit build. type_SIZE_32 is the first of
// them in both builds (getInterfaceBuildNumber in !VpVersion.h).
#if VP_64_BIT
#define VP_ASSERT_SIZE(type, size32, size64) enum { type##_SIZE_32 = (size32) }; \
	VP_STATIC_ASSERT(sizeof(type) == (size64), type##_size_changed)
#else
#define VP_ASSERT_SIZE(type, size32, size64) enum { type##_SIZE_32 = (size32) }; \
	VP_STATIC_ASSERT(sizeof(type) == (size32), type##_size_changed)
#endif

// ---------------------------------------------------------------------------------------------------------------------
// Fixed-width names. They name the plain types, so a signature may use either; the names make intent explicit.

namespace VpInterface
{
	typedef signed char        int8;
	typedef unsigned char      uint8;
	typedef short              int16;
	typedef unsigned short     uint16;
	typedef int                int32;
	typedef unsigned int       uint32;
	typedef long long          int64;
	typedef unsigned long long uint64;
}

// ---------------------------------------------------------------------------------------------------------------------
// The checks

VP_STATIC_ASSERT(sizeof(char) == 1, char_is_not_1_byte);
VP_STATIC_ASSERT(static_cast<char>(-1) < 0, char_is_not_signed); // MSVC default; /J makes it unsigned
#if defined(_WIN32)
VP_STATIC_ASSERT(sizeof(wchar_t) == 2, wchar_t_is_not_2_bytes);  // UTF-16; 4 bytes elsewhere, file names only
#endif
VP_STATIC_ASSERT(sizeof(bool) == 1, bool_is_not_1_byte);
VP_STATIC_ASSERT(sizeof(short) == 2, short_is_not_2_bytes);
VP_STATIC_ASSERT(sizeof(int) == 4, int_is_not_4_bytes);
#if defined(_WIN32)
VP_STATIC_ASSERT(sizeof(long) == 4, long_is_not_4_bytes);        // LLP64; 8 on an LP64 (Unix) ABI. No signature has it
#endif
VP_STATIC_ASSERT(sizeof(long long) == 8, long_long_is_not_8_bytes);
VP_STATIC_ASSERT(sizeof(float) == 4, float_is_not_4_bytes);
VP_STATIC_ASSERT(sizeof(double) == 8, double_is_not_8_bytes);

VP_STATIC_ASSERT(sizeof(VpInterface::int8) == 1 && sizeof(VpInterface::uint8) == 1, int8_size);
VP_STATIC_ASSERT(sizeof(VpInterface::int16) == 2 && sizeof(VpInterface::uint16) == 2, int16_size);
VP_STATIC_ASSERT(sizeof(VpInterface::int32) == 4 && sizeof(VpInterface::uint32) == 4, int32_size);
VP_STATIC_ASSERT(sizeof(VpInterface::int64) == 8 && sizeof(VpInterface::uint64) == 8, int64_size);

// Enums are int-sized, so they can cross as int32
namespace VpInterface { enum EnumSizeProbe { ENUM_SIZE_PROBE }; }
VP_STATIC_ASSERT(sizeof(VpInterface::EnumSizeProbe) == 4, enum_is_not_4_bytes);

// The exceptions: pointer-sized
#if VP_64_BIT
VP_STATIC_ASSERT(sizeof(void*) == 8, pointer_is_not_8_bytes);
#else
VP_STATIC_ASSERT(sizeof(void*) == 4, pointer_is_not_4_bytes);
#endif
VP_STATIC_ASSERT(sizeof(size_t) == sizeof(void*) && sizeof(ptrdiff_t) == sizeof(void*), size_t_is_not_pointer_sized);
VP_STATIC_ASSERT(sizeof(void (*)()) == sizeof(void*), function_pointer_size_differs);

#endif // INCLUDED_VP_BASIC_TYPES
