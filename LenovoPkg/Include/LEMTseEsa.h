//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Include\LEMTseEsa.h   2013/02/28 13:23:16   lucifer $
//
// $Revision:1 $
//
// $Date: 2013/02/28 13:23:16 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\LEMTseEsa.h $
//
// 1. 2013/02/28 13:23:16	lucifer
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMTseEsa.h
//
// Description:	
//		This file includes all the Lenovo TSE definitions
//
//<AMI_FHDR_END>
//******************************************************************************

#ifndef _LEM_TSE_ESA_H_
#define _LEM_TSE_ESA_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "Token.h"
//#include <PwdLib.h>
#include "Protocol\AmiKeycode.h"
#include "Protocol\PasswordEncodeProtocol.h"

#define LENOVO_TSE_PAPPOP_UPDATE_GUID\
    { 0xffd07b88, 0x3ac8, 0x4834, 0x99, 0xb5, 0x60, 0x84, 0xf5, 0xd4, 0x4b, 0xa }

#define LENOVO_TSE_SETUP_SAVE_AND_RESET_EVENT_GUID\
    { 0xec44b351, 0xa439, 0x4d6f, 0xb2, 0x5a, 0x8b, 0x2b, 0x75, 0xad, 0xf0, 0x93 }

#define LENOVO_TSE_SETUP_PRESS_ESC_RESET_EVENT_GUID\
    { 0xb95ac658, 0x902d, 0x4e61, 0xaf, 0xfb, 0x8b, 0xd5, 0x96, 0xe0, 0xc0, 0xf1 }

#define LENOVO_BEFORE_READY_TO_BOOT_GUID\
    { 0x6cc6b3b0, 0xb00b, 0x42a8, 0xb6, 0x2, 0xc1, 0x3c, 0x27, 0x40, 0xf, 0x6c}

#define LENOVO_AFTER_READY_TO_BOOT_GUID\
    { 0x91550AF2, 0x38E9, 0x4ACE, 0xB0, 0x32, 0xDA, 0x6E, 0x3D, 0xDB, 0x1D, 0xBC}


#define LEM_BEFORE_BOOT_LAUNCH_BOOTOPTION_EVENT_GUID\
    { 0xa65593ce, 0x55d2, 0x4ac8, { 0x9c, 0x5, 0x1d, 0x28, 0x11, 0xc4, 0x9f, 0xc9 } }

extern EFI_GUID  gLEMBeforeBootLaunchBootOptionEventGuid;

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------

#define POPUP_STYLE_PROMPT	    2
#define POPUP_STYLE_PASSWORD	3
#define POPUP_STYLE_SINGLE_PASSWORD     4

//OEM message box type defiend start from 7
#define MSGBOX_TYPE_USERMASTER	7
	#define MSGBOX_USER		    0
	#define MSGBOX_USERMASTER   1

#define MSGBOX_TYPE_CONTINUE	8
#define MSGBOX_ESC              9

#define MSGBOX_TYPE_UHDPMHDP	9
    #define MSGBOX_UHDP		    0
    #define MSGBOX_MHDP         1

//NVME ADMIN
//EIP577869 update OpalPasswordSupport minimum patch >>*
//define 10 for MSGBOX_TYPE_RED_ERROR in DisplayMessageBoxEx
#define MSGBOX_TYPE_ANVPUNVP    11
#define MSGBOX_TYPE_ADMINUSER   12
//EIP577869 update OpalPasswordSupport minimum patch <<*
//NVME ADMIN

//EIP592276 [USI][Lenovo-AIO][M90a-2] Release add TDS_patch test BIOS. >>
//TDS UI:
#define MSGBOX_TYPE_TDS_CONTINUESHUTDOWN    15
//EIP592276 [USI][Lenovo-AIO][M90a-2] Release add TDS_patch test BIOS. <<
 
/*
* Message Box Type Definiton For Lenovo Style msg
*/
#define  CHANGE_ALL_HDP_MSGBOX            0
#define  SET_HDP_ALL_MSGBOX               1
#define  SET_HDP_MASTER_MSGBOX            2
#define  SET_HDP_USER_MSGBOX              3
#define  HDP_FROZEN_MSGBOX                4
#define  HDP_RETRY_COUNT_ERROR_MSGBOX     5
#define  HDP_CHECKEC_FAIL_MSGBOX          6
#define  CHANGES_HAVE_BEEN_SAVED          7
#define  HDP_SET_PASSWORD_FAIL_MSGBOX     8
#define  REQ_MASTER_DISABLE_PSWD_MSGBOX   9
#define  DONT_CLEAR_POP_UNDER_USERMODE_MSGBOX   10
#define  HDP_ERASE_UNIT_WARNING_MSGBOX    11
#define  HDP_ERASE_UNIT_CONFIRM_MSGBOX    12
#define  REQ_ADMIN_DISABLE_PSWD_MSGBOX    25

