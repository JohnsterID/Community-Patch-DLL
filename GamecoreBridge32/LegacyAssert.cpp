#include "LegacyPCH.h"
#include "LegacyCore.h"
#include "LegacyExe.h"
#include "LegacyFiles.h"
#include "LegacyLogging.h"
#include <time.h>

// The bridge's implementation of the legacy CvAssert.h. A failed check goes to CustomMods.log and to CvAssert.log in the
// crash log folder, and an assertion shows a message box. It follows the same user settings as the gamecore's
// (docs/minidumps.md), but keeps no statistics.

// Not in the reduced windows.h of the PCH
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(void* hWnd, const char* lpText, const char* lpCaption, unsigned int uType);
extern "C" __declspec(dllimport) int __stdcall MessageBoxW(void* hWnd, const wchar_t* lpText, const wchar_t* lpCaption, unsigned int uType);
enum { BOX_OK = 0x0, BOX_OKCANCEL = 0x1, BOX_YESNOCANCEL = 0x3, BOX_ICONERROR = 0x10, BOX_SYSTEMMODAL = 0x1000,
	BOX_TASKMODAL = 0x2000, BOX_SETFOREGROUND = 0x10000, BOX_DEFBUTTON2 = 0x100 };
enum { ANSWER_OK = 1, ANSWER_YES = 6, ANSWER_NO = 7 };

namespace
{
	const wchar_t* const INI_SECTION = L"Vox Populi";

	//! The user's config.ini; empty before the exe has handed over its interface.
	std::wstring iniPath()
	{
		wchar_t wszPath[MAX_PATH];
		const char* szPath = Legacy::exe() != NULL ? legacyGetPath(ENGINE_PATH_USER_CONFIG_INI) : "";
		return MultiByteToWideChar(CP_UTF8, 0, szPath, -1, wszPath, MAX_PATH) > 0 ? wszPath : L"";
	}

	bool arePopupsDisabled()
	{
		if (GetFileAttributesA("crashlogs\\nopopups.please") != INVALID_FILE_ATTRIBUTES)
			return true;
		char szValue[16];
		const DWORD dwLength = GetEnvironmentVariableA("VP_ERROR_POPUPS", szValue, sizeof(szValue));
		if (dwLength > 0 && dwLength < sizeof(szValue) && strcmp(szValue, "0") == 0)
			return true;
		const std::wstring ini = iniPath();
		return !ini.empty() && GetPrivateProfileIntW(INI_SECTION, L"ErrorPopups", 1, ini.c_str()) == 0;
	}

	//! CvAssert.log in the user's crash log folder, or in the default one if that cannot be used.
	FILE* openAssertLog()
	{
		const std::wstring ini = iniPath();
		wchar_t wszFolder[MAX_PATH];
		FILE* pLog = NULL;
		if (!ini.empty() && GetPrivateProfileStringW(INI_SECTION, L"CrashLogPath", L"", wszFolder, MAX_PATH, ini.c_str()) > 0
			&& _wfopen_s(&pLog, (std::wstring(wszFolder) + L"\\CvAssert.log").c_str(), L"a") == 0)
			return pLog;
		CreateDirectoryA("crashlogs", NULL);
		return fopen_s(&pLog, "crashlogs\\CvAssert.log", "a") == 0 ? pLog : NULL;
	}

	void logFailure(const char* kind, const char* expr, const char* file, unsigned int line, const std::string& message)
	{
		Legacy::logLine(file, line, kind, "%s %s", expr, message.c_str());
		file = Legacy::shortPath(file);
		FILE* pLog = openAssertLog();
		if (pLog == NULL)
			return;
		char szTime[26] = "";
		const time_t now = time(NULL);
		ctime_s(szTime, sizeof(szTime), &now);
		szTime[24] = '\0'; // the newline
		fprintf(pLog, "\n[%s] %s in %s:%u\nExpression: %s\n", szTime, kind, file, line, expr);
		if (!message.empty())
			fprintf(pLog, "Message: %s\n", message.c_str());
		fclose(pLog);
	}

