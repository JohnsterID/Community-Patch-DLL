#pragma once
#ifndef INCLUDED_VP_CORE_SYNC_ARCHIVE
#define INCLUDED_VP_CORE_SYNC_ARCHIVE

// DRAFT for review.
//
// ISyncArchive: the synced members of one player, city, unit or plot, for the sync checks of a network multiplayer
// game. They find clients whose games have drifted apart, and repair small differences.
//
// - The engine calls INetworkResponses::sendSyncChecks at a moment that is the same in the command stream for everyone.
//   The gamecore then sends the members that have changed since its last check, one message per object, with
//   IEngineNetwork::send*SyncCheck. Each object is sent by one client only: the one whose player owns it, or the host
//   for the AI players.
// - Every other client that gets such a message looks the object up and passes the data to its archive: compare, and if
//   that returns false, apply. An object that does not exist there cannot be repaired: the engine should resync.
//
// The data is opaque to the engine. Data that another version of the gamecore has sent is recognized: compare logs it
// and returns true, apply does nothing.

#include "!VPArray.h"
#include "!VPBasicTypes.h"

struct ISyncArchive {
	//! Compares the sender's values with the own ones and logs every member that differs. true: all are the same.
	//! Needs the read lock.
	virtual bool compare(const ConstArray<VPInterface::uint8>& data) const = 0;
	//! Takes over the sender's values, except for members that are only compared. A unit whose position changes is also
	//! moved to its new plot. Changes the game; the same rules as for INetworkResponses.
	virtual void apply(const ConstArray<VPInterface::uint8>& data) = 0;
};

#endif
