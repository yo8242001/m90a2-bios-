//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2015, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
// $Archive: /Alaska/BIN/Modules/AMITSE2_0/AMITSE/commonoem.c $
//
// $Author: Arunsb $
//
// $Revision: 39 $
//
// $Date: 5/29/12 3:18a $
//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
/** @file commonoem.c
    contains default implementation of TSE hooks

**/

#include "minisetup.h"
#include "commonoem.h"
#include "AMITSEElinks.h"

#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
#include "Protocol/AmiKeycode.h"
#else
#ifndef _AMI_EFI_KEY_DATA_
#define _AMI_EFI_KEY_DATA_
typedef struct {
  EFI_INPUT_KEY  Key;
} AMI_EFI_KEY_DATA;
#endif
#endif

#define CharIsUpper(c) ((c >= L'A') && (c <= L'Z'))
#define CharIsLower(c) ((c >= L'a') && (c <= L'z'))
#define CharIsAlpha(c) (CharIsUpper(c) || CharIsLower(c)) 
#define CharIsNumeric(c) ((c >= L'0') && (c <= L'9'))

typedef struct {
    UINT8 CtrlAction;
    CHAR16 UnicodeChar;
    UINT16 ScanCode;
    UINT32 KeyShiftState;
}   USER_CONTROL_KEY_DATA;


BOOLEAN GetKeySelection(USER_CONTROL_KEY_DATA UserCtrlKeyData, AMI_EFI_KEY_DATA AmiKey, BOOLEAN KeyCodeProtocolSupport);


static USER_CONTROL_KEY_DATA   gUserControlKeyData[]= { CONTROL_KEY_MAP_LIST };

CONTROL_ACTION LEMMapControlKeys(AMI_EFI_KEY_DATA key)
{
    UINT8 CtrlCnt=0;
    UINT32 UserCtrlKeyCount=0;
    UserCtrlKeyCount = ( sizeof(gUserControlKeyData) / sizeof(USER_CONTROL_KEY_DATA));

///EIP-47387: Start
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
    ///To get the selected key data with shiftstate using Keycode protocol. 
    for( CtrlCnt=0; CtrlCnt<UserCtrlKeyCount; CtrlCnt++ )
    {
        if( GetKeySelection (gUserControlKeyData[CtrlCnt], key, 1) )       
        {
            return gUserControlKeyData[CtrlCnt].CtrlAction;
        }
    }
#endif    
    ///To get the selected key data without shiftstate 
    for( CtrlCnt=0; CtrlCnt<UserCtrlKeyCount; CtrlCnt++ )
    {
#if TSE_USE_AMI_EFI_KEYCODE_PROTOCOL
        if(gUserControlKeyData[CtrlCnt].KeyShiftState == 0)  
#endif
        if( GetKeySelection (gUserControlKeyData[CtrlCnt], key, 0) )       
        {
            return gUserControlKeyData[CtrlCnt].CtrlAction;
        }
    }   


///EIP-47387: End
    
    if( CharIsAlpha(key.Key.UnicodeChar) ) 
        return ControlActionAlpha;
    if( CharIsNumeric(key.Key.UnicodeChar) )
        return ControlActionNumeric;

    return ControlActionUnknown;
}

//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2015, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
