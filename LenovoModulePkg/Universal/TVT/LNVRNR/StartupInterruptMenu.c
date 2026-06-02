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
// $Log: /Lenovo\OEMEM\LNVTVT\LNVRNR\LNVRNR.c $
// 
// 1     12/01/2010 1:55p Jakesenwang
//
//*************************************************************************
//<AMI_FHDR_START>
//
// Name: LNVRNR.c
//
// Description:	
//
//<AMI_FHDR_END>
//*************************************************************************
#include "Token.h"
#include "AmiDxeLib.h"
#include "GenericVar.h"
#if defined CSM_SUPPORT && CSM_SUPPORT == 1
#include <Protocol/LegacyBios.h>
#endif
#include <Protocol/SimpleTextOut.h>
#include <Protocol/SimpleTextIn.h>
#include <Protocol/SimpleTextInEx.h>
#include <Protocol/ConsoleControl.h>
#include <Setup.h>
#include <LenovoModulePkg/Universal/TVT/LNVTVT/LNVTVT.h>
#include <LenovoModulePkg\Universal\TVT\LNVRNR\LNVRNR.h>
#include <Library/OEMEMLib.h>
#include "minisetup.h"
//LEM_D20141111_CZ_Seamlessbootissue Start
#include <Protocol\LEMPostFlagProtocol.h>
#include <Library\LEMBoardIdsLib.h>
#include <Protocol\TseInterfacesUsedOnLEMProtocol.h>


//[Add]LEM_D20120910_DL_INVALIDBGRT Start
//EFI_STATUS
//SetInvaldBgrtStatusFlag();
//[Add]LEM_D20120910_DL_INVALIDBGRT End
//LEM_D20141111_CZ_Seamlessbootissue End

EFI_SIMPLE_TEXT_OUTPUT_PROTOCOL     *TxtOut = NULL;
EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL   *mConInEx = NULL;

TvtKeyActionStruc	TvtHkAct;
BOOLEAN				gRnRSimPause =FALSE;
BOOLEAN				gSimExit =FALSE;
extern UINTN 				gMaxRows ;
extern UINTN 				gMaxCols  ;
extern VOID ClearScreen( UINT8 Attrib );
extern UINTN StyleGetTextMode( UINTN Rows, UINTN Cols );
extern VOID RnRSetCmosFlag(UINT8 val);
extern VOID RnRGetCmosFlag(UINT8 *pVal);
extern UINTN gPostStatus;
LEM_POST_FLAG_PROTOCOL    *PostFlagProtocol = NULL;
BOOLEAN                     BoardIdNEC = FALSE;
VOID StopClickEvent(VOID);

//CHAR16		Simlu=0x250c,Simru=0x2510,Simld=0x2514,Simrd=0x2518,Simcol=0x2502,Simrow=0x2500;
CHAR16		SimFrm[6]={0x250c,0x2510,0x2514,0x2518,0x2502,0x2500};
CHAR16		*pSimStr[]={SIM_TITLE_STRING,		// 0
						SIM_SPACE_STRING,		// 1
						SIM_SEL_STRING,			// 2
						SIM_ESC_STRING, 		// 3
						SIM_F1_STRING,			// 4
						SIM_F11_STRING,			// 5
						SIM_F12_STRING,			// 6
						SIM_ENTP_STRING,		// 7
						SIM_ENTC_STRING,		// 8
						SIM_CTRLP_STRING1,		// 9
						SIM_CTRLP_STRING2,		// 10
						// add the F10 key
						SIM_F10_STRING,			// 11
						SIM_F11_STRING_1,		// 12
						SIM_F9_STRING,          // 13
						SIM_F2_STRING,          // 14
						
						// add new string before here
						SIM_SPACE_STRING		// no-fix, use as end of the structure
						};
UINT8		EnterLineIndex = 0;

//==========================================================

VOID RnROutString(UINT16 ColIdx,UINT16 RowIdx, CHAR16 * String)
{
	TxtOut->SetCursorPosition(TxtOut,SIM_START_COL+ColIdx,SIM_START_ROW+RowIdx);
	TxtOut->SetAttribute(TxtOut,EFI_BACKGROUND_BLUE	| EFI_WHITE);
	TxtOut->OutputString(TxtOut, String);
	return;
}

VOID RnRPrint(CHAR16 * inpStr, CHAR16 char1, CHAR16 char2, CHAR16 * outpStr)
{
	pBS->SetMem(outpStr, sizeof(CHAR16)*(SIM_COL_WIDTH+3),0);		// clear outpStr buffer
	*outpStr = char1;
	pBS->CopyMem(outpStr+1,inpStr, sizeof(CHAR16)*SIM_COL_WIDTH);
	*(outpStr+SIM_COL_WIDTH+1) = char2;
	return;	
}