	void assertFailed(const char* expr, const char* file, unsigned int line, bool& ignore, const std::string& message)
	{
		logFailure("Assert", expr, file, line, message);
		// In a network game a message box would stall everyone
		if (arePopupsDisabled() || (getGamecore() != NULL && Legacy::pregame()->getGameType() == GAME_NETWORK_MULTIPLAYER))
		{
			ignore = true;
			return;
		}

		std::string text;
		CvString::format(text, "Expression: %s\nFile: %s\nLine: %u\nMessage: %s\n\n", expr, Legacy::shortPath(file), line,
			message.c_str());
#if defined(VPRELEASE_ERRORMSG)
		text = "An error in the code has occurred. Please report the issue at https://github.com/VoxPopuliTeam/Vox-Populi/issues "
			"so it can be fixed.\n\n" + text + "Cancel - Exit the game.\nOK - Continue playing. This warning will not be shown again.";
		if (MessageBoxA(NULL, text.c_str(), "Assertion Failed", BOX_OKCANCEL | BOX_ICONERROR | BOX_TASKMODAL) != ANSWER_OK)
			__debugbreak();
		ignore = true;
#else
		text += "Yes - Break into debugger\nNo - Continue execution\nCancel - Ignore this assert";
		const int iResult = MessageBoxA(NULL, text.c_str(), "Assertion Failed", BOX_YESNOCANCEL | BOX_ICONERROR | BOX_TASKMODAL);
		if (iResult == ANSWER_YES)
			__debugbreak();
		else if (iResult != ANSWER_NO)
			ignore = true;
#endif
	}

	//! Ends the game: the gamecore's crash handler writes the report and tells the user.
	__declspec(noreturn) void preconditionFailed(const char* expr, const char* file, unsigned int line, const std::string& message)
	{
		logFailure("Precondition failed", expr, file, line, message);
		BUILTIN_TRAP();
	}
}

void Legacy::showError(const char* message)
{
	// System modal: it has to stand above the game's window
	if (!arePopupsDisabled())
		MessageBoxW(NULL, legacyToWide(message).c_str(), L"Community Patch", BOX_OK | BOX_ICONERROR | BOX_SYSTEMMODAL);
}

void Legacy::exitGame(const char* message)
{
	showError(message);
	TerminateProcess(GetCurrentProcess(), 1);
}

VpInterface::int32 Legacy::showErrorBox(const char* title, const char* message, VpInterface::int32 buttons)
{
#if defined(VPRELEASE_ERRORMSG)
	unsigned int uiType = BOX_ICONERROR | BOX_SYSTEMMODAL | BOX_SETFOREGROUND; // above the game's window
#else
	unsigned int uiType = BOX_ICONERROR | BOX_TASKMODAL;
#endif
	switch (buttons)
	{
	case ERROR_BOX_OK_CANCEL:
		uiType |= BOX_OKCANCEL | BOX_DEFBUTTON2;
		break;
	case ERROR_BOX_YES_NO_CANCEL:
		uiType |= BOX_YESNOCANCEL;
		break;
	default:
		uiType |= BOX_OK | BOX_SETFOREGROUND;
		break;
	}
	switch (MessageBoxW(NULL, legacyToWide(message).c_str(), legacyToWide(title).c_str(), uiType))
	{
	case ANSWER_OK:
		return ERROR_BOX_ANSWER_OK;
	case ANSWER_YES:
		return ERROR_BOX_ANSWER_YES;
	case ANSWER_NO:
		return ERROR_BOX_ANSWER_NO;
	default:
		return ERROR_BOX_ANSWER_CANCEL;
	}
}

#ifdef CVASSERT_ENABLE
void CvAssertFailedFormat(const char* expr, const char* file, unsigned int line, bool& ignore)
{
	assertFailed(expr, file, line, ignore, std::string());
}

void CvAssertFailedFormat(const char* expr, const char* file, unsigned int line, bool& ignore, const char* format, ...)
{
	va_list args;
	va_start(args, format);
	const std::string message = CvString::formatv(format, args);
	va_end(args);
	assertFailed(expr, file, line, ignore, message);
}
#endif

void CvPreconditionFailedFormat(const char* expr, const char* file, unsigned int line)
{
	preconditionFailed(expr, file, line, std::string());
}

void CvPreconditionFailedFormat(const char* expr, const char* file, unsigned int line, const char* format, ...)
{
	va_list args;
	va_start(args, format);
	const std::string message = CvString::formatv(format, args);
	va_end(args);
	preconditionFailed(expr, file, line, message);
}
