//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <AmiDxeLib.h>
#include <Library/UefiLib.h>
#include <Protocol/AmiPause.h>
#include <Protocol/SimpleTextInEx.h>
#include <Protocol/AMIPostMgr.h>
#include <Protocol/LEMPostFlagProtocol.h>
#include "minisetup.h"
//#include <setupdata.h>
#include <Library/OEMEMLib.h>
#include <Protocol\TseInterfacesUsedOnLEMProtocol.h>
#include <Protocol\EsaTseInterfaces.h>
#include "AMITSEStrTokens.h"
#include <Setup.h>
#include <GenericVar.h>
//#if MINISETUP_MOUSE_SUPPORT
//#include <Protocol\MouseProtocol.h>
//#endif

#define ERROR_STRING_COUNT          4

EFI_EVENT              ReadyToBootEvent;
EFI_KEY_DATA           gLemPauseKey = { { SCAN_PAUSE, CHAR_NULL} , { 0, 0} };
VOID                   *LemPauseKeyNotifyHandle;
VOID                   *LemAnyKeyNotifyHandle;
volatile     BOOLEAN   LemPauseFlag = FALSE;
EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL   *gSimpleEx = NULL;  


UINT16 PausePopupErrorStringToken[] = {
        STRING_TOKEN(STRING_PAUSE_NOSYSTEM),
        STRING_TOKEN(STRING_PAUSE_PRESS_F1),
        STRING_TOKEN(STRING_PAUSE_PRESS_POWER),
        STRING_TOKEN(STRING_PAUSE_RESTART),
};

/**
    Procedure:   LemPauseKeyNotificationFunction
    Description:  Set LemPauseFlag to 1 so that LemPause could work  
    
    @param  
    @retval 
**/
EFI_STATUS 
LemPauseKeyNotificationFunction ( IN EFI_KEY_DATA *KeyData )
{
    LemPauseFlag = TRUE;
    LEM_DEBUG ((DEBUG_INFO, " [CHL] LemPauseKeyNotificationFunction \n"));
    return EFI_SUCCESS;
}

/**
    Procedure:   LemInstalledPauseKeyCallback
    Description:  Install Pause key call back function
    
    @param  
    @retval 
**/
VOID 
EFIAPI
LemInstalledPauseKeyCallback(
    IN EFI_EVENT Event, 
    IN VOID *Context)
{
    EFI_STATUS   Status =  EFI_SUCCESS ;
    EFI_HANDLE   ConsoleHandle ;
    
    LEM_DEBUG ((DEBUG_INFO, 
            " [CHL] LemPauseKey_ConInInstalledCallback \n"));
    if (pST->ConIn == NULL)
        return;
    else
    {
        if ((pST->ConsoleInHandle == NULL)&& (pST->ConsoleOutHandle == NULL))
            return ;
        else if (pST->ConsoleInHandle == NULL)
            ConsoleHandle = pST->ConsoleOutHandle ;
        else
            ConsoleHandle = pST->ConsoleInHandle ;
    }
    
    // Get the SimpleTextInEx Protocol from the ConInHandle in the System Table
    Status = pBS->HandleProtocol (
            ConsoleHandle,
            &gEfiSimpleTextInputExProtocolGuid,
            (VOID**)&gSimpleEx
            );
    LEM_DEBUG ((DEBUG_INFO, 
            " [CHL] HandleProtocol SimpleTextInputEx Status = %r \n" , Status));
    
    Status = gSimpleEx->RegisterKeyNotify(
                           gSimpleEx,
                           &gLemPauseKey,
                           LemPauseKeyNotificationFunction, 
                           &LemPauseKeyNotifyHandle);
    if (EFI_ERROR(Status))
    {
        // The RegisterKeyNotify did not happen as expected, 
        //exit here and wait for next call
        LEM_DEBUG ((DEBUG_INFO, "PauseKey RegisterKeyNotify Failed.\n\r"));
        return;
    }

    LEM_DEBUG ((DEBUG_INFO, " [CHL] Pause key registered \n"));
    pBS->CloseEvent(Event);
}

