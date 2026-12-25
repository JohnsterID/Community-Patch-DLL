/*	-------------------------------------------------------------------------------------------------------
	© 1991-2012 Take-Two Interactive Software and its subsidiaries.  Developed by Firaxis Games.  
	Sid Meier's Civilization V, Civ, Civilization, 2K Games, Firaxis Games, Take-Two Interactive Software 
	and their respective logos are all trademarks of Take-Two interactive Software, Inc.  
	All other marks and trademarks are the property of their respective owners.  
	All rights reserved. 
	------------------------------------------------------------------------------------------------------- */
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
//!	 \file		CvLuaGameInfo.cpp
//!  \brief     Public interface to CvLuaGameInfo.
//!
//!		This file includes the implementation for exposing game infos to Lua.
//!
//+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
#include "CvGameCoreDLLPCH.h"
#include "../CvGameCoreDLLPCH.h"
#include "!VPScriptingSupport.h"

namespace CvLuaGameInfo {

	// Picks the IScriptApiArray setter from the value's type
	static void setVal(IScriptApiArray& a, size_t row, const char* col, int val) { a.setInteger((VPInterface::uint32)row, col, val); }
	static void setVal(IScriptApiArray& a, size_t row, const char* col, bool val) { a.setBoolean((VPInterface::uint32)row, col, val); }
	static void setVal(IScriptApiArray& a, size_t row, const char* col, const char* val) { if(val) a.setString((VPInterface::uint32)row, col, val); }
	
	static void pRegisterActions(IScriptApiCollector* coll)
	{	
		std::vector<CvActionInfo*>& infos = GC.getActionInfo();
		IScriptApiArray& actions = *coll->addGameCoreArray("GameInfoActions",(VPInterface::int32)infos.size());
		
		for(size_t row = 0; row<infos.size(); ++row)
		{
			CvActionInfo* pEntry = infos[row];

			setVal( actions, row, "MissionData", pEntry->getMissionData() );
			setVal( actions, row, "CommandData", pEntry->getCommandData() );

			setVal( actions, row, "AutomateType", pEntry->getAutomateType() );
			setVal( actions, row, "InterfaceModeType", pEntry->getInterfaceModeType() );
			setVal( actions, row, "MissionType", pEntry->getMissionType() );
			setVal( actions, row, "CommandType", pEntry->getCommandType() );
			setVal( actions, row, "ControlType", pEntry->getControlType() );
			setVal( actions, row, "OriginalIndex", pEntry->getOriginalIndex() );

			setVal( actions, row, "ConfirmCommand", pEntry->isConfirmCommand() );
			setVal( actions, row, "Visible", pEntry->isVisible() );
			setVal( actions, row, "SubType", (int)pEntry->getSubType() );

			setVal( actions, row, "Type", pEntry->GetType() );
			setVal( actions, row, "TextKey", pEntry->GetTextKey() );

			setVal( actions, row, "ActionInfoIndex", pEntry->getActionInfoIndex() );
			setVal( actions, row, "HotKeyVal", pEntry->getHotKeyVal() );
			setVal( actions, row, "HotKeyPriority", pEntry->getHotKeyPriority() );
			setVal( actions, row, "HotKeyValAlt", pEntry->getHotKeyValAlt() );
			setVal( actions, row, "HotKeyPriorityAlt", pEntry->getHotKeyPriorityAlt() );
			setVal( actions, row, "OrderPriority", pEntry->getOrderPriority() );

			setVal( actions, row, "AltDown", pEntry->isAltDown() );
			setVal( actions, row, "ShiftDown", pEntry->isShiftDown() );
			setVal( actions, row, "CtrlDown", pEntry->isCtrlDown() );
			setVal( actions, row, "AltDownAlt", pEntry->isAltDownAlt() );
			setVal( actions, row, "ShiftDownAlt", pEntry->isShiftDownAlt() );
			setVal( actions, row, "CtrlDownAlt", pEntry->isCtrlDownAlt() );

			setVal( actions, row, "HotKey", pEntry->getHotKeyString() );
			setVal( actions, row, "Help", pEntry->GetHelp() );
			setVal( actions, row, "DisabledHelp", pEntry->GetDisabledHelp() );
		}
	}
	
	static void pRegisterTypesInfo(IScriptApiCollector* coll)
	{
		IScriptApiTable& map = *coll->addGameCoreUtility("GameInfoTypes");

		const CvGlobals::InfosMap& kInfosMap = GC.GetInfoTypes();
		for(CvGlobals::InfosMap::const_iterator it = kInfosMap.begin(); it != kInfosMap.end(); ++it)
		{
			map.addInteger(it->first.c_str(),(int)(it->second));
		}
	}
	
	REGISTER_SCRIPTING_LIBRARY(GameInfoTypes,pRegisterTypesInfo);
	REGISTER_SCRIPTING_LIBRARY(GameInfoActions,pRegisterActions);
}

