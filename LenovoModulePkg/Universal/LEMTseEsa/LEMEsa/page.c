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
// $Archive: /Alaska/SOURCE/Modules/AMITSE2_0/AMITSE/TseLite/page.c $
//
// $Author: Arunsb $
//
// $Revision: 10 $
//
// $Date: 12/07/11 3:34p $
//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//

/** @file page.c
    This file contains code to handle page level operations

**/
#include <token.h>
#include "minisetup.h"
#include "AutoId.h"
#include <Protocol\AMIPostMgr.h>
#include <GenericVar.h>
#include "LenovoModulePkg\Universal\ExtendedComputrace\AbsolutePkg\Include\Protocol\AbtExtendedMessage.h"


#if TSE_CLANG_SUPPORT
#define HiiGetString TseHiiGetString
#endif

static  EFI_GUID    AmiPostManagerProtocolGuid = AMI_POST_MANAGER_PROTOCOL_GUID;

//#if defined Computrace_SUPPORT && Computrace_SUPPORT
void LemESAShowComputraceMsgBox()
{
    EFI_STATUS          Status = EFI_SUCCESS;
    UINT8               Temp = 0x00;
    UINTN               VariableSize = sizeof(UINT8);
    UINT8               ComputraceMessageFlag = 0;
    static BOOLEAN      CheckFlagDone = FALSE;
#if defined Computrace_SUPPORT && Computrace_SUPPORT
    COMPUTRACE_STATE    CptVar;
#endif
    AMI_POST_MANAGER_PROTOCOL       *gAmiPostManagerProtocol = NULL;
    UINT8                           MsgBoxSel = 0;
#if defined Computrace_Version && Computrace_Version != 0
    AMI_POST_MGR_KEY                OutKey;
#endif

#if defined Computrace_Version && Computrace_Version == 2
    EFI_GUID gLEMAbtVendorGuid    = ABT_VENDOR_GUID;
    ABT_STATUS_VARIABLE             AbtStatusVariable;
    UINTN                           AbtStatusVariableSize = sizeof(ABT_STATUS_VARIABLE);
    UINT32                          AbtStatusVariableAttr=0;
#endif
    
    
    Status = pBS->LocateProtocol(&AmiPostManagerProtocolGuid, NULL, &gAmiPostManagerProtocol);
    if(EFI_ERROR(Status)) return;
    
    if(CheckFlagDone == FALSE) 
    {
#if defined Computrace_Version && Computrace_Version == 1
        //Get variable L"CptMessageFlag"
        VariableSize = sizeof(UINT8);
        Status = gRT->GetVariable(
                L"CptMessageFlag",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VariableSize,
                &ComputraceMessageFlag
                );
        if (EFI_ERROR(Status)) {
            ComputraceMessageFlag = 0;
        }
        
        //Get variable L"CptState"
        VariableSize = sizeof(COMPUTRACE_STATE);
        Status = gRT->GetVariable(
                L"CptState",
                &gLenovoGlobalVariableGuid,
                NULL,
                &VariableSize,
                &CptVar
                );
        if (EFI_ERROR(Status)) {
            CptVar.CurrentState = 0;
        }
        
        if (ComputraceMessageFlag == 1 && CptVar.CurrentState == 1) {
            Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
                HiiGetString( gHiiHandle, STRING_TOKEN(STR_COMPUTRACE_ENABLETITLE)),
                HiiGetString( gHiiHandle, STRING_TOKEN(STR_COMPUTRACE_ENABLE)),
                NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_OK,
                NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
            );
        }
#endif
#if defined Computrace_Version && Computrace_Version == 2
       Status = gRT->GetVariable(L"AbtStatus", 
                                    &gLEMAbtVendorGuid, 
                                    NULL,
                                    &AbtStatusVariableSize, 
                                    &AbtStatusVariable);
       if(EFI_ERROR (Status)){
            AbtStatusVariable.Flags=0;
           }

       Status = gRT->GetVariable(
               L"CptMessageFlag",
               &gLenovoGlobalVariableGuid,
               NULL,
               &VariableSize,
               &ComputraceMessageFlag
               );
       if (EFI_ERROR(Status)) {
           ComputraceMessageFlag = 0;
       } 
       if( (((UINT8)(AbtStatusVariable.Flags))&BIT0) && (ComputraceMessageFlag == 1)){
           Status = gAmiPostManagerProtocol->DisplayMsgBoxEx(
               HiiGetString( gHiiHandle, STRING_TOKEN(STR_COMPUTRACE_ENABLETITLE)),
               HiiGetString( gHiiHandle, STRING_TOKEN(STR_COMPUTRACE_ENABLE)),
               NULL, MSGBOX_EX_CATAGORY_ERROR, MSGBOX_TYPE_OK,
               NULL, 0, NULL, 0, &MsgBoxSel, &OutKey
           );
       }
#endif //Computrace_SUPPORT
       
        CheckFlagDone = TRUE;
    }
    
    return;
}
//#endif //Computrace_SUPPORT

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2015, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**     5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093     **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
