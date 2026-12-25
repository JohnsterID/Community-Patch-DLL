//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//!	 \file		CvAssert.h
//!  \brief     Assertions of the gamecore (implemented in CvGameCoreUtils.cpp).
//!
//!		This file includes assertion macros used by Civilization.
//!
//!  Key Macros:
//!  - ASSERT(expr, ...)			- assertions w/ printf style messages
//!  - ASSERT_DEBUG(expr, ...)	- the same, only in _DEBUG builds
//!  - VALIDATE_OBJECT()			- this is not NULL
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#ifndef INCLUDED_CV_ASSERT_H
#define INCLUDED_CV_ASSERT_H
#pragma once

// Adopted from the legacy CvGameCoreDLLUtil/include/CvAssert.h, which stays unchanged for old build setups. Defining its
// include guard as well makes a legacy header that includes "CvAssert.h" later get this one. If the legacy one came
// first, both would be defined.
#ifdef _CVASSERT_H
#error "The legacy CvAssert.h was included before Utils/CvAssert.h."
#endif
#define _CVASSERT_H

// Failure-only formatting stays out of successful checked accessor frames.
// The per-callsite ignore flag and expression evaluation remain in ASSERT.
void CvAssertFailedFormat(const char* expr, const char* file, unsigned int line, bool& ignore);
void CvAssertFailedFormat(const char* expr, const char* file, unsigned int line, bool& ignore, const char* format, ...);
#if defined(_MSC_VER)
#define CV_PRECONDITION_NORETURN __declspec(noreturn)
#elif defined(__clang__)
#define CV_PRECONDITION_NORETURN __attribute__((noreturn))
#else
#define CV_PRECONDITION_NORETURN
#endif
CV_PRECONDITION_NORETURN void CvPreconditionFailedFormat(const char* expr, const char* file, unsigned int line);
CV_PRECONDITION_NORETURN void CvPreconditionFailedFormat(const char* expr, const char* file, unsigned int line, const char* format, ...);
#undef CV_PRECONDITION_NORETURN

// Set breakpoint creation macros
#if defined (_WIN32)
#define CVASSERT_BREAKPOINT __debugbreak()
#else
#define CVASSERT_BREAKPOINT assert(0)
#endif

// Only compile in CvAssertMsg's in debug configuration, or in release configuration (with a more user-friendly text) if VPRELEASE_ERRORMSG is defined
// Asserts can be disabled by defining DISABLE_CVASSERT in the project settings
#if !defined(CVASSERT_ENABLE) && !defined(DISABLE_CVASSERT)
#if !defined(FINAL_RELEASE) || defined(VPDEBUG) || defined(VPRELEASE_ERRORMSG)
#define		CVASSERT_ENABLE
#endif	// FINAL_RELEASE
#endif	// DISABLE_CVASSERT

#ifdef CVASSERT_ENABLE 

// shows a message dialog if expr is false and CVASSERT_ENABLE is defined.
// Unlike PRECONDITION, a failed assertion does not cause the game to crash
#define ASSERT(expr, ...)																\
{																							\
	static bool bIgnoreAlways = false;														\
	if( !bIgnoreAlways && !(expr) )								                			\
	{																						\
		CvAssertFailedFormat(#expr, __FILE__, __LINE__, bIgnoreAlways, ##__VA_ARGS__);\
	}																						\
}

// An assert that only happens in the when CVASSERT_ENABLE is true AND it is a debug build
#ifdef _DEBUG
#define ASSERT_DEBUG( expr, ...) ASSERT( expr, __VA_ARGS__)
#else
#define ASSERT_DEBUG(expr, ...)
#endif

#define VALIDATE_OBJECT() PRECONDITION(this, "Null pointer exception")

#else	//CVASSERT_ENABLE == FALSE

#define ASSERT(expr, ...)
#define ASSERT_DEBUG(expr, ...)

#define VALIDATE_OBJECT()

#endif


#endif // INCLUDED_CV_ASSERT_H