VOID SetDesiredTextModeAndDisplay(VOID)
{
	EFI_STATUS 	Status;
	UINT16 		i, SimIndex=0; //,TimeCount=OneSecondValue, TenCount = 10;
	CHAR16		SimOneLine[SIM_COL_WIDTH+3];
	CHAR16		*ptrStr=&SimOneLine[0];
	UINTN		ScrMode;
	UINTN 		ScrCol=0, ScrRow=0;
	EFI_CONSOLE_CONTROL_PROTOCOL	*ConsoleControl = NULL;
//LEM_D20150728_FL_StartupInterruptMenu-	UINT8		idxStrF11=5;	// 0 - base, maybe 12 if f10 support
	
	Status = pBS->LocateProtocol (&gEfiConsoleControlProtocolGuid, NULL, &ConsoleControl);	
	if(!EFI_ERROR(Status))
	    ConsoleControl->SetMode(ConsoleControl, EfiConsoleControlScreenText);

	Status = TxtOut->Reset(TxtOut, FALSE);
	ScrMode = StyleGetTextMode(gMaxRows, gMaxCols);
	Status = TxtOut->SetMode(TxtOut, ScrMode);
	if (EFI_ERROR(Status))
	{
		ScrMode = 0;
		gMaxRows = STYLE_STD_MAX_ROWS; 
		gMaxCols = STYLE_STD_MAX_COLS;
		TxtOut->SetMode(TxtOut, ScrMode);
	}
	
	TxtOut->EnableCursor(TxtOut, FALSE);
	
	TxtOut->QueryMode(TxtOut, ScrMode, &ScrCol, &ScrRow);

	pBS->SetMem(ptrStr, sizeof(CHAR16)*(SIM_COL_WIDTH+3),0);
	// top line				
	SimIndex = 0;
	*ptrStr = SimFrm[0];
	for(i=1;i<=SIM_COL_WIDTH;i++)	*(ptrStr+i) = SimFrm[5];		// -
	*(ptrStr+i)	= SimFrm[1];
	RnROutString(0,SimIndex++, ptrStr);

	// second line
	RnRPrint(pSimStr[0], SimFrm[4], SimFrm[4], ptrStr);		// Startup Interrupt menu
	RnROutString(0,SimIndex++, ptrStr);

	// line 3
	pBS->SetMem(ptrStr, sizeof(CHAR16)*(SIM_COL_WIDTH+3),0);
	*ptrStr = SimFrm[4];
	for(i=1;i<=SIM_COL_WIDTH;i++)	*(ptrStr+i) = SimFrm[5];
	*(ptrStr+i) = SimFrm[4];
	RnROutString(0,SimIndex++, ptrStr);

	// line 4
	RnRPrint(pSimStr[1], SimFrm[4], SimFrm[4], ptrStr);		// "                          "
	RnROutString(0,SimIndex++, ptrStr);

	// line 5
	RnRPrint(pSimStr[2], SimFrm[4], SimFrm[4], ptrStr);		// SIM_SEL_STRING
	RnROutString(0,SimIndex++, ptrStr);

	// line 6
	RnRPrint(pSimStr[1], SimFrm[4], SimFrm[4], ptrStr);		// "               "
	RnROutString(0,SimIndex++, ptrStr);

	// line 7
	RnRPrint(pSimStr[3], SimFrm[4], SimFrm[4], ptrStr);		// SIM_ESC_STRING
	RnROutString(0,SimIndex++, ptrStr);

	// line 8
	if(BoardIdNEC){
        RnRPrint(pSimStr[14], SimFrm[4], SimFrm[4], ptrStr);     // SIM_F2_STRING
        RnROutString(0,SimIndex++, ptrStr);
	}else{
	    RnRPrint(pSimStr[4], SimFrm[4], SimFrm[4], ptrStr);		// SIM_F1_STRING
	    RnROutString(0,SimIndex++, ptrStr);
	}

#if defined(ELABEL_SUPPORT) && (ELABEL_SUPPORT == 1)
    // line 8
	if(TvtHkAct.KeyElabel.EnHK){
        RnRPrint(pSimStr[13], SimFrm[4], SimFrm[4], ptrStr);     // SIM_F9_STRING
        RnROutString(0,SimIndex++, ptrStr);
	}
#endif
    
	// line 9-
	if(TvtHkAct.KeyF10.EnHK)
	{
		RnRPrint(pSimStr[11], SimFrm[4], SimFrm[4], ptrStr);	// SIM_F10_STRING
		RnROutString(0,SimIndex++, ptrStr);
//LEM_D20150728_FL_StartupInterruptMenu-		idxStrF11 = 12;
	}

	// line 9
	if(TvtHkAct.KeyF11.EnHK)
	{
//LEM_D20150728_FL_StartupInterruptMenu-		RnRPrint(pSimStr[idxStrF11], SimFrm[4], SimFrm[4], ptrStr);	// SIM_F11_STRING
        RnRPrint(pSimStr[12], SimFrm[4], SimFrm[4], ptrStr); // SIM_F11_STRING  //LEM_D20150728_FL_StartupInterruptMenu
		RnROutString(0,SimIndex++, ptrStr);
	}

	// line 10
	if(TvtHkAct.KeyF12.EnHK)
	{
		RnRPrint(pSimStr[6], SimFrm[4], SimFrm[4], ptrStr);		// SIM_F12_STRING
		RnROutString(0,SimIndex++, ptrStr);
	}
	// add ctrl-p for mebx
	if(TvtHkAct.KeyCtrlP.EnHK)
	{
		RnRPrint(pSimStr[9], SimFrm[4], SimFrm[4], ptrStr);		// SIM_CtrlP_STRING1
		RnROutString(0,SimIndex++, ptrStr);

		RnRPrint(pSimStr[10], SimFrm[4], SimFrm[4], ptrStr);		// SIM_CtrlP_STRING2
		RnROutString(0,SimIndex++, ptrStr);
	}
	
	// line 11
	RnRPrint(pSimStr[1], SimFrm[4], SimFrm[4], ptrStr);		// "               "
	RnROutString(0,SimIndex++, ptrStr);

	EnterLineIndex = (UINT8)SimIndex;
	
	// line 12
	if(gRnRSimPause)
	{
		RnRPrint(pSimStr[8], SimFrm[4], SimFrm[4], ptrStr);		// SIM_ENTC_STRING
		RnROutString(0,SimIndex++, ptrStr);
	}
	else
	{
		RnRPrint(pSimStr[7], SimFrm[4], SimFrm[4], ptrStr);		//SIM_ENTP_STRING
		RnROutString(0,SimIndex++, ptrStr);
	}

	
	// line 13
	
	RnRPrint(pSimStr[1], SimFrm[4], SimFrm[4], ptrStr);		// "               "
	RnROutString(0,SimIndex++, ptrStr);

	// line 14
		
	pBS->SetMem(ptrStr, sizeof(CHAR16)*(SIM_COL_WIDTH+3),0);
	*ptrStr = SimFrm[2];
	for(i=1;i<=SIM_COL_WIDTH;i++)	*(ptrStr+i) = SimFrm[5];
	*(ptrStr+i) = SimFrm[3];
	RnROutString(0,SimIndex++, ptrStr);
	
	return;
	
} 

