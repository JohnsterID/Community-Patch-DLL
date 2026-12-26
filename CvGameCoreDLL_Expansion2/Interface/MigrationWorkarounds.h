#pragma once
#ifndef INCLUDED_MIGRATION_WORKAROUNDS
#define INCLUDED_MIGRATION_WORKAROUNDS

// TEMPORARY workarounds of the interface migration, collected in one place: they keep old spellings working so that
// mechanical renames across the gamecore can be done later in one go. Everything here is meant to disappear.
// Included by the PCH before the gamecore's own headers.
//
// The old names of types and namespaces are declared in the namespace INTERFACE_MIGRATION_HELPER, which is opened for the
// whole gamecore at the end of this file. An old type name is a typedef, so it cannot be forward-declared
// (class FDataStream;): use the new name there.
//
// In the same namespace, but in headers of their own: Database (VpDatabase.h) and Localization (VpLocalization.h),
// which mirror the legacy namespaces.
// The calls to gDLL and to the user interface are in !LegacyCallShims.h.

#include <array>
#include "!VpEnums.h"
#include "!LegacyStructShims.h"
#include "VpDatabase.h"
#include "VpLocalization.h"
#include "VpLogging.h"
#include "VpStream.h"

//------------------------------------------------------------------------------
// std namespace
//------------------------------------------------------------------------------
// Opened for the whole gamecore by the legacy CvGameCoreDLLUtil.h; the gamecore relies on it in about 4,500 places.
// Removing it is a follow-up project.
using namespace std;

namespace INTERFACE_MIGRATION_HELPER
{
	//------------------------------------------------------------------------------
	// Old type names
	//------------------------------------------------------------------------------
	// FirePlace
	typedef VpStream FDataStream;
	typedef MigrationLogFile FILogFile;
	typedef MigrationLogFileMgr FILogFileMgr;
	// CvStructs.h
	typedef OwnedID IDInfo;
	typedef PopupRequest CvPopupInfo;

	//------------------------------------------------------------------------------
	// Keyboard codes
	//------------------------------------------------------------------------------
	// The legacy spelling FKBInputDevice::KB_* (FirePlace Win32/FKBInputDevice.h) for the interface's keyboard codes.
	namespace FKBInputDevice = VpKeyboard;

	//------------------------------------------------------------------------------
	// Fixed-size arrays
	//------------------------------------------------------------------------------
	// Firaxis::Array, FirePlace's fixed-size array (FArray.h), as a thin wrapper of std::tr1::array (std::array with a
	// C++11 library). Replace with the standard array across the gamecore, then delete.
	// - Derived, so it is not an aggregate: no brace initialization.
	// - Comparisons and other templates on tr1::array deduce through the base class.
	// - Stream operators of its own: VpStream's catch-all template operator would beat the tr1::array ones (it needs
	//   no derived-to-base conversion). Same format as FirePlace's: the elements in order, no length. They are in the
	//   namespace of Array, where every caller finds them.
	namespace Firaxis
	{
		template<class T, unsigned int N>
		struct Array : std::tr1::array<T, N> {};

		template<class T, unsigned int N>
		VpStream& operator<<(VpStream& saveTo, const Array<T, N>& readFrom)
		{
			for(unsigned int i = 0; i < N; ++i)
				saveTo << readFrom[i];
			return saveTo;
		}

		template<class T, unsigned int N>
		VpStream& operator>>(VpStream& loadFrom, Array<T, N>& writeTo)
		{
			for(unsigned int i = 0; i < N; ++i)
				loadFrom >> writeTo[i];
			return loadFrom;
		}
	}
}
using namespace INTERFACE_MIGRATION_HELPER;

//------------------------------------------------------------------------------
// Memory
//------------------------------------------------------------------------------
// FirePlace FDefNew.h. The memory pool and tag arguments are ignored, as they are by FirePlace without its memory
// tracker. Replace FNEW(T, pool, tag) with `new T` across the gamecore.
#define	FNEW( type, mpool, tag ) new type

#endif
