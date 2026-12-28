#include "LegacyPCH.h"
#include <string>
#include <vector>
#include "LegacyContentPackages.h"
#include "LegacyFiles.h"
#include "LegacyLogging.h"
#include "LegacyServices.h"

using VpInterface::int32;

namespace
{
// The EXE registers every *.Civ5Pkg below its Assets folder (cvContentPackageManager::FindPackages
// searches it recursively) without checking its version. A registered package's folder joins the
// file catalog, so an XML file there with the name of a base game database file replaces that file
// at every start, whatever the Mods menu says; the last package listing a game DLL also supplies
// the DLL used without mods. That is how a modpack (Modpack Maker: VP_MODPACK\Override) brings its
// database, so an old Vox Populi or modpack left there sets up its own version of the tables this
// DLL reads (#13451), and verifying the game files does not remove it. A Firaxis package that is
// on disk but not owned by the current Steam account (installed by another account on the same PC)
// is rejected by the ownership test, yet its folder still broke loading saves in #13247.
struct CvContentPackage
{
	std::string strFile; // relative to the game folder
	std::string strName;
	bool bFiraxis;
	bool bAccepted; // of a Firaxis package: registered and owned, as the EXE decides (IsDLCValid)
	bool bChangesGameplay; // lists a game DLL or holds database files
	std::string strGameplayFile; // first database file found, relative to the package folder

