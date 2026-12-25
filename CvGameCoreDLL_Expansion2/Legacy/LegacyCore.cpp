#include "LegacyPCH.h"
#include "LegacyCore.h"
#include "LegacyFiles.h"
#include "LegacyLogging.h"
#include "!VPVersion.h"

// Loading and unloading of the gamecore dll

namespace
{
	const wchar_t* const GAMECORE_DLL = L"VPGameCore32.dll";

	HMODULE s_module = NULL;
	IGameCore* s_gameCore = NULL;

	//! The gamecore dll is next to this one, which the exe loads from the folder of a mod: not a folder the system searches.
	std::wstring gameCorePath()
	{
		HMODULE self = NULL;
		wchar_t path[1024];
		if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
			reinterpret_cast<const wchar_t*>(&gameCorePath), &self))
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

IGameCore* getGameCore()
{
	return s_gameCore;
}

void Legacy::loadGameCore()
{
	if (s_gameCore != NULL)
		return;

	const std::wstring path = gameCorePath();
	s_module = LoadLibraryW(path.c_str());
	if (s_module == NULL)
	{
		failToLoad(path, "The gamecore could not be loaded", GetLastError());
		return;
	}
	typedef bool (*IsCompatible)(VPInterface::uint32, VPInterface::uint32);
	typedef IGameCore* (*GetGameCore)();
	const IsCompatible isCompatible = reinterpret_cast<IsCompatible>(GetProcAddress(s_module, "isGameCoreInterfaceCompatible"));
	const GetGameCore function = reinterpret_cast<GetGameCore>(GetProcAddress(s_module, "getGameCore"));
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
	s_gameCore = function();
}

void Legacy::unloadGameCore()
{
	s_gameCore = NULL;
	if (s_module != NULL)
		FreeLibrary(s_module);
	s_module = NULL;
}