/**
    Procedure:   LemReadyToBootUnregisterKeypress
    Description:  Unregister the notify function  
    
    @param  
    @retval 
**/
VOID
EFIAPI
LemReadyToBootUnregisterKeypress(
    IN EFI_EVENT    Event, 
    IN VOID         *Context
)
{
    EFI_STATUS      Status;
    EFI_HANDLE      ConsoleHandle;
    
    LEM_DEBUG ((DEBUG_INFO, 
            " [CHL] LemReadyToBootUnregisterKeypress \n"));
    
    if (pST->ConIn == NULL)
    {
        return;
    }
    else 
    {
        // neither handle has been defined yet. wait until the next call, 
        //we can't do anything without the handle
        if ((pST->ConsoleInHandle == NULL) && (pST->ConsoleOutHandle == NULL))
            return; 
        // Both use the same handle, but the call may have happened
        //before the pST->ConInHandle is set
        else if (pST->ConsoleInHandle == NULL)
            ConsoleHandle = pST->ConsoleOutHandle;
        else 
            ConsoleHandle = pST->ConsoleInHandle;
    }
    
    Status = pBS->HandleProtocol(ConsoleHandle,
            &gEfiSimpleTextInputExProtocolGuid,
            (VOID**)&gSimpleEx) ;
    
    Status = gSimpleEx->UnregisterKeyNotify(gSimpleEx,LemPauseKeyNotifyHandle);
    LEM_DEBUG ((DEBUG_INFO, " [CHL] UnregisterKeyNotify Status = %r \n" , Status));
    
    //Status = gSimpleEx->UnregisterKeyNotify(gSimpleEx,LemAnyKeyNotifyHandle);
    pBS->CloseEvent(Event);
    
}


/**
    Procedure:   LemPause
    Description:  Function that used to override original pause protocol .
        Main fucntion to call Pause screen  
    
    @param  
    @retval 
**/
VOID 
EFIAPI 
LemPause(VOID)
{

    EFI_STATUS                           Status =  EFI_SUCCESS ;
    UINT16                               i = 0;
    UINT16                               Selection = 3;//0xFF;
    LISTBOX_BSS_POPUP_DATA               *ListBoxSummaryInfo = NULL;
    LEM_POST_FLAG_PROTOCOL               *PostFlagProtocol = NULL;
    TSE_INTERFACES_USED_ON_LEM_PROTOCOL  *pTseInterfacesUsedOnLEM = NULL;

    if (LemPauseFlag == 0)  return;
    
    LEM_DEBUG ((DEBUG_INFO, " [CHL] Lem pause function start \n"));
    
    Status = pBS->LocateProtocol(&gEfiLEMPostFlagProtocolGuid, 
                    NULL, &PostFlagProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE ,
            "  Locate PostFlagProtocol = %r \n", Status));
    if(EFI_ERROR(Status)) PostFlagProtocol = NULL;
    Status = LEMHotKeyInactive(PostFlagProtocol);
    LEM_DEBUG (( DEBUG_VERBOSE , 
            "  LEMHotKeyInactive Status = %r \n", Status));
    
    Status = pBS->LocateProtocol(&gTseInterfacesUsedOnLEMProtocolGuid,
                      NULL, (VOID **)&pTseInterfacesUsedOnLEM);
    if(EFI_ERROR(Status)) pTseInterfacesUsedOnLEM = NULL;
    if(pTseInterfacesUsedOnLEM) 
        pTseInterfacesUsedOnLEM->StopTseKeyTimer();
    
    Status = InitEsaTseInterfaces ();
    LEM_DEBUG (( DEBUG_VERBOSE, 
            " Init Status = %r, HandleAddr = %x\n",Status,gHiiHandle));
    
    if(!EFI_ERROR(Status) && (gPostStatus != TSE_POST_STATUS_IN_TSE ) )
    {
        ListBoxSummaryInfo = EfiLibAllocateZeroPool(sizeof(ListBoxSummaryInfo));
        if(ListBoxSummaryInfo == NULL) return ;
        
        ListBoxSummaryInfo->TitleToken = STRING_TOKEN( STRING_PAUSE_WARNING);
        ListBoxSummaryInfo->Help1Token = HiiAddString( gHiiHandle, L"" );
        ListBoxSummaryInfo->ItemCount = ERROR_STRING_COUNT;
        ListBoxSummaryInfo->PtrItems = EfiLibAllocateZeroPool(sizeof(POSTMENU_TEMPLATE) * ERROR_STRING_COUNT);
        
        if(ListBoxSummaryInfo->PtrItems == NULL) {
            MemFreePointer((VOID**)&ListBoxSummaryInfo);
            LEM_DEBUG (( DEBUG_VERBOSE , " Allocate fail  \n" ));
            return ;
        }
        
        //Init pause screen strings 
        for(i = 0; i < ERROR_STRING_COUNT; i++) {
            ListBoxSummaryInfo->PtrItems[i].ItemToken = PausePopupErrorStringToken[i];
            ListBoxSummaryInfo->PtrItems[i].Attribute = AMI_POSTMENU_ATTRIB_NON_FOCUS;
        }
        
        ListBoxSummaryInfo->PtrItems[0].Key.Key.ScanCode = SCAN_F1;
        ListBoxSummaryInfo->PtrItems[1].Key.Key.ScanCode = SCAN_PAUSE;
        
        LEM_DEBUG ((DEBUG_INFO, " [CHL] Before DisplayPostMenu \n"));
        Status = gEsaInterfaceForTSE->DisplayPostMenu (
                gHiiHandle,
                ListBoxSummaryInfo->TitleToken,
                ListBoxSummaryInfo->Help1Token,
                ListBoxSummaryInfo->PtrItems,
                ListBoxSummaryInfo->ItemCount,
                &Selection);
        
        //GraphicsLibEntry will set 0 to this variable , 
        //post screen info will display depending on this variable 
        gPostMsgProtocolActive = 1 ;
        LEM_DEBUG ((DEBUG_INFO, " [CHL] After DisplayPostMenu  \n"));
        
        if(Selection != 0xFF){
            if(ListBoxSummaryInfo->PtrItems[Selection].Key.Key.ScanCode == SCAN_F1) 
                gEnterSetup = TRUE;
            
        }
    }
    
    if(PostFlagProtocol) 
        LEMHotKeyActive(PostFlagProtocol,0xFFFF);
    
    LemPauseFlag = FALSE;
    
    if(pTseInterfacesUsedOnLEM) 
        pTseInterfacesUsedOnLEM->StartTseKeyTimer();
    
}

