#include "LegacyPCH.h"
#include "LegacyLogging.h"
#include "LegacyModpackMaker.h"
#include "lua.hpp"
#include <fstream>
#include <regex>

using namespace std;

static int DeleteDirectory(const string& refcstrRootDirectory, bool bDeleteSubdirectories);
static int OverrideGamePlayFiles(const string& refcstrRootDirectory);
static int CopyModFiles(const string& strModDirectory, const string& strDLCDirectory, const string& strRootModSource);
static CvString GetModFromIdAndVersion(const string& refcstrRootDirectory, const string& modName, const string& id, const string& version);

static void writeLog(const char* text)
{
	legacyLog("ModpackMaker.log", text, 0);
}

// Modpack making functions by Gedemon/cicero225
static bool DeleteMPMP()
{
	writeLog("Delete MPMP...");

	// Delete the previous VP_MODPACK folder
	int iRC = DeleteDirectory("Assets\\DLC\\VP_MODPACK", true);
	if (iRC)
	{
		CvString strTemp = CvString::format("DeleteDirectory failed with Error %d", iRC);
		writeLog(strTemp);
		writeLog("--------------------------------------------------------------------------------");
		return false;
	}
	writeLog("MPMP Folder deleted...");
	writeLog("--------------------------------------------------------------------------------");
	return true;
}

static bool CreateMPMP()
{
	writeLog("Create MPMP Folder...");

	// Create the VP_MODPACK DLC folder
	CreateDirectory("Assets\\DLC\\VP_MODPACK", NULL);

	// Create the MPModsPack.Civ5Pkg (to do: copy the file from the mods folder)
	writeLog("Create MPModsPack.Civ5Pkg...");
	ofstream civ5Pkg("Assets\\DLC\\VP_MODPACK\\MPModsPack.Civ5Pkg");
	civ5Pkg << "<?xml version=\"1.0\" encoding=\"utf-8\"?>\n"
	           "<Civ5Package>\n"
	           "  <GUID>{b5932ae4-0f4f-498f-9333-e2d31b20e095}</GUID>\n"
	           "  <SteamApp>235580</SteamApp>\n"
	           "  <Version>1</Version>\n"
	           "  <Priority>300</Priority>\n"
	           "  <Key>bf6d34a0074b7ad4b1d1716475f7f7fe</Key>\n"
	           "  <PTags>\n"
	           "    <Tag>Version</Tag>\n"
	           "  </PTags>\n"
	           "  <Name>\n"
	           "    <Value language=\"en_US\">VP Modpack</Value>\n"
	           "  </Name>\n"
	           "  <Description>\n"
	           "    <Value language=\"en_US\">Modpack compatible with VP</Value>\n"
	           "  </Description>\n"
	           "  <UISkin name=\"Expansion2Primary\" set=\"Expansion2\" platform=\"Common\">\n"
	           "    <GameplaySkin>\n"
	           "      <Directory>Mods</Directory>\n"
	           "      <Directory>UI</Directory>\n"
	           "    </GameplaySkin>\n"
	           "  </UISkin>\n"
	           "</Civ5Package>\n";
	civ5Pkg.close();

	// Create subdirs
	writeLog("Create Subdirs...");
	CreateDirectory("Assets\\DLC\\VP_MODPACK\\UI", NULL);
	CreateDirectory("Assets\\DLC\\VP_MODPACK\\Override", NULL);
	CreateDirectory("Assets\\DLC\\VP_MODPACK\\Mods", NULL);

	// Copy files from the base game for UIAddins
	writeLog("Copy UI files from base game...");
	CopyFile("Assets\\DLC\\Expansion2\\UI\\InGame\\InGame.lua", "Assets\\DLC\\VP_MODPACK\\UI\\InGame.lua", false);
	CopyFile("Assets\\DLC\\Expansion2\\UI\\InGame\\CityView\\CityView.lua", "Assets\\DLC\\VP_MODPACK\\UI\\CityView.lua", false);
	CopyFile("Assets\\DLC\\Expansion2\\UI\\InGame\\LeaderHead\\LeaderHeadRoot.lua", "Assets\\DLC\\VP_MODPACK\\UI\\LeaderHeadRoot.lua", false);

	// Create empty gameplay files for the base game and DLC (the Database changes will be handled in the override of the base game's files)
	// This way we keep the database.log clean.
	writeLog("Create empty gameplay files from the Assets folder");
	OverrideGamePlayFiles("Assets");

	writeLog("Base Folder created...");
	writeLog("--------------------------------------------------------------------------------");
	return true;
}

