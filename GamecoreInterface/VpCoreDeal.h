#pragma once
#ifndef INCLUDED_VP_CORE_DEAL
#define INCLUDED_VP_CORE_DEAL

// DRAFT for review.
//
// IDeal: a deal between two players. IGameDeals: the deals of the game. Both read-only.
// Rules for all game objects (lifetime, locks, handles): !VpGameObjects.h.
//
// Deals are kept by value in lists, so a deal goes away easily: any change to a list can end the deals in it. A copy is
// a new deal with a handle of its own.

#include "!VpBasicTypes.h"
#include "!VpGameObjects.h"
#include "!VpStreamBase.h"

struct IDeal {
	//! The raw value of the deal's handle.
	virtual VpInterface::uint64 getUID() const = 0;
	DealHandle getHandle() const { return DealHandle::fromUID(getUID()); }
	//! The other side of the deal, seen from player.
	virtual VpInterface::int32 getOtherPlayer(VpInterface::int32 player) const = 0;
	//! Writes the deal, e.g. into a network message. Read it with IGameUnsafe::readDeal.
	virtual void write(VpStreamBase* stream) const = 0;
};

struct IGameDeals {
	// Proposed: waiting for an answer
	//! The player that player has proposed a deal to; NO_PLAYER: none.
	virtual VpInterface::int32 hasMadeProposal(VpInterface::int32 player) const = 0;
	virtual bool proposedDealExists(VpInterface::int32 fromPlayer, VpInterface::int32 toPlayer) const = 0;
	//! NULL: none.
	virtual IDeal* getProposedDeal(VpInterface::int32 fromPlayer, VpInterface::int32 toPlayer) const = 0;

	// In force, and ended
	virtual VpInterface::uint32 getNumCurrentDeals(VpInterface::int32 player) const = 0;
	virtual IDeal* getCurrentDeal(VpInterface::int32 player, VpInterface::uint32 index) const = 0; //!< NULL: none
	virtual VpInterface::uint32 getNumHistoricDeals(VpInterface::int32 player) const = 0;
	virtual IDeal* getHistoricDeal(VpInterface::int32 player, VpInterface::uint32 index) const = 0; //!< NULL: none

	// Scratch
	//! The one temporary deal of the game. Never NULL.
	virtual IDeal* getTempDeal() const = 0;
	//! A deal made with IGameUnsafe::createScratchDeal, by the id that returned. NULL: none.
	virtual IDeal* getScratchDeal(VpInterface::uint32 id) const = 0;
};

#endif
