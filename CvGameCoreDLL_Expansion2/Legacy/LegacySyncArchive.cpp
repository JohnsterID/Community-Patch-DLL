#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
#undef FDataStream // FAutoArchive.h names FirePlace's stream (see Interface/VpStream.h)
#include <FireWorks/FAutoArchive.h>
#include "LegacySyncArchive.h"

namespace
{
	// An archive without variables. The gamecore sends no sync checks, so the exe receives none to compare against it or
	// to load into it.
	class EmptySyncArchive : public FAutoArchive
	{
	public:
		virtual ~EmptySyncArchive() {}

		virtual const std::string* getVariableName(const FAutoVariableBase&) const
		{
			return NULL;
		}
		virtual void setVariableName(const FAutoVariableBase&, const std::string&) const
		{
		}
		virtual std::string debugDump(const FAutoVariableBase&) const
		{
			return std::string();
		}
		virtual std::string stackTraceRemark(const FAutoVariableBase&) const
		{
			return std::string();
		}
	};

	EmptySyncArchive s_emptySyncArchive;
}

FAutoArchive& legacyEmptySyncArchive()
{
	return s_emptySyncArchive;
}