static bool WriteMPMP(const char* szFileName, const char* szDataBase, bool bInitialize)
{
	writeLog("Write Data in file...");

	// Do not allow NULL entries
	if (szDataBase == NULL || strlen(szDataBase) == 0)
	{
		writeLog("szDataBase is NULL, aborting");
		writeLog("--------------------------------------------------------------------------------");
		return false;
	}

	CvString filePath = CvString::format("Assets\\DLC\\VP_MODPACK\\Override\\%s", szFileName);

	ofstream outFile;
	if (bInitialize)
		outFile.open(filePath, ofstream::trunc);
	else
		outFile.open(filePath, ofstream::out | ofstream::app);

	outFile << szDataBase << endl;
	outFile.close();

	writeLog("File updated...");
	writeLog("--------------------------------------------------------------------------------");
	return true;
}

static bool CopyModDataToMPMP(const char* szModName, const char* szId, const char* szVersion)
{
	writeLog(CvString::format("Copy Mod's Data To MPMP Folder for %s", szModName));

	// Get Mods folder
	DWORD dwType = REG_SZ;
    HKEY hKey = 0;
	char strPath[1024];
	DWORD strPath_length = 1024;
	const char* subkey = "SOFTWARE\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Shell Folders";
	if (::RegOpenKeyExA(HKEY_CURRENT_USER, subkey, 0, KEY_READ, &hKey) == ERROR_SUCCESS)
	{
		::RegQueryValueExA(hKey, "Personal", NULL, &dwType, (LPBYTE) strPath, &strPath_length);
		::RegCloseKey(hKey);
	}
	else
	{
		writeLog("Failed to open the Explorer registry configuration hive paths, aborting...");
		writeLog("--------------------------------------------------------------------------------");
		return false;
	}

	writeLog(CvString::format("Path to \"My Documents\" folder: %s", strPath));

	CvString strModsPath = CvString::format("%s\\My Games\\Sid Meier's Civilization 5\\MODS", strPath);
	writeLog(CvString::format("Path to the MODS folder: %s", strModsPath.c_str()));

	// Check mod folder for correct mod, which has the correct id and version in its .modinfo
	CvString strFolderPath = GetModFromIdAndVersion(strModsPath, szModName, szId, szVersion);
	if (strFolderPath.empty())
	{
		writeLog("Copying mod failed: Folder Not Found");
		writeLog("--------------------------------------------------------------------------------");
		return false;
	}

	// Create new folder in MP Modspack
	CvString strDLCPath = CvString::format("Assets\\DLC\\VP_MODPACK\\Mods\\%s", szModName);
	CreateDirectory(strDLCPath, NULL);

	// Copy the mod's files into the new folder
	int iRC = CopyModFiles(strFolderPath, strDLCPath, "");
	if (iRC)
	{
		writeLog(CvString::format("Copying mod failed with Error %d", iRC));
		writeLog("--------------------------------------------------------------------------------");
		return false;
	}

	writeLog("Mod's Data copied...");
	writeLog("--------------------------------------------------------------------------------");
	return true;
}

