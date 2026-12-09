#pragma once
#ifndef INCLUDED_VP_LOCALIZATION
#define INCLUDED_VP_LOCALIZATION

#include <string.h> // strlen
#include "VpEngineLocalization.h"
#include "VpInterfaceGlobals.h"

// Header-local: the engine provides the localization service for now
#define locService gEngineSafe

// Mirrors the part of the legacy Localization API (CvLocalization.h) that the gamecore uses, so the call sites stay
// unchanged. Each String owns one ILocString from the engine; an empty String owns none and needs no engine.
namespace INTERFACE_MIGRATION_HELPER {
	namespace Localization {
		class String;
		String Lookup(const char* textKey);

		class String {
		public:
			//! Localization::String::Empty: converts to an empty String without touching the engine.
			enum EmptyTag { Empty };

			String() : handle(NULL) {}
			String(EmptyTag) : handle(NULL) {}
			//! text is the base text, not a text key (see Lookup).
			String(const char* text) : handle(text ? locService->newLocString(text) : NULL) {}
			String(const String& other) : handle(other.handle ? other.handle->duplicate() : NULL) {}
			~String() { if (handle) handle->release(); }

			String& operator=(const String& other) {
				if (this == &other) return *this;
				if (!other.handle) {
					if (handle) handle->release();
					handle = NULL;
				} else if (handle) {
					handle->assign(other.handle);
				} else {
					handle = other.handle->duplicate();
				}
				return *this;
			}
			String& operator=(const char* text) {
				if (handle) handle->assignCString(text);
				else if (text) handle = locService->newLocString(text);
				return *this;
			}

			bool IsEmpty() const { return !handle || handle->isEmpty(); }

			//! The composed text. Valid until this String is changed or destroyed.
			const char* toUTF8() { return handle ? handle->toUTF8() : ""; }
			const char* toUTF8(size_t& bytes, int nForm = 1) {
				if (handle) return handle->toUTF8Form(bytes, nForm);
				bytes = 0;
				return "";
			}

			// Arguments. Members rather than free operators, so they also work on temporaries.
			String& operator<<(int value) { ensureHandle()->pushInt(value); return *this; }
			String& operator<<(float value) { ensureHandle()->pushFloat(value); return *this; }
			String& operator<<(const char* text) { ensureHandle()->pushString(text, text ? strlen(text) : 0); return *this; }
			String& operator<<(const String& other) { ensureHandle()->pushLocString(other.handle); return *this; }

		private:
			struct AdoptTag {};
			String(ILocString* adopted, AdoptTag) : handle(adopted) {}
			friend String Lookup(const char* textKey);

			ILocString* ensureHandle() {
				if (!handle) handle = locService->newLocString(NULL);
				return handle;
			}

			ILocString* handle;
		};

		//! The text of textKey in the current language.
		inline String Lookup(const char* textKey) { return String(locService->lookupLocString(textKey), String::AdoptTag()); }
	}
}
using namespace INTERFACE_MIGRATION_HELPER;

#undef locService

#endif
