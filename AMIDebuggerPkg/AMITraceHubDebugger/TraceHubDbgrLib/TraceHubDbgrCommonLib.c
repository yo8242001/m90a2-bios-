//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//---------------------------------------------------------------------------

/** @file TraceHubDbgr.c
  This file provides the AmiTraceHub debugger library functionality

  Defines the functions internally used by AmiTraceHub debugger library module

*/

//---------------------------------------------------------------------------

#include <Uefi.h>
#include <Library/BaseLib.h>
//#include <Library/UefiLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Token.h>
#include <AmiTraceHubDbgrCommon.h>
#include <TraceHubDbgr.h>

#ifndef EFIx64
#include <PiPei.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Library/PeiServicesLib.h>
#endif

#pragma optimize( "", off )

EFI_SYSTEM_TABLE    *gSystemTable;
EFI_BOOT_SERVICES   *gBootServices;

UINTN
GetTraceHubDbgDataBaseAddress (
    VOID
);

#ifndef EFIx64
EFI_STATUS
EFIAPI
PeiGetPciBaseAddressNotifyCallback (
  IN EFI_PEI_SERVICES           **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi)
{
    UINTN               Mailbox;
    TH_PEI_DEBUGDATA    *ThPeiDebugDataBaseAddress;
    TH_DBG_CONTEXT_BUF  *DbgContext;
    
    Mailbox = GetTraceHubDbgDataBaseAddress();
    
    ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
    
    if(!ThPeiDebugDataBaseAddress)
        return EFI_SUCCESS;
    
    //  $AMI - 0x494D4124, $THD - 0x44485424
    if(CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature1), "$AMI", 4) 
            || CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature2), "$THD", 4)) {
        return EFI_SUCCESS;
    }
    
    DbgContext = (TH_DBG_CONTEXT_BUF *)ThPeiDebugDataBaseAddress->DbgContext;
    
    DbgContext->ThDbgContext.m_PciExBaseAddress = (UINTN) PcdGet64 (PcdPciExpressBaseAddress);
    
    DbgContext->ThDbgContext.pThDbgrIfc->UpdatePcieData();
       
    return EFI_SUCCESS;
}

static EFI_PEI_NOTIFY_DESCRIPTOR mgPcdProtocolGuidNotifyList = {
    (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
    &gPcdProtocolGuid,
    PeiGetPciBaseAddressNotifyCallback
};

EFI_STATUS
EFIAPI
InitPeiDbgPciExpressLib(
        IN EFI_FFS_FILE_HEADER *FfsHeader,
        IN VOID **PeiServices
        )
{
    return (**(EFI_PEI_SERVICES**)PeiServices).NotifyPpi ((EFI_PEI_SERVICES **)PeiServices, &mgPcdProtocolGuidNotifyList);
}

#else

VOID DxeGetPciBaseAddressNotificationFunction (EFI_EVENT Event, VOID *Context)
{
    UINTN               Mailbox;
    TH_DEBUGDATA        *ThPeiDebugDataBaseAddress;
    TH_DBG_CONTEXT_BUF    *DbgContext;
    
    Mailbox = GetTraceHubDbgDataBaseAddress();
    
    ThPeiDebugDataBaseAddress = (TH_DEBUGDATA *)Mailbox;
    
    if(!ThPeiDebugDataBaseAddress)
        return;
    
    //  $AMI - 0x494D4124, $THD - 0x44485424
    if(CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature1), "$AMI", 4) 
            || CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature2), "$THD", 4)) {
        return;
    }
    
    DbgContext = (TH_DBG_CONTEXT_BUF *)ThPeiDebugDataBaseAddress->DbgContext;
    
    DbgContext->ThDbgContext.m_PciExBaseAddress = (UINTN) PcdGet64 (PcdPciExpressBaseAddress);

    DbgContext->ThDbgContext.pThDbgrIfc->UpdatePcieData();
}

/**
 * 
 */
EFI_STATUS
InitDxeDbgPciExpressLib(
    IN VOID* ImageHandle,
    IN VOID *SystemTable)
{
    EFI_BOOT_SERVICES *BootService = NULL;
    EFI_STATUS  Status = EFI_UNSUPPORTED;
    EFI_EVENT   callBackEvent = NULL;
    VOID        *DeActivateRegistration = NULL;
    
    BootService = ((EFI_SYSTEM_TABLE*)(SystemTable))->BootServices;

    Status = BootService->CreateEvent(
            EVT_NOTIFY_SIGNAL,
            TPL_CALLBACK,
            DxeGetPciBaseAddressNotificationFunction,
            NULL,
            &callBackEvent
            );

    if (!EFI_ERROR (Status))
    {
        Status = BootService->RegisterProtocolNotify(
                &gPcdProtocolGuid,
                callBackEvent,
                &DeActivateRegistration
                );
    }

    return Status;
}

