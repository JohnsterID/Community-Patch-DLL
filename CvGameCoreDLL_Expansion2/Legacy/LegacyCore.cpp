#include "LegacyPCH.h"
#include "LegacyCore.h"
#include "LegacyFiles.h"
#include "LegacyLogging.h"
#include "!VpVersion.h"

// Loading and unloading of the gamecore dll

namespace
{
	const wchar_t* const GAMECORE_DLL = L"VpGamecore32.dll";

	HMODULE s_module = NULL;
	IGamecore* s_gamecore = NULL;

	//! The gamecore dll is next to this one, which the exe loads from the folder of a mod: not a folder the system searches.
	std::wstring gamecorePath()
	{
		HMODULE self = NULL;
		wchar_t path[1024];
		if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
			reinterpret_cast<const wchar_t*>(&gamecorePath), &self))
			return std::wstring();
		const DWORD length = GetModuleFileNameW(self, path, _countof(path));
		if (length == 0 || length >= _countof(path))
			return std::wstring();
		const std::wstring own(path, length);
		return own.substr(0, own.find_last_of(L"\\/") + 1) + GAMECORE_DLL;
	}

	void failToLoad(const std::wstring& path, const char* reason, DWORD error)
	{
		std::string text;
		CvString::format(text, "%s (error %u):\n%s\n\nThe installation of the Community Patch is incomplete or damaged. "
			"Please reinstall it.", reason, (unsigned int)error, legacyToUtf8(path.c_str()).c_str());
		CUSTOMLOG("%s", text.c_str());
		Legacy::exitGame(text.c_str());
	}
}

IGamecore* getGamecore()
{
	return s_gamecore;
}

void Legacy::loadGamecore()
{
	if (s_gamecore != NULL)
		return;

	const std::wstring path = gamecorePath();
	s_module = LoadLibraryW(path.c_str());
	if (s_module == NULL)
	{
		failToLoad(path, "The gamecore could not be loaded", GetLastError());
		return;
	}
	typedef bool (*IsCompatible)(VpInterface::uint32, VpInterface::uint32);
	typedef IGamecore* (*GetGamecore)();
	const IsCompatible isCompatible = reinterpret_cast<IsCompatible>(GetProcAddress(s_module, "isGamecoreInterfaceCompatible"));
	const GetGamecore function = reinterpret_cast<GetGamecore>(GetProcAddress(s_module, "getGamecore"));
	if (function == NULL)
	{
		failToLoad(path, "This file is not a gamecore", GetLastError());
		return;
	}
	// The two dlls are separate files: one of them can be left over from another version.
	if (isCompatible == NULL || !isCompatible(VP_INTERFACE_VERSION, getInterfaceBuildNumber()))
	{
		failToLoad(path, "This gamecore does not belong to this version of CvGameCore_Expansion2.dll", 0);
		return;
	}
	s_gamecore = function();
}

void Legacy::unloadGamecore()
{
	s_gamecore = NULL;
	if (s_module != NULL)
		FreeLibrary(s_module);
	s_module = NULL;
}