VOID RnRCheckForKey( EFI_EVENT Event, VOID *Context )
{
    EFI_STATUS      Status = EFI_SUCCESS;
    EFI_KEY_DATA    KeyEx;
    
    if(pST->ConIn == NULL)     return;

    Status = mConInEx->ReadKeyStrokeEx(mConInEx, &KeyEx);
    if(EFI_ERROR(Status))
    {
        Status = pST->ConIn->ReadKeyStroke(pST->ConIn, &KeyEx.Key); 
        KeyEx.KeyState.KeyShiftState |= LEFT_CONTROL_PRESSED;
    }   
    
    if (!EFI_ERROR(Status))
    {
        LEM_DEBUG (( DEBUG_VERBOSE, "Scan=%x, UniCode=%x, KeyStatus=%x", KeyEx.Key.ScanCode, KeyEx.Key.UnicodeChar, KeyEx.KeyState.KeyShiftState));

        // F12 key
        if ((KeyEx.Key.UnicodeChar == POPUP_MENU_ENTRY_UNICODE) && (KeyEx.Key.ScanCode == POPUP_MENU_ENTRY_SCAN)
            && TvtHkAct.KeyF12.EnHK)
        {
            *((UINT32 *)TvtHkAct.KeyF12.pFnKey) = BOOT_FLOW_CONDITION_BBS_POPUP;
            gSimExit = TRUE;
        }
        // add the f10 key
        else if (( KeyEx.Key.UnicodeChar == CHAR_NULL ) && ( KeyEx.Key.ScanCode == SCAN_F10)    // F10 key
            && TvtHkAct.KeyF10.EnHK)
        {
            *((BOOLEAN *)TvtHkAct.KeyF10.pFnKey) = TRUE;
            gSimExit = TRUE;
        }
        // add ctrl-p enter mebx
        else if (((KeyEx.Key.UnicodeChar == 0x0050) || (KeyEx.Key.UnicodeChar == 0x0070)) &&    // P
            (KeyEx.KeyState.KeyShiftState & (LEFT_CONTROL_PRESSED | RIGHT_CONTROL_PRESSED)) &&  // Ctrl
            TvtHkAct.KeyCtrlP.EnHK)
        {
        
            *((BOOLEAN *)TvtHkAct.KeyCtrlP.pFnKey) = TRUE;
            gSimExit = TRUE;
        }
        // F11 Key
        else if (( KeyEx.Key.UnicodeChar == CHAR_NULL ) && ( KeyEx.Key.ScanCode == SCAN_F11 )   // F11 key
            && TvtHkAct.KeyF11.EnHK)
        {
            *((BOOLEAN *)TvtHkAct.KeyF11.pFnKey) = TRUE;
            gSimExit = TRUE;
        }
        else if ((KeyEx.Key.UnicodeChar == CHAR_CARRIAGE_RETURN) && ( KeyEx.Key.ScanCode == SCAN_NULL)) // Enter Key for pause/continue
        {
            gRnRSimPause = !gRnRSimPause;
        }
        else if ((KeyEx.Key.UnicodeChar == CHAR_NULL) && (KeyEx.Key.ScanCode == SCAN_ESC))      // ESC for exit
        {
            gSimExit = TRUE;
        }
        else if ((KeyEx.Key.UnicodeChar == CHAR_NULL) && (KeyEx.Key.ScanCode == SCAN_F1))       // enter setup F1
        {
            if(!BoardIdNEC){
                *((BOOLEAN *)TvtHkAct.KeyF1.pFnKey) = TRUE;
                gSimExit = TRUE;
            }
        }
#if defined(NEC_BOARDID_PRESENT) && NEC_BOARDID_PRESENT == 1 
        else if((KeyEx.Key.UnicodeChar == CHAR_NULL) && (KeyEx.Key.ScanCode == SCAN_F2))       // enter setup F2
        {
            if(BoardIdNEC){
                *((BOOLEAN *)TvtHkAct.KeyF2.pFnKey) = TRUE;
                gSimExit = TRUE;
            }
        }
#endif
#if defined(ELABEL_SUPPORT) && (ELABEL_SUPPORT == 1)
        else if ((KeyEx.Key.UnicodeChar == CHAR_NULL) && (KeyEx.Key.ScanCode == SETUP_OEM_KEY1_SCAN))
        {
            *((UINT32 *)TvtHkAct.KeyElabel.pFnKey) = BOOT_FLOW_CONDITION_OEM_KEY1;
            gSimExit = TRUE;
        }
#endif
    }

    return;
}

