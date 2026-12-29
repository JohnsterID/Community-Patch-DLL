// The functions of Windows and of Microsoft's C runtime which the gamecore calls, on Linux. See Windows.h in this folder.

#include "Windows.h"

#include <errno.h>
#include <sys/random.h>
#include <sys/syscall.h>
#include <time.h>
#include <unistd.h>

#include <chrono>
#include <condition_variable>
#include <mutex>
#include <string>

namespace
{
	const int INVALID_ARGUMENT = 22; // EINVAL
	const int DOES_NOT_FIT = 34;     // ERANGE
	const DWORD WAIT_TIMED_OUT = 258;

	long long nanoseconds()
	{
		timespec now;
		clock_gettime(CLOCK_MONOTONIC, &now);
		return static_cast<long long>(now.tv_sec) * 1000000000LL + now.tv_nsec;
	}

	struct Event
	{
		std::mutex mutex;
		std::condition_variable changed;
		bool manualReset;
		bool isSet;
	};

	//! The character at position and its number of bytes. 0xFFFD and 1 for a byte that is not UTF-8.
	wchar_t decode(const unsigned char* text, size_t length, size_t& bytes)
	{
		const unsigned char first = text[0];
		bytes = 1;
		if (first < 0x80)
			return first;
		size_t following;
		unsigned int character, smallest;
		if ((first & 0xE0) == 0xC0) { following = 1; character = first & 0x1F; smallest = 0x80; }
		else if ((first & 0xF0) == 0xE0) { following = 2; character = first & 0x0F; smallest = 0x800; }
		else if ((first & 0xF8) == 0xF0) { following = 3; character = first & 0x07; smallest = 0x10000; }
		else return 0xFFFD;
		if (following >= length)
			return 0xFFFD;
		for (size_t i = 1; i <= following; ++i)
		{
			if ((text[i] & 0xC0) != 0x80)
				return 0xFFFD;
			character = (character << 6) | (text[i] & 0x3F);
		}
		if (character < smallest || character > 0x10FFFF || (character >= 0xD800 && character <= 0xDFFF))
			return 0xFFFD;
		bytes = following + 1;
		return static_cast<wchar_t>(character);
	}

	void encode(unsigned int character, std::string& result)
	{
		if (character > 0x10FFFF || (character >= 0xD800 && character <= 0xDFFF))
			character = 0xFFFD;
		if (character < 0x80)
			result += static_cast<char>(character);
		else if (character < 0x800)
		{
			result += static_cast<char>(0xC0 | (character >> 6));
			result += static_cast<char>(0x80 | (character & 0x3F));
		}
		else if (character < 0x10000)
		{
			result += static_cast<char>(0xE0 | (character >> 12));
			result += static_cast<char>(0x80 | ((character >> 6) & 0x3F));
			result += static_cast<char>(0x80 | (character & 0x3F));
		}
		else
		{
			result += static_cast<char>(0xF0 | (character >> 18));
			result += static_cast<char>(0x80 | ((character >> 12) & 0x3F));
			result += static_cast<char>(0x80 | ((character >> 6) & 0x3F));
			result += static_cast<char>(0x80 | (character & 0x3F));
		}
	}

	//! resultLength 0: only the length. A text that does not fit: 0.
	template<class Text> int copyOut(const Text& text, typename Text::value_type* result, int resultLength)
	{
		if (resultLength == 0)
			return static_cast<int>(text.size());
		if (resultLength < 0 || text.size() > static_cast<size_t>(resultLength))
			return 0;
		memcpy(result, text.data(), text.size() * sizeof(typename Text::value_type));
		return static_cast<int>(text.size());
	}

	template<class Char> int copyText(Char* destination, size_t size, const Char* source, size_t length)
	{
		if (destination == NULL || size == 0)
			return INVALID_ARGUMENT;
		if (length >= size)
		{
			destination[0] = 0;
			return DOES_NOT_FIT;
		}
		memcpy(destination, source, (length + 1) * sizeof(Char));
		return 0;
	}
}

