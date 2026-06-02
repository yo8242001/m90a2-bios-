//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmtBypass.c
    Amt Bypass Functions.

**/
#include <Setup.h>
#include <Protocol/AsfProtocol.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Protocol/FastBootProtocol2.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

VOID AmtBypassPasswordRestore(VOID);

/**
    Restore the password

    @param VOID

    @retval VOID

**/
VOID AmtBypassPasswordRestore(VOID)
{
    EFI_STATUS                   Status;
    UINTN                        VariableSize;
    EFI_GUID                     AmiTseSetupGuid = AMITSESETUP_GUID;
    AMITSESETUP                  AmiTseData;
    UINT32                       Attributes = 0;
    EFI_GUID                     FastBootPolicyGuid = FAST_BOOT_POLICY_PROTOCOL2_GUID;
    FAST_BOOT_POLICY2            *FastBootPolicy;

    VariableSize = sizeof(AMITSESETUP);
    Status = gRT->GetVariable ( L"AMITSESetupBackup", \
                                &AmiTseSetupGuid, \
                                &Attributes, \
                                &VariableSize, \
                                &AmiTseData );

    // If we get this variable, restore it back
    if (!EFI_ERROR (Status))
    {
        VariableSize = sizeof(AMITSESETUP);
        gRT->SetVariable ( L"AMITSESetup", \
                           &AmiTseSetupGuid, \
                           Attributes, \
                           VariableSize, \
                           &AmiTseData );

        VariableSize = 0;
        gRT->SetVariable ( L"AMITSESetupBackup", \
                           &AmiTseSetupGuid, \
                           Attributes, \
                           VariableSize, \
                           &AmiTseData );

        //Since the Fastboot is checking the password status in early phase.
        //So we need to set FastBootPolicy->CheckPassword to 1 when restore the password to avoid issue when Fastboot is enable.
        Status = gBS->LocateProtocol(&FastBootPolicyGuid, NULL, (VOID**)&FastBootPolicy);

        if (!EFI_ERROR(Status)) 
        {
            if(FastBootPolicy->FastBootEnable)
            {
                FastBootPolicy->CheckPassword = TRUE;
            }
        }
    }
}

/**
    Register callback at gAlertStandardFormatProtocolGuid
    If this function does not work, please make sure gAlertStandardFormatProtocolGuid is installed before AMITSE 
    If AMT Bypass user password, Delete AMITSESetup.

    @param VOID

    @retval VOID

**/
VOID 
EFIAPI
AmtBypassPasswordCheck(
        IN EFI_EVENT Event,
        IN VOID *Context
)
{
    EFI_STATUS                       Status;
    UINTN                            VariableSize;
    EFI_GUID                         AmiTseSetupGuid = AMITSESETUP_GUID;
    AMITSESETUP                      AmiTseData;
    UINTN                            VarSize = 0;
    ALERT_STANDARD_FORMAT_PROTOCOL   *AsfProtocol;
    ASF_BOOT_OPTIONS                 *AsfBootOptions = NULL;
    UINT32                           Attributes = 0;

    //
    // Get Protocol for ASF, If locate fail, Please check gAlertStandardFormatProtocolGuid is installed before AMITSE or not
    //
    Status = gBS->LocateProtocol (
                  &gAlertStandardFormatProtocolGuid,
                  NULL,
                  (VOID**)&AsfProtocol
                  );
    if (EFI_ERROR (Status)) {
      return;
    }

    // Close event and continue AMTBypass check function.
    gBS->CloseEvent (Event);

    AsfBootOptions = AllocateZeroPool (sizeof (ASF_BOOT_OPTIONS));
    if (AsfBootOptions != NULL) {
        ///
        /// Get ASF Boot Options
        ///
        CopyMem (AsfBootOptions, &AsfProtocol->AsfBootOptions, sizeof (ASF_BOOT_OPTIONS));
    }
    // Configuration data reset.
    if(AsfBootOptions->BootOptionsMaskByte2 & CONFIG_DATA_RESET)
    {
        // Delete Variable.
        VariableSize = 0;
        gRT->GetVariable ( L"Setup", \
                           &gSetupVariableGuid, \
                           &Attributes, \
                           &VariableSize, \
                           NULL );

        gRT->SetVariable(
                           L"Setup",
                           &gSetupVariableGuid,
                           Attributes,
                           0,
                           &VarSize);

        VariableSize = 0;
        gRT->GetVariable(  L"NetworkStackVar",
                           &gEfiNetworkStackSetupGuid,
                           &Attributes,
                           &VariableSize,
                           NULL);

        gRT->SetVariable(
                           L"NetworkStackVar",
                           &gEfiNetworkStackSetupGuid,
                           Attributes,
                           0,
                           &VarSize);
    }
    // ByPass Password
    if(AsfBootOptions->BootOptionsMaskByte2 & USER_PASSWORD_BYPASS)
    {
        VariableSize = sizeof(AMITSESETUP);
        Status = gRT->GetVariable ( L"AMITSESetup", \
                                    &AmiTseSetupGuid, \
                                    &Attributes, \
                                    &VariableSize, \
                                    &AmiTseData );

        // No Password installed just return
        if (Status == EFI_NOT_FOUND) {
            return;
        }
        // If exist , store a backup then delete AMITSESetup
        VariableSize = sizeof(AMITSESETUP);
        gRT->SetVariable ( L"AMITSESetupBackup", \
                           &AmiTseSetupGuid, \
                           Attributes, \
                           VariableSize, \
                           &AmiTseData );

        gRT->SetVariable ( L"AMITSESetup", \
                           &AmiTseSetupGuid, \
                           Attributes, \
                           0, \
                           &AmiTseData );
    }
    else
    {
        // If not bypass password , check AMITSESetupBackup variable
        AmtBypassPasswordRestore();
    }
    return;
}

/**
    This function is the entry point for this DXE driver. It implements
    AMT bypass feature

    @param[in] ImageHandle       Image handle of this driver.
    @param[in] SystemTable       Global system service table.

    @retval EFI_DEVICE_ERROR     Initialization fails
    @retval EFI_SUCCESS          Initialization completes successfully.

**/

EFI_STATUS EFIAPI AmtBypassEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS  Status;
    EFI_EVENT   AmtBypassEvt;
    VOID        *AmtBypassReg;
    
    //Create Event to do Bypass
    Status = gBS->CreateEvent(
        EFI_EVENT_NOTIFY_SIGNAL,
        TPL_CALLBACK, 
        AmtBypassPasswordCheck, 
        NULL, 
        &AmtBypassEvt
    );
    if (!EFI_ERROR(Status)) 
    Status = gBS->RegisterProtocolNotify(&gAlertStandardFormatProtocolGuid , AmtBypassEvt, &AmtBypassReg);
    ASSERT_EFI_ERROR (Status);

    AmtBypassPasswordCheck(AmtBypassEvt, NULL);

    return EFI_SUCCESS;
}