/**
    Procedure:   PauseKeyCustomizeEntry
    Description: Override AmiPause protocol if in Graphic Mode .
        Register protocol call back to support pause key function.
    
    @param  
    
    @retval 
**/
EFI_STATUS 
PauseKeyCustomizeEntry(
    IN EFI_HANDLE ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS          Status =  EFI_SUCCESS ;
    AMI_PAUSE_PROTOCOL  *gAmiPauseKeyProtocol = NULL;
    EFI_EVENT           Event;
    VOID                *pRegistration;
    UINT8               SeupUIMode;
    EFI_GUID            SetupGuid = SETUP_GUID;
    UINTN               TseEsaSwitchSize = sizeof(UINT8);
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = pRS->GetVariable(L"TseEsaSwitch",
                             &SetupGuid,
                             NULL,
                             &TseEsaSwitchSize, &SeupUIMode);
    LEM_DEBUG((DEBUG_INFO,
            "GetVariable TseEsaSwitch Status = %r \n ",Status));
    if(EFI_ERROR(Status)) return Status;
    
    if(SeupUIMode == 1)
    {
        Status = pBS->LocateProtocol(&gAmiPauseProtocolGuid,
                        NULL, &gAmiPauseKeyProtocol);
        LEM_DEBUG((DEBUG_INFO,
                " [CHL] Locate AmiPauseProtocol Status = %r \n" , Status));
        if (EFI_ERROR(Status))
            return Status ;
        
        //Override AmiPause function with LEM pause function in graphic mode
        gAmiPauseKeyProtocol->Pause = LemPause ;
        Status = pBS->InstallProtocolInterface(&ImageHandle,
                                 &gAmiPauseProtocolGuid,
                                 EFI_NATIVE_INTERFACE,
                                 &gAmiPauseKeyProtocol);
        LEM_DEBUG((DEBUG_INFO,
                " [CHL] Install AmiPauseProtocol Status = %r \n" , Status));
        
        //Install pause key call back function .
        Status = RegisterProtocolCallback(
                              &gEfiSimpleTextInputExProtocolGuid, 
                              LemInstalledPauseKeyCallback, 
                              NULL, &Event, &pRegistration);
        LEM_DEBUG((DEBUG_INFO,
                " [CHL] RegisterProtocolCallback Status = %r " , Status));
        
        //Install any other key call back function (other than pause key) .
        Status = EfiCreateEventReadyToBootEx(
                    TPL_NOTIFY, LemReadyToBootUnregisterKeypress, 
                    NULL, &ReadyToBootEvent);
        LEM_DEBUG((DEBUG_INFO,
                " [CHL] EfiCreateEventReadyToBootEx Status = %r " , Status));
    }
    
    return EFI_SUCCESS;
}

