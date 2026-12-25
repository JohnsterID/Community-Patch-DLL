#pragma once
#ifndef INCLUDED_VP_LOGGING
#define INCLUDED_VP_LOGGING

#include <stdarg.h>
#include <map>
#include <string>
#include "VPEngineLogging.h"

// The gamecore's logging, in namespace Logging together with the interface's levels and flags (VPEngineLogging.h); the
// namespace is opened below for the whole gamecore. Every message goes through Logging::Log: it is formatted once and
// routed to the sinks (for now only the engine). Thread-safe: the exe calls into the gamecore from several threads.
//
// channel: a file name in the log folder. modifier: Level | Flags; 0 is a plain message.
namespace Logging {
	void Log(const char* channel, int modifier, const char* format, ...);
	void LogV(const char* channel, int modifier, const char* format, va_list args);
	//! text as is, not formatted. NULL with LOG_CLOSE only closes the channel.
	void LogText(const char* channel, const char* text, int modifier = 0);
}
using namespace Logging;

// TEMPORARY (interface migration): the legacy log API (FirePlace FILogFile.h) on top of Logging::Log, so the call sites stay
// unchanged. A log is a channel name and its flags.
//
// The legacy names reach the gamecore through macros: the bridge includes FirePlace's FILogFile.h, whose global
// FILogFile and FILogFileMgr must keep their names (the exe's log manager is reached through the FireWorks library's
// FILogFileMgr::GetInstance). The bridge #undefs the three macros.
class MigrationLogFile {
public:
	enum EFlags {
		kDontTimeStamp = 0x1,
		kDontFlushOnWrite = 0x2
	};

	MigrationLogFile(const std::string& strChannel, uint uiFlags) : m_strChannel(strChannel), m_uiFlags(uiFlags) {}

	void Msg(const char* format, ...);
	void DebugMsg(const char* format, ...);
	void WarningMsg(const char* format, ...);
	//! Does nothing: the legacy Close stopped all later messages until DeleteLog. Channels close with DeleteLog.
	void Close();

private:
	friend class MigrationLogFileMgr;
	//! The modifier for messages of level iLevel
	int modifier(int iLevel) const;

	std::string m_strChannel;
	uint m_uiFlags;
};

class MigrationLogFileMgr {
public:
	static MigrationLogFileMgr& GetInstance();

	//! The log szFileName. The pointer stays valid for good (also after DeleteLog: nested users of one log may hold it).
	MigrationLogFile* GetLog(const char* szFileName, uint uiFlags);
	//! Closes the log (LOG_CLOSE): the next message starts the file anew, as after the legacy DeleteLog. The entry
	//! stays, so pointers to it stay valid.
	bool DeleteLog(MigrationLogFile* pLog);

private:
	// One MigrationLogFile per name, never removed (a name and flags each; one per distinct log name, e.g. per turn
	// for the dumps). Only looked up, never iterated.
	typedef std::map<std::string, MigrationLogFile> LogMap;
	LogMap m_logs;
};

#define FILogFile MigrationLogFile
#define FILogFileMgr MigrationLogFileMgr
#define LOGFILEMGR MigrationLogFileMgr::GetInstance()

#endif