	// worth naming when the database does not match this DLL
	bool IsSuspect() const { return bFiraxis ? !bAccepted : bChangesGameplay; }
};

// Text of the first <szTag ...>text< at or after uiFrom (package files are small and flat).
std::string GetTagText(const std::string& strXml, const char* szTag, size_t uiFrom)
{
	const size_t uiTag = strXml.find(std::string("<") + szTag, uiFrom);
	if (uiTag == std::string::npos)
		return std::string();
	const size_t uiStart = strXml.find('>', uiTag);
	if (uiStart == std::string::npos)
		return std::string();
	const size_t uiEnd = strXml.find('<', uiStart + 1);
	if (uiEnd == std::string::npos)
		return std::string();
	return strXml.substr(uiStart + 1, uiEnd - uiStart - 1);
}

bool ReadPackageFile(const std::wstring& strPath, std::string& strXml)
{
	HANDLE hFile = CreateFileW(strPath.c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE)
		return false;
	bool bRead = false;
	const DWORD dwSize = GetFileSize(hFile, NULL);
	if (dwSize != INVALID_FILE_SIZE && dwSize > 0 && dwSize < 1024 * 1024)
	{
		strXml.resize(dwSize);
		DWORD dwRead = 0;
		bRead = ReadFile(hFile, &strXml[0], dwSize, &dwRead, NULL) && dwRead == dwSize;
	}
	CloseHandle(hFile);
	return bRead;
}

// The FiraxisPackage of a GUID as written in a package file (with or without braces and blanks); -1 for any other.
int32 FindFiraxisPackage(const std::string& strGUID)
{
	const size_t uiFirst = strGUID.find_first_not_of(" \t\r\n{");
	const size_t uiLast = strGUID.find_last_not_of(" \t\r\n}");
	if (uiFirst == std::string::npos || uiLast < uiFirst)
		return -1;
	const std::string strID = strGUID.substr(uiFirst, uiLast - uiFirst + 1);
	for (int32 i = 0; i < FiraxisPackage::COUNT; i++)
	{
		const GUID kGUID = legacyPackageGUID(i);
		std::string strFiraxis;
		CvString::format(strFiraxis, "%08X-%04X-%04X-%02X%02X-%02X%02X%02X%02X%02X%02X", kGUID.Data1, kGUID.Data2, kGUID.Data3,
			kGUID.Data4[0], kGUID.Data4[1], kGUID.Data4[2], kGUID.Data4[3], kGUID.Data4[4], kGUID.Data4[5], kGUID.Data4[6], kGUID.Data4[7]);
		if (_stricmp(strID.c_str(), strFiraxis.c_str()) == 0)
			return i;
	}
	return -1;
}

// First XML file below strDir that is database data (<GameData> near its start, the test the
// Modpack Maker uses too), relative to strDir; empty if there is none.
std::wstring FindGameDataFile(const std::wstring& strDir, const std::wstring& strRelative, int iDepth)
{
	WIN32_FIND_DATAW kFindData;
	HANDLE hFind = FindFirstFileW((strDir + L"\\*").c_str(), &kFindData);
	if (hFind == INVALID_HANDLE_VALUE)
		return std::wstring();
	std::wstring strFound;
	do
	{
		const std::wstring strEntry = kFindData.cFileName;
		if (strEntry == L"." || strEntry == L"..")
			continue;
		const std::wstring strEntryRelative = strRelative.empty() ? strEntry : strRelative + L"\\" + strEntry;
		if (kFindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			if (iDepth < 16)
				strFound = FindGameDataFile(strDir + L"\\" + strEntry, strEntryRelative, iDepth + 1);
		}
		else if (strEntry.size() > 4 && _wcsicmp(strEntry.c_str() + strEntry.size() - 4, L".xml") == 0)
		{
			HANDLE hFile = CreateFileW((strDir + L"\\" + strEntry).c_str(), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
			if (hFile != INVALID_HANDLE_VALUE)
			{
				char szHead[4096];
				DWORD dwRead = 0;
				if (ReadFile(hFile, szHead, sizeof(szHead) - 1, &dwRead, NULL))
				{
					szHead[dwRead] = '\0';
					if (strstr(szHead, "<GameData") != NULL)
						strFound = strEntryRelative;
				}
				CloseHandle(hFile);
			}
		}
	}
	while (strFound.empty() && FindNextFileW(hFind, &kFindData));
	FindClose(hFind);
	return strFound;
}

void FindContentPackages(const std::wstring& strDir, size_t uiGameDirLength, int iDepth, std::vector<CvContentPackage>& vPackages)
{
	WIN32_FIND_DATAW kFindData;
	HANDLE hFind = FindFirstFileW((strDir + L"\\*").c_str(), &kFindData);
	if (hFind == INVALID_HANDLE_VALUE)
		return;
	do
	{
		const std::wstring strEntry = kFindData.cFileName;
		if (strEntry == L"." || strEntry == L"..")
			continue;
		const std::wstring strPath = strDir + L"\\" + strEntry;
		if (kFindData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			// bounded so that a junction loop cannot hang the game
			if (iDepth < 16)
				FindContentPackages(strPath, uiGameDirLength, iDepth + 1, vPackages);
		}
		else if (strEntry.size() > 8 && _wcsicmp(strEntry.c_str() + strEntry.size() - 8, L".civ5pkg") == 0)
		{
			std::string strXml;
			if (!ReadPackageFile(strPath, strXml))
				continue;
			const int32 iFiraxisPackage = FindFiraxisPackage(GetTagText(strXml, "GUID", 0));
			CvContentPackage kPackage;
			kPackage.bFiraxis = iFiraxisPackage != -1;
			kPackage.bAccepted = kPackage.bFiraxis && legacyIsDLCValid(iFiraxisPackage);
			kPackage.strFile = legacyToUtf8(strPath.substr(uiGameDirLength).c_str());
			const size_t uiName = strXml.find("<Name");
			if (uiName != std::string::npos)
				kPackage.strName = GetTagText(strXml, "Value", uiName);
			// Firaxis folders are not searched: theirs is the reference data
			if (!kPackage.bFiraxis)
				kPackage.strGameplayFile = legacyToUtf8(FindGameDataFile(strDir, std::wstring(), 0).c_str());
			kPackage.bChangesGameplay = !kPackage.strGameplayFile.empty() || strXml.find("<GameCore") != std::string::npos;
			vPackages.push_back(kPackage);
		}
	}
	while (FindNextFileW(hFind, &kFindData));
	FindClose(hFind);
}

// Scanned once per DLL load: the packages cannot change while the game runs.
const std::vector<CvContentPackage>& GetContentPackages()
{
	static std::vector<CvContentPackage> s_vPackages;
	static bool s_bScanned = false;
	if (!s_bScanned)
	{
		s_bScanned = true;
		const std::wstring strGameFolder = legacyToWide(legacyGetPath(ENGINE_PATH_GAME_FOLDER));
		if (!strGameFolder.empty())
			FindContentPackages(strGameFolder + L"Assets", strGameFolder.length(), 0, s_vPackages);
	}
	return s_vPackages;
}

std::string DescribeSuspectContentPackages()
{
	std::string strList;
	const std::vector<CvContentPackage>& vPackages = GetContentPackages();
	for (std::vector<CvContentPackage>::const_iterator it = vPackages.begin(); it != vPackages.end(); ++it)
	{
		if (!it->IsSuspect())
			continue;
		if (!strList.empty())
			strList += ", ";
		strList += it->strFile;
		if (!it->strName.empty())
			strList += " (" + it->strName + ")";
		if (!it->strGameplayFile.empty())
			strList += " with " + it->strGameplayFile;
	}
	return strList;
}
}

const char* legacyGetSuspectContentPackages()
{
	static const std::string s_strPackages = DescribeSuspectContentPackages();
	return s_strPackages.c_str();
}

void Legacy::logContentPackages()
{
	const std::vector<CvContentPackage>& vPackages = GetContentPackages();
	CUSTOMLOG("Content packages below Assets: %u", static_cast<unsigned int>(vPackages.size()));
	for (std::vector<CvContentPackage>::const_iterator it = vPackages.begin(); it != vPackages.end(); ++it)
	{
		if (it->bFiraxis && it->bAccepted)
			continue;
		// CUSTOMLOG is a block, so the branches need braces
		if (it->bFiraxis)
		{
			CUSTOMLOG("  %s - %s: Firaxis, on disk but not accepted by the game (not owned by this account?)", it->strFile.c_str(), it->strName.c_str());
		}
		else if (!it->strGameplayFile.empty())
		{
			CUSTOMLOG("  %s - %s: not made by Firaxis, replaces game database files (%s)", it->strFile.c_str(), it->strName.c_str(), it->strGameplayFile.c_str());
		}
		else
		{
			CUSTOMLOG("  %s - %s: not made by Firaxis, %s", it->strFile.c_str(), it->strName.c_str(), it->bChangesGameplay ? "lists a game DLL" : "no database files");
		}
	}
}
