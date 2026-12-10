#pragma once
#ifndef INCLUDED_VP_OBJECT_POOL
#define INCLUDED_VP_OBJECT_POOL

/// A pool of reusable objects of type T.
///
/// GetFreeObject() hands out an object, Release() takes it back for reuse; both are O(1). The pool owns every object
/// it ever created and deletes them all when it is destroyed, so the objects must not outlive the pool and must not be
/// deleted by the user.
///
/// A released object is handed out again as it was released: it is neither destroyed nor reset. Callers that need a
/// clean object must reset it themselves (e.g. clear a container before releasing it, which keeps its capacity for the
/// next user). New objects are value-initialized.
///
/// Released objects are reused last in, first out. Object addresses therefore depend on the order of Release() calls;
/// never let game logic depend on them (multiplayer determinism).
///
/// T must be a class type: the pool's elements derive from it. Not thread-safe. Not copyable.
///
/// Requirements on the use:
/// - Only release objects obtained from this pool's GetFreeObject().
/// - Release each object at most once per GetFreeObject() (a double release corrupts the free list).
template<class T>
class VpObjectPool {
	// Derives from T, so that Release() can convert the T* back with a static_cast
	struct ListElem : T {
		ListElem* next;     // chain of all elements, for destruction
		ListElem* nextFree; // chain of free elements
		explicit ListElem(ListElem* pNext) : T(), next(pNext), nextFree(NULL) {}
	};
	ListElem* freeChain;    // released elements, most recently released first
	ListElem* chain;        // every element the pool created, most recently created first
	VpObjectPool(const VpObjectPool&);
	VpObjectPool& operator=(const VpObjectPool&);
public:
	VpObjectPool() : freeChain(NULL), chain(NULL) {}

	/// Deletes every object the pool created, released or not.
	~VpObjectPool() {
		while(ListElem* tmp = chain) { chain = tmp->next; delete tmp; }
	}

	/// Returns obj to the pool for reuse. obj must come from GetFreeObject() and must not be used afterwards.
	void Release(T* obj) {
		ListElem* el = static_cast<ListElem*>(obj);
		el->nextFree = freeChain;
		freeChain = el;
	}

	/// Returns an object for exclusive use until it is released: a released one if there is any, otherwise a new one.
	T* GetFreeObject() {
		if(freeChain) { ListElem* ret = freeChain; freeChain = ret->nextFree; ret->nextFree = NULL; return ret; }
		chain = new ListElem(chain);
		return chain;
	}
};

#endif