// Code from http://forums.codeguru.com/showthread.php?239271-Windows-SDK-File-System-How-to-delete-a-directory-and-subdirectories
// with minor fixes applied
static int DeleteDirectory(const string& refcstrRootDirectory, bool bDeleteSubdirectories)
{

	string strPattern = refcstrRootDirectory + "\\*.*";
	WIN32_FIND_DATA FileInformation; // File information
	HANDLE hFile = ::FindFirstFile(strPattern.c_str(), &FileInformation); // Handle to directory
	if (hFile != INVALID_HANDLE_VALUE)
	{
		bool bSubdirectory = false; // Flag, indicating whether subdirectories have been found
		do
		{
			string cName = FileInformation.cFileName;
			if (cName != "." && cName != "..")
			{
				string strFilePath = refcstrRootDirectory + "\\" + cName;

				if (FileInformation.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					if (bDeleteSubdirectories)
					{
						// Delete subdirectory
						int iRC = DeleteDirectory(strFilePath, bDeleteSubdirectories);
						if (iRC)
							return iRC;
					}
					else
						bSubdirectory = true;
				}
				else
				{
					// Set file attributes
					if (::SetFileAttributes(strFilePath.c_str(), FILE_ATTRIBUTE_NORMAL) == FALSE)
						return ::GetLastError();

					// Delete file
					if (::DeleteFile(strFilePath.c_str()) == FALSE)
						return ::GetLastError();
				}
			}
		} while (::FindNextFile(hFile, &FileInformation) == TRUE);

		// Close handle
		::FindClose(hFile);

		DWORD dwError = ::GetLastError();
		if (dwError != ERROR_NO_MORE_FILES)
			return dwError;

		if (!bSubdirectory)
		{
			// Set directory attributes
			if (::SetFileAttributes(refcstrRootDirectory.c_str(), FILE_ATTRIBUTE_NORMAL) == FALSE)
				return ::GetLastError();

			// Delete directory
			if (::RemoveDirectory(refcstrRootDirectory.c_str()) == FALSE)
				return ::GetLastError();
		}
	}

	return 0;
}

// Recursively copy all gameplay files from the game folder (and empty their contents)
static int OverrideGamePlayFiles(const string& refcstrRootDirectory)
{
	string strPattern = refcstrRootDirectory + "\\*.*";
	WIN32_FIND_DATA FileInformation; // File information
	HANDLE hFile = ::FindFirstFile(strPattern.c_str(), &FileInformation); // Handle to directory
	if (hFile != INVALID_HANDLE_VALUE)
	{
		char szCurrentDir[MAX_PATH];
		::GetCurrentDirectoryA(MAX_PATH, szCurrentDir);

		do
		{
			string cName = FileInformation.cFileName;
			if (cName != "." && cName != "..")
			{
				string strFilePath = refcstrRootDirectory + "\\" + cName;

				if (FileInformation.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					// Found subdirectory
					int iRC = OverrideGamePlayFiles(strFilePath);
					if (iRC)
						return iRC;
				}
				else
				{
					// Filter strictly for XML targets
					if (cName.size() >= 4 && (_stricmp(cName.c_str() + cName.size() - 4, ".xml") == 0))
					{
						// Peek inside the file to check for <GameData> tag
						ifstream inFile(strFilePath.c_str());
						if (inFile.is_open())
						{
							string strLine;
							bool bIsGameData = false;
							int iLinesChecked = 0;
							while (getline(inFile, strLine) && iLinesChecked < 50)
							{
								if (strLine.find("<GameData>") != string::npos)
								{
									bIsGameData = true;
									break;
								}
								iLinesChecked++;
							}
							inFile.close();

							if (bIsGameData)
							{
								string strNewFilePath = string("\\\\?\\") + szCurrentDir + "\\Assets\\DLC\\VP_MODPACK\\Override\\" + cName;
								ofstream outFile(strNewFilePath.c_str(), ios::trunc);
							}
						}
					}
				}
			}
		} while (::FindNextFile(hFile, &FileInformation) == TRUE);

		// Close handle
		::FindClose(hFile);
	}
	return 0;
}

