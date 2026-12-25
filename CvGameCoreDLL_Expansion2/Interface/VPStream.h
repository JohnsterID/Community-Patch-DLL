#pragma once
#ifndef INCLUDED_VP_STREAM
#define INCLUDED_VP_STREAM

#include <algorithm>
#include <deque>
#include <exception>
#include <guiddef.h>
#ifndef VP_NEWER_STD_LIBRARY
#include <hash_map>
#endif
#include <list>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "!VPStreamBase.h"

// The gamecore's serialization stream: the save game and the network messages are written through it. It only turns
// values into bytes; the bytes go to and come from a VPStreamBase, which the engine provides.
//
// It replaces FirePlace's FDataStream and writes the same bytes, so that saves stay compatible: every value is its
// in-memory bytes in the order of the calls (little-endian, no padding, no type tags). FirePlace's endianness setting
// is dropped; it never swapped on x86.
//
// The gamecore still spells it FDataStream: the PCH defines FDataStream as VPStream (end of this file), so that the
// rename across the gamecore can be done later in one go. The bridge does not see this header: there FDataStream is
// FirePlace's own.
//
// Overload resolution must stay exactly that of FDataStream, or values would change their size in the stream. So the
// member operators are the same catch-all templates that call the same set of protected Write/Read overloads, and the
// free operators below are FirePlace's (FDataStream.h, FStlContainerSerialization.h). For instance an enum without an
// operator of its own is written as int (promotion), a pointer as bool (one byte). A type with neither an operator nor
// a matching overload does not compile.
class VPStream
{
public:
	//! base must outlive this object.
	explicit VPStream(VPStreamBase* base) : m_pBase(base) {}

	template <typename T>
	VPStream& operator<<(const T& kData)
	{
		Write(kData);
		return *this;
	}
	template <typename T>
	VPStream& operator>>(T& kData)
	{
		Read(kData);
		return *this;
	}

	// The raw bytes (see VPStreamBase)
	//! Reads byteCount bytes into buffer; returns the number read.
	unsigned int ReadIt(unsigned int byteCount, void* buffer) { return m_pBase->readBytes(byteCount, buffer); }
	//! Writes byteCount bytes from buffer; returns the number written.
	unsigned int WriteIt(unsigned int byteCount, const void* buffer) { return m_pBase->writeBytes(byteCount, buffer); }
	//! True when nothing is left to read.
	bool AtEnd() const { return m_pBase->atEnd(); }
	//! The number of bytes left to read. The string readers check their length against it.
	unsigned int GetSizeLeft() const { return m_pBase->getSizeLeft(); }

protected:
	// Strings: the length (int32), then the characters without a terminator. Reading checks the length against the
	// data left.
	void Write(const std::string& szValue)
	{
		int iLength = static_cast<int>(szValue.size());
		Write(iLength);
		if (iLength > 0)
			WriteIt(iLength, szValue.data());
	}
	void Read(std::string& szValue)
	{
		int iLength = 0;
		Read(iLength);
		szValue.clear();
		if (iLength < 0 || iLength > static_cast<int>(GetSizeLeft()))
		{
			m_pBase->raiseError("VPStream: string length exceeds the data left");
			return;
		}
		if (iLength > 0)
		{
			std::vector<char> aBuffer(iLength);
			ReadIt(iLength, &aBuffer[0]);
			szValue.assign(&aBuffer[0], iLength);
		}
	}

