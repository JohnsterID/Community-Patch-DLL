#include "CvGameCoreDLLPCH.h"
#include "VpRuntime.h"

//------------------------------------------------------------------------------
// Clock (Win32)
//------------------------------------------------------------------------------
static double QueryClockSecondsPerTick() {
	LARGE_INTEGER kFrequency;
	if(!QueryPerformanceFrequency(&kFrequency) || kFrequency.QuadPart == 0) return 1.0; // cannot fail on Windows XP and later
	return 1.0 / (double)kFrequency.QuadPart;
}

// Initialized when the DLL is loaded, so no thread can observe it unset
static const double s_dClockSecondsPerTick = QueryClockSecondsPerTick();

long long VpClockTicks() {
	LARGE_INTEGER kCounter;
	QueryPerformanceCounter(&kCounter);
	return kCounter.QuadPart;
}

double VpClockSecondsPerTick() {
	return s_dClockSecondsPerTick;
}

//------------------------------------------------------------------------------
// Text encoding (Win32)
//------------------------------------------------------------------------------
static std::wstring ConvertToUtf16(const char* szUtf8, int iBytes) {
	if(szUtf8 == NULL || iBytes <= 0) return std::wstring();
	const int iChars = MultiByteToWideChar(CP_UTF8, 0, szUtf8, iBytes, NULL, 0);
	if(iChars <= 0) return std::wstring();
	std::wstring strResult(iChars, L'\0');
	MultiByteToWideChar(CP_UTF8, 0, szUtf8, iBytes, &strResult[0], iChars);
	return strResult;
}

static std::string ConvertToUtf8(const wchar_t* wszUtf16, int iChars) {
	if(wszUtf16 == NULL || iChars <= 0) return std::string();
	const int iBytes = WideCharToMultiByte(CP_UTF8, 0, wszUtf16, iChars, NULL, 0, NULL, NULL);
	if(iBytes <= 0) return std::string();
	std::string strResult(iBytes, '\0');
	WideCharToMultiByte(CP_UTF8, 0, wszUtf16, iChars, &strResult[0], iBytes, NULL, NULL);
	return strResult;
}

std::wstring Utf8ToUtf16(const char* szUtf8) {
	return ConvertToUtf16(szUtf8, szUtf8 ? (int)strlen(szUtf8) : 0);
}

std::wstring Utf8ToUtf16(const std::string& strUtf8) {
	return ConvertToUtf16(strUtf8.c_str(), (int)strUtf8.size());
}

std::string Utf16ToUtf8(const wchar_t* wszUtf16) {
	return ConvertToUtf8(wszUtf16, wszUtf16 ? (int)wcslen(wszUtf16) : 0);
}

std::string Utf16ToUtf8(const std::wstring& strUtf16) {
	return ConvertToUtf8(strUtf16.c_str(), (int)strUtf16.size());
}
