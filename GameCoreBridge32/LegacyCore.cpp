#include "LegacyPCH.h"
#include "LegacyCore.h"
#include "LegacyFiles.h"
#include "LegacyLogging.h"

// The commit id: the bridge's own git version
#include "../commit_id.inc"
#define VP_INTERFACE_COMMIT CURRENT_GAMECORE_VERSION
#include "!!VPInterfaceVersioning.cpp"

// Loading and unloading of the gamecore dll

namespace
{
	const wchar_t* const GAMECORE_DLL = L"vpcore32.dll";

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

	std::string describe(const InterfaceVersionV1& version)
	{
		std::string fork;
		if (version.fork != 0)
			CvString::format(fork, "fork %016I64x, ", version.fork);
		std::string text;
		CvString::format(text, "%sinterface %u.%u, hash %016I64x, git version %s",
			fork.c_str(), version.version, version.patch64, version.interfaceHash, version.commit);
		return text;
	}

	void failToLoad(const std::wstring& path, const std::string& reason)
	{
		std::string text;
		CvString::format(text, "%s\n\n%s\n\nThe installation of the Community Patch is incomplete or damaged. "
			"Please reinstall it.", reason.c_str(), legacyToUtf8(path.c_str()).c_str());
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
		std::string reason;
		CvString::format(reason, "The gamecore could not be loaded (error %u).", (unsigned int)GetLastError());
		failToLoad(path, reason);
		return;
	}
	typedef const InterfaceVersionV1* (*GetVersion)();
	typedef IGameCore* (*GetGameCore)();
	const GetVersion getVersion = reinterpret_cast<GetVersion>(GetProcAddress(s_module, "getGameCoreInterfaceVersionV1"));
	const GetGameCore function = reinterpret_cast<GetGameCore>(GetProcAddress(s_module, "getGameCore"));
	if (function == NULL)
	{
		failToLoad(path, "This file is not a gamecore.");
		return;
	}
	// The two dlls are separate files: one of them can be left over from another version.
	const InterfaceVersionV1 own;
	const InterfaceVersionV1* gamecore = getVersion != NULL ? getVersion() : NULL;
	const std::string ownText = describe(own);
	const std::string gamecoreText = gamecore != NULL ? describe(*gamecore) :
		"unknown, it has no getGameCoreInterfaceVersionV1";
	CUSTOMLOG("CvGameCore_Expansion2.dll: %s", ownText.c_str());
	CUSTOMLOG("vpcore32.dll: %s", gamecoreText.c_str());
	if (gamecore == NULL || !areInterfacesCompatible(own, *gamecore))
	{
		std::string reason = "The two DLLs of the Community Patch do not belong together.\n\nCvGameCore_Expansion2.dll: "
			+ ownText + "\nvpcore32.dll: " + gamecoreText;
		if (own.mismatchMessage != NULL)
			reason += std::string("\n\n") + own.mismatchMessage;
		if (gamecore != NULL && gamecore->mismatchMessage != NULL)
			reason += std::string("\n\n") + gamecore->mismatchMessage;
		failToLoad(path, reason);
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
