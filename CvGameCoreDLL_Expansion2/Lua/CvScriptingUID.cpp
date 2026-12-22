#include "CvGameCoreDLLPCH.h"
#include "!CvScriptingUID.h"

// The UID system behind ScriptingUID (!CvScriptingUID.h): the records that give every UIDObject its id. Not Lua
// specific: the gamecore and its interfaces (Interface/VpObjectHandles.h) use the ids too.

namespace UIDSystem {

	namespace {
		static const size_t PAGE_BITS = 16;
		static const size_t PAGE_NUM_RECORDS = 1 << PAGE_BITS;
		static const size_t INDEX_IN_PAGE_BITMASK = PAGE_NUM_RECORDS-1;
		static const size_t MAX_PAGES = 1 << (INDEX_BITS - PAGE_BITS);
		static const index_t MAX_INDEX = (index_t)INDEX_BITMASK;
		
		struct RecordPage { UID_RECORD data[PAGE_NUM_RECORDS]; };
		
		// Pages are allocated once and never move, so reading a record needs no lock:
		// a page pointer is always written before high_index is raised past it.
		// No constructor on purpose: the members are zero-initialized before any dynamic
		// initialization, so objects with static storage in other TUs can acquire UIDs safely.
		static struct PageTable {
			RecordPage* pages[MAX_PAGES];
			volatile index_t high_index;
			bool deleted;
			~PageTable() {
				deleted = true;
				for (size_t i = 0; i < MAX_PAGES; ++i) { delete pages[i]; pages[i] = NULL; }
			}
		} page_table;
		
		// The records' own lock: ids are also taken and released outside the game state (copies of deals on the UI
		// thread, static storage), where the gamecore's locks (!VpThreading.h) are not to be had. Held for a few
		// instructions, with nothing else acquired inside. Zero-initialized, so it works before any constructor runs.
		volatile LONG s_lRecordLock = 0;
		class RecordLock
		{
		public:
			RecordLock() { while(InterlockedCompareExchange(&s_lRecordLock, 1, 0) != 0) Sleep(0); }
			~RecordLock() { InterlockedExchange(&s_lRecordLock, 0); }

		private:
			RecordLock(const RecordLock&);
			RecordLock& operator=(const RecordLock&);
		};

		static serial_t serial_number = 0;
		static index_t unused_chain_start_index = 0;
		
		static ttag_t tag_counter = 0;
		
		UID_RECORD& idxToRecUnsafe(index_t index) { --index; return page_table.pages[index>>PAGE_BITS]->data[index&INDEX_IN_PAGE_BITMASK]; }
	}

	bool isShutdown() { return page_table.deleted; }
	
	const UID_RECORD* getRecordFromIndex(index_t index) {
		return (index && index <= page_table.high_index && !page_table.deleted) ? &idxToRecUnsafe(index) : NULL;
	}
	
	void* validObject(uid_t uid) {
		const UID_RECORD* rec = getRecordFromIndex((index_t)(uid&INDEX_BITMASK));
		return (rec && (*rec)==uid) ? rec->obj : NULL ;
	}
	
	void UIDObjectBase::syncRegisterType(ttag_t* tag, const char* name)
	{
		{
		RecordLock kLock;
		if(tag && !(*tag))
		{
			ASSERT(tag_counter != (ttag_t)-1, "UIDSystem: out of type tags");
			*tag = ++tag_counter;
		}
		}
	}

	void UIDObjectBase::syncAcquireUID(UID_RECORD** rec, void* obj, ttag_t type_tag)
	{
		if (page_table.deleted) {*rec = NULL; return;}
		
		{
		RecordLock kLock;
		
		index_t index = 0;
		if (unused_chain_start_index)
		{
			index = unused_chain_start_index;
			*rec = &idxToRecUnsafe(index);
			unused_chain_start_index = (**rec).index();
		}
		else
		{
			index = page_table.high_index + 1;
			if (index > MAX_INDEX)
			{
				ASSERT(false, "UIDSystem: out of UID records");
				*rec = NULL;
				return;
			}
			RecordPage*& page = page_table.pages[(index-1) >> PAGE_BITS];
			if (!page) { page = new RecordPage; }
			*rec = &idxToRecUnsafe(index);
			// Make sure the page pointer is visible before readers can see the new high_index.
			MemoryBarrier();
			page_table.high_index = index;
		}
		UID_RECORD& record = **rec;
		record.obj = obj;
		record.setIndex(index);
		record.setTypeTag(type_tag);
		record.setSerial(++serial_number);
		
		}
	}

	void UIDObjectBase::syncReleaseUID(UID_RECORD** rec)
	{
		if (!rec || !(*rec)) return;
		if (page_table.deleted) {*rec = NULL; return;}
		
		{
		RecordLock kLock;
		
		UID_RECORD& record = **rec;
		*rec = NULL;
		index_t index = unused_chain_start_index;
		unused_chain_start_index = record.index();
		record.invalidate(index);
		
		}
		
		
		ScriptingEvents.INVALIDATE_OBJECT_SYNC.Hook();
		
	}
}
