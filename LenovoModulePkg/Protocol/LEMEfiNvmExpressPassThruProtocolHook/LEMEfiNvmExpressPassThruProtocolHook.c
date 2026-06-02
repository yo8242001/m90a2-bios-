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
#include "LEMEfiNvmExpressPassThruProtocolHook.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
typedef VOID (LEM_EFI_NVMEXPRESS_PASSTHRU_PROTOCOL_HOOK)(EFI_HANDLE *HandleBuffer, UINTN NumHandles);

extern LEM_EFI_NVMEXPRESS_PASSTHRU_PROTOCOL_HOOK LEM_EFI_NVMEXPRESS_PASSTHRU_PROTOCOL_HOOKLIST EndOfLEMEfiNvmExpressPassThruProtocolHookList;
LEM_EFI_NVMEXPRESS_PASSTHRU_PROTOCOL_HOOK* LEMEfiNvmExpressPassThruProtocolHookList[] = {LEM_EFI_NVMEXPRESS_PASSTHRU_PROTOCOL_HOOKLIST NULL};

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
    LEMEfiNvmExpressPassThruProtocolNotificationFunction
        This notification will be called when EfiNvmExpressPassThruProtocol installed.
        It will loop the hook list. 

    @param IN EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
VOID
LEMEfiNvmExpressPassThruProtocolNotificationFunction(
    EFI_EVENT Event,
    VOID *RegContext
)
{
    EFI_STATUS  Status;
    EFI_HANDLE  *HandleBuffer = NULL;
    UINTN       NumHandles = 0;
    UINT8       i = 0;
    
    
    Status = pBS->LocateHandleBuffer(ByRegisterNotify,
                      NULL,
                      NotifyRegistration,
                      &NumHandles,
                      &HandleBuffer);
    if(EFI_ERROR(Status)) return;
    
    for(i=0; LEMEfiNvmExpressPassThruProtocolHookList[i] != NULL; i++){
        LEMEfiNvmExpressPassThruProtocolHookList[i](HandleBuffer, NumHandles);
    }
    
    if(HandleBuffer) pBS->FreePool(HandleBuffer);
    
    return;
}

/**
    LEMEfiNvmExpressPassThruProtocolHookEntry
        This routine will create a wrapper for EfiNvmExpressPassThruProtocol
        As some code will be run when this event signal , so we will provide this wrapper.

    @param IN EFI_HANDLE       ImageHandle,
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMEfiNvmExpressPassThruProtocolHookEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = pBS->CreateEvent(  EFI_EVENT_NOTIFY_SIGNAL,
                                TPL_CALLBACK,
                                LEMEfiNvmExpressPassThruProtocolNotificationFunction,
                                &NotifyRegistration,
                                &NotifyEvent);
    if (EFI_ERROR(Status)) return Status;
    
    Status = pBS->RegisterProtocolNotify( &gEfiNvmExpressPassThruProtocolGuid,
                                          NotifyEvent,
                                          &NotifyRegistration);
    
//    pBS->SignalEvent( NotifyEvent );
    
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
