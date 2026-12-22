#include "CvGameCoreDLLPCH.h"
#include "!VpThreading.h"

// One mutex guards the state below; it is only ever held for a few instructions. Threads wait on manual-reset events
// that mirror whether a request could be granted right now, and check again under the mutex when they wake up.

namespace Threading
{
	namespace
	{
		class LockState
		{
		public:
			LockState()
				: updateThread(0)
				, writer(0)
				, writeDepth(0)
				, exclusiveReader(0)
				, exclusiveDepth(0)
				, readers(0)
				, waitingWriters(0)
				, waiting(0)
				, readDepthSlot(TlsAlloc())
				, readable(CreateEvent(NULL, TRUE, TRUE, NULL))
				, writable(CreateEvent(NULL, TRUE, TRUE, NULL))
				, exclusiveFree(CreateEvent(NULL, TRUE, TRUE, NULL))
			{
				InitializeCriticalSection(&mutex);
				PRECONDITION(readDepthSlot != TLS_OUT_OF_INDEXES && readable != NULL && writable != NULL && exclusiveFree != NULL, "Threading: out of system resources");
			}
			// No destructor: objects with static storage may still use the locks during shutdown.

			void enter() { EnterCriticalSection(&mutex); }
			void leave() { LeaveCriticalSection(&mutex); }

			// Call with the mutex held
			bool canRead() const { return writer == 0 && waitingWriters == 0; }
			bool canWrite() const { return writer == 0 && readers == 0; }
			void stateChanged()
			{
				if(waiting > 0)
					updateEvents();
			}
			void updateEvents()
			{
				if(canRead()) SetEvent(readable); else ResetEvent(readable);
				if(canWrite()) SetEvent(writable); else ResetEvent(writable);
				if(exclusiveReader == 0) SetEvent(exclusiveFree); else ResetEvent(exclusiveFree);
			}
			//! Leaves the mutex, waits, and enters it again. The caller has to check its condition again.
			void wait(HANDLE event)
			{
				++waiting;
				updateEvents();
				leave();
				WaitForSingleObject(event, INFINITE);
				enter();
				--waiting;
			}

			// The calling thread's own depth: no mutex needed
			int readDepth() const { return (int)(INT_PTR)TlsGetValue(readDepthSlot); }
			void setReadDepth(int depth) { TlsSetValue(readDepthSlot, (void*)(INT_PTR)depth); }

			//! Waits for the read lock and takes it with the given depth. The caller must hold no lock.
			void acquireRead(int depth)
			{
				enter();
				while(!canRead())
					wait(readable);
				++readers;
				stateChanged();
				leave();
				setReadDepth(depth);
			}
			void releaseRead()
			{
				setReadDepth(0);
				enter();
				--readers;
				stateChanged();
				leave();
			}
			//! Takes the exclusive part, and the read lock (depth 1) too if the caller does not hold it yet. The caller
			//! must hold neither the write lock nor the exclusive part. False if it would have to wait and may not.
			bool acquireExclusive(int depth, bool mayWait)
			{
				// A thread that already reads must not queue behind a waiting writer, which waits for that very thread
				const bool bReading = readDepth() > 0;
				enter();
				while(exclusiveReader != 0 || (!bReading && !canRead()))
				{
					if(!mayWait)
					{
						leave();
						return false;
					}
					wait(exclusiveReader != 0 ? exclusiveFree : readable);
				}
				exclusiveReader = GetCurrentThreadId();
				exclusiveDepth = depth;
				if(!bReading)
					++readers;
				stateChanged();
				leave();
				if(!bReading)
					setReadDepth(1);
				return true;
			}
			//! Gives up the exclusive part only; the read lock stays.
			void releaseExclusive()
			{
				enter();
				exclusiveDepth = 0;
				exclusiveReader = 0;
				stateChanged();
				leave();
			}
			//! Waits for the write lock and takes it with the given depth. The caller must hold no lock, and the mutex.
			void acquireWriteInMutex(int depth)
			{
				++waitingWriters;
				stateChanged();
				while(!canWrite())
					wait(writable);
				--waitingWriters;
				writer = GetCurrentThreadId();
				writeDepth = depth;
				stateChanged();
			}
			void releaseWrite()
			{
				enter();
				writeDepth = 0;
				writer = 0;
				stateChanged();
				leave();
			}

			// A thread may compare these with its own id without the mutex: only the thread itself sets or clears its id
			volatile DWORD updateThread;
			volatile DWORD writer;
			volatile DWORD exclusiveReader;
			int writeDepth;     // only touched by the writer
			int exclusiveDepth; // only touched by the exclusive reader
			int readers;    // threads, not nested requests
			int waitingWriters;
			int waiting;    // threads inside wait(); the events are only kept up to date for them
			const DWORD readDepthSlot;
			const HANDLE readable;
			const HANDLE writable;
			const HANDLE exclusiveFree;

		private:
			LockState(const LockState&);
			LockState& operator=(const LockState&);

			CRITICAL_SECTION mutex;
		};

		LockState s_state;
	}

	//--------------------------------------------------------------------------
	bool isUpdateThread() { return s_state.updateThread == GetCurrentThreadId(); }
	bool isBusy() { return s_state.updateThread != 0; }
	bool hasWriteLock() { return s_state.writer == GetCurrentThreadId(); }
	bool hasReadLock() { return hasWriteLock() || s_state.readDepth() > 0; }