	// Plain values: their bytes
	void Write(const bool& value) { WriteIt(sizeof(value), &value); }
	void Write(const unsigned char& value) { WriteIt(sizeof(value), &value); }
	void Write(const char& value) { WriteIt(sizeof(value), &value); }
	void Write(const int& value) { WriteIt(sizeof(value), &value); }
	void Write(const unsigned int& value) { WriteIt(sizeof(value), &value); }
	void Write(const unsigned __int64& value) { WriteIt(sizeof(value), &value); }
	void Write(const __int64& value) { WriteIt(sizeof(value), &value); }
	// 4 bytes also where long has 8, as in every save
	void Write(const unsigned long& value) { Write(static_cast<unsigned int>(value)); }
	void Write(const short& value) { WriteIt(sizeof(value), &value); }
	void Write(const unsigned short& value) { WriteIt(sizeof(value), &value); }
	void Write(const wchar_t& value) { WriteIt(sizeof(value), &value); }
	void Write(const float& value) { WriteIt(sizeof(value), &value); }
	void Write(const double& value) { WriteIt(sizeof(value), &value); }
	void Write(const GUID& value) { WriteIt(sizeof(value), &value); }

	void Read(bool& value) { ReadIt(sizeof(value), &value); }
	void Read(unsigned char& value) { ReadIt(sizeof(value), &value); }
	void Read(char& value) { ReadIt(sizeof(value), &value); }
	void Read(int& value) { ReadIt(sizeof(value), &value); }
	void Read(unsigned int& value) { ReadIt(sizeof(value), &value); }
	void Read(unsigned __int64& value) { ReadIt(sizeof(value), &value); }
	void Read(__int64& value) { ReadIt(sizeof(value), &value); }
	void Read(unsigned long& value) { unsigned int bytes = 0; Read(bytes); value = bytes; }
	void Read(short& value) { ReadIt(sizeof(value), &value); }
	void Read(unsigned short& value) { ReadIt(sizeof(value), &value); }
	void Read(wchar_t& value) { ReadIt(sizeof(value), &value); }
	void Read(float& value) { ReadIt(sizeof(value), &value); }
	void Read(double& value) { ReadIt(sizeof(value), &value); }
	void Read(GUID& value) { ReadIt(sizeof(value), &value); }

private:
	VPStream(const VPStream&);
	VPStream& operator=(const VPStream&);

	VPStreamBase* m_pBase;
};

//------------------------------------------------------------------------------
// Fixed-size arrays: the elements, no count
//------------------------------------------------------------------------------
template<typename ValueType, size_t count>
VPStream& operator<<(VPStream& saveTo, const ValueType (&readFrom)[count])
{
	for (size_t i = 0; i < count; ++i)
		saveTo << readFrom[i];
	return saveTo;
}

template<typename ValueType, size_t count>
VPStream& operator>>(VPStream& loadFrom, ValueType (&writeTo)[count])
{
	for (size_t i = 0; i < count; ++i)
		loadFrom >> writeTo[i];
	return loadFrom;
}

//! FirePlace's ArrayWrapper (spelled ArrayWrapper in the gamecore, like FDataStream): an array given by pointer and
//! count, streamed as its elements without the count.
template<typename ValueType>
class VPArrayWrapper
{
public:
	VPArrayWrapper(int count, ValueType* values) : m_values(values), m_count(count) {}

	ValueType* getArray() { return m_values; }
	const ValueType* getArray() const { return m_values; }
	int getCount() const { return m_count; }

private:
	VPArrayWrapper();
	VPArrayWrapper(const VPArrayWrapper&);
	VPArrayWrapper& operator=(const VPArrayWrapper&);

	ValueType* m_values;
	int m_count;
};

template<typename ValueType>
VPStream& operator<<(VPStream& saveTo, const VPArrayWrapper<ValueType>& v)
{
	const ValueType* values = v.getArray();
	for (int i = 0; i < v.getCount(); ++i)
		saveTo << values[i];
	return saveTo;
}

template<typename ValueType>
VPStream& operator>>(VPStream& loadFrom, VPArrayWrapper<ValueType>& v)
{
	ValueType* values = v.getArray();
	for (int i = 0; i < v.getCount(); ++i)
		loadFrom >> values[i];
	return loadFrom;
}

//------------------------------------------------------------------------------
// Standard containers (FirePlace's FStlContainerSerialization.h)
//------------------------------------------------------------------------------
// A container is its size (uint32), then its elements in iteration order. Reading clears the container first; the
// size 0xFFFFFFFF reads as empty.

