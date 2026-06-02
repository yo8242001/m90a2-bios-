//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <AmiPeiLib.h>
#include <Library\ManufactureLib.h>
#include <Library\EcrotCmdLib.h>
#include <Library\DebugLib.h>

EFI_STATUS
EFIAPI
EcRotEnterUnlockModeNotify (
  IN EFI_PEI_SERVICES          **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDesc,
  IN VOID                      *Ppi
);

EFI_PEI_NOTIFY_DESCRIPTOR gEcRotEnterUnlockModeNotify = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &gEndOfSiInitPpiGuid,
  EcRotEnterUnlockModeNotify
};

/**
  Notify EC to enter unlock mode when Bios is in the Recovery or Update mode or Mfgdone is not be set.
 
  @param  PeiServices   A pointer to the PEI Services.

  @retval EFI_SUCCESS   The constructor always returns EFI_SUCCESS.

**/
EFI_STATUS
EFIAPI
EcRotEnterUnlockModeNotify (
  IN EFI_PEI_SERVICES          **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR *NotifyDesc,
  IN VOID                      *Ppi
)
{
    EFI_STATUS                  Status;
    EFI_BOOT_MODE               BootMode = 0xFF;
    UINT8                       ErrorCode = 0xFE;
    
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] EcRotEnterUnlockModeNotify Start\n"));
    if (!CheckMfgDone()) {
        ErrorCode = EcRotSendCmdToEC(EcRotCommandLock,EC_ROT_CMD_UNLOCK_EC,ECROT_SAVE_REGISTER);
        LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] EcRotEnterUnlockModeNotify ErrorCode:%x End\n",ErrorCode));
        return EFI_SUCCESS;
    }
    Status = (*PeiServices)->GetBootMode(PeiServices, &BootMode);
    if (!EFI_ERROR(Status) && \
        (BootMode == BOOT_IN_RECOVERY_MODE || BootMode == BOOT_ON_FLASH_UPDATE)) {
        ErrorCode = EcRotSendCmdToEC(EcRotCommandLock,EC_ROT_CMD_UNLOCK_EC,ECROT_SAVE_REGISTER);
        LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] EcRotEnterUnlockModeNotify ErrorCode:%x End\n",ErrorCode));
    }
    return EFI_SUCCESS;
}

/**
    This function is the entry point for this PEI. 

    @param FileHandle  Pointer to the file handle
    @param PeiServices Pointer to the PEI services table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.
**/
EFI_STATUS EFIAPI EcRotUnlockEcPeiEntry (
    IN       EFI_PEI_FILE_HANDLE   FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices )
{
    EFI_STATUS  Status;
    
    Status = (*PeiServices)->NotifyPpi(PeiServices, &gEcRotEnterUnlockModeNotify);
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] EcRotUnlockEcPeiEntry Status:%r\n",Status));
    
    return Status;
}
