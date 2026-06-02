//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file AmiSgxPreserveLib.c
    Sgx data preserve function.

**/

#include <Library/SmmServicesTableLib.h>
#include <Protocol/SmmVariable.h>

#define AMI_EP_GUID \
    {0x73dad563, 0x8f27, 0x42af, 0x91, 0x8f, 0x86, 0x51, 0xeb, 0x0a, 0x93, 0xef}

typedef struct {
	UINT8	AfterFlashFlag;
	UINT8   Enable;
	UINT8	Update;
	UINT64  Ep0;
	UINT64  Ep1;
	UINT32  PrSize;
} EP_DATA;

EP_DATA		EpData;
BOOLEAN     EpDataExist;

/**
    This function reserves the Sgx variable before erasing NVRAM block

    @param VOID

    @retval VOID

    @note  Modify SmmComputraceNVData and mComputraceVariableSize
**/

VOID
PreserveSgxData(VOID)
{
    EFI_STATUS  Status;
    UINTN       EpSize = sizeof(EP_DATA);
    EFI_GUID    gAmiEpGuid = AMI_EP_GUID;
    EFI_SMM_VARIABLE_PROTOCOL *SmmVariable;

    Status = gSmst->SmmLocateProtocol (&gEfiSmmVariableProtocolGuid, NULL, (VOID**) &SmmVariable);
    if (!EFI_ERROR(Status)) {
        Status = SmmVariable->SmmGetVariable (
                                L"Ep",
                                &gAmiEpGuid,
                                NULL,
                                &EpSize,
                                &EpData
                               );
        if (!EFI_ERROR(Status)) {
            EpDataExist = TRUE;
        }
    }

}
/**
    This function restore the Sgx variable after programming NVRAM block

    @param VOID

    @retval VOID

**/
VOID
RestoreSgxData(VOID)
{
    EFI_GUID    gAmiEpGuid = AMI_EP_GUID;
    EFI_SMM_VARIABLE_PROTOCOL *SmmVariable;
    EFI_STATUS  Status;

    if (!EpDataExist) return;
    
    EpData.AfterFlashFlag = 1;

    Status = gSmst->SmmLocateProtocol (&gEfiSmmVariableProtocolGuid, NULL, (VOID**) &SmmVariable);

    if (!EFI_ERROR(Status)) {
        SmmVariable->SmmSetVariable (
                            L"Ep",
                            &gAmiEpGuid,
                            EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                            sizeof(EP_DATA),
                            &EpData
                           );
    }
}