//! std::string through a free operator, which beats the member template: the same bytes as the member one (length,
//! characters), but read character by character and without the length check.
inline VPStream& operator<<(VPStream& saveTo, const std::string& readFrom)
{
	saveTo << static_cast<unsigned int>(readFrom.size());
	for (std::string::const_iterator it = readFrom.begin(); it != readFrom.end(); ++it)
		saveTo << *it;
	return saveTo;
}

inline VPStream& operator>>(VPStream& loadFrom, std::string& writeTo)
{
	unsigned int count = 0;
	loadFrom >> count;
	writeTo.clear();
	for (unsigned int i = 0; i < count; ++i)
	{
		char c;
		loadFrom >> c;
		writeTo.push_back(c);
	}
	return loadFrom;
}

template<typename FirstType, typename SecondType>
VPStream& operator<<(VPStream& saveTo, const std::pair<FirstType, SecondType>& readFrom)
{
	saveTo << readFrom.first;
	saveTo << readFrom.second;
	return saveTo;
}

template<typename FirstType, typename SecondType>
VPStream& operator>>(VPStream& loadFrom, std::pair<FirstType, SecondType>& writeTo)
{
	loadFrom >> writeTo.first;
	loadFrom >> writeTo.second;
	return loadFrom;
}

template<typename ContainerType>
void VPStreamWriteContainer(VPStream& saveTo, const ContainerType& readFrom)
{
	saveTo << static_cast<unsigned int>(readFrom.size());
	for (typename ContainerType::const_iterator it = readFrom.begin(); it != readFrom.end(); ++it)
		saveTo << *it;
}

// Each standard library keeps the elements of a hash container in its own order. They are written in key order, so that
// the same game gives the same bytes in every build.
struct VPStreamLessByKey
{
	template<typename KeyType, typename ElementType>
	bool operator()(const std::pair<const KeyType, ElementType>* left, const std::pair<const KeyType, ElementType>* right) const
	{
		return left->first < right->first;
	}
	template<typename KeyType>
	bool operator()(const KeyType* left, const KeyType* right) const { return *left < *right; }
};

template<typename ContainerType>
void VPStreamWriteHashContainer(VPStream& saveTo, const ContainerType& readFrom)
{
	std::vector<const typename ContainerType::value_type*> sorted;
	sorted.reserve(readFrom.size());
	for (typename ContainerType::const_iterator it = readFrom.begin(); it != readFrom.end(); ++it)
		sorted.push_back(&*it);
	std::sort(sorted.begin(), sorted.end(), VPStreamLessByKey());

	saveTo << static_cast<unsigned int>(sorted.size());
	for (size_t i = 0; i < sorted.size(); ++i)
		saveTo << *sorted[i];
}

template<typename ElementType, typename ContainerType>
void VPStreamReadSequence(VPStream& loadFrom, ContainerType& writeTo)
{
	writeTo.clear();
	unsigned int count = 0;
	loadFrom >> count;
	if (count == 0xFFFFFFFF)
		return;
	for (unsigned int i = 0; i < count; ++i)
	{
		ElementType v;
		loadFrom >> v;
		writeTo.push_back(v);
	}
}

template<typename ElementType, typename ContainerType>
void VPStreamReadAssociative(VPStream& loadFrom, ContainerType& writeTo)
{
	writeTo.clear();
	unsigned int count = 0;
	loadFrom >> count;
	if (count == 0xFFFFFFFF)
		return;
	for (unsigned int i = 0; i < count; ++i)
	{
		ElementType e;
		loadFrom >> e;
		writeTo.insert(e);
	}
}

template<typename ElementType>
VPStream& operator<<(VPStream& saveTo, const std::vector<ElementType>& readFrom)
{
	VPStreamWriteContainer(saveTo, readFrom);
	return saveTo;
}
template<typename ElementType>
VPStream& operator>>(VPStream& loadFrom, std::vector<ElementType>& writeTo)
{
	VPStreamReadSequence<ElementType>(loadFrom, writeTo);
	return loadFrom;
}

