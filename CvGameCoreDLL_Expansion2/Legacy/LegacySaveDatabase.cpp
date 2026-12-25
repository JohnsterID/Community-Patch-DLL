#include "LegacyPCH.h"
#include <CvGameDatabase.h>
#include <vector>
#include "LegacyFiles.h"
#include "LegacySaveDatabase.h"

using VpInterface::uint32;

namespace
{
	const uint32 CHUNK = 1024 * 1024;

	std::string databasePath()
	{
		return std::string(legacyGetPath(ENGINE_PATH_CACHE_FOLDER)) + "Civ5SavedGameDatabase.db";
	}

	const char* describeDeleteError(DWORD error)
	{
		switch (error)
		{
		case ERROR_SHARING_VIOLATION:
		case ERROR_LOCK_VIOLATION:
			return "the file is currently open in another process (another game instance, antivirus, or a backup/sync tool)";
		case ERROR_ACCESS_DENIED:
			return "access was denied (the file may be read-only or the cache folder permissions are restrictive)";
		case ERROR_PATH_NOT_FOUND:
			return "the containing cache folder does not exist";
		default:
			return "of an unrecognized error";
		}
	}
}

void Legacy::resetSaveDatabase()
{
	const std::string path = databasePath();
	if (DeleteFileW(legacyToWide(path.c_str()).c_str()) == FALSE)
	{
		const DWORD error = GetLastError();
		ASSERT(error == ERROR_FILE_NOT_FOUND, "Warning! Cannot delete existing Civ5SavedGameDatabase at '%s' because %s (Win32 error %lu).",
			path.c_str(), describeDeleteError(error), error);
	}

	::Database::Connection db;
	if (db.Open(path.c_str(), ::Database::OPEN_CREATE | ::Database::OPEN_READWRITE | ::Database::OPEN_FULLMUTEX))
	{
		db.Execute("CREATE TABLE SimpleValues(Name TEXT Primary Key, Value VARIANT)");
	}
	else
	{
		ASSERT(false, "Warning! Cannot create new Civ5SavedGameDatabase at '%s'.", path.c_str());
	}
}

void Legacy::readSaveDatabase(VpStreamBase* stream)
{
	uint32 remaining = 0;
	stream->readBytes(sizeof(remaining), &remaining);
	if (remaining == 0)
		return;

	const HANDLE file = CreateFileW(legacyToWide(databasePath().c_str()).c_str(), GENERIC_WRITE, FILE_SHARE_READ | FILE_SHARE_WRITE,
		NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
	ASSERT(file != INVALID_HANDLE_VALUE, "Cannot open Civ5SavedGameDatabase.db for write! Does something have this opened?");

	// Without the file the bytes still have to be read: the rest of the save comes after them
	std::vector<char> buffer(CHUNK);
	while (remaining > 0)
	{
		const uint32 size = remaining < CHUNK ? remaining : CHUNK;
		stream->readBytes(size, &buffer[0]);
		if (file != INVALID_HANDLE_VALUE)
		{
			DWORD written = 0;
			WriteFile(file, &buffer[0], size, &written, NULL);
		}
		remaining -= size;
	}
	if (file != INVALID_HANDLE_VALUE)
		CloseHandle(file);
}

void Legacy::writeSaveDatabase(VpStreamBase* stream)
{
	const HANDLE file = CreateFileW(legacyToWide(databasePath().c_str()).c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE,
		NULL, OPEN_EXISTING, FILE_FLAG_SEQUENTIAL_SCAN, NULL);
	if (file == INVALID_HANDLE_VALUE)
	{
		ASSERT(false, "Saved game database exists, but could not open it!");
		const uint32 none = 0;
		stream->writeBytes(sizeof(none), &none);
		return;
	}

	uint32 remaining = GetFileSize(file, NULL);
	if (remaining != INVALID_FILE_SIZE)
	{
		stream->writeBytes(sizeof(remaining), &remaining);
		std::vector<char> buffer(CHUNK);
		while (remaining > 0)
		{
			DWORD read = 0;
			if (ReadFile(file, &buffer[0], remaining < CHUNK ? remaining : CHUNK, &read, NULL) != TRUE || read == 0)
				break;
			stream->writeBytes(read, &buffer[0]);
			remaining -= read;
		}
	}
	else
	{
		ASSERT(false, "Saved game database exists, but could not get file size???");
	}
	CloseHandle(file);
}