//NVME Admin change
#define  SET_NVMEP_ADMIN_MSGBOX              21
#define  CHANGE_ALL_NVMEP_MSGBOX             22
#define  SET_NVMEP_ALL_MSGBOX               23
#define  SET_NVMEP_USER_MSGBOX            24
//NVME Admin change


#define  MHDP_CHANGE_BYPOP_MSGBOX		  13
#define  UHDP_CLEAR_BYPOP_MSGBOX		  14
#define  FATAL_ERROR_MSGBOX               15

#define  SECURITY_ERASE_FAIL_MSGBOX       18
#define  SET_STRONG_PASSWORD_FAIL_MSGBOX  19
#define  HDP_FATAL_ERROR_MSGBOX           20

/*
//Popup edit type  Definiton For Lenovo popup edit...
*/
#define  SINGLE_POPUP_EDIT               1
#define  DUAL_POPUP_EDIT_SET_USER_HDP    2
#define  DUAL_POPUP_EDIT_SET_MASTER_HDP  3
#define  DUAL_POPUP_EDIT_SET_PAP         4
#define  DUAL_POPUP_EDIT_SET_POP         5
#define  SINGLE_HDP_ERASE_GET_MHDP       6
#define  SINGLE_HDP_ERASE_GET_UHDP       7
#define  DUAL_POPUP_EDIT_SET_SMP         8
#define  TRIPLE_POPUP_EDIT_SET_POP        9
#define  TRIPLE_POPUP_EDIT_SET_SVP        10
#define  TRIPLE_POPUP_EDIT_SET_SMP        11
#define  TRIPLE_POPUP_EDIT_SET_USER_HDP   12
#define  TRIPLE_POPUP_EDIT_SET_MASTER_HDP 13
//NVME ADMIN 
#define  TRIPLE_POPUP_EDIT_SET_ADMIN_NVMEP  14
#define  DUAL_POPUP_EDIT_SET_ADMIN_NVMEP  15
//NVME ADMIN 
#define  SINGLE_NVME_ERASE_GET_ADMINP       16

//password check rule..
#define LEMPSWPOSTFlag  0x800000

//will be defined in LenovoTSELib.c
extern UINT32 gPswConfirmFlags;//// = AMI_PASSWORD_ANY;

extern BOOLEAN ECSPressRunIntoSetupFlag;
//psw key code

//-#define CharIsUpper(c) ((c >= L'A') && (c <= L'Z'))
//-#define CharIsLower(c) ((c >= L'a') && (c <= L'z'))
//-#define CharIsAlpha(c) (CharIsUpper(c) || CharIsLower(c)) 
//-#define CharIsNumeric(c) ((c >= L'0') && (c <= L'9'))

//support lenovo style key code..
//-#define Char0Special(c) ((c == L';'))
//-#define Char1Special(c) ((c == L':'))
//-#define CharIsAlphaNumeric(c) (CharIsAlpha(c) || CharIsNumeric(c) || Char0Special(c) || Char1Special(c))


#define ShiftCtrlIsPressed(KeyData) ( \
                                   (KeyData.KeyState.KeyShiftState == (SHIFT_STATE_VALID + RIGHT_CONTROL_PRESSED)) \
                                || (KeyData.KeyState.KeyShiftState == (SHIFT_STATE_VALID + LEFT_CONTROL_PRESSED)) \
                                || (KeyData.KeyState.KeyShiftState == (SHIFT_STATE_VALID + RIGHT_ALT_PRESSED)) \
                                || (KeyData.KeyState.KeyShiftState == (SHIFT_STATE_VALID + LEFT_ALT_PRESSED)) \
                                || (KeyData.KeyState.KeyShiftState == (SHIFT_STATE_VALID + LEFT_CONTROL_PRESSED + RIGHT_CONTROL_PRESSED)) \
                                || (KeyData.KeyState.KeyShiftState == (SHIFT_STATE_VALID + LEFT_ALT_PRESSED + RIGHT_ALT_PRESSED)) \
                                || (KeyData.KeyState.KeyShiftState == (SHIFT_STATE_VALID + LEFT_CONTROL_PRESSED + LEFT_ALT_PRESSED)) \
                                || (KeyData.KeyState.KeyShiftState == (SHIFT_STATE_VALID + LEFT_CONTROL_PRESSED + RIGHT_ALT_PRESSED)) \
                                || (KeyData.KeyState.KeyShiftState == (SHIFT_STATE_VALID + RIGHT_CONTROL_PRESSED + LEFT_ALT_PRESSED)) \
                                || (KeyData.KeyState.KeyShiftState == (SHIFT_STATE_VALID + RIGHT_CONTROL_PRESSED + RIGHT_ALT_PRESSED)) )
    
