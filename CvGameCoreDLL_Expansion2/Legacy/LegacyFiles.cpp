#include "LegacyPCH.h"
#include "LegacyExe.h"
#include <FireWorks/FIFile.h>
#include "LegacyFiles.h"
#include <string>

// Paths are worked out on first use and kept once found, so the text stays valid as long as the engine. A path that is
// not available yet (the exe sets the cache folder before it hands gDLL to CvGlobals::init) is looked for again on the
// next call.

namespace
{
	bool isAbsoluteWidePath(const wchar_t* wszPath)
	{
		// "C:\..." or a UNC path "\\server\...". A relative path would make the profile API look in the Windows
		// directory instead.
		return (wszPath[0] != L'\0' && wszPath[1] == L':' && (wszPath[2] == L'\\' || wszPath[2] == L'/'))
			|| (wszPath[0] == L'\\' && wszPath[1] == L'\\');
	}

	// Full path of the user's config.ini (My Games\Sid Meier's Civilization 5\config.ini). The exe resolves My Games
	// through the shell's Documents folder, so this follows per-user profiles and USERPROFILE overrides.
	bool getUserConfigIniPath(wchar_t* wszPath, size_t cchPath)
	{
		// The cache folder is "<My Games>\Sid Meier's Civilization 5\cache\" in UTF-8; config.ini sits in its parent.
		const char* szCacheFolder = Legacy::exe() ? Legacy::exe()->GetCacheFolderPath() : NULL;
		if (szCacheFolder && szCacheFolder[0] != '\0' && MultiByteToWideChar(CP_UTF8, 0, szCacheFolder, -1, wszPath, (int)cchPath) > 0)
		{
			size_t iLen = wcslen(wszPath);
			// Drop the trailing separator, then the "cache" component.
			while (iLen > 0 && (wszPath[iLen - 1] == L'\\' || wszPath[iLen - 1] == L'/'))
				iLen--;
			while (iLen > 0 && wszPath[iLen - 1] != L'\\' && wszPath[iLen - 1] != L'/')
				iLen--;
			if (iLen > 0)
			{
				wszPath[iLen] = L'\0';
				if (wcscat_s(wszPath, cchPath, L"config.ini") == 0 && isAbsoluteWidePath(wszPath) && GetFileAttributesW(wszPath) != INVALID_FILE_ATTRIBUTES)
					return true;
			}
		}

		// Fallback: Documents\My Games\... (where the exe looks), resolved at runtime so the DLL needs no shell headers
		// (the exe has shell32 loaded already).
		typedef HRESULT (WINAPI *SHGetFolderPathWFn)(HWND, int, HANDLE, DWORD, LPWSTR);
		const int iCSIDL_PERSONAL = 0x0005;
		bool bFound = false;
		HMODULE hShell32 = LoadLibraryA("shell32.dll");
		if (hShell32)
		{
			SHGetFolderPathWFn pfnSHGetFolderPathW = (SHGetFolderPathWFn)GetProcAddress(hShell32, "SHGetFolderPathW");
			wchar_t wszDocuments[MAX_PATH];
			bFound = pfnSHGetFolderPathW && SUCCEEDED(pfnSHGetFolderPathW(NULL, iCSIDL_PERSONAL, NULL, 0, wszDocuments))
				&& _snwprintf_s(wszPath, cchPath, _TRUNCATE, L"%s\\My Games\\Sid Meier's Civilization 5\\config.ini", wszDocuments) > 0
				&& isAbsoluteWidePath(wszPath);
			FreeLibrary(hShell32);
		}

		if (!bFound)
			wszPath[0] = L'\0';
		return bFound;
	}

	// The folder of the exe, with the separator at its end.
	std::string getGameFolder()
	{
		wchar_t wszPath[MAX_PATH];
		const DWORD dwLength = GetModuleFileNameW(NULL, wszPath, _countof(wszPath));
		const std::wstring strPath(wszPath, dwLength < _countof(wszPath) ? dwLength : 0);
		return legacyToUtf8(strPath.substr(0, strPath.find_last_of(L"\\/") + 1).c_str());
	}

	std::string findPath(EnginePath path)
	{
		switch (path)
		{
		case ENGINE_PATH_CACHE_FOLDER:
		{
			const char* szCacheFolder = Legacy::exe() ? Legacy::exe()->GetCacheFolderPath() : NULL;
			return szCacheFolder ? szCacheFolder : "";
		}
		case ENGINE_PATH_USER_CONFIG_INI:
		{
			wchar_t wszPath[MAX_PATH];
			return getUserConfigIniPath(wszPath, _countof(wszPath)) ? legacyToUtf8(wszPath) : std::string();
		}
		case ENGINE_PATH_GAME_FOLDER:
			return getGameFolder();
		default:
			return std::string();
		}
	}
}

std::string legacyToUtf8(const wchar_t* text)
{
	const int length = WideCharToMultiByte(CP_UTF8, 0, text, -1, NULL, 0, NULL, NULL);
	if (length <= 1)
		return std::string();
	std::string result(length - 1, '\0');
	WideCharToMultiByte(CP_UTF8, 0, text, -1, &result[0], length, NULL, NULL);
	return result;
}

std::wstring legacyToWide(const char* text)
{
	const int length = MultiByteToWideChar(CP_UTF8, 0, text, -1, NULL, 0);
	if (length <= 1)
		return std::wstring();
	std::wstring result(length - 1, L'\0');
	MultiByteToWideChar(CP_UTF8, 0, text, -1, &result[0], length);
	return result;
}

const char* legacyGetPath(EnginePath path)
{
	static std::string s_aPaths[NUM_ENGINE_PATHS];
	if (path < 0 || path >= NUM_ENGINE_PATHS)
		return "";
	std::string& strPath = s_aPaths[path];
	if (strPath.empty())
	{
		strPath = findPath(path);
		if (strPath.empty())
			return ""; // not the string's buffer: a later call may still fill it
	}
	return strPath.c_str();
}

bool legacyFileExists(const char* name)
{
	return name != NULL && FFILESYSTEM.Exist(name);
}
