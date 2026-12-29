#pragma once
#ifndef INCLUDED_LINUX_PLATFORM_WINDOWS
#define INCLUDED_LINUX_PLATFORM_WINDOWS

// The part of windows.h and of Microsoft's C runtime which the gamecore uses, for its build on Linux
// (build_vp_core64.py). Only that build has this folder on its include path. The functions are in LinuxPlatform.cpp.
//
// Nothing here may change what the gamecore computes. Types have the size they have on Windows: long, and with it
// LONG and DWORD, has 4 bytes there and 8 on 64-bit Linux.

#if defined(_WIN32)
#error The folder LinuxPlatform must not be on the include path of a Windows build
#endif

#include <pthread.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <wchar.h>

// ---------------------------------------------------------------------------------------------------------------------
// The compiler

#define __int64 long long
#define __forceinline __attribute__((always_inline)) inline
#define __stdcall
#define __cdecl
#define __declspec(attribute) LINUX_DECLSPEC_##attribute
#define LINUX_DECLSPEC_dllexport __attribute__((visibility("default")))
#define LINUX_DECLSPEC_dllimport
#define LINUX_DECLSPEC_noreturn __attribute__((noreturn))
#define LINUX_DECLSPEC_noinline __attribute__((noinline))

// Notes for Microsoft's code analysis
#define _In_
#define _In_z_
#define _In_opt_
#define _In_opt_z_
#define _Out_
#define _Ret_maybenull_

#define UNREFERENCED_PARAMETER(parameter) ((void)(parameter))
inline int __noop(...) { return 0; }

// ---------------------------------------------------------------------------------------------------------------------
// Types and constants

typedef int BOOL;
typedef int INT;
typedef int LONG;
typedef int INT32;
typedef unsigned int UINT;
typedef unsigned int DWORD;
typedef unsigned short WORD;
typedef unsigned char BYTE;
typedef intptr_t INT_PTR;
typedef uintptr_t UINT_PTR;
typedef void* HANDLE;
typedef const char* LPCSTR;
typedef const char* LPCTSTR;
typedef const wchar_t* LPCWSTR;

struct GUID
{
	unsigned int Data1;
	unsigned short Data2;
	unsigned short Data3;
	unsigned char Data4[8];
};
inline bool operator==(const GUID& a, const GUID& b) { return memcmp(&a, &b, sizeof(GUID)) == 0; }
inline bool operator!=(const GUID& a, const GUID& b) { return !(a == b); }

union LARGE_INTEGER { long long QuadPart; };

#define TRUE 1
#define FALSE 0
#define MAX_PATH 260
#define S_OK 0
#define INFINITE 0xFFFFFFFFu
#define TLS_OUT_OF_INDEXES 0xFFFFFFFFu
#define CP_ACP 0 // the code page of the system: UTF-8 here
#define CP_UTF8 65001

// ---------------------------------------------------------------------------------------------------------------------
// Functions of Windows

extern "C" {
long CoCreateGuid(GUID* guid);

DWORD GetCurrentThreadId();
DWORD GetTickCount();
DWORD timeGetTime();
BOOL QueryPerformanceCounter(LARGE_INTEGER* counter);
BOOL QueryPerformanceFrequency(LARGE_INTEGER* frequency);
void Sleep(DWORD milliseconds);

//! Says nothing: Windows shows this text in a debugger only.
void OutputDebugStringA(const char* text);

//! Any code page is read as UTF-8. wchar_t has 4 bytes here and holds a whole character, without surrogates.
int MultiByteToWideChar(UINT codePage, DWORD flags, const char* text, int length, wchar_t* result, int resultLength);
int WideCharToMultiByte(UINT codePage, DWORD flags, const wchar_t* text, int length, char* result, int resultLength, const char* defaultChar, BOOL* usedDefaultChar);

//! Events only: WaitForSingleObject knows no other handles.
HANDLE CreateEventA(void* security, BOOL manualReset, BOOL initialState, const char* name);
BOOL SetEvent(HANDLE event);
BOOL ResetEvent(HANDLE event);
DWORD WaitForSingleObject(HANDLE event, DWORD milliseconds);

DWORD TlsAlloc();
BOOL TlsSetValue(DWORD index, void* value);
void* TlsGetValue(DWORD index);
}
#define OutputDebugString OutputDebugStringA
#define CreateEvent CreateEventA

