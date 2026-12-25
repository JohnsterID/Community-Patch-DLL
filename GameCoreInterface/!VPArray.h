#pragma once
#ifndef INCLUDED_VP_ARRAY
#define INCLUDED_VP_ARRAY

// DRAFT for review.

#include "!VPBasicTypes.h"

//! A read-only run of count elements, valid for the call it is passed to. Passed by const reference.
template<class T>
struct ConstArray {
	const T* data;            //!< NULL if count is 0
	VPInterface::uint32 count;

	static ConstArray make(const T* data, VPInterface::uint32 count) { ConstArray a; a.data = data; a.count = count; return a; }
	static ConstArray empty() { return make(0, 0); }
	const T& operator[](VPInterface::uint32 i) const { return data[i]; }
};

//! A caller's buffer of count elements that the callee fills, valid for the call it is passed to. Passed by const
//! reference (the elements are writable, the wrapper is not).
template<class T>
struct Array {
	T* data;                  //!< NULL if count is 0
	VPInterface::uint32 count;

	static Array make(T* data, VPInterface::uint32 count) { Array a; a.data = data; a.count = count; return a; }
	static Array empty() { return make(0, 0); }
	T& operator[](VPInterface::uint32 i) const { return data[i]; }
};

#endif
