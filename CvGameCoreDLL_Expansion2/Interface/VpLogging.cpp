#include "CvGameCoreDLLPCH.h"
#include "VpLogging.h"
#include "VpInterfaceGlobals.h"
#include <stdio.h>
#include <vector>

namespace
{
	// One lock for all logging: formatting happens outside, routing and the shim's table inside. A spin lock on a
	// zero-initialized LONG, so it works before static constructors have run. Not recursive: no sink may log.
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

	// printf-style formatting. Reads args twice: fine with the Windows ABIs, where va_list is a plain pointer (C++03 has
	// no va_copy).
	std::string formatV(const char* format, va_list args)
	{
		const int iLength = _vscprintf(format, args);
		if(iLength <= 0)
			return std::string();
		std::vector<char> buffer(iLength + 1);
		_vsnprintf(&buffer[0], buffer.size(), format, args);
		return std::string(&buffer[0], iLength);
	}
}

namespace Logging {
	void Log(const char* channel, int modifier, const char* format, ...)
	{
		va_list args;
		va_start(args, format);
		LogV(channel, modifier, format, args);
		va_end(args);
	}

	void LogV(const char* channel, int modifier, const char* format, va_list args)
	{
		const std::string text = formatV(format, args);
		LogText(channel, text.c_str(), modifier);
	}

	void LogText(const char* channel, const char* text, int modifier)
	{
		IEngine* engine = getEngine();
		if(engine == NULL)
			return; // before oneTimeInit (e.g. an assertion while the dll loads) there is nowhere to log to
		LogLock lock;
		// The sinks
		engine->log(channel, text, modifier);
	}
}

//------------------------------------------------------------------------------
// Legacy log API
//------------------------------------------------------------------------------
int MigrationLogFile::modifier(int iLevel) const
{
	int iModifier = iLevel;
	if(!(m_uiFlags & kDontTimeStamp))
		iModifier |= LOG_TIMESTAMP;
	if(m_uiFlags & kDontFlushOnWrite)
		iModifier |= LOG_DONT_FLUSH;
	return iModifier;
}

void MigrationLogFile::Msg(const char* format, ...)
{
	va_list args;
	va_start(args, format);
	LogV(m_strChannel.c_str(), modifier(LOG_LEVEL_MESSAGE), format, args);
	va_end(args);
}

void MigrationLogFile::DebugMsg(const char* format, ...)
{
	va_list args;
	va_start(args, format);
	LogV(m_strChannel.c_str(), modifier(LOG_LEVEL_DEBUG), format, args);
	va_end(args);
}

void MigrationLogFile::WarningMsg(const char* format, ...)
{
	va_list args;
	va_start(args, format);
	LogV(m_strChannel.c_str(), modifier(LOG_LEVEL_WARNING), format, args);
	va_end(args);
}

void MigrationLogFile::Close()
{
}

MigrationLogFileMgr& MigrationLogFileMgr::GetInstance()
{
	static MigrationLogFileMgr s_instance;
	return s_instance;
}

MigrationLogFile* MigrationLogFileMgr::GetLog(const char* szFileName, uint uiFlags)
{
	if(szFileName == NULL)
		return NULL;
	LogLock lock;
	const std::string strChannel(szFileName);
	LogMap::iterator it = m_logs.find(strChannel);
	if(it == m_logs.end())
		it = m_logs.insert(std::make_pair(strChannel, MigrationLogFile(strChannel, uiFlags))).first;
	else
		it->second.m_uiFlags = uiFlags;
	return &it->second;
}

bool MigrationLogFileMgr::DeleteLog(MigrationLogFile* pLog)
{
	if(pLog == NULL)
		return false;
	LogText(pLog->m_strChannel.c_str(), NULL, pLog->modifier(LOG_LEVEL_MESSAGE) | LOG_CLOSE);
	return true;
}
