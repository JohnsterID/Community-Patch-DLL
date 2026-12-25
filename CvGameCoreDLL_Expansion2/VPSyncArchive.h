#pragma once
#ifndef VPSYNCARCHIVE_H
#define VPSYNCARCHIVE_H

#include "VPCoreSyncArchive.h"

// Sync vars: the members of players, cities, units and plots that network multiplayer games compare between the clients
// (see VPCoreSyncArchive.h). Each of the four classes lists them after its declaration:
//
//	SYNC_ARCHIVE_BEGIN(CvPlot)
//	SYNC_ARCHIVE_VAR(char, m_cContinentType)
//	SYNC_ARCHIVE_END()
//
// has SYNC_ARCHIVE_MEMBER(CvPlot) in its declaration, and attaches the archive in its constructor
// (m_syncArchive.attach(this, getSyncTable(*this)), see VPSyncTable.h). A sync var is no object: there is one table per
// class (VPSyncTable), and each object only keeps a copy of the values it has sent, and only in a network game.

template<typename Container>
struct VPSyncVarList;

class VPSyncArchive;
struct VPSyncTable;

//! Takes over the values of a received sync check. Specialize it (declare that next to the class's list of sync vars) if
//! something outside of the synced members has to follow: see CvUnit.
template<typename Container>
void customApply(Container& object, VPSyncArchive& archive, const ConstArray<VPInterface::uint8>& data);

// In the container's class declaration: the archive, and access to the private members for its list
#define SYNC_ARCHIVE_MEMBER(containerType) \
	friend struct VPSyncVarList<containerType>; \
	VPSyncArchive m_syncArchive;

// Begins a container's list of sync vars
#define SYNC_ARCHIVE_BEGIN(containerType) \
template<> struct VPSyncVarList<containerType> { \
	enum { FIRST_VAR_ = __COUNTER__ + 1 }; \
	template<typename Visitor> \
	static void visit(const containerType& container, Visitor& visitor) {

// One synced member. memberType must be exactly its type (a pointer does not convert). It is used here directly and never
// passed on to another macro, so a type with commas (SYNC_ARCHIVE_VAR_TYPE) works.
#define SYNC_ARCHIVE_VAR(memberType, memberName) \
		visitor.template var<memberType>(__COUNTER__ - FIRST_VAR_, #memberName, #memberType, &container.memberName, true);

// Same as SYNC_ARCHIVE_VAR, but a received sync check only compares the value and does not write it.
// Use it for counters that the game keeps up to date from other state which is not in the sync check
// (worked plots, production queues, city-state friendships...): a written value would no longer match
// that state, and the difference would stay when the state itself agrees again.
#define SYNC_ARCHIVE_VAR_COMPARE_ONLY(memberType, memberName) \
		visitor.template var<memberType>(__COUNTER__ - FIRST_VAR_, #memberName, #memberType, &container.memberName, false);

// Ends a container's list of sync vars
#define SYNC_ARCHIVE_END() } \
	enum { NUM_VARS = __COUNTER__ - FIRST_VAR_ }; \
};

// Expands into what you pass it
// Useful if you need to pass multiple template parameters since the preprocessor wont cooperate otherwise
// Feel free to move this to another file and give it a better name
#define SYNC_ARCHIVE_VAR_TYPE(...) __VA_ARGS__

//! The sync archive of one object.
class VPSyncArchive : public ISyncArchive
{
public:
	VPSyncArchive();
	virtual ~VPSyncArchive();

	//! For the object's constructor; table: getSyncTable(*this).
	void attach(void* pObject, const VPSyncTable& kTable);

	//! Starts to track changes: the first check sends what differs from the types' default values...
	void startFromDefaults();
	//! ... or from the current values. Both start over if the archive is tracking already.
	void startFromCurrentValues();
	//! The object is about to be reused: start over from the default values, if tracking.
	void restart();
	void stop();

	//! Writes the members that have changed since the last call to data, in place of its contents. false: none.
	//! Does nothing unless the archive is tracking.
	bool collectChanges(std::vector<VPInterface::uint8>& data);

	virtual bool compare(const ConstArray<VPInterface::uint8>& data) const;
	virtual void apply(const ConstArray<VPInterface::uint8>& data);

	//! Only writes the values into the members, for customApply.
	void applyValues(const ConstArray<VPInterface::uint8>& data);

private:
	VPSyncArchive(const VPSyncArchive&);
	VPSyncArchive& operator=(const VPSyncArchive&);

	void* m_pObject;
	const VPSyncTable* m_pTable;
	char* m_pSentValues; // the values last sent, laid out by the table; NULL: not tracking
};

#endif // VPSYNCARCHIVE_H