VOID GUIRnRCheckForKey( AMI_POST_MGR_KEY    *AmiPostMgrKey )
{
    AMI_POST_MGR_KEY    gAmiPostMgrKey;
    
    MemCpy(&gAmiPostMgrKey, AmiPostMgrKey, sizeof(AMI_POST_MGR_KEY));
    
        // F12 key
        if ((gAmiPostMgrKey.Key.UnicodeChar == POPUP_MENU_ENTRY_UNICODE) && (gAmiPostMgrKey.Key.ScanCode == POPUP_MENU_ENTRY_SCAN)
            && TvtHkAct.KeyF12.EnHK)
        {
            *((UINT32 *)TvtHkAct.KeyF12.pFnKey) = BOOT_FLOW_CONDITION_BBS_POPUP;
        }
        // add the f10 key
        else if (( gAmiPostMgrKey.Key.UnicodeChar == CHAR_NULL ) && ( gAmiPostMgrKey.Key.ScanCode == SCAN_F10)    // F10 key
            && TvtHkAct.KeyF10.EnHK)
        {
            *((BOOLEAN *)TvtHkAct.KeyF10.pFnKey) = TRUE;
        }
        // add ctrl-p enter mebx
        else if (((gAmiPostMgrKey.Key.UnicodeChar == 0x0050) || (gAmiPostMgrKey.Key.UnicodeChar == 0x0070)) &&    // P
            (gAmiPostMgrKey.KeyShiftState & (LEFT_CONTROL_PRESSED | RIGHT_CONTROL_PRESSED)) &&  // Ctrl
            TvtHkAct.KeyCtrlP.EnHK)
        {
        
            *((BOOLEAN *)TvtHkAct.KeyCtrlP.pFnKey) = TRUE;
        }
        // F11 Key
        else if (( gAmiPostMgrKey.Key.UnicodeChar == CHAR_NULL ) && ( gAmiPostMgrKey.Key.ScanCode == SCAN_F11 )   // F11 key
            && TvtHkAct.KeyF11.EnHK)
        {
            *((BOOLEAN *)TvtHkAct.KeyF11.pFnKey) = TRUE;
        }
        else if ((gAmiPostMgrKey.Key.UnicodeChar == CHAR_CARRIAGE_RETURN) && ( gAmiPostMgrKey.Key.ScanCode == SCAN_NULL)) // Enter Key for pause/continue
        {
        }
        else if ((gAmiPostMgrKey.Key.UnicodeChar == CHAR_NULL) && (gAmiPostMgrKey.Key.ScanCode == SCAN_ESC))      // ESC for exit
        {
        }
        else if ((gAmiPostMgrKey.Key.UnicodeChar == CHAR_NULL) && (gAmiPostMgrKey.Key.ScanCode == SCAN_F1))       // enter setup F1
        {
            if(!BoardIdNEC){
                *((BOOLEAN *)TvtHkAct.KeyF1.pFnKey) = TRUE;
            }
        }
#if defined(NEC_BOARDID_PRESENT) && NEC_BOARDID_PRESENT == 1 
        else if((gAmiPostMgrKey.Key.UnicodeChar == CHAR_NULL) && (gAmiPostMgrKey.Key.ScanCode == SCAN_F2))       // enter setup F2
        {
            if(BoardIdNEC){
                *((BOOLEAN *)TvtHkAct.KeyF2.pFnKey) = TRUE;
            }
        }
#endif
#if defined(ELABEL_SUPPORT) && (ELABEL_SUPPORT == 1)
        else if ((gAmiPostMgrKey.Key.UnicodeChar == CHAR_NULL) && (gAmiPostMgrKey.Key.ScanCode == SETUP_OEM_KEY1_SCAN))
        {
            *((UINT32 *)TvtHkAct.KeyElabel.pFnKey) = BOOT_FLOW_CONDITION_OEM_KEY1;
        }
#endif
    
    return;
}

