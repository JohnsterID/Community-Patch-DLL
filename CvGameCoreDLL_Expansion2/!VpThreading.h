#pragma once
#ifndef INCLUDED_VP_THREADING
#define INCLUDED_VP_THREADING

// Who may touch the game state, and when. The gamecore owns these locks; they replace the exe's game core lock.
//
// Update: the span of CvGame::update. The thread inside it is the update thread, and the gamecore is busy meanwhile.
//         An update holds neither lock by itself, so other threads could keep reading while it runs. For now
//         CvGame::update also takes the write lock, which keeps them out except inside a LiftScope.
// Read:   shared. Every thread other than the update thread needs it to read game state.
// Write:  exclusive. Every thread other than the update thread needs it to change game state, and can only get it
//         while the gamecore is not busy. The update thread needs it only for what a reader cannot survive, above all
//         destroying objects.
//
//   Request             Waits for                          Refused if
//   beginUpdate         the writer, and waiting writers    an update is running, or the caller holds a lock
//   beginRead           the writer, and waiting writers    never
//   beginExclusiveRead  the same, and the exclusive        never
//                       reader
//   beginWrite          the writer and all readers         the caller holds only a read lock, or
//                                                          another thread is updating
//
// Exclusive read: a read lock that only one thread can have at a time. Plain readers are not kept out. For functions
//         that only read game state but share scratch data or a cache between threads. Internal to the gamecore, and
//         temporary: each such function should get data of its own per thread, and then use the plain read lock.
//
// - All locks are recursive. A nested request never waits.
// - Either read inside write is allowed and just nests the write lock. Exclusive read inside read is fine too. Write
//   inside either read is refused: two threads doing it would wait for each other forever.
// - A refused request is a bug in the caller. It asserts, returns false, and must not be paired with an end call.
// - Every end call comes from the thread that made the begin call.
// - Lock order: the scripting system's lock comes first. Script events are therefore fired inside a LiftScope:
//   otherwise the other thread can hold the script lock and wait for ours.
// - Hold the locks briefly. Never keep one while waiting for another thread or for the user.
//
// Prefer the scope classes below to the begin/end pairs.

namespace Threading
{
	//--------------------------------------------------------------------------
	// Begin/end pairs
	//--------------------------------------------------------------------------
	//! Makes the calling thread the update thread. Not recursive. False if refused.
	bool beginUpdate();
	void endUpdate();

	//! Acquires the read lock.
	void beginRead();
	void endRead();

	//! Acquires the read lock and keeps other exclusive readers out. Not part of IGameCore.
	void beginExclusiveRead();
	//! The same, but never waits: false, and nothing to end, if it would have to.
	bool tryBeginExclusiveRead();
	void endExclusiveRead();

	//! Acquires the write lock. False if refused.
	bool beginWrite();
	void endWrite();

	//--------------------------------------------------------------------------
	// Queries
	//--------------------------------------------------------------------------
	//! Is the calling thread inside CvGame::update?
	bool isUpdateThread();
	//! Is any thread inside CvGame::update? Only a snapshot, unless the caller is the update thread or holds the write
	//! lock: otherwise an update can begin or end right after the call.
	bool isBusy();
	//! Does the calling thread hold the read lock? Also true if it holds the write lock, which includes reading.
	//! False on the update thread unless it acquired a lock explicitly.
	bool hasReadLock();
	//! Does the calling thread hold the write lock? False on the update thread unless it acquired it explicitly.
	bool hasWriteLock();

	//--------------------------------------------------------------------------
	// Scopes: begin in the constructor, end in the destructor
	//--------------------------------------------------------------------------
	class UpdateScope
	{
	public:
		UpdateScope() : m_acquired(beginUpdate()) {}
		~UpdateScope() { if(m_acquired) endUpdate(); }
		//! False if the request was refused: do not update.
		bool acquired() const { return m_acquired; }

	private:
		UpdateScope(const UpdateScope&);
		UpdateScope& operator=(const UpdateScope&);

		const bool m_acquired;
	};

	class ReadScope
	{
	public:
		ReadScope() { beginRead(); }
		~ReadScope() { endRead(); }

	private:
		ReadScope(const ReadScope&);
		ReadScope& operator=(const ReadScope&);
	};

	class ExclusiveReadScope
	{
	public:
		enum Mode { WAIT, TRY };
		explicit ExclusiveReadScope(Mode mode = WAIT) : m_acquired(mode == WAIT ? (beginExclusiveRead(), true) : tryBeginExclusiveRead()) {}
		~ExclusiveReadScope() { if(m_acquired) endExclusiveRead(); }
		//! Always true with WAIT.
		bool acquired() const { return m_acquired; }

	private:
		ExclusiveReadScope(const ExclusiveReadScope&);
		ExclusiveReadScope& operator=(const ExclusiveReadScope&);

		const bool m_acquired;
	};

	class WriteScope
	{
	public:
		WriteScope() : m_acquired(beginWrite()) {}
		~WriteScope() { if(m_acquired) endWrite(); }
		//! False if the request was refused: do not write.
		bool acquired() const { return m_acquired; }

	private:
		WriteScope(const WriteScope&);
		WriteScope& operator=(const WriteScope&);

		const bool m_acquired;
	};

	//! The reverse: releases every level of whichever lock the calling thread holds (none is fine), and acquires as
	//! many again at the end. In between, other threads may read or change the game state, so nothing looked up before
	//! can be trusted afterwards.
	class LiftScope
	{
	public:
		LiftScope();
		~LiftScope();

	private:
		LiftScope(const LiftScope&);
		LiftScope& operator=(const LiftScope&);

		const int m_writeDepth;
		const int m_readDepth; // includes the exclusive ones
		const int m_exclusiveDepth;
	};
}

#endif
