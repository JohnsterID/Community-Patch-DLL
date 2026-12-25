#pragma once
#ifndef INCLUDED_VP_CORE_IMPLEMENTATIONS
#define INCLUDED_VP_CORE_IMPLEMENTATIONS

// The gamecore's implementations of the interfaces that exist once. Internal: the engine gets them from IGamecore, and
// the gamecore itself calls its own classes. They hold no state, so they can be had at any time.

#include <string>
#include "VpCore.h"

IPregame* getPregameImplementation();
IWorldBuilderMaps* getWorldBuilderMapsImplementation();
IGameSetup* getGameSetupImplementation();
IGame* getGameImplementation();
IGameUnsafe* getGameUnsafeImplementation();
INetworkResponses* getNetworkResponsesImplementation();
IMap* getMapImplementation();
IGameDeals* getGameDealsImplementation();

//! Whether a proposed deal between the two is one of CvGameDeals' MP deals: network games with active diplomacy, unless
//! both are humans.
bool isNetworkDealWithAI(PlayerTypes eFromPlayer, PlayerTypes eToPlayer);

//! Fills an interface's text buffer: as much as fits, zero-terminated. Returns the length of the whole text without the
//! terminator.
inline VpInterface::uint32 copyText(const std::string& text, const Array<char>& buffer)
{
	if (buffer.count > 0)
	{
		const size_t length = text.size() < buffer.count ? text.size() : buffer.count - 1;
		memcpy(buffer.data, text.data(), length);
		buffer.data[length] = '\0';
	}
	return (VpInterface::uint32)text.size();
}

//! IScriptApi::readReplay (VpCoreReplay.cpp)
VpInterface::int32 readReplay(ScriptCall* call, VpStreamBase* stream);

#endif