// Recursively copy all files from a mod's folder
static int CopyModFiles(const string& strModDirectory, const string& strDLCDirectory, const string& strRootModSource)
{
	// If strRootModSource is provided, use it. Otherwise, this is the root, so use strModDirectory.
	const string& strBaseSource = strRootModSource.empty() ? strModDirectory : strRootModSource;

	string strPattern = strModDirectory + "\\*.*";
	WIN32_FIND_DATA FileInformation;
	HANDLE hFile = ::FindFirstFile(strPattern.c_str(), &FileInformation);

	int iRC = 0;

	if (hFile != INVALID_HANDLE_VALUE)
	{
		// Only log the start statement on the very first top-level call
		if (strRootModSource.empty())
		{
			writeLog("Beginning Mod File Copy...");
		}

		do
		{
			string cName = FileInformation.cFileName;
			if (cName != "." && cName != "..")
			{
				string strFilePath = strModDirectory + "\\" + cName;

				// Calculate relative destination path (e.g., "Art\Textures\Unit.dds")
				string strRelativePath = strFilePath.substr(strBaseSource.size() + 1);
				string strNewFilePath = strDLCDirectory + "\\" + strRelativePath;

				if (FileInformation.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					// Safely create the matching subdirectory structure in the DLC folder layout
					::CreateDirectoryA(strNewFilePath.c_str(), NULL);

					// Recurse deeper, passing down the dynamically computed folder destination string
					iRC = CopyModFiles(strFilePath, strDLCDirectory, strBaseSource);
					if (iRC != 0)
					{
						::FindClose(hFile);
						return iRC;
					}
				}
				else
				{
					// All Lua files with custom entry points need to be listed here
					const char* specialUiFiles[] = {
						"InGame.lua",
						"CityView.lua",
						"LeaderHeadRoot.lua",
						"MiniMapPanel.lua",
						"MapGenerator.lua",
					};

					int iNumFiles = sizeof(specialUiFiles) / sizeof(specialUiFiles[0]);
					for (int i = 0; i < iNumFiles; i++)
					{
						if (_stricmp(cName.c_str(), specialUiFiles[i]) == 0)
						{
							string strUiDest = "Assets\\DLC\\VP_MODPACK\\UI\\" + cName;
							::CopyFileA(strFilePath.c_str(), strUiDest.c_str(), FALSE);
							break;
						}
					}

					// Safely execute the file copy operation into the tree structure
					::CopyFileA(strFilePath.c_str(), strNewFilePath.c_str(), FALSE);
				}
			}
		} while (::FindNextFile(hFile, &FileInformation) == TRUE);

		::FindClose(hFile);
	}

	return iRC;
}

static bool AddUIAddinToMPMP(const char* szUIFileName, const char* szAddinFileName)
{
	writeLog("Add UIAddin...");

	// Do not allow NULL entries
	if (szUIFileName == NULL || strlen(szUIFileName) == 0 || szAddinFileName == NULL || strlen(szAddinFileName) == 0 )
	{
		writeLog("One or both FileName(s) are NULL, aborting");
		writeLog("--------------------------------------------------------------------------------");
		return false;
	}

	CvString strUIfilePath = CvString::format("Assets\\DLC\\VP_MODPACK\\UI\\%s", szUIFileName);

	// Check if the file exists
	DWORD ftyp = GetFileAttributesA(strUIfilePath.c_str());
	if (ftyp == INVALID_FILE_ATTRIBUTES)
	{
		writeLog("UI file does not exist, aborting...");
		writeLog("--------------------------------------------------------------------------------");
		return false;
	}

	CvString strInclude = CvString::format("g_uiAddins[#g_uiAddins + 1] = \"%s\";", szAddinFileName);

	// Check if the LoadNewContext line is already included in the file
	ifstream checkFile(strUIfilePath.c_str());
	string line;
	while (getline(checkFile, line))
	{
		if (line.find(strInclude.c_str()) != string::npos)
		{
			writeLog("UI Addin entry already exists in target file. Skipping...");
			writeLog("--------------------------------------------------------------------------------");
			return true; // Return true because the desired end state is already satisfied
		}
	}

	ofstream outFile(strUIfilePath.c_str(), ios::out | ios::app);
	if (outFile.is_open())
	{
		// Leading newline protects against a missing trailing newline in the source file
		outFile << "\n" << strInclude.c_str() << "\n";
		outFile.close();
	}
	else
	{
		writeLog("Failed to open UI file for writing!");
		writeLog("--------------------------------------------------------------------------------");
		return false;
	}
	
	writeLog("File updated...");
	writeLog("--------------------------------------------------------------------------------");
	return true;
}

