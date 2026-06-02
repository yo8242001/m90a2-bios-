//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//** POPUPERROR_TITLE_STRING                                                  **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\ExBootSequence\ExPopupErrorDisplay.c $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\ExPopupErrorDisplay.c $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//   Initial Version.
// 

/**
      Name: ExPopupErrorDisplay.c
      Description: 
**/
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <EFI.h>
#include <token.h>
#include <Setup.h>
#include "minisetup.h"
#include <setupdata.h>
#include <build\autoid.h>
#include <GenericVar.h>
#if MINISETUP_MOUSE_SUPPORT
#include <Protocol\MouseProtocol.h>
#endif
#include "ExPopupBox.h"
#include <Library/OEMEMLib.h>
#include <Protocol\TseInterfacesUsedOnLEMProtocol.h>
#include "ExPopupErrorDisplay.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern BOOLEAN      gEnterSetup;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
#define ERROR_STRING_COUNT 4
#define POPUP_ERROR_TITLE_STRING                L"Warning"
#define POPUP_ERROR_STRING_0                    L"No operation system found"
#define POPUP_ERROR_STRING_1                    L"Press F1 to enter BIOS Setup Utility"
#define POPUP_ERROR_STRING_2                    L"Press Power Button to shutdown"
#define POPUP_ERROR_STRING_3                    L"Press Ctrl + Alt + Delete to reboot"


CHAR16* PopupErrorString[] = {
        POPUP_ERROR_STRING_0,
        POPUP_ERROR_STRING_1,
        POPUP_ERROR_STRING_2,
        POPUP_ERROR_STRING_3,
};
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------
 
/**
     Procedure:   SetScreenStatus
     Description:  
     
     @param  
     
     @retval  
**/
EFI_STATUS 
SetScreenStatus()
{
    EFI_STATUS Status = EFI_SUCCESS;
#if defined(LENOVO_TSE_BUILD)
    SetDesiredTextMode();
    ClearScreen( EFI_BACKGROUND_BLACK | EFI_LIGHTGRAY );
    StyleInit();
#endif
    return Status; 
}
 
