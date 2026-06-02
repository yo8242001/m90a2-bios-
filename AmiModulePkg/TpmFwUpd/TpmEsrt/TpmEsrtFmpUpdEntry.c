//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file TpmEsrtFmpUpdEntry.c
    C Source file of main entry point
**/
#include <Uefi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include "TpmEsrtFmpUpd.h"

EFI_STATUS          ConfigTpmEsrtFwUpd();
EFI_STATUS EFIAPI   HookTcg2Tpm20ShutdownFunc();

/**
 * The module TPM ESRT main entry point
 *
 * @param   ImageHandle
 * @param   SystemTable
 *
 * @retval  EFI_SUCCESS
 *
 */
EFI_STATUS EFIAPI TpmEsrtFmpUpdEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS          Status = EFI_SUCCESS;

    DEBUG(( DEBUG_INFO, "[%d]: Enter TpmEsrtFmpUpdEntryPoint(...)\n", __LINE__ ));

    do
    {
        Status = ConfigTpmEsrtFwUpd();
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "Fail on ConfigTpmEsrtFwUpd(...) - %r\n", Status ));
            break;
        }

        Status = HookTcg2Tpm20ShutdownFunc ();
        if( EFI_ERROR(Status) )
        {
            DEBUG(( DEBUG_INFO, "Fail on HookTcg2Tpm20ShutdownFunc(...) - %r\n", Status ));
            break;
        }
    } while ( FALSE );

    return EFI_SUCCESS;
}
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
