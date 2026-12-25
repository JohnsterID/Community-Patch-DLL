#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
// The PCH maps these names onto the gamecore's log shim (Interface/VpLogging.h); free them for FirePlace's classes
#undef FILogFile
#undef FILogFileMgr
#undef LOGFILEMGR
#include <FireWorks/FILogFile.h>
#include "LegacyLogging.h"
#include <set>
#include <stdarg.h>
#include <string>
#include <vector>

// The exe's log manager keeps one FILogFile per name. The bridge never keeps one across calls: each call fetches it
// by name, so no call can reach an FILogFile that was deleted. The modifier's flags become the FILogFile flags; they
// count when the exe creates the log, so a log the exe opened itself keeps its own. Text is passed on as "%s", so a
// '%' is written as is.
//
// What the exe does (measured with a probe DLL in the game): GetLog creates the file, truncating an existing one, and
// holds it open; the same name returns the same object, with the flags it was created with. Close closes the file, and
// later messages to that object are dropped. DeleteLog destroys the object (a call through a pointer to it is a pure
// virtual call) and leaves the file as it is; the next GetLog truncates it.
//
// LOG_CLOSE: Close + DeleteLog, so the next message gets a new object, which starts the file anew.
//
// Thread safety: legacyLog runs under a lock of its own, because the gamecore and the bridge itself call it from any
// thread. Whether the exe's log manager is safe against the exe's own threads is unknown.

namespace
{
	// A spin lock on a zero-initialized LONG, so it works before static constructors have run and while the DLL
	// unloads. Not recursive.
	volatile LONG s_lLogLock = 0;

	class LogLock
	{
	public:
		LogLock()
		{
			while(InterlockedCompareExchange(&s_lLogLock, 1, 0) != 0)
				Sleep(0);
		}
		~LogLock() { InterlockedExchange(&s_lLogLock, 0); }
	};

	std::string formatV(const char* format, va_list args)
	{
		const int iLength = _vscprintf(format, args);
		if(iLength <= 0)
			return std::string();
		std::vector<char> buffer(iLength + 1);
		_vsnprintf(&buffer[0], buffer.size(), format, args);
		return std::string(&buffer[0], iLength);
	}

	std::string formatText(const char* format, ...)
	{
		va_list args;
		va_start(args, format);
		const std::string text = formatV(format, args);
		va_end(args);
		return text;
	}

	//! A source path without what comes before Legacy, the folder of the bridge
	const char* shortPath(const char* file)
	{
		const char* found = strstr(file, "Legacy");
		return found ? found : file;
	}

	// Channels of the exe: never closed from here (DeleteLog would destroy an object the exe still uses). Every
	// file in the Logs folder of a game run that the gamecore does not create, plus the three both write
	// (net_message_debug.log, stopwatch.log, xml.log).
	const char* const s_aszEngineChannels[] =
	{
		"APP.log",
		"Database.log",
		"Localization.log",
		"Lua.log",
		"achievements_debug.log",
		"modding.log",
		"net_message_debug.log",
		"stopwatch.log",
		"system_init.log",
		"xml.log",
	};

	bool isEngineChannel(const char* channel)
	{
		for(size_t i = 0; i < sizeof(s_aszEngineChannels) / sizeof(s_aszEngineChannels[0]); ++i)
			if(_stricmp(channel, s_aszEngineChannels[i]) == 0)
				return true;
		return false;
	}

	// The channels this bridge has fetched from the exe and not deleted since, so that closing a channel that is not
	// open neither creates the log nor empties its file. Only looked up, never iterated.
	std::set<std::string>& openChannels()
	{
		static std::set<std::string> s_channels;
		return s_channels;
	}

	FILogFile* getLog(const char* channel, int modifier)
	{
		uint uiFlags = 0;
		if(!(modifier & Logging::LOG_TIMESTAMP))
			uiFlags |= FILogFile::kDontTimeStamp;
		if(modifier & Logging::LOG_DONT_FLUSH)
			uiFlags |= FILogFile::kDontFlushOnWrite;
		FILogFile* pLog = FILogFileMgr::GetInstance().GetLog(channel, uiFlags);
		if(pLog != NULL)
			openChannels().insert(channel);
		return pLog;
	}

	void closeChannel(const char* channel, int modifier)
	{
		if(openChannels().count(channel) == 0)
			return;
		FILogFile* pLog = getLog(channel, modifier);
		if(pLog != NULL)
		{
			pLog->Close();
			FILogFileMgr::GetInstance().DeleteLog(pLog);
		}
		openChannels().erase(channel);
	}
}

void legacyLog(const char* channel, const char* text, int modifier)
{
	if(channel == NULL)
		return;
	LogLock lock;
	// Like the exe's netMessageDebugLog: its network log is only written while its logs are enabled
	if(_stricmp(channel, "net_message_debug.log") == 0 && !FILogFileMgr::GetInstance().IsLoggingEnabled())
		return;
	if(text != NULL)
	{
		FILogFile* pLog = getLog(channel, modifier);
		if(pLog == NULL)
			return;
		switch(modifier & Logging::LOG_LEVEL_MASK)
		{
		case Logging::LOG_LEVEL_DEBUG:
			pLog->DebugMsg("%s", text);
			break;
		case Logging::LOG_LEVEL_WARNING:
			pLog->WarningMsg("%s", text);
			break;
		default:
			pLog->Msg("%s", text);
			break;
		}
	}

	if((modifier & Logging::LOG_CLOSE) && !isEngineChannel(channel))
		closeChannel(channel, modifier);
}

void Legacy::logLine(const char* file, int line, const char* function, const char* format, ...)
{
	va_list args;
	va_start(args, format);
	const std::string message = formatV(format, args);
	va_end(args);
	const std::string text = formatText("%s[%i]: %s - %s", shortPath(file), line, function, message.c_str());
	legacyLog("CustomMods.log", text.c_str(), 0);
	OutputDebugStringA((text + '\n').c_str());
}
