//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmtTseFunc.c
    AMT TSE Functions.

**/
#include <Setup.h>
#include <TseCommon.h>
#include <Protocol/AmtWrapperProtocol.h>
#include <Protocol/AsfProtocol.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

#ifndef BOOT_MANAGER_GUID
#define	BOOT_MANAGER_GUID \
	{ 0xB4909CF3, 0x7B93, 0x4751, 0x9B, 0xD8, 0x5B, 0xA8, 0x22, 0x0B, 0x9B, 0xB2 }
#endif

#define AMI_EFI_SOL_POST_MESSAGE_GUID \
 { 0xf42f3752, 0x12e, 0x4812, 0x99, 0xe6, 0x49, 0xf9, 0x43, 0x4, 0x84, 0x54 }
EFI_GUID gAmiEfiSolPostMessageGuid = AMI_EFI_SOL_POST_MESSAGE_GUID;

extern BOOLEAN               gEnterSetup;

/**
    Process ASF boot options and if available, attempt the boot    

    @param Event 
    @param Context 

    @retval VOID

**/
VOID AmiBdsBootViaAsf ( EFI_EVENT Event, VOID *Context)
{
    AMT_WRAPPER_PROTOCOL            *AmtWrapper = NULL;
    EFI_STATUS                      Status;
    ALERT_STANDARD_FORMAT_PROTOCOL  *AsfProtocol;
    ASF_BOOT_OPTIONS                *AsfBootOptions = NULL;

    Status = gBS->LocateProtocol(&gAmtWrapperProtocolGuid, NULL, (VOID**)&AmtWrapper);

    //case SRoU
    if (!EFI_ERROR (Status))
    {
        if (AmtWrapper->IsStorageRedirectionEnabled()||AmtWrapper->IsSolEnabled())
        {
            Status = AmtWrapper->BdsBootViaAsf();
            return;
        }
    }

    //case ASF
    //Get the ASF options
    Status = gBS->LocateProtocol (
                  &gAlertStandardFormatProtocolGuid,
                  NULL,
                  (VOID**)&AsfProtocol
                  );

    if (EFI_ERROR (Status)) {
        return;
    }

    AsfBootOptions = AllocateZeroPool(sizeof(ASF_BOOT_OPTIONS));

    if (AsfBootOptions == NULL) {
        return;
    }

    CopyMem (AsfBootOptions, &AsfProtocol->AsfBootOptions, sizeof (ASF_BOOT_OPTIONS));

    if (AsfBootOptions->SubCommand != ASF_BOOT_OPTIONS_PRESENT) {
        return;
    } else {
        if (AsfBootOptions->SpecialCommandParamLowByte == USE_KVM) {
            return;
        } else {
            Status = AmtWrapper->BdsBootViaAsf();
            return;
        }
    }
}
/**
    Set BootManager to 0xFFFF once Storage Redirection is enable    

    @param Event 
    @param Context 

    @retval VOID

**/
VOID AmiProcessBdsBoot  ( EFI_EVENT Event, VOID *Context)
{
    EFI_STATUS                  Status;
    UINT16	                    count = 0;
    EFI_GUID                    BootManagerGuid = BOOT_MANAGER_GUID;
    AMT_WRAPPER_PROTOCOL        *AmtWrapper = NULL;

    Status = gBS->LocateProtocol(&gAmtWrapperProtocolGuid, NULL, (VOID**)&AmtWrapper);

    if (!EFI_ERROR (Status)) {
        if (AmtWrapper->IsStorageRedirectionEnabled()) {
            count = 0xFFFF;
        }
    }
    if (count == 0xFFFF){ 
        gRT->SetVariable( L"BootManager", &BootManagerGuid, EFI_VARIABLE_BOOTSERVICE_ACCESS,sizeof(count),&count );}
}
/**
    Install driver to display SOL message and boot to BIOS Setup Boot if return true.

    @param VOID

    @retval VOID

**/
BOOLEAN AmiEnterSetupViaAsf(VOID)
{
    AMT_WRAPPER_PROTOCOL              *AmtWrapper = NULL;
    EFI_HANDLE	                      SolPostMessageHandle = NULL;
    EFI_STATUS                        Status;
    
    // Handle EnterSetup Flag here !!
    Status = gBS->LocateProtocol(&gAmtWrapperProtocolGuid, NULL, (VOID**)&AmtWrapper);
    if(EFI_ERROR(Status))
        return FALSE;

    if(AmtWrapper->IsEnterSetupEnabled())
    {
        gEnterSetup = TRUE;
    }
    // Install Protocol here, Trigger Callback event to show SOL message.
    Status = gBS->InstallMultipleProtocolInterfaces(
                 &SolPostMessageHandle,
                 &gAmiEfiSolPostMessageGuid,
                 NULL,
                 NULL);


    return FALSE;
}

