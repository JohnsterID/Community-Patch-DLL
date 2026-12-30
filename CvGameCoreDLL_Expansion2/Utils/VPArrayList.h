#pragma once
#ifndef INCLUDED_VP_ARRAY_LIST
#define INCLUDED_VP_ARRAY_LIST

#include <vector>

/// A list stored as an array, with a node-pointer interface: head() / next(p) / prev(p) / tail() iterate, getAt(i)
/// indexes, and nodes are inserted and deleted by pointer. Replaces FirePlace's FFastSmallFixedList with the same
/// behaviour, minus its fixed local storage.
///
/// Nodes are elements of the array, so:
/// - Any insertion may invalidate every node pointer (when the array grows).
/// - Inserting or deleting moves the nodes behind it: pointers to them then point to other elements. deleteNode()
///   returns the node that took the deleted node's place, to continue an iteration with.
/// Do not hold node pointers across changes to the list; iterate over a copy if the loop body may change the list.
///
/// Elements are copied with their copy constructor and assignment. Capacity is kept when nodes are removed or the
/// list is cleared.
template<class T>
class VPArrayList
{
public:
	void clear() { m_vec.clear(); }

	int getLength() const { return (int)m_vec.size(); }

	/// The node at iIndex, or NULL if iIndex is out of range.
	T* getAt(int iIndex) { return (unsigned int)iIndex < m_vec.size() ? &m_vec[iIndex] : NULL; }
	const T* getAt(int iIndex) const { return (unsigned int)iIndex < m_vec.size() ? &m_vec[iIndex] : NULL; }

	/// First / last node, or NULL if the list is empty.
	T* head() { return getAt(0); }
	const T* head() const { return getAt(0); }
	T* tail() { return getAt(getLength() - 1); }
	const T* tail() const { return getAt(getLength() - 1); }

	/// The node after / before pNode, or NULL at the end of the list. pNode must be a node of this list.
	T* next(const T* pNode) { return getAt(indexOf(pNode) + 1); }
	const T* next(const T* pNode) const { return getAt(indexOf(pNode) + 1); }
	T* prev(const T* pNode) { return getAt(indexOf(pNode) - 1); }
	const T* prev(const T* pNode) const { return getAt(indexOf(pNode) - 1); }

	/// Inserts a copy of *pData at the end / at the beginning / before the node pBefore (which must be a node of this
	/// list).
	void insertAtEnd(const T* pData) { m_vec.push_back(*pData); }
	void insertAtBeginning(const T* pData) { m_vec.insert(m_vec.begin(), *pData); }
	void insertBefore(const T* pData, const T* pBefore) { m_vec.insert(m_vec.begin() + indexOf(pBefore), *pData); }

	/// Removes pNode. Returns the node now at its position (the one that followed it), or NULL if it was the last.
	T* deleteNode(const T* pNode)
	{
		const int iIndex = indexOf(pNode);
		if((unsigned int)iIndex >= m_vec.size())
		{
			// Not a node of this list (e.g. a stale pointer into an emptied list)
			ASSERT(false, "deleteNode called with a node that is not in the list");
			return NULL;
		}
		m_vec.erase(m_vec.begin() + iIndex);
		return getAt(iIndex);
	}

	/// Swaps the nodes at iIndex and iIndex + 1, if both exist.
	void swapUp(int iIndex)
	{
		if(iIndex >= 0 && iIndex + 1 < getLength())
			std::swap(m_vec[iIndex], m_vec[iIndex + 1]);
	}

private:
	int indexOf(const T* pNode) const { return m_vec.empty() ? -1 : (int)(pNode - &m_vec[0]); }

	std::vector<T> m_vec;
};

#endif
