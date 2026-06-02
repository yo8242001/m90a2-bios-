//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

//*************************************************************************
// $Header:$
//
// $Revision: 00 $
//
// $Date: 12/01/2010 1:55p $
//*************************************************************************
// Revision History
// ----------------
// $Log: /Lenovo\OEMEM\LNVTVT\LNVTVT.h $
// 
// 1     12/01/2010 1:55p Jakesenwang
//
//*************************************************************************
//<AMI_FHDR_START>
//
// Name: LNVTVT.h
//
// Description:	
//
//<AMI_FHDR_END>
//*************************************************************************

#ifndef	_LNV_TVT_H
#define	_LNV_TVT_H

#include <Protocol\AmiSMBios.h>
#include <Protocol\AMIPostMgr.h>

#define EFI_LNVCORE_VARIABLE \
	{0x8BE4DF61,0x93EA,0x11d2,0xAA,0xD,0x0,0xE0,0x98,0x03,0x2B,0x8C}

extern BOOLEAN 		gQuietBoot;
extern BOOLEAN		gEnterSetup;
extern UINTN		gMaxRows;

extern EFI_BOOT_SERVICES 	*gBS;
extern EFI_RUNTIME_SERVICES *gRT;
extern EFI_SYSTEM_TABLE     *gST;

#pragma pack (1)

typedef	UINT32	TVT_STATUS;
#define		TVTRC_SUCCESS		0x00000000
#define		TVTRC_ERROR			0x80000000
#define		SyrmaF12BaseIndex	5


#ifndef		EFI_TPL_NOTIFY
#define 	EFI_TPL_NOTIFY TPL_NOTIFY
#endif

typedef struct {
	BOOLEAN		EnHK;				// if the key function active
	UINT8		*pFnKey;		// check or set the Function varirable
}TvTHotKeyStruc;

typedef struct {

	TvTHotKeyStruc	KeyEnter;
	TvTHotKeyStruc	KeyF1;
	TvTHotKeyStruc  KeyF2;
	TvTHotKeyStruc	KeyF11;
	TvTHotKeyStruc	KeyF12;
	TvTHotKeyStruc	KeyCtrlP;
	TvTHotKeyStruc	KeyF10;
	TvTHotKeyStruc  KeyElabel;
} TvtKeyActionStruc;

#define EFI_RNR_EVENT_GUID \
	{0x8BE4DF61,0x93DA,0x11d2,0xAA,0xD,0x0,0xE0,0x98,0x03,0x2B,0x8C}

#ifndef BOOT_FLOW_VARIABLE_GUID
#define	BOOT_FLOW_VARIABLE_GUID \
	{ 0xEF152FB4, 0x7B2F, 0x427D, 0xBD, 0xB4, 0x7E, 0x0A, 0x05, 0x82, 0x6E, 0x64 }
#endif
//MUST same as \AmiTsePkg\Core\em\AMITSE\bootflow.h
#define	BOOT_FLOW_CONDITION_BBS_POPUP	6
#define BOOT_FLOW_CONDITION_OEM_KEY1   0x00001001

extern	UINT32		gBootFlow;
extern 	BOOLEAN  	gEnterFunctionKey;
extern	BOOLEAN		gEnHK_F12;
extern 	BOOLEAN		gF11FunctionKey;
extern	BOOLEAN		gEnterSimDone;

EFI_STATUS 	RnRPostManagerHandshake (VOID);
EFI_STATUS	RnRAddMessageOnLogo(BOOLEAN isAction);
EFI_STATUS	RnRShowShortcutKeyInfo();

EFI_STATUS
PostManagerDisplayQuietBootMessage(
    CHAR16 *Message,
    INTN CoOrdX,
    INTN CoOrdY,
    CO_ORD_ATTRIBUTE Attribute,
    EFI_UGA_PIXEL Foreground,
    EFI_UGA_PIXEL Background
);

VOID DrawStringWithAttribute( UINTN Col, UINTN Row, CHAR16 *String, UINT8 Attrib );
VOID POSTFlushLines( UINTN Top, UINTN Bottom );

// *******************************************************
// Startup Interrupt Menu
// *******************************************************

#define SIM_TITLE_STRING	  	L"                Startup Interrupt Menu                       "
#define SIM_SPACE_STRING	  	L"                                                             "
#define SIM_SEL_STRING	  		L" Press one of the following keys to continue:                "
#define SIM_ESC_STRING	  		L"     ESC to resume normal startup                            "
#define SIM_F1_STRING		  	L"     F1 to enter the BIOS Setup Utility                      "
#define SIM_F11_STRING	  		L"     F11 to diagnose hardware or recover your system         "
#define SIM_F12_STRING	  		L"     F12 to choose a temporary startup device                "
#define SIM_CTRLP_STRING1	 	L"     <CTRL-P> to enter the Management Engine setup screen or "
#define SIM_CTRLP_STRING2	 	L"     initiate a remote connection                            "
#define SIM_ENTP_STRING	  		L" Press ENTER to pause ...                                    "
#define SIM_ENTC_STRING	  		L" Press ENTER to continue                                     "
#define SIM_F10_STRING	  		L"     F10 to diagnose hardware                                "
#define SIM_F11_STRING_1  		L"     F11 to recover your system                              "
#define SIM_F9_STRING           L"     F9 to show Regulatory Information                       "
#define SIM_F2_STRING           L"     F2 to enter the BIOS Setup Utility                      "

#define	SIM_COL_WIDTH		(sizeof(SIM_TITLE_STRING) / 2 -1)
#define	SIM_ROW_HEIGHT		14		// just use to define the start location of the Row, no the really height

#define	SIM_START_ROW		(gMaxRows-SIM_ROW_HEIGHT) / 2
#define	SIM_START_COL		(gMaxCols-SIM_COL_WIDTH) / 2

//-------------------------------------------------------
// common setting
//-------------------------------------------------------
//
// Required unicode control chars
//
#define CHAR_NULL             0x0000
#define CHAR_BACKSPACE        0x0008
#define CHAR_TAB              0x0009
#define CHAR_LINEFEED         0x000A
#define CHAR_CARRIAGE_RETURN  0x000D

#define EFI_TPL_DRIVER      6

#define		Tvt_Signature               "TVT-Enablement"
typedef struct {
  SMBIOS_STRUCTURE_HEADER       Header;
  UINT8                         TvtVer;	
  UINT8                         TvtStruc[16];
  UINT8                         DescString;		// String number
  UINT8                         DescStringAscii[sizeof(Tvt_Signature)-1];
  UINT16						Zero;		//terminator
} EFI_MISC_OEM_TYPE_0x83; 

#pragma pack()

#endif
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009 Lenovo Group		         **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**										    						 **
//*************************************************************************
//*************************************************************************