extern "C" {
long CoCreateGuid(GUID* guid)
{
	unsigned char bytes[sizeof(GUID)];
	if (getrandom(bytes, sizeof(bytes), 0) != static_cast<ssize_t>(sizeof(bytes)))
		return static_cast<int>(0x80004005); // E_FAIL
	// A random one (version 4), as Windows makes them
	bytes[7] = static_cast<unsigned char>((bytes[7] & 0x0F) | 0x40);
	bytes[8] = static_cast<unsigned char>((bytes[8] & 0x3F) | 0x80);
	memcpy(guid, bytes, sizeof(bytes));
	return S_OK;
}

DWORD GetCurrentThreadId()
{
	static thread_local const DWORD id = static_cast<DWORD>(syscall(SYS_gettid));
	return id;
}

DWORD GetTickCount() { return static_cast<DWORD>(nanoseconds() / 1000000); }
DWORD timeGetTime() { return GetTickCount(); }

BOOL QueryPerformanceCounter(LARGE_INTEGER* counter)
{
	counter->QuadPart = nanoseconds();
	return TRUE;
}

BOOL QueryPerformanceFrequency(LARGE_INTEGER* frequency)
{
	frequency->QuadPart = 1000000000LL;
	return TRUE;
}

void Sleep(DWORD milliseconds)
{
	timespec time;
	time.tv_sec = milliseconds / 1000;
	time.tv_nsec = static_cast<long>(milliseconds % 1000) * 1000000L;
	while (nanosleep(&time, &time) != 0 && errno == EINTR)
	{
	}
}

void OutputDebugStringA(const char*) {}

int MultiByteToWideChar(UINT, DWORD, const char* text, int length, wchar_t* result, int resultLength)
{
	const size_t bytes = length < 0 ? strlen(text) + 1 : static_cast<size_t>(length);
	std::wstring converted;
	for (size_t position = 0, used; position < bytes; position += used)
		converted += decode(reinterpret_cast<const unsigned char*>(text) + position, bytes - position, used);
	return copyOut(converted, result, resultLength);
}

int WideCharToMultiByte(UINT, DWORD, const wchar_t* text, int length, char* result, int resultLength, const char*, BOOL*)
{
	const size_t characters = length < 0 ? wcslen(text) + 1 : static_cast<size_t>(length);
	std::string converted;
	for (size_t i = 0; i < characters; ++i)
		encode(static_cast<unsigned int>(text[i]), converted);
	return copyOut(converted, result, resultLength);
}

HANDLE CreateEventA(void*, BOOL manualReset, BOOL initialState, const char*)
{
	Event* event = new Event;
	event->manualReset = manualReset != FALSE;
	event->isSet = initialState != FALSE;
	return event;
}

BOOL SetEvent(HANDLE handle)
{
	Event* event = static_cast<Event*>(handle);
	std::lock_guard<std::mutex> lock(event->mutex);
	event->isSet = true;
	event->changed.notify_all();
	return TRUE;
}

BOOL ResetEvent(HANDLE handle)
{
	Event* event = static_cast<Event*>(handle);
	std::lock_guard<std::mutex> lock(event->mutex);
	event->isSet = false;
	return TRUE;
}

DWORD WaitForSingleObject(HANDLE handle, DWORD milliseconds)
{
	Event* event = static_cast<Event*>(handle);
	std::unique_lock<std::mutex> lock(event->mutex);
	if (milliseconds == INFINITE)
		event->changed.wait(lock, [event] { return event->isSet; });
	else if (!event->changed.wait_for(lock, std::chrono::milliseconds(milliseconds), [event] { return event->isSet; }))
		return WAIT_TIMED_OUT;
	if (!event->manualReset)
		event->isSet = false;
	return 0; // WAIT_OBJECT_0
}

DWORD TlsAlloc()
{
	pthread_key_t key;
	return pthread_key_create(&key, NULL) == 0 ? key : TLS_OUT_OF_INDEXES;
}

BOOL TlsSetValue(DWORD index, void* value) { return pthread_setspecific(index, value) == 0; }
void* TlsGetValue(DWORD index) { return pthread_getspecific(index); }
}

int _vscprintf(const char* format, va_list arguments)
{
	va_list copy;
	va_copy(copy, arguments);
	const int length = vsnprintf(NULL, 0, format, copy);
	va_end(copy);
	return length;
}

int strcpy_s(char* destination, size_t size, const char* source) { return copyText(destination, size, source, strlen(source)); }
int wcscpy_s(wchar_t* destination, size_t size, const wchar_t* source) { return copyText(destination, size, source, wcslen(source)); }

int vsprintf_s(char* buffer, size_t size, const char* format, va_list arguments)
{
	if (buffer == NULL || size == 0)
		return -1;
	const int length = vsnprintf(buffer, size, format, arguments);
	if (length >= 0 && static_cast<size_t>(length) < size)
		return length;
	buffer[0] = '\0';
	return -1;
}

int sprintf_s(char* buffer, size_t size, const char* format, ...)
{
	va_list arguments;
	va_start(arguments, format);
	const int length = vsprintf_s(buffer, size, format, arguments);
	va_end(arguments);
	return length;
}

int _vsnprintf_s(char* buffer, size_t size, size_t count, const char* format, va_list arguments)
{
	if (buffer == NULL || size == 0)
		return -1;
	const size_t room = count < size ? count + 1 : size;
	const int length = vsnprintf(buffer, room, format, arguments);
	return length >= 0 && static_cast<size_t>(length) < room ? length : -1;
}

int _snprintf_s(char* buffer, size_t size, size_t count, const char* format, ...)
{
	va_list arguments;
	va_start(arguments, format);
	const int length = _vsnprintf_s(buffer, size, count, format, arguments);
	va_end(arguments);
	return length;
}
