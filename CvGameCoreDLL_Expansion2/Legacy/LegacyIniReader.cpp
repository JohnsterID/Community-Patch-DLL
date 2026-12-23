#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#include "Legacy/LegacyCore.h"
#define I_NEED_LEGACY_ACCESS
#include <list>
#include <FireWorks/FIGameIniParser.h>
#include "VpEngineIniReader.h"
#include "Legacy/CvDll/CvDllPreGame.h"
#include "CvPreGame.h"

namespace
{
	// IIniReader on the exe's FIGameIniParser. Every string returned is kept until the reader is destroyed, as the
	// interface requires. If the parser fails, a call returns the previous call's value, as the gamecore's code did
	// before the interface: the next string starts as a copy of the last one.
	class LegacyIniReader : public IIniReader
	{
	public:
		explicit LegacyIniReader(FIGameIniParser& kParser) : m_kParser(kParser), m_iValue(0) {}

		const char* getString(const char* szGroup, const char* szKey, const char* szDescription, const char* szDefault)
		{
			FString strValue = m_strValues.empty() ? FString() : m_strValues.back();
			m_kParser.GetKeyValue(szGroup, szKey, &strValue, szDescription, szDefault);
			// A list never moves its elements, so the returned pointers stay valid
			m_strValues.push_back(strValue);
			return m_strValues.back().c_str();
		}

		int getInt(const char* szGroup, const char* szKey, const char* szDescription, int iDefault)
		{
			m_kParser.GetKeyValue(szGroup, szKey, &m_iValue, szDescription, iDefault);
			return m_iValue;
		}

	private:
		FIGameIniParser& m_kParser;
		std::list<FString> m_strValues;
		int m_iValue;
	};
}

// Inbound call from the exe (ICvPreGame1). Defined here rather than in CvDllPreGame.cpp: only the bridge may see the
// exe's ini parser.
void CvDllPreGame::loadFromIni(FIGameIniParser& iniParser)
{
	LegacyIniReader kReader(iniParser);
	Legacy::pregame()->loadFromIni(&kReader);
}
