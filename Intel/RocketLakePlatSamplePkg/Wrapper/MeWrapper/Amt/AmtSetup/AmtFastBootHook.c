//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmtFastBootHook.c
    Implementation of IsiAmtBoot functionality.

**/
#include <Setup.h>
#include "bootflow.h"
#include <Protocol/AmtWrapperProtocol.h>
#include <Protocol/AsfProtocol.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/HobLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

//
// Please refer to FastBoot.c
//
EFI_STATUS 
ChangeSetupBootFlow (
    IN UINT32 BootFlow 
);

#if iME_SUPPORT
BOOLEAN 
EFIAPI
IsiAmtBoot(IN SETUP_DATA *FbSetupData)
{
    AMT_WRAPPER_PROTOCOL            *AmtWrapper = NULL;
    EFI_STATUS                      Status;
    ALERT_STANDARD_FORMAT_PROTOCOL  *AsfProtocol;
    ASF_BOOT_OPTIONS                *AsfBootOptions;
    EFI_BOOT_MODE                   BootMode;
    
    BootMode = GetBootModeHob ();
    //If Boot mode is BOOT_ON_FLASH_UPDATE or BOOT_IN_RECOVERY_MODE, return FALSE to disable fast boot.
    if(BootMode == BOOT_ON_FLASH_UPDATE || BootMode == BOOT_IN_RECOVERY_MODE)
    {
        return FALSE;
    }

    Status = gBS->LocateProtocol(&gAmtWrapperProtocolGuid, NULL, (VOID**)&AmtWrapper);

    ///case SRoU
    if (!EFI_ERROR (Status))
    {
        if (AmtWrapper->IsStorageRedirectionEnabled() || AmtWrapper->IsSolEnabled())
        {
            ChangeSetupBootFlow(BOOT_FLOW_CONDITION_NORMAL);
            return FALSE;   ///Is AMT boot, return FALSE for fast boot disabled.
        }
    }

    ///case ASF
    ///Get the ASF options
    ///if set then we have to do and Asfboot
    Status = gBS->LocateProtocol (
                    &gAlertStandardFormatProtocolGuid,
                    NULL,
                    (VOID**)&AsfProtocol
                    );
    
    if (EFI_ERROR (Status))
    {
        ///Is not AMT boot, return TRUE for fast boot enabled.
        return TRUE;
    }

    AsfBootOptions = AllocateZeroPool (sizeof (ASF_BOOT_OPTIONS));
    if (AsfBootOptions != NULL) 
    {
        ///
        /// Get ASF Boot Options
        ///
        CopyMem(AsfBootOptions, &AsfProtocol->AsfBootOptions, sizeof (ASF_BOOT_OPTIONS));

        if (AsfBootOptions->SubCommand != ASF_BOOT_OPTIONS_PRESENT) 
        {
            return TRUE;   ///Is not AMT boot, return TRUE for fast boot enabled.
        }
    }

    ChangeSetupBootFlow(BOOT_FLOW_CONDITION_NORMAL);
    return FALSE;    ///Is AMT boot, return FALSE for fast boot disabled.
}
#else

#define AMI_AMT_BOOT_OPTION_GUID \
{0x9ba25957, 0x21bf, 0x41d0, {0x81, 0xe7, 0xe7, 0xb6, 0xd8, 0x88, 0x2a, 0x49}}

/**
 * Do NOT perform FastBoot if AMT boot is request.
 *    
 * @param[in]   FbSetupData        Point of SetupData. 
 *
 * @retval TRUE                            Fast boot is enabled.
 * @retval FALSE                        Fast boot is not enabled.
 */

BOOLEAN IsiAmtBoot(IN SETUP_DATA *FbSetupData)
{
    EFI_GUID                   gAmtBootOptionGuid = AMI_AMT_BOOT_OPTION_GUID;
    EFI_STATUS                 Status;
    UINT16                     AmtBootOption;
    UINTN                      VariableSize;

    //If Boot mode is BOOT_ON_FLASH_UPDATE or BOOT_IN_RECOVERY_MODE, return FALSE to disable fast boot.
    if(BootMode == BOOT_ON_FLASH_UPDATE || BOOT_IN_RECOVERY_MODE)
    {
        return FALSE;
    }
    
    /// Get Device Type Variable of AMT Boot Option.
    VariableSize = sizeof(UINT16);

    Status = gRS->GetVariable ( L"AmtBootOption",
                                  &gAmtBootOptionGuid,
                                  NULL,
                                  &VariableSize,
                                  &AmtBootOption  );

    if (EFI_ERROR(Status))
    {
///Is not AMT boot, return TRUE for fastboot enabled.
        return TRUE;
    } 
    else 
    {
///Is AMT boot, return FALSE for fastboot disabled.
        ChangeSetupBootFlow(BOOT_FLOW_CONDITION_NORMAL);
        return FALSE;
    }
}
#endif    