#define MAXIMUM_GUI_TVT_PREITEM 0x20
VOID GUIModeAndDisplay(VOID)
{
    POSTMENU_TEMPLATE  *PreItems;
    UINT16             ItemCount=0; 
    UINT16             Selection = 2;//0xFF; //[AMIASP_MOD]
    EFI_STATUS         Status = EFI_SUCCESS;
    UINT16             TitleToken = 0;
    UINT16             Help1Token = 0;
    
    
    Status = pBS->AllocatePool(EfiBootServicesData, sizeof( POSTMENU_TEMPLATE ) * MAXIMUM_GUI_TVT_PREITEM, &PreItems);
    pBS->SetMem(PreItems, sizeof( POSTMENU_TEMPLATE ) * MAXIMUM_GUI_TVT_PREITEM, 0);
    
    //ItemCount: 1; Selection: 0
    PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[2] ); // SIM_SEL_STRING
    PreItems[ItemCount].Callback = (VOID*)NULL ;
    PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
    PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;    
    ItemCount ++;
    
    //ItemCount: 2; Selection: 1
    PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[1] );  // "               "
    PreItems[ItemCount].Callback = (VOID*)NULL ;
    PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
    PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
    ItemCount ++;
    
    //ItemCount: 3; Selection: 2
    PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[3] );  // SIM_ESC_STRING
    PreItems[ItemCount].Callback = (VOID*)NULL ;
    PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
    PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
    PreItems[ItemCount].Key.Key.ScanCode = SCAN_ESC;
    PreItems[ItemCount].Key.Key.UnicodeChar = 0 ;
    PreItems[ItemCount].Key.KeyShiftState = 0 ;
    ItemCount ++;
    
    //ItemCount: 4; Selection: 3
    if(BoardIdNEC){
        PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[14] );  // SIM_F2_STRING
        PreItems[ItemCount].Callback = (VOID*)NULL ;
        PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
        PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;  //AMI_POSTMENU_ATTRIB_NON_FOCUS;
        PreItems[ItemCount].Key.Key.ScanCode = SCAN_F2;
        PreItems[ItemCount].Key.Key.UnicodeChar = 0 ;
        PreItems[ItemCount].Key.KeyShiftState = 0 ;
        ItemCount ++;
    }else{
        PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[4] );  // SIM_F1_STRING
        PreItems[ItemCount].Callback = (VOID*)NULL ;
        PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
        PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;  //AMI_POSTMENU_ATTRIB_NON_FOCUS;
        PreItems[ItemCount].Key.Key.ScanCode = SCAN_F1;
        PreItems[ItemCount].Key.Key.UnicodeChar = 0 ;
        PreItems[ItemCount].Key.KeyShiftState = 0 ;
        ItemCount ++;
    }
    
