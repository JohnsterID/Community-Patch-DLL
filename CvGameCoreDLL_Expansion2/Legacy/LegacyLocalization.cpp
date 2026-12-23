#include "CvGameCoreDLLPCH.h"
#include "Legacy/LegacyInterfaces.h"
#define I_NEED_LEGACY_ACCESS
#include <CvLocalization.h>
#include "LegacyLocalization.h"

// The PCH makes INTERFACE_MIGRATION_HELPER::Localization visible too, so the legacy namespace is always written as
// ::Localization here.

namespace {
	class LegacyLocString : public ILocString {
	public:
		LegacyLocString() {}
		explicit LegacyLocString(const char* text) : m_str(text) {}
		explicit LegacyLocString(const ::Localization::String& str) : m_str(str) {}

		ILocString* duplicate() const { return new LegacyLocString(m_str); }
		void release() { delete this; }

		void assign(const ILocString* other) { m_str = static_cast<const LegacyLocString*>(other)->m_str; }
		void assignCString(const char* text) {
			if (text) m_str = text;
			else m_str = ::Localization::String();
		}

		bool isEmpty() const { return m_str.IsEmpty(); }

		const char* toUTF8() { return m_str.toUTF8(); }
		const char* toUTF8Form(size_t& bytes, int nForm) { return m_str.toUTF8(bytes, nForm); }

		void pushInt(int value) { m_str.PushArgument(value); }
		void pushFloat(float value) { m_str.PushArgument(value); }
		void pushString(const char* text, size_t length) { m_str.PushArgument(text ? text : "", text ? length : 0); }
		void pushLocString(const ILocString* other) {
			m_str.PushArgument(other ? static_cast<const LegacyLocString*>(other)->m_str : ::Localization::String::Empty);
		}

	private:
		::Localization::String m_str;
	};
}

ILocString* legacyNewLocString(const char* text) {
	return text ? new LegacyLocString(text) : new LegacyLocString();
}

ILocString* legacyLookupLocString(const char* textKey) {
	return new LegacyLocString(::Localization::Lookup(textKey));
}
