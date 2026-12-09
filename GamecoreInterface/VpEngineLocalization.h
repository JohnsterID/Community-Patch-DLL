#pragma once
#ifndef INCLUDED_VP_ENGINE_LOCALIZATION
#define INCLUDED_VP_ENGINE_LOCALIZATION

#include <stddef.h> // size_t

//! A localized string, composed from a base text and pushed arguments. Created by IEngine::newLocString or
//! IEngine::lookupLocString; owned by whoever created it and given back with release().
//! Text is UTF-8. Not thread-safe.
struct ILocString {
	//! A new string with the same text and arguments.
	virtual ILocString* duplicate() const = 0;
	//! Destroys the string.
	virtual void release() = 0;

	//! Takes over the text and arguments of other, which must come from the same engine.
	virtual void assign(const ILocString* other) = 0;
	//! Makes text (not looked up) the new base text, like assigning a C string to a legacy Localization::String.
	virtual void assignCString(const char* text) = 0;

	virtual bool isEmpty() const = 0;

	//! The composed text of the first form. Valid until the string is changed or released.
	virtual const char* toUTF8() = 0;
	//! The composed text of form nForm (1-based); bytes receives its length. Valid as for toUTF8().
	virtual const char* toUTF8Form(size_t& bytes, int nForm) = 0;

	//! Arguments, in the order of the text's parameters.
	virtual void pushInt(int value) = 0;
	virtual void pushFloat(float value) = 0;
	virtual void pushString(const char* text, size_t length) = 0;
	//! Pushes the composed text of other. NULL pushes an empty string.
	virtual void pushLocString(const ILocString* other) = 0;
};

#endif