#if defined(ELABEL_SUPPORT) && (ELABEL_SUPPORT == 1)
    //ItemCount: 5; Selection: 4
    if(TvtHkAct.KeyElabel.EnHK){
        PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[13] );  // SIM_F9_STRING
        PreItems[ItemCount].Callback = (VOID*)NULL ;
        PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
        PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
        PreItems[ItemCount].Key.Key.ScanCode = SETUP_OEM_KEY1_SCAN;
        PreItems[ItemCount].Key.Key.UnicodeChar = 0 ;
        PreItems[ItemCount].Key.KeyShiftState = 0 ;
        ItemCount ++;
    }
#endif
    
    //ItemCount: 6; Selection: 5
    if(TvtHkAct.KeyF10.EnHK){
        PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[11] );  // SIM_F10_STRING
        PreItems[ItemCount].Callback = (VOID*)NULL ;
        PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
        PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
        PreItems[ItemCount].Key.Key.ScanCode = SCAN_F10;
        PreItems[ItemCount].Key.Key.UnicodeChar = 0 ;
        PreItems[ItemCount].Key.KeyShiftState = 0 ;
        ItemCount ++;
    }
    
    //ItemCount: 7; Selection: 6
    if(TvtHkAct.KeyF11.EnHK){
        PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[12] );  // SIM_F11_STRING
        PreItems[ItemCount].Callback = (VOID*)NULL ;
        PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
        PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
        PreItems[ItemCount].Key.Key.ScanCode = SCAN_F11;
        PreItems[ItemCount].Key.Key.UnicodeChar = 0 ;
        PreItems[ItemCount].Key.KeyShiftState = 0 ;
        ItemCount ++; 
    }
    
    //ItemCount: 8; Selection: 7
    if(TvtHkAct.KeyF12.EnHK){
        PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[6] );  // SIM_F12_STRING
        PreItems[ItemCount].Callback = (VOID*)NULL ;
        PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
        PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;  //AMI_POSTMENU_ATTRIB_NON_FOCUS;
        PreItems[ItemCount].Key.Key.ScanCode = SCAN_F12;
        PreItems[ItemCount].Key.Key.UnicodeChar = 0 ;
        PreItems[ItemCount].Key.KeyShiftState = 0 ;
        ItemCount ++;  
    }
    
    if(TvtHkAct.KeyCtrlP.EnHK){
        //ItemCount: 9; Selection: 8
        PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[9] );  // SIM_CtrlP_STRING1
        PreItems[ItemCount].Callback = (VOID*)NULL ;
        PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
        PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
        PreItems[ItemCount].Key.Key.ScanCode = 0;
        PreItems[ItemCount].Key.Key.UnicodeChar = 0x0050 ;
        PreItems[ItemCount].Key.KeyShiftState = LEFT_CONTROL_PRESSED ;
        ItemCount ++;
        
        //ItemCount: 10; Selection: 9
        PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[10] );  // SIM_CtrlP_STRING2
        PreItems[ItemCount].Callback = (VOID*)NULL ;
        PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
        PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
        ItemCount ++; 
    }
    
    //ItemCount: 11; Selection: 10
    PreItems[ItemCount].ItemToken = HiiAddString( gHiiHandle, pSimStr[1] );   // "               "
    PreItems[ItemCount].Callback = (VOID*)NULL ;
    PreItems[ItemCount].CallbackContext = (VOID*)NULL ;
    PreItems[ItemCount].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
    ItemCount ++;
    
    TitleToken = HiiAddString( gHiiHandle, L"Startup Interrupt Menu" );
    Help1Token = HiiAddString( gHiiHandle, L"" ); //HiiAddString( gHiiHandle, L"_StartupInterruptMenu_" ); //[AMIASP_MOD]
    
    Status = gEsaInterfaceForTSE->DisplayPostMenu (
                gHiiHandle,
                TitleToken, 
                Help1Token,
                PreItems,
                ItemCount,
                &Selection
            );
    
    //Not the default value
    if(Selection != 0xFF){
        GUIRnRCheckForKey(&(PreItems[Selection].Key));
    }
    
    MemFreePointer((VOID**)&PreItems);
    
    return;
}