#pragma pack(push,1)

#pragma pack(pop)
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

EFI_STATUS LemPswSetupPopupEdit(
  IN      VOID   *pControlData ,
  IN      UINT8  PopupEditType,
  IN UINT16 PageTitleStrToken,
  IN OUT  CHAR16 **Text1,
  IN OUT  CHAR16 **Text2 
);

EFI_STATUS LemPswSetupPopupEditEx(
  IN      VOID   *pControlData ,
  IN      UINT8  PopupEditType,
  IN OUT  CHAR16 **Text1,
  IN OUT  CHAR16 **Text2,
  IN OUT  CHAR16 **Text3
);

UINT8 LemPswSetupMessagebox(
    IN  UINT8   MsgBoxType
);
VOID DrawPswFailWarningBox_Setup();

VOID _OEMDrawPasswordWindow_Setup(UINT16 PromptToken, UINTN PasswordLength, UINTN CurrXPos, UINTN CurrYPos, EFI_STRING SubTitle);

VOID Beep(UINT8 note, UINT8 octave, UINT32 duration);
EFI_STATUS LemErrorMessageHaltSystem(IN BOOLEAN UnderSetup);

EFI_STATUS _LemGetPassword(
        CHAR16 *PasswordEntered,
        UINTN PasswordLength,
        UINTN CurrXPos,
        UINTN CurrYPos,
        UINTN *pTimeOut
        );

VOID LogHddSecurityError();

EFI_STATUS
_LenovoTseHdpEncode(CHAR16 *Password, UINTN MaxSize, UINT8 *HddSerialNumber);

VOID
ReadSpecialVariable(
    IN  EFI_GUID *VarGuid, 
    IN  CHAR16 *VarName,
    IN  UINT16 VariSize, 
    IN  VOID* Data
);

VOID
WriteSpecialVariable(
    IN  EFI_GUID *VarGuid, 
    IN  CHAR16 *VarName,
    IN  UINT16 VariSize, 
    IN  VOID* Data
);

/**
  Only invoked by CheckPapBeforePopupMenu function. Run only at F12 key pressed
  to select the boot device and need password at that point.

  @internal
  1. If have checked the supervisor password successfully before, return.
  2. If not detect the supervisor password or system management password, return.
  3. Invoke the CheckSystemPassword interface to check the password.
  @endinternal

**/
VOID
PapCheckSystemPassword (
    VOID
    ) ;

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
VOID SignalBeforeReadyToBootEvent();
VOID SignalAfterReadyToBootEvent();
VOID SetPwdTimeOut( EFI_EVENT Event, BOOLEAN *timeout );
VOID TSESignalBeforeBootLaunchBootoptionEvent();

//[Add]LEM_D20140613_DL_CLEAREVENTLOG Start
#if defined ErrorLogSubFunction_SUPPORT && ErrorLogSubFunction_SUPPORT == 1
VOID ClearEventLogCallback(VOID);
#endif
//[Add]LEM_D20140613_DL_CLEAREVENTLOG End

//LEM_CZ_D20170619_NECWLAN Start
#if defined NECWlanInfo_SUPPORT && NECWlanInfo_SUPPORT == 1
VOID NECWlanInfoCallback(VOID);
#endif
//LEM_CZ_D20170619_NECWLAN End

#if defined LenovoTSE_SUPPORT && LenovoTSE_SUPPORT
extern VOID HandleSaveResetKey( VOID *app, VOID *hotkey, VOID *cookie );
extern VOID HandleResetSysKey( VOID *app, VOID *hotkey, VOID *cookie );     //LEM_D201500714_FL_EIP226860
#endif

#if defined OemBadging_SUPPORT && OemBadging_SUPPORT == 1
VOID SetLenovoLogoScreenResolution();
#endif

extern  EFI_GUID    gLemTseSetupSaveAndResetEventGuid;
extern  EFI_GUID    gLemTseSetupPressESCResetEventGuid;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
