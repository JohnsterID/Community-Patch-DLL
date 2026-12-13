#pragma once

#ifndef CVSERIALIZE_H
#define CVSERIALIZE_H

#include "Utils/CvAssert.h"

#include "CvEnums.h"
#include "CvEnumSerialization.h"

#include "CvGameCoreEnums.h"
#include "CvGameCoreEnumSerialization.h"

#include "CvSpanSerialization.h"

#include <array>

// Include for debug logging functionality
#include <sstream>
#include "CvGlobals.h"

// A serialize visitor that saves items it visits into a stream
class CvStreamSaveVisitor
{
public:
	CvStreamSaveVisitor(FDataStream& stream)
		: m_stream(stream)
	{}

	template<typename T>
	inline void operator()(const T& value)
	{
		m_stream << value;
	}

	template<typename To, typename From>
	inline void as(const From& value)
	{
		m_stream << static_cast<To>(value);
	}

	template<typename T>
	inline CvStreamSaveVisitor& operator<<(const T& value)
	{
		m_stream << value;
		return *this;
	}

	template<typename T>
	inline CvStreamSaveVisitor& operator>>(const T& value)
	{
		ASSERT(false, "CvStreamSaveVisitor is not meant for loading");
		return *this;
	}

	static inline bool isSaving() 
	{
		return true;
	}

	static inline bool isLoading() 
	{
		return false;
	}

	inline const FDataStream& stream() const
	{
		return m_stream;
	}
	inline FDataStream& stream()
	{
		return m_stream;
	}

	template<typename Dst, typename Src>
	inline void loadAssign(Dst& dst, const Src& src)
	{
		ASSERT(false, "CvStreamSaveVisitor is not meant for loading");
	}

	template<typename T>
	void loadIgnore()
	{
		ASSERT(false, "CvStreamSaveVisitor is not meant for loading");
	}

private:
	FDataStream& m_stream;
};

// A serialize visitor that loads items it visits from a stream
class CvStreamLoadVisitor
{
public:
	CvStreamLoadVisitor(FDataStream& stream)
		: m_stream(stream)
	{}

	template<typename T>
	inline void operator()(T& value)
	{
		m_stream >> value;
	}

	template<typename To, typename From>
	inline void as(From& value)
	{
		To to;
		m_stream >> to;
		value = static_cast<From>(to);
	}

	template<typename T>
	inline CvStreamLoadVisitor& operator<<(const T& value)
	{
		ASSERT(false, "CvStreamLoadVisitor is not meant for saving");
		return *this;
	}

	template<typename T>
	inline CvStreamLoadVisitor& operator>>(T& value)
	{
		m_stream >> value;
		return *this;
	}

	static inline bool isSaving() 
	{
		return false;
	}

	static inline bool isLoading() 
	{
		return true;
	}

	inline const FDataStream& stream() const
	{
		return m_stream;
	}
	inline FDataStream& stream()
	{
		return m_stream;
	}

	template<typename Dst, typename Src>
	inline void loadAssign(Dst& dst, const Src& src)
	{
		dst = src;
	}

	template<typename T>
	void loadIgnore()
	{
		T x;
		m_stream >> x;
	}

private:
	FDataStream& m_stream;
};

// Sync vars are dropped for now; they come back with the network interface. The SYNC_ARCHIVE_* lists in CvCity.h,
// CvPlayer.h, CvPlot.h and CvUnit.h keep the record of which members were synced, and whether a received value was
// applied (SYNC_ARCHIVE_VAR) or only compared (SYNC_ARCHIVE_VAR_COMPARE_ONLY). They generate no code: each entry only
// checks at compile time that the container still has that member, with that type.
template<typename Container>
struct CvSyncVarList;

// Fails to compile unless the member's type is exactly T (a pointer does not convert, a reference would take a
// converted temporary)
template<typename T>
inline void CvSyncVarCheckType(const T*) {}

// In the container's class declaration: lets its list name the private members
#define SYNC_ARCHIVE_MEMBER(containerType) \
	friend struct CvSyncVarList<containerType>;

// Begins a container's list of sync vars
#define SYNC_ARCHIVE_BEGIN(containerType) \
template<> struct CvSyncVarList<containerType> { \
	typedef containerType ContainerType;

// One synced member: a received value is applied. memberType is used here directly and never passed on to another
// macro, so a type with commas (SYNC_ARCHIVE_VAR_TYPE) works.
#define SYNC_ARCHIVE_VAR(memberType, memberName) \
	static void memberName##_Check(const ContainerType& container) { CvSyncVarCheckType<memberType>(&container.memberName); }

// Same as SYNC_ARCHIVE_VAR, but the sync var reported varName as its name() instead of the member name
// (the game identified it by that name).
#define SYNC_ARCHIVE_VAR_NAMED(memberType, memberName, varName) \
	static void memberName##_Check(const ContainerType& container) { CvSyncVarCheckType<memberType>(&container.memberName); }

// Same as SYNC_ARCHIVE_VAR, but a received sync check only compared the value and did not write it.
// Used for counters that the game keeps up to date from other state which is not in the sync check
// (worked plots, production queues, city-state friendships...): a written value would no longer match
// that state, and the difference would stay when the state itself agrees again.
#define SYNC_ARCHIVE_VAR_COMPARE_ONLY(memberType, memberName) \
	static void memberName##_Check(const ContainerType& container) { CvSyncVarCheckType<memberType>(&container.memberName); }

// Ends a container's list of sync vars
#define SYNC_ARCHIVE_END() };

// Expands into what you pass it
// Useful if you need to pass multiple template parameters since the preprocessor wont cooperate otherwise
// Feel free to move this to another file and give it a better name
#define SYNC_ARCHIVE_VAR_TYPE(...) __VA_ARGS__

template <typename T, std::size_t N>
FDataStream& operator<<(FDataStream& saveTo, const tr1::array<T, N>& readFrom) {
	const CvSpan<const T, N> span(readFrom.begin(), readFrom.end());
	return saveTo << span;
}
template <typename T, std::size_t N>
FDataStream& operator>>(FDataStream& loadFrom, tr1::array<T, N>& writeTo) {
	const CvSpan<T, N> span(writeTo.begin(), writeTo.end());
	return loadFrom >> span;
}


#endif // CVSERIALIZE_H