//----------------------------------------------------------------------------
// Name:	RnRStartupInterruptMenu
//
// Description:	Show the Startup Interrupt Menu and do some key input
//				
//
//----------------------------------------------------------------------------

EFI_STATUS RnRStartupInterruptMenu (VOID)
{

#define OneSecondValue 80       // 1ms x 1000 = 1s
#define StallValue 10000        // 10ms

    EFI_STATUS                  Status = EFI_UNSUPPORTED;
    EFI_HANDLE                  Handle = NULL;
    UINT16                      TimeCount = OneSecondValue, TenCount = 9;
    CHAR16                      SimOneLine[2][SIM_COL_WIDTH+3];
    CHAR16                      *ptrStrEntP = &SimOneLine[0][0];
    CHAR16                      *ptrStrEntC = &SimOneLine[1][0];
    CHAR16                      CountDown[2] = {0x0039, 0};
    BOOLEAN                     IsGuiMode = FALSE ;
    EFI_TPL                     CurrentTpl = 0;
    TSE_INTERFACES_USED_ON_LEM_PROTOCOL  *pTseInterfacesUsedOnLEM = NULL;
    EFI_GUID                    GuidBootFlow = BOOT_FLOW_VARIABLE_GUID;
    UINT32                      BootFlow = BOOT_FLOW_CONDITION_NORMAL;
    UINTN                       Size = sizeof(UINT32);
    UINT32                      BootFlowAttr = EFI_VARIABLE_BOOTSERVICE_ACCESS; //default Attribute NEED double check with CRB source code
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] RnRStartupInterruptMenu start \n"));
    LEM_DEBUG (( DEBUG_VERBOSE, "  gPostStatus = %x \n",gPostStatus));
    
    Status = pRS->GetVariable(L"BootFlow", &GuidBootFlow, &BootFlowAttr, &Size, &BootFlow);
    LEM_DEBUG (( DEBUG_VERBOSE, "  GetVariable BootFlow Status = %r BootFlow = %x BootFlowAttr = %x \n",Status, BootFlow, BootFlowAttr));
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    
    Status = pBS->LocateProtocol(&gTseInterfacesUsedOnLEMProtocolGuid, NULL, (VOID **)&pTseInterfacesUsedOnLEM);
    if(EFI_ERROR(Status)) pTseInterfacesUsedOnLEM = NULL;
    
    BoardIdNEC = IsNecBoardId();
    
    Status = InitEsaTseInterfaces ();
    if(!EFI_ERROR (Status))
        IsGuiMode = TRUE;
    
    if(PostFlagProtocol) LEMHotKeyInactive(PostFlagProtocol);
    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->StopTseKeyTimer();
    
    // Startup Interrupt Menu press hot key can enter MEBX
    PcdSet8(IsLnvPostDisplayInterface, 0);
    
    if(IsGuiMode){
        CurrentTpl = pBS->RaiseTPL( TPL_HIGH_LEVEL ); //we store the current TPL
        pBS->RestoreTPL( TPL_APPLICATION); //setting the TPL level as application Level TPL
        
        //MouseStop();    //Stopping the mouse
        GUIModeAndDisplay();
        //MouseInit();    // Refreshing the mouse
        
        pBS->RaiseTPL( TPL_HIGH_LEVEL ); // Raising the TPL before reverting back as TPL may be changes in between
        pBS->RestoreTPL( CurrentTpl );  //reverting back the original TPL
    }else{
        Status = pBS->HandleProtocol(pST->ConsoleInHandle, &gEfiSimpleTextInputExProtocolGuid, (VOID *)&mConInEx);
        // we press enter only during logo display
        if(EFI_ERROR(Status)) goto Exit;
        
        Handle = pST->ConsoleOutHandle;
        Status = pBS->HandleProtocol (
                      Handle,
                      &gEfiSimpleTextOutProtocolGuid,
                      &TxtOut
                      );
        
        SetDesiredTextModeAndDisplay();
        pBS->SetMem(&SimOneLine, sizeof(SimOneLine), 0);
        
        gSimExit = FALSE;
        RnRPrint(pSimStr[8], SimFrm[4], SimFrm[4], ptrStrEntC);     // SIM_ENTC_STRING
        RnRPrint(pSimStr[7], SimFrm[4], SimFrm[4], ptrStrEntP);     // SIM_ENTC_STRING
        
        Status = EFI_SUCCESS;
        
        pBS->RestoreTPL( EFI_TPL_APPLICATION );
        
        while(!gSimExit)
        {
            
            // line for Enter Key information
            if(gRnRSimPause)
            {
                RnROutString(0,EnterLineIndex, ptrStrEntC);
            }
            else
            {
                RnROutString(0,EnterLineIndex, ptrStrEntP);
            }
            
            // display remain count
            RnROutString(SIM_COL_WIDTH/2, EnterLineIndex+2, CountDown);
            
            RnRCheckForKey( (EFI_EVENT)NULL, NULL );
            
            pBS->Stall(StallValue);     // wait 1 msec
            if(!gRnRSimPause)
            {
                if(TimeCount == 0)
                {
                    TimeCount = OneSecondValue;
                    if(TenCount == 0)
                    {
                        gSimExit = TRUE;
                        Status = EFI_UNSUPPORTED;
                    }
                    else
                    {
                        TenCount--;
    //                  ptrStrEntP[VALUE_PAUSE_LOCATION]    = 0x0030;
                        switch(TenCount)
                        {
                            case 9:
                                CountDown[0] = 0x0039;
                                break;
                            case 8:
                                CountDown[0] = 0x0038;
                                break;
                            case 7:
                                CountDown[0] = 0x0037;
                                break;
                            case 6:
                                CountDown[0] = 0x0036;
                                break;
                            case 5:
                                CountDown[0] = 0x0035;
                                break;
                            case 4:
                                CountDown[0] = 0x0034;
                                break;
                            case 3:
                                CountDown[0] = 0x0033;
                                break;
                            case 2:
                                CountDown[0] = 0x0032;
                                break;
                            case 1:
                                CountDown[0] = 0x0031;
                                break;
                            default:
                                CountDown[0] = 0x0030;
                                break;
                        }
                    }
                }
                TimeCount--;
            }
        }
        
        pBS->RaiseTPL( EFI_TPL_DRIVER );    // guarantees that RestoreTPL won't ASSERT
        ClearScreen(EFI_BACKGROUND_BLACK|EFI_WHITE);
    }
    