// A critical section can be entered again by the thread that is in it
typedef pthread_mutex_t CRITICAL_SECTION;
inline void InitializeCriticalSection(CRITICAL_SECTION* section)
{
	pthread_mutexattr_t attributes;
	pthread_mutexattr_init(&attributes);
	pthread_mutexattr_settype(&attributes, PTHREAD_MUTEX_RECURSIVE);
	pthread_mutex_init(section, &attributes);
	pthread_mutexattr_destroy(&attributes);
}
inline void DeleteCriticalSection(CRITICAL_SECTION* section) { pthread_mutex_destroy(section); }
inline void EnterCriticalSection(CRITICAL_SECTION* section) { pthread_mutex_lock(section); }
inline void LeaveCriticalSection(CRITICAL_SECTION* section) { pthread_mutex_unlock(section); }

// Full barriers, as on Windows
inline void MemoryBarrier() { __atomic_thread_fence(__ATOMIC_SEQ_CST); }
inline LONG InterlockedIncrement(volatile LONG* value) { return __atomic_add_fetch(value, 1, __ATOMIC_SEQ_CST); }
inline LONG InterlockedDecrement(volatile LONG* value) { return __atomic_sub_fetch(value, 1, __ATOMIC_SEQ_CST); }
inline LONG InterlockedExchange(volatile LONG* target, LONG value) { return __atomic_exchange_n(target, value, __ATOMIC_SEQ_CST); }
inline LONG InterlockedCompareExchange(volatile LONG* target, LONG value, LONG comparand)
{
	__atomic_compare_exchange_n(target, &comparand, value, false, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
	return comparand;
}

// ---------------------------------------------------------------------------------------------------------------------
// Functions of Microsoft's C runtime

#define ZeroMemory(memory, size) memset((memory), 0, (size))
#define _countof(array) (sizeof(array) / sizeof((array)[0]))
#define _TRUNCATE ((size_t)-1)
#define _stricmp strcasecmp
#define _strnicmp strncasecmp
#define _strdup strdup
#define _vsnprintf vsnprintf

#define _malloca malloc
#define _freea free
inline void* _aligned_malloc(size_t size, size_t alignment)
{
	void* memory = NULL;
	return posix_memalign(&memory, alignment < sizeof(void*) ? sizeof(void*) : alignment, size) == 0 ? memory : NULL;
}
inline void _aligned_free(void* memory) { free(memory); }

//! The length of the text without the zero at its end.
int _vscprintf(const char* format, va_list arguments);

// A text that does not fit leaves an empty one and gives an error
int strcpy_s(char* destination, size_t size, const char* source);
int wcscpy_s(wchar_t* destination, size_t size, const wchar_t* source);
int vsprintf_s(char* buffer, size_t size, const char* format, va_list arguments);
int sprintf_s(char* buffer, size_t size, const char* format, ...) __attribute__((format(printf, 3, 4)));
//! At most count characters; _TRUNCATE: as many as fit. -1 if the text was cut.
int _vsnprintf_s(char* buffer, size_t size, size_t count, const char* format, va_list arguments);
int _snprintf_s(char* buffer, size_t size, size_t count, const char* format, ...) __attribute__((format(printf, 4, 5)));

template<size_t size> inline int strcpy_s(char (&destination)[size], const char* source) { return strcpy_s(destination, size, source); }
template<size_t size> __attribute__((format(printf, 3, 4))) inline int _snprintf_s(char (&buffer)[size], size_t count, const char* format, ...)
{
	va_list arguments;
	va_start(arguments, format);
	const int length = _vsnprintf_s(buffer, size, count, format, arguments);
	va_end(arguments);
	return length;
}
template<size_t size> inline int vsprintf_s(char (&buffer)[size], const char* format, va_list arguments) { return vsprintf_s(buffer, size, format, arguments); }
template<size_t size> __attribute__((format(printf, 2, 3))) inline int sprintf_s(char (&buffer)[size], const char* format, ...)
{
	va_list arguments;
	va_start(arguments, format);
	const int length = vsprintf_s(buffer, size, format, arguments);
	va_end(arguments);
	return length;
}

#endif
