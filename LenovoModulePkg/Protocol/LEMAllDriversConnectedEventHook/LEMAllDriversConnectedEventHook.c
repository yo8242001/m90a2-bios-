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
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <LEMAllDriverEventHook.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
typedef VOID (LEM_ALL_DRIVERS_CONNECTED_HOOK )(VOID);
extern LEM_ALL_DRIVERS_CONNECTED_HOOK LEM_ALL_DRIVERS_CONNECTED_EVENT_HOOK_LIST EndOfLEMAllDriversConnectedEventHookList;
LEM_ALL_DRIVERS_CONNECTED_HOOK *  LEMAllDriversConnectedEventHookList[] = {LEM_ALL_DRIVERS_CONNECTED_EVENT_HOOK_LIST NULL};

extern EFI_GUID gBdsAllDriversConnectedProtocolGuid;
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
EFI_EVENT   NotifyEvent = NULL;
VOID        *NotifyRegistration =  NULL;

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    LEMAllDriversConnectedNotificationFunction
        This notification will be called when all drivers connected. It will loop the hook list. 

    @param EFI_EVENT Event
    @param VOID *RegContext
    
    @retval
    
**/
VOID LEMAllDriversConnectedNotificationFunction( EFI_EVENT Event, VOID *RegContext )
{
    UINT8  i;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LEM] LEMAllDriversConnectedNotificationFunction \n"));
    
    for(i=0; LEMAllDriversConnectedEventHookList[i]!=NULL; i++){
        LEMAllDriversConnectedEventHookList[i]();
    }
    
    return ;
}

/**
    LEMAllDriversConnectedEventHookEntry
        This routine will create a wrapper for all drivers connected event.
        As some code will be run when this event signal , so we will provide this wrapper.
    
    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMAllDriversConnectedEventHookEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = pBS->CreateEvent(  EFI_EVENT_NOTIFY_SIGNAL,
                                TPL_CALLBACK,
                                LEMAllDriversConnectedNotificationFunction,
                                &NotifyRegistration,
                                &NotifyEvent);
    if (EFI_ERROR(Status)) return Status;
    
    Status = pBS->RegisterProtocolNotify( &gBdsAllDriversConnectedProtocolGuid,
                                          NotifyEvent,
                                          &NotifyRegistration);
    //
    // get any of these events that have occured in the past
    //
    pBS->SignalEvent( NotifyEvent );
    
    return Status;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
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