template<typename ElementType>
VPStream& operator<<(VPStream& saveTo, const std::list<ElementType>& readFrom)
{
	VPStreamWriteContainer(saveTo, readFrom);
	return saveTo;
}
template<typename ElementType>
VPStream& operator>>(VPStream& loadFrom, std::list<ElementType>& writeTo)
{
	VPStreamReadSequence<ElementType>(loadFrom, writeTo);
	return loadFrom;
}

template<typename ElementType>
VPStream& operator<<(VPStream& saveTo, const std::deque<ElementType>& readFrom)
{
	VPStreamWriteContainer(saveTo, readFrom);
	return saveTo;
}
template<typename ElementType>
VPStream& operator>>(VPStream& loadFrom, std::deque<ElementType>& writeTo)
{
	VPStreamReadSequence<ElementType>(loadFrom, writeTo);
	return loadFrom;
}

template<typename ElementType>
VPStream& operator<<(VPStream& saveTo, const std::set<ElementType>& readFrom)
{
	VPStreamWriteContainer(saveTo, readFrom);
	return saveTo;
}
template<typename ElementType>
VPStream& operator>>(VPStream& loadFrom, std::set<ElementType>& writeTo)
{
	VPStreamReadAssociative<ElementType>(loadFrom, writeTo);
	return loadFrom;
}

template<typename KeyType>
VPStream& operator<<(VPStream& saveTo, const std::tr1::unordered_set<KeyType>& readFrom)
{
	VPStreamWriteHashContainer(saveTo, readFrom);
	return saveTo;
}
template<typename KeyType>
VPStream& operator>>(VPStream& loadFrom, std::tr1::unordered_set<KeyType>& writeTo)
{
	VPStreamReadAssociative<KeyType>(loadFrom, writeTo);
	return loadFrom;
}

// Maps: the elements are (key, value) pairs. Read as pair<Key, Value>, not pair<const Key, Value>.
template<typename KeyType, typename ElementType>
VPStream& operator<<(VPStream& saveTo, const std::map<KeyType, ElementType>& readFrom)
{
	VPStreamWriteContainer(saveTo, readFrom);
	return saveTo;
}
template<typename KeyType, typename ElementType>
VPStream& operator>>(VPStream& loadFrom, std::map<KeyType, ElementType>& writeTo)
{
	VPStreamReadAssociative<std::pair<KeyType, ElementType> >(loadFrom, writeTo);
	return loadFrom;
}

#ifndef VP_NEWER_STD_LIBRARY // there it is the same type as unordered_map
template<typename KeyType, typename ElementType>
VPStream& operator<<(VPStream& saveTo, const stdext::hash_map<KeyType, ElementType>& readFrom)
{
	VPStreamWriteHashContainer(saveTo, readFrom);
	return saveTo;
}
template<typename KeyType, typename ElementType>
VPStream& operator>>(VPStream& loadFrom, stdext::hash_map<KeyType, ElementType>& writeTo)
{
	VPStreamReadAssociative<std::pair<KeyType, ElementType> >(loadFrom, writeTo);
	return loadFrom;
}
#endif

template<typename KeyType, typename ElementType>
VPStream& operator<<(VPStream& saveTo, const std::tr1::unordered_map<KeyType, ElementType>& readFrom)
{
	VPStreamWriteHashContainer(saveTo, readFrom);
	return saveTo;
}
template<typename KeyType, typename ElementType>
VPStream& operator>>(VPStream& loadFrom, std::tr1::unordered_map<KeyType, ElementType>& writeTo)
{
	VPStreamReadAssociative<std::pair<KeyType, ElementType> >(loadFrom, writeTo);
	return loadFrom;
}

//------------------------------------------------------------------------------
// The legacy spelling (TEMPORARY, interface migration)
//------------------------------------------------------------------------------
#define FDataStream VPStream
#define ArrayWrapper VPArrayWrapper

#endif
