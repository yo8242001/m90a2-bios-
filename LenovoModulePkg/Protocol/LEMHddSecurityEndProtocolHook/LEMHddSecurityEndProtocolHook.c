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
#include <Protocol\AmiBdsAllDriversConnected.h>
#include <Protocol\LEMDiskRelatedProtocol.h>
#include <LEMHddSecurityEndProtocolHook.h>


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
typedef VOID (LEM_HDD_SECURITY_END_PROTCOL_HOOK )(EFI_HANDLE *HandleBuffer, UINTN NumHandles);
extern LEM_HDD_SECURITY_END_PROTCOL_HOOK LEM_HDD_SECURITY_END_PROTOCOL_HOOKLIST EndOfLEMHddSecurityEndProtocolHookList;
LEM_HDD_SECURITY_END_PROTCOL_HOOK *  LEMHddSecurityEndProtocolHookList[] = {LEM_HDD_SECURITY_END_PROTOCOL_HOOKLIST NULL};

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
    LEMHddSecurityEndProtocolNotificationFunction
        This notification will be called when hdd security end protocol installed.
        It will loop the hook list. 
    
    @param EFI_EVENT Event
    @param VOID *RegContext
    
    @retval VOID
    
**/
VOID LEMHddSecurityEndProtocolNotificationFunction( EFI_EVENT Event, VOID *RegContext )
{
    EFI_STATUS  Status;
    EFI_HANDLE  *HandleBuffer = NULL;
    UINTN       NumHandles = 0;
    UINT8       i = 0;
    
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] AmiHddSecurityEndProtocol Notify start \n"));
    
    Status = pBS->LocateHandleBuffer(ByRegisterNotify,
                      NULL,
                      NotifyRegistration,
                      &NumHandles,
                      &HandleBuffer);
    LEM_DEBUG (( DEBUG_INFO, "[LDR] LocateHandleBuffer %r NumHandles %x \n",Status, NumHandles));
    //do not pass NULL to HookList
    if(EFI_ERROR(Status)) return;
    
    for(i=0; LEMHddSecurityEndProtocolHookList[i]!=NULL; i++){
        
        PERF_START (NULL,"HddSecurityEnd many times", NULL, 0);
        
        LEMHddSecurityEndProtocolHookList[i](HandleBuffer, NumHandles);
        
        PERF_END (NULL,"HddSecurityEnd many times", NULL, 0);
    }
    
    if(HandleBuffer) pBS->FreePool(HandleBuffer);
    
    LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] AmiHddSecurityEndProtocol Notify end \n"));
    
    return ;
}

/**
    LEMHddSecurityEndProtocolHookEntry
        This routine will create a wrapper for hdd security end protocol.
        As some code will be run when this event signal , so we will provide this wrapper.
    
    @param EFI_HANDLE       ImageHandle
    @param EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
    
**/
EFI_STATUS
LEMHddSecurityEndProtocolHookEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    
    InitAmiLib(ImageHandle,SystemTable);
    LEM_DEBUG (( DEBUG_VERBOSE, "[LDR] LEMHddSecurityEndProtocolHookEntry \n"));
    
    Status = pBS->CreateEvent(  EFI_EVENT_NOTIFY_SIGNAL,
                                TPL_CALLBACK,
                                LEMHddSecurityEndProtocolNotificationFunction,
                                &NotifyRegistration,
                                &NotifyEvent);
                                
    if (EFI_ERROR(Status)) return Status;                                
    
    Status = pBS->RegisterProtocolNotify( &gAmiHddSecurityEndProtocolGuid,
                                          NotifyEvent,
                                          &NotifyRegistration);
    //
    // get any of these events that have occured in the past
    //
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