/**
     Procedure:   DrawPopupMenu
     Description:  
     
     @param  
     
     @retval  
**/
EFI_STATUS 
ExPopupErrorDisplayHook()
{
    EFI_STATUS Status = EFI_SUCCESS;
    CONTROL_INFO *NewControlInfo = NULL;
    EXPOPUPBOX_SUMMARY_DATA *PopupBoxSummaryInfo = NULL;
    EXPOPUPBOX_DATA *PopupBoxCtrl = NULL;
    UINT16 i = 0;
    CHAR16* TitleSrting = POPUP_ERROR_TITLE_STRING;
    EFI_INPUT_KEY Key = {0, 0};
    AMI_EFI_KEY_DATA KeyData = {0};
    UINT16 Selection = 3;//0xFF;
    LEM_POST_FLAG_PROTOCOL    *PostFlagProtocol = NULL;
    TSE_INTERFACES_USED_ON_LEM_PROTOCOL  *pTseInterfacesUsedOnLEM = NULL;
#if MINISETUP_MOUSE_SUPPORT
    DXE_MOUSE_PROTOCOL *TSEMouse = NULL;
    EFI_GUID MouseDriverGuid = EFI_MOUSE_DRIVER_PROTOCOL_GUID;
#endif
    
    
#if MINISETUP_MOUSE_SUPPORT
    Status = pBS->LocateProtocol((EFI_GUID *)&MouseDriverGuid, (void *)NULL, (void **)&TSEMouse);
    if(EFI_ERROR(Status)) TSEMouse = NULL;
#endif
    
    Status = pBS->LocateProtocol(&gTseInterfacesUsedOnLEMProtocolGuid, NULL, (VOID **)&pTseInterfacesUsedOnLEM);
    if(EFI_ERROR(Status)) pTseInterfacesUsedOnLEM = NULL;
    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->StopTseKeyTimer();
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, NULL, &PostFlagProtocol);
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    if(PostFlagProtocol) LEMHotKeyInactive(PostFlagProtocol);
    
    Status = InitEsaTseInterfaces ();
    if (!EFI_ERROR (Status))
    {
        LISTBOX_BSS_POPUP_DATA *ListBoxSummaryInfo = NULL;
        
#if MINISETUP_MOUSE_SUPPORT
        if(TSEMouse){
            TSEMouse->StopUpdatingMouseCursor(TSEMouse);
            TSEMouse->UpdateMousePointerProperty(TSEMouse, MOUSE_POINTER_PROPERTY_HIDE);
            TSEMouse->StopPointingDevice(TSEMouse);
        }
#endif
        
        NewControlInfo = EfiLibAllocateZeroPool(sizeof(CONTROL_INFO));
        NewControlInfo->ControlHandle = gHiiHandle;
        NewControlInfo->ControlFlags.ControlVisible = TRUE;
    
        ListBoxSummaryInfo = EfiLibAllocateZeroPool(sizeof(ListBoxSummaryInfo));
        
        if(ListBoxSummaryInfo == NULL) {
            MemFreePointer((VOID**)&NewControlInfo);
            Status = EFI_OUT_OF_RESOURCES;
            goto Exit;
        }
    
        ListBoxSummaryInfo->TitleToken = HiiAddString(gHiiHandle, TitleSrting);
        ListBoxSummaryInfo->Help1Token = HiiAddString( gHiiHandle, L"" );
        ListBoxSummaryInfo->pControlData = NewControlInfo;
           
        ListBoxSummaryInfo->ItemCount = ERROR_STRING_COUNT;
        ListBoxSummaryInfo->PtrItems = EfiLibAllocateZeroPool(sizeof(POSTMENU_TEMPLATE) * ListBoxSummaryInfo->ItemCount);
        
        if(ListBoxSummaryInfo->PtrItems == NULL) {
            MemFreePointer((VOID**)&NewControlInfo);
            MemFreePointer((VOID**)&ListBoxSummaryInfo);
            Status = EFI_OUT_OF_RESOURCES;
            goto Exit;
        }
        
        for(i = 0; i < ERROR_STRING_COUNT; i++) {
            ListBoxSummaryInfo->PtrItems[i].ItemToken = HiiAddString(gHiiHandle, PopupErrorString[i]);
            ListBoxSummaryInfo->PtrItems[i].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;  //AMI_POSTMENU_ATTRIB_NON_FOCUS;
        }
        
        //L"   Press F1 to enter BIOS Setup Utility         "
        ListBoxSummaryInfo->PtrItems[1].Key.Key.ScanCode = SCAN_F1;
        
        Status = gEsaInterfaceForTSE->DisplayPostMenu (
                gHiiHandle,
                ListBoxSummaryInfo->TitleToken,
                ListBoxSummaryInfo->Help1Token,
                ListBoxSummaryInfo->PtrItems,
                ListBoxSummaryInfo->ItemCount,
                &Selection
            );
        
        if(Selection != 0xFF){
            if(ListBoxSummaryInfo->PtrItems[Selection].Key.Key.ScanCode == SCAN_F1) gEnterSetup = TRUE;
        }
    }
    else
    {
#if defined(LENOVO_TSE_BUILD)
        Status = SetScreenStatus();
        
#if MINISETUP_MOUSE_SUPPORT
        if(TSEMouse){
            TSEMouse->StopUpdatingMouseCursor(TSEMouse);
            TSEMouse->UpdateMousePointerProperty(TSEMouse, MOUSE_POINTER_PROPERTY_HIDE);
            TSEMouse->StopPointingDevice(TSEMouse);
        }
#endif
        
        NewControlInfo = EfiLibAllocateZeroPool(sizeof(CONTROL_INFO));
        NewControlInfo->ControlHandle = gHiiHandle;
        NewControlInfo->ControlFlags.ControlVisible = TRUE;
    
        PopupBoxSummaryInfo = EfiLibAllocateZeroPool(sizeof(EXPOPUPBOX_SUMMARY_DATA));
        
        if(PopupBoxSummaryInfo == NULL) {
            MemFreePointer((VOID**)&NewControlInfo);
            Status = EFI_OUT_OF_RESOURCES;
            goto Exit;
        }
    
        //PopupBoxSummaryInfo->Style = LENOVO_ERROR_MESSAGE_BOX;
        PopupBoxSummaryInfo->TitleToken = HiiAddString(gHiiHandle, TitleSrting);
        PopupBoxSummaryInfo->pControlData = NewControlInfo;
    
        //Status = gAction.Create(&Action);
        //if(EFI_ERROR(Status)) {
        //    MemFreePointer((VOID**)&NewControlInfo);
        //    MemFreePointer((VOID**)&PopupBoxSummaryInfo);
        //    Status = Status;
        //    goto Exit;
        //}
        
        PopupBoxSummaryInfo->ItemCount = ERROR_STRING_COUNT;
        PopupBoxSummaryInfo->PtrItems = EfiLibAllocateZeroPool(sizeof(EXPOPUPBOX_TEMPLATE) * PopupBoxSummaryInfo->ItemCount);
        
        if(PopupBoxSummaryInfo->PtrItems == NULL) {
            MemFreePointer((VOID**)&NewControlInfo);
            MemFreePointer((VOID**)&PopupBoxSummaryInfo);
            Status = EFI_OUT_OF_RESOURCES;
            goto Exit;
        }
        
        for(i = 0; i < ERROR_STRING_COUNT; i++) {
            
            PopupBoxSummaryInfo->PtrItems[i].ItemToken = HiiAddString(gHiiHandle, PopupErrorString[i]);
        }
    

        if(gExPopupBox.Create((void**)&PopupBoxCtrl) == EFI_SUCCESS) {
            
            Status = gExPopupBox.Initialize(PopupBoxCtrl, PopupBoxSummaryInfo);
            
            PopupBoxCtrl->Sel = 0xff; 
            
            // Free allocated init data
            MemFreePointer((VOID**)&NewControlInfo);
            MemFreePointer((VOID**)&PopupBoxSummaryInfo->PtrItems);
            MemFreePointer((VOID**)&PopupBoxSummaryInfo);
    
            if(Status == EFI_SUCCESS ) {
                
                PopupBoxCtrl->QuitPopupLoop = 0 ;    
                //PopupBoxCtrl->
                while(!PopupBoxCtrl->QuitPopupLoop) {
                    
                    DoRealFlushLines();
                    gExPopupBox.Draw(PopupBoxCtrl);
                    
                    Status = AMIReadKeyStroke(&Key, &KeyData);
                    if(!(EFI_ERROR(Status)) && (Key.ScanCode == SCAN_F1)) {
                        PopupBoxCtrl->QuitPopupLoop = 1;
                        gEnterSetup = TRUE;
                    }
                }
            }
        }
            
        //Enable the following cleanup code if it going to come out this loop.
        gExPopupBox.Destroy(PopupBoxCtrl, TRUE);
        PopupBoxCtrl = NULL;
        
        FlushLines(0, gMaxRows - 1);
        DoRealFlushLines(); 
#endif
    }
    
Exit:
    if(PostFlagProtocol) LEMHotKeyActive(PostFlagProtocol,0xFFFF);
    if(pTseInterfacesUsedOnLEM) pTseInterfacesUsedOnLEM->StartTseKeyTimer();
    
    return Status;
}
 
/**
     Procedure:   LenovoBootFailMessage
     Description:  
     
     @param  
     
     @retval  
**/
VOID
LenovoBootFailMessage(VOID)
{
    ExPopupErrorDisplayHook();
}
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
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
