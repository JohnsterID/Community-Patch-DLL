#pragma once
#ifndef INCLUDED_LEGACY_STRUCT_SHIMS
#define INCLUDED_LEGACY_STRUCT_SHIMS

// TEMPORARY (interface migration): the gamecore's own versions of structs from the legacy CvStructs.h, which it no longer
// includes. The defines keep the legacy names working, so the gamecore's code stays unchanged. The bridge uses the
// originals: Legacy/LegacyStructs.h switches the defines off, includes CvStructs.h and checks that the layouts match
// where it casts between the two.

//! A unit or city, by its owner and id. Same layout as the legacy IDInfo: the exe walks the unit lists of the plots.
struct OwnedID
{
	OwnedID(PlayerTypes eOwner=NO_PLAYER, int iID=-1) : eOwner(eOwner), iID(iID) {}
	PlayerTypes eOwner;
	int iID;

	bool operator== (const OwnedID& info) const
	{
		return (eOwner == info.eOwner && iID == info.iID);
	}

	bool operator !=(const OwnedID& other) const
	{
		return (eOwner != other.eOwner || iID != other.iID);
	}

	void reset()
	{
		eOwner = NO_PLAYER;
		iID = -1;
	}

	bool isInvalid() const
	{
		return eOwner == NO_PLAYER && iID == -1;
	}
};

FDataStream& operator<<(FDataStream& saveTo, const OwnedID& readFrom);
FDataStream& operator>>(FDataStream& loadFrom, OwnedID& writeTo);

//! A popup to show. Holds its text, unlike the interface's PopupInfo, which LegacyUserInterfaceShim::AddPopup turns it
//! into.
struct PopupRequest
{
public:
	PopupRequest(ButtonPopupTypes buttonPopupType = BUTTONPOPUP_TEXT, int data1 = -1, int data2 = -1, int data3 = -1, int flags = 0, bool option1 = false, bool option2 = false)
		: iData1(data1)
		, iData2(data2)
		, iData3(data3)
		, iFlags(flags)
		, bOption1(option1)
		, bOption2(option2)
		, eButtonPopupType(buttonPopupType)
	{
		//Nothing
		szText[0] = 0;
	}
	
	int iData1;
	int iData2;
	int iData3;
	int iFlags;
	bool bOption1;
	bool bOption2;
	ButtonPopupTypes eButtonPopupType;
	char szText[512];
};

#define POPUP_PARAM_INT_ARRAY(x)	sizeof(x)/sizeof(int), &x[0]
#define POPUP_PARAM_BOOL_ARRAY(x)	sizeof(x)/sizeof(bool), &x[0]

#define IDInfo OwnedID
#define CvPopupInfo PopupRequest

#endif
