#pragma once
#ifndef INCLUDED_MIGRATION_WORKAROUNDS
#define INCLUDED_MIGRATION_WORKAROUNDS

// TEMPORARY workarounds of the interface migration, collected in one place: shims that keep old spellings working so
// that mechanical renames across the gamecore can be done later in one go. Everything here is meant to disappear.
// Included by the PCH after the legacy utility headers and before the gamecore's own headers.
//
// Workarounds that cannot live here (listed so that they are not forgotten):
// - Interface/VpDatabase.h, Interface/VpLocalization.h: INTERFACE_MIGRATION_HELPER::Database / ::Localization mirror
//   the legacy namespaces so that call sites stay unchanged (pulled in with a using-directive).
// - ICvDLLUtility.h: ICvEngineUtility1::TEMP_GameplayUnitMoved (non-virtual, implemented in
//   Interface/Legacy/LegacyEngineUtility.cpp) and the opaque CvPlotIndexVector declaration.
// - CvDllPreGame::loadFromIni is defined in Interface/Legacy/LegacyIniReader.cpp, not in CvDllPreGame.cpp, so that
//   only the bridge sees the exe's FIGameIniParser. Move it back when the CvDll* wrappers move into the bridge.

#include <array>
#include "VpKeyboardCodes.h"

//------------------------------------------------------------------------------
// std namespace
//------------------------------------------------------------------------------
// Opened for the whole gamecore by the legacy CvGameCoreDLLUtil.h; the gamecore relies on it in about 4,500 places.
// Removing it is a follow-up project.
using namespace std;

//------------------------------------------------------------------------------
// Fixed-size arrays
//------------------------------------------------------------------------------
// Firaxis::Array, FirePlace's fixed-size array (FArray.h), as a thin wrapper of std::tr1::array (std::array with a
// C++11 library). Replace with the standard array across the gamecore, then delete.
// - Derived, so it is not an aggregate: no brace initialization.
// - Comparisons and other templates on tr1::array deduce through the base class.
// - Stream operators of its own: FDataStream's catch-all template operator would beat the tr1::array ones (it needs
//   no derived-to-base conversion). Same format as FirePlace's: the elements in order, no length.
// The legacy libraries do not instantiate FirePlace's Firaxis::Array, and FArray.h is guarded, so the name is free.
namespace Firaxis
{
	template<class T, unsigned int N>
	struct Array : std::tr1::array<T, N> {};
}

template<class T, unsigned int N>
FDataStream& operator<<(FDataStream& saveTo, const Firaxis::Array<T, N>& readFrom)
{
	for(unsigned int i = 0; i < N; ++i)
		saveTo << readFrom[i];
	return saveTo;
}

template<class T, unsigned int N>
FDataStream& operator>>(FDataStream& loadFrom, Firaxis::Array<T, N>& writeTo)
{
	for(unsigned int i = 0; i < N; ++i)
		loadFrom >> writeTo[i];
	return loadFrom;
}

//------------------------------------------------------------------------------
// Memory
//------------------------------------------------------------------------------
// FirePlace FDefNew.h. The memory pool and tag arguments are ignored, as they are by FirePlace without its memory
// tracker. Replace FNEW(T, pool, tag) with `new T` across the gamecore. Spelled exactly like FirePlace's definition:
// FDefNew.h still arrives through the legacy interfaces (ICvDLLUtility.h -> FMemoryStream.h -> FDataStream.h ->
// FFastVector.h -> FMemHooks.h), and an identical redefinition is allowed and silent.
#define	FNEW( type, mpool, tag ) new type

//------------------------------------------------------------------------------
// Keyboard codes
//------------------------------------------------------------------------------
// The legacy spelling FKBInputDevice::KB_* (FirePlace Win32/FKBInputDevice.h) for the interface's keyboard codes.
namespace FKBInputDevice = VpKeyboard;

#endif
