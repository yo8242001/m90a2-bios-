//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiTpmSxWorkaroundLib.c
    Tpm Sx Workaround Library implementation

*/
#include <Token.h>
#include <PiPei.h>
#include <Uefi.h>
#include <MeDataHob.h>
#include <Register/PttPtpRegs.h>
#include <Library/HobLib.h>
#include <Library/DebugLib.h>
#include <Library/IoLib.h>

EFI_STATUS
EFIAPI
AmiCspTpmSxFunc(
    IN  UINTN       StageIndicate,
    IN  VOID        *Context,
    OUT BOOLEAN     *ReturnStsFlg
)
{
    UINT32          TpmStsFtif; 
    ME_DATA_HOB     *MeDataHob;
    UINT32          LocalityState;
    UINT32          *TpmlocState = NULL;
   
    TpmStsFtif = MmioRead32(R_PTT_TXT_STS_FTIF);
       
    if ((TpmStsFtif & V_FTIF_FTPM_PRESENT) != V_FTIF_FTPM_PRESENT) {
        return EFI_NOT_FOUND;
    }

    MeDataHob = GetFirstGuidHob(&gMeDataHobGuid);
    
    if (MeDataHob != NULL) {
        LocalityState = MeDataHob->LocalityState;
    } else {
        LocalityState = MmioRead32(R_PTT_HCI_BASE_ADDRESS + R_PTT_LOCALITY_STATE);
    }

    switch (StageIndicate) {
        case 2:
            // BIOS shall not put the TPM back into idle or relinqusih locatlity during POST.
            // Except for S3 resume flow. After TPM2_STARTUP(state) is sent, BIOS is required 
            // to put TPM back into idle. BIOS shall not still relinquish locatlity.
            // Ref: CFL_CNL_KBL_SKL_IntelPPT_BWG.
            if (GetBootModeHob() == BOOT_ON_S3_RESUME) {
                return EFI_SUCCESS;
            }
        case 0:

            if((((LocalityState & V_CRB_LOCALITY_STATE_ACTIVE_LOC_MASK) >> 2) == 0) &&
                    ((LocalityState & B_CRB_LOCALITY_STATE_LOCALITY_ASSIGNED) != 0)) {
                DEBUG((DEBUG_INFO, "PTT Locality already assigned\n"));
                *ReturnStsFlg = TRUE;
            }
            break;
        case 1:
            if (MeDataHob != NULL) {
                TpmlocState = Context;
                MeDataHob->LocalityState = *TpmlocState;
            }
            break;
        default:
            break;
    }
    
    return EFI_SUCCESS;
}

