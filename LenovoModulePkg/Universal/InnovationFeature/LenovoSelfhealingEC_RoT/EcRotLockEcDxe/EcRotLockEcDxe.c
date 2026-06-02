//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Efi.h>
#include <Token.h>
#include <AmiDxeLib.h>
#include <Library\ManufactureLib.h>
#include <Library\EcrotCmdLib.h>
#include <Library\DebugLib.h>
/**
    This function will notify EC to enter lock mode of PFRsystem.

    @param Event signalled event
    @param Context calling context

    @retval VOID
**/
VOID
EcrotLockEcReadyToBootEvent (
    IN  EFI_EVENT Event,
    IN  VOID      *Context
) 
{
    UINT8                         ErrorCode = 0xFF;

    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] EcrotLockEcReadyToBootEvent Start\n"));
    if (CheckMfgDone()) {
        ErrorCode = EcRotSendCmdToEC(EcRotCommandLock,EC_ROT_CMD_LOCK_EC,ECROT_SAVE_REGISTER);
    }
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] EcrotLockEcReadyToBootEvent ErrorCode:%x End\n",ErrorCode));
    return;
}

/**
    This function is the entry point for this DXE.

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.

**/
EFI_STATUS EcRotLockEcDxeEntry(
    IN EFI_HANDLE ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_EVENT           EcrotLockEcEvent;
    
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] EcRotLockEcDxeEntry Start\n"));
    InitAmiLib(ImageHandle,SystemTable);
    
    CreateReadyToBootEvent( TPL_NOTIFY,
                            EcrotLockEcReadyToBootEvent,
                            NULL,
                            &EcrotLockEcEvent
                            );
    LVIF_DEBUG((DEBUG_INFO,"[LVIF-EC_ROT] EcRotLockEcDxeEntry End\n"));
    
    return EFI_SUCCESS;
}