Exit:

//LEM_D20141111_CZ_Seamlessbootissue Start
    if(PostFlagProtocol) SetInvaldBgrtStatusFlag(PostFlagProtocol);   // Not seamless boot ,need to invalid BGRT status flag
    if(PostFlagProtocol) LEMHotKeyActive(PostFlagProtocol,0xFFFF);
    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->StartTseKeyTimer();
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "  gBootFlow = %x \n",gBootFlow));
    //update L"BootFlow"
    if(gBootFlow == BOOT_FLOW_CONDITION_BBS_POPUP)
    {
        Status = pRS->SetVariable(L"BootFlow", &GuidBootFlow, BootFlowAttr, Size, &gBootFlow);
        LEM_DEBUG (( DEBUG_VERBOSE, "  SetVariable BootFlow to BOOT_FLOW_CONDITION_BBS_POPUP Status = %r \n",Status));
    }
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] RnRStartupInterruptMenu end \n"));
    
//[Add]LEM_D20120910_DL_INVALIDBGRT Start
//	Status = SetInvaldBgrtStatusFlag();
//[Add]LEM_D20120910_DL_INVALIDBGRT End
//LEM_D20141111_CZ_Seamlessbootissue End
    
    return Status;
}

//----------------------------------------------------------------------------
// Name:	RnRPostEventHandler
//
// Description:	The real function of RnR post handshake 
//				signaled(in protocol.c ).
//
//----------------------------------------------------------------------------

VOID RnRPostEventHandler (
    IN EFI_EVENT    Event,
    IN VOID       *Context
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINTN                       size = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "\n ---RnR F11 Key start ---\n"));
    
    // first get the TvtHkAction from the variable and determine continue or not
    size = sizeof(TvtKeyActionStruc);
    pBS->SetMem(&TvtHkAct, size, 0);
    Status = pRS->GetVariable(L"TvtHkAction", &gLenovoGlobalVariableGuid, NULL, &size, &TvtHkAct);
    if(!EFI_ERROR(Status))
    {
        Status = RnRStartupInterruptMenu();
    }
    
    return;
}

//**********************************************************************
//
// Procedure:	DrawStartupInterruptMenu
//
//
//**********************************************************************   

VOID 
EFIAPI 
DrawStartupInterruptMenu(VOID)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_EVENT	gRnRPostEvent;
    EFI_GUID  	gEfiRnREvtGuid  = EFI_RNR_EVENT_GUID;
    
    
    Status = pBS->CreateEventEx(
                    EVT_NOTIFY_SIGNAL,
                    EFI_TPL_NOTIFY,
                    RnRPostEventHandler,
                    NULL,
                    &gEfiRnREvtGuid,
                    &gRnRPostEvent);
    
    return;
}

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