	//--------------------------------------------------------------------------
	bool beginUpdate()
	{
		if(hasReadLock())
		{
			ASSERT(false, "Threading: an update must not begin on a thread that holds a lock");
			return false;
		}

		s_state.enter();
		// The same condition as for a reader: an update waits for the writer, and for writers that were there first
		while(s_state.updateThread == 0 && !s_state.canRead())
			s_state.wait(s_state.readable);
		const bool bGranted = s_state.updateThread == 0;
		if(bGranted)
			s_state.updateThread = GetCurrentThreadId();
		s_state.leave();

		ASSERT(bGranted, "Threading: an update is already running");
		return bGranted;
	}

	void endUpdate()
	{
		if(!isUpdateThread())
		{
			ASSERT(false, "Threading: endUpdate on a thread that is not updating");
			return;
		}
		ASSERT(!hasReadLock(), "Threading: the update ends while its thread still holds a lock");
		s_state.enter();
		s_state.updateThread = 0;
		s_state.leave();
	}

	//--------------------------------------------------------------------------
	void beginRead()
	{
		if(hasWriteLock())
		{
			++s_state.writeDepth;
			return;
		}
		const int iDepth = s_state.readDepth();
		if(iDepth > 0)
			s_state.setReadDepth(iDepth + 1);
		else
			s_state.acquireRead(1);
	}

	void endRead()
	{
		if(hasWriteLock())
		{
			endWrite();
			return;
		}
		const int iDepth = s_state.readDepth();
		if(iDepth > 1)
			s_state.setReadDepth(iDepth - 1);
		else if(iDepth == 1)
			s_state.releaseRead();
		else
			ASSERT(false, "Threading: endRead without a lock");
	}

	//--------------------------------------------------------------------------
	// Every exclusive read also counts as a read, so the read depth covers both.
	static bool beginExclusiveRead(bool bMayWait)
	{
		if(hasWriteLock())
		{
			++s_state.writeDepth;
			return true;
		}
		if(s_state.exclusiveReader == GetCurrentThreadId())
		{
			++s_state.exclusiveDepth;
			s_state.setReadDepth(s_state.readDepth() + 1);
			return true;
		}
		const int iReadDepth = s_state.readDepth();
		if(!s_state.acquireExclusive(1, bMayWait))
			return false;
		s_state.setReadDepth(iReadDepth + 1);
		return true;
	}

	void beginExclusiveRead() { beginExclusiveRead(true); }
	bool tryBeginExclusiveRead() { return beginExclusiveRead(false); }

	void endExclusiveRead()
	{
		if(hasWriteLock())
		{
			endWrite();
			return;
		}
		if(s_state.exclusiveReader != GetCurrentThreadId())
		{
			ASSERT(false, "Threading: endExclusiveRead without the lock");
			return;
		}
		if(s_state.exclusiveDepth > 1)
			--s_state.exclusiveDepth;
		else
			s_state.releaseExclusive();
		endRead();
	}

	//--------------------------------------------------------------------------
	bool beginWrite()
	{
		if(hasWriteLock())
		{
			++s_state.writeDepth;
			return true;
		}
		if(s_state.readDepth() > 0)
		{
			ASSERT(false, "Threading: the write lock was requested while holding the read lock");
			return false;
		}

		s_state.enter();
		const bool bGranted = s_state.updateThread == 0 || isUpdateThread();
		if(bGranted)
			s_state.acquireWriteInMutex(1);
		s_state.leave();

		ASSERT(bGranted, "Threading: the write lock was requested while another thread is updating");
		return bGranted;
	}

	void endWrite()
	{
		if(!hasWriteLock())
		{
			ASSERT(false, "Threading: endWrite without the write lock");
			return;
		}
		if(s_state.writeDepth > 1)
			--s_state.writeDepth;
		else
			s_state.releaseWrite();
	}

	//--------------------------------------------------------------------------
	LiftScope::LiftScope()
		: m_writeDepth(hasWriteLock() ? s_state.writeDepth : 0)
		, m_readDepth(s_state.readDepth())
		, m_exclusiveDepth(s_state.exclusiveReader == GetCurrentThreadId() ? s_state.exclusiveDepth : 0)
	{
		if(m_exclusiveDepth > 0)
			s_state.releaseExclusive();
		if(m_writeDepth > 0)
			s_state.releaseWrite();
		else if(m_readDepth > 0)
			s_state.releaseRead();
	}

	LiftScope::~LiftScope()
	{
		if(m_writeDepth == 0 && m_readDepth == 0)
			return;
		PRECONDITION(!hasReadLock(), "Threading: a lock acquired inside a LiftScope was not released");
		if(m_writeDepth > 0)
		{
			// Never refused: an update that began on another thread meanwhile is not the caller's bug. It only waits.
			s_state.enter();
			s_state.acquireWriteInMutex(m_writeDepth);
			s_state.leave();
		}
		else if(m_exclusiveDepth > 0)
		{
			s_state.acquireExclusive(m_exclusiveDepth, true);
			s_state.setReadDepth(m_readDepth);
		}
		else
			s_state.acquireRead(m_readDepth);
	}
}