static CvString GetModFromIdAndVersion(const string& refcstrModsRootDirectory, const string& modName, const string& id, const string& version)
{
	string strPattern = refcstrModsRootDirectory + "\\*.*";
	WIN32_FIND_DATA FolderInformation;
	HANDLE hFolderFile = ::FindFirstFile(strPattern.c_str(), &FolderInformation);
	
	if (hFolderFile != INVALID_HANDLE_VALUE)
	{
		tr1::regex modTagRegex("<Mod\\s+([^>]+)>", tr1::regex_constants::icase);
		tr1::regex idRegex("id\\s*=\\s*[\"']([^\"']+)[\"']", tr1::regex_constants::icase);
		tr1::regex verRegex("version\\s*=\\s*[\"']([^\"']+)[\"']", tr1::regex_constants::icase);
		
		do
		{
			string cFolderName = FolderInformation.cFileName;
			if (cFolderName != "." && cFolderName != "..")
			{
				string strCurrentModFolder = refcstrModsRootDirectory + "\\" + cFolderName;
				
				if (FolderInformation.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					string strModinfoPattern = strCurrentModFolder + "\\*.modinfo";
					WIN32_FIND_DATA ModinfoFileInformation;
					HANDLE hModInfoFile = ::FindFirstFile(strModinfoPattern.c_str(), &ModinfoFileInformation);
					
					if (hModInfoFile != INVALID_HANDLE_VALUE)
					{
						string strFilePath = strCurrentModFolder + "\\" + ModinfoFileInformation.cFileName;
						ifstream file(strFilePath.c_str());
						
						string fileContent((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
						
						tr1::smatch modTagMatch;
						
						// Isolate the main opening <Mod> attribute string segment
						if (tr1::regex_search(fileContent, modTagMatch, modTagRegex))
						{
							string modAttributes = modTagMatch[1].str();
							
							tr1::smatch idMatch;
							tr1::smatch verMatch;
							
							// Scan strictly inside the isolated attribute block
							if (tr1::regex_search(modAttributes, idMatch, idRegex) && tr1::regex_search(modAttributes, verMatch, verRegex))
							{
								string strModId = idMatch[1].str();
								string strModVersion = verMatch[1].str();
								
								if (_stricmp(id.c_str(), strModId.c_str()) == 0 && _stricmp(version.c_str(), strModVersion.c_str()) == 0)
								{
									::FindClose(hModInfoFile);
									::FindClose(hFolderFile);
									return strCurrentModFolder;
								}
							}
						}
						::FindClose(hModInfoFile);
					}
				}
			}
		} while (::FindNextFile(hFolderFile, &FolderInformation) == TRUE);

		::FindClose(hFolderFile);
	}

	writeLog(CvString::format("Modinfo not found for %s (v %s). This folder will not copy!", modName.c_str(), version.c_str()));
	return CvString();
}

namespace
{
	int lDeleteMPMP(lua_State* L)
	{
		lua_pushboolean(L, DeleteMPMP());
		return 1;
	}

	int lCreateMPMP(lua_State* L)
	{
		lua_pushboolean(L, CreateMPMP());
		return 1;
	}

	// (fileName, text, initialize)
	int lWriteMPMP(lua_State* L)
	{
		lua_pushboolean(L, WriteMPMP(lua_tostring(L, 1), lua_tostring(L, 2), lua_toboolean(L, 3) != 0));
		return 1;
	}

	// (modName, id, version)
	int lCopyModDataToMPMP(lua_State* L)
	{
		lua_pushboolean(L, CopyModDataToMPMP(lua_tostring(L, 1), lua_tostring(L, 2), lua_tostring(L, 3)));
		return 1;
	}

	// (uiFileName, addinFileName)
	int lAddUIAddinToMPMP(lua_State* L)
	{
		lua_pushboolean(L, AddUIAddinToMPMP(lua_tostring(L, 1), lua_tostring(L, 2)));
		return 1;
	}
}

void Legacy::registerModpackMaker(lua_State* L)
{
	lua_getglobal(L, "Game");
	if(lua_istable(L, -1))
	{
		lua_pushcfunction(L, lDeleteMPMP);
		lua_setfield(L, -2, "DeleteMPMP");
		lua_pushcfunction(L, lCreateMPMP);
		lua_setfield(L, -2, "CreateMPMP");
		lua_pushcfunction(L, lWriteMPMP);
		lua_setfield(L, -2, "WriteMPMP");
		lua_pushcfunction(L, lCopyModDataToMPMP);
		lua_setfield(L, -2, "CopyModDataToMPMP");
		lua_pushcfunction(L, lAddUIAddinToMPMP);
		lua_setfield(L, -2, "AddUIAddinToMPMP");
	}
	lua_pop(L, 1);
}