/**
  Callback function for ExitBS.

  Gets the DebugData from IDT and updates the Identifier as ExitBS.
  Issues special breakpoint for ExitBS Phase

  @param Event      Event whose notification function is being invoked
  @param Context    Pointer to the notification function's context

  @return None
*/
VOID ThPrepareToBoot(IN EFI_EVENT Event, IN VOID *Context)
{
    UINTN               Mailbox;
    TH_DEBUGDATA        *ThPeiDebugDataBaseAddress;
    TH_DBG_CONTEXT_BUF  *DbgContext;
    
    Mailbox = GetTraceHubDbgDataBaseAddress();
    
    ThPeiDebugDataBaseAddress = (TH_DEBUGDATA *)Mailbox;
    
    if(!ThPeiDebugDataBaseAddress)
        return;
    
    //  $AMI - 0x494D4124, $THD - 0x44485424
    if(CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature1), "$AMI", 4) 
            || CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature2), "$THD", 4)) {
        return;
    }
    
    DbgContext = (TH_DBG_CONTEXT_BUF *)ThPeiDebugDataBaseAddress->DbgContext;
    
    DbgContext->ThDbgContext.pThDbgrIfc->SendPhaseNotify(ID_EXITBS);
    gBootServices->CloseEvent (Event);
}

/**
  On Ready To Boot Services Event notification handler.

  Gets the DebugData from IDT and updates the Identifier as ExitBS.
  Issues special breakpoint for ExitBS Phase

  @param[in]  Event     Event whose notification function is being invoked
  @param[in]  Context   Pointer to the notification function's context

**/
VOID
EFIAPI
ThOnReadyToBoot (
    IN      EFI_EVENT                         Event,
    IN      VOID                              *Context
)
{
    UINTN               Mailbox;
    TH_DEBUGDATA        *ThPeiDebugDataBaseAddress;
    TH_DBG_CONTEXT_BUF  *DbgContext;
    
    Mailbox = GetTraceHubDbgDataBaseAddress();
    
    ThPeiDebugDataBaseAddress = (TH_DEBUGDATA *)Mailbox;
    
    if(!ThPeiDebugDataBaseAddress)
        return;
    
    //  $AMI - 0x494D4124, $THD - 0x44485424
    if(CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature1), "$AMI", 4) 
            || CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature2), "$THD", 4)) {
        return;
    }
    
    DbgContext = (TH_DBG_CONTEXT_BUF *)ThPeiDebugDataBaseAddress->DbgContext;

    DbgContext->ThDbgContext.pThDbgrIfc->SendPhaseNotify(ID_READYTOBOOT);
    gBootServices->CloseEvent (Event);
}

/**
  Hook function to register callback handlers.

  Registers callback event handlers for ReadToBoot and ExitBS events.

  @param[in]  ImageHandle
  @param[in]  SystemTable

  @return EFI_STATUS
**/
EFI_STATUS
ThRegisterExitBsEvent (
        IN VOID *ImageHandle,
        IN VOID *SystemTable)
{
    EFI_STATUS          Status = EFI_SUCCESS;
    EFI_EVENT           BootEvent = NULL;
    EFI_EVENT           ReadyToBootEvent;
    
    gSystemTable = (EFI_SYSTEM_TABLE *)SystemTable;
    gBootServices = (EFI_BOOT_SERVICES *)gSystemTable->BootServices;
    
    // To register notification the LegacyBoot
    Status = gBootServices->CreateEventEx (
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  ThPrepareToBoot,
                  (VOID*)FALSE,
                  &gEfiEventLegacyBootGuid,
                  &BootEvent
                  );
    
    if(EFI_ERROR(Status))
    {
        return EFI_ABORTED;
    }
    
    // TO register notification for UEFI Boot
    Status = gBootServices->CreateEvent(
        EVT_SIGNAL_EXIT_BOOT_SERVICES,
        TPL_CALLBACK,
        ThPrepareToBoot,
        (VOID*)(UINTN)TRUE,
        &BootEvent
    );
    
    if(EFI_ERROR(Status))
    {
        return EFI_ABORTED;
    }
    
    //
    // For UEFI 2.0 and the future use an Event Group
    //
    Status = gBootServices->CreateEventEx (
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  ThOnReadyToBoot,
                  NULL,
                  &gEfiEventReadyToBootGuid,
                  &ReadyToBootEvent
                  );
    
/*    Status = EfiCreateEventReadyToBootEx (
               TPL_CALLBACK,
               ThOnReadyToBoot,
               NULL,
               &ReadyToBootEvent
               );*/

    return Status;
}
#endif  //EFIx64

#pragma optimize( "", on )

//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
