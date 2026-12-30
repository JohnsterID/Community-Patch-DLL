#pragma once

#ifndef CVSERIALIZE_H
#define CVSERIALIZE_H

#include "Utils/CvAssert_GameCore.h"

#include "!VPEnums.h"

#include "CvGameCoreEnums.h"
#include "CvGameCoreEnumSerialization.h"

#include "CvSpanSerialization.h"

#include <array>
#include <type_traits>

// Include for debug logging functionality
#include <sstream>
#include "CvGlobals.h"

class fraction;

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

//--------------------------------------------------------------------------------------------------------------------
// Values as text, for the desync log (VPSyncArchive.h). A type without a specialization is shown as "?".

template<typename T, bool bIsNumber>
struct VPSyncTextOfNumber
{
	static void write(std::ostream& out, const T& value) { out << static_cast<long long>(value); }
};
template<typename T>
struct VPSyncTextOfNumber<T, false>
{
	static void write(std::ostream& out, const T&) { out << "?"; }
};
template<typename T>
struct VPSyncText : VPSyncTextOfNumber<T, std::tr1::is_integral<T>::value || std::tr1::is_enum<T>::value> {};

template<typename Iterator, typename Value>
inline void VPSyncWriteRange(std::ostream& out, Iterator it, Iterator end, const Value*)
{
	out << "{";
	for (bool bFirst = true; it != end; ++it, bFirst = false)
	{
		if (!bFirst)
			out << ",";
		const Value& value = *it;
		VPSyncText<Value>::write(out, value);
	}
	out << "}";
}

template<>
struct VPSyncText<CvString>
{
	static void write(std::ostream& out, const CvString& value) { out << "\"" << value.c_str() << "\""; }
};
template<>
struct VPSyncText<fraction>
{
	static void write(std::ostream& out, const fraction& value);
};
template<typename A, typename B>
struct VPSyncText<std::pair<A, B> >
{
	static void write(std::ostream& out, const std::pair<A, B>& value)
	{
		VPSyncText<typename std::tr1::remove_const<A>::type>::write(out, value.first);
		out << ":";
		VPSyncText<B>::write(out, value.second);
	}
};
template<typename T>
struct VPSyncText<std::vector<T> >
{
	static void write(std::ostream& out, const std::vector<T>& value) { VPSyncWriteRange(out, value.begin(), value.end(), static_cast<const T*>(NULL)); }
};
template<typename T>
struct VPSyncText<std::set<T> >
{
	static void write(std::ostream& out, const std::set<T>& value) { VPSyncWriteRange(out, value.begin(), value.end(), static_cast<const T*>(NULL)); }
};
template<typename K, typename V>
struct VPSyncText<std::map<K, V> >
{
	static void write(std::ostream& out, const std::map<K, V>& value) { VPSyncWriteRange(out, value.begin(), value.end(), static_cast<const std::pair<const K, V>*>(NULL)); }
};

#endif // CVSERIALIZE_H
