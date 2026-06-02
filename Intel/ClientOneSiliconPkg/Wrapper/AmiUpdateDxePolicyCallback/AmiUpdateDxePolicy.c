//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiUpdateDxePolicy.c
    AmiUpdateDxePolicy driver to create ProtocolGuid event callback during Dxe.

**/

#include <Library/DebugLib.h>
#include <Library/UefiLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include "AmiUpdateDxePolicy.h"

EFI_STATUS EFIAPI AmiUpdateDxePolicyCallback(
    IN EFI_HANDLE ImageHandle, 
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS          Status;
    VOID                *Registration;
    EFI_EVENT           Event;
 
    DEBUG((EFI_D_INFO, "Install AmiUpdateDxePolicyCallback Start.\n"));
    
    //Create gDxeCpuPolicyProtocolGuid callback event
    Status = gBS->CreateEvent (
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  AmiUpdateDxeCpuPolicy,
                  NULL,
                  &Event
                  );
    ASSERT_EFI_ERROR (Status);
    
    gBS->RegisterProtocolNotify (
        &gDxeCpuPolicyProtocolGuid,
        Event,
        &Registration
        );

    //Create gPchPolicyProtocolGuid callback event
    Status = gBS->CreateEvent (
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  AmiUpdateDxePchPolicy,
                  NULL,
                  &Event
                  );
    ASSERT_EFI_ERROR (Status);
    
    gBS->RegisterProtocolNotify (
        &gPchPolicyProtocolGuid,
        Event,
        &Registration
        );    
    
    //Create gSaPolicyProtocolGuid callback event
    Status = gBS->CreateEvent (
                  EVT_NOTIFY_SIGNAL,
                  TPL_CALLBACK,
                  AmiUpdateDxeSaPolicy,
                  NULL,
                  &Event
                  );
    ASSERT_EFI_ERROR (Status);
    
    gBS->RegisterProtocolNotify (
        &gSaPolicyProtocolGuid,
        Event,
        &Registration
        );          

    DEBUG((EFI_D_INFO, "Install AmiUpdateDxePolicyCallback End.\n"));
    
    return EFI_SUCCESS;
}
