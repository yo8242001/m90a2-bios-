//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiSgxTseHook.c
    Sgx Tse hook function

**/

#include <SetupVariable.h>
#include <Library/UefiRuntimeServicesTableLib.h>

typedef struct {
	UINT8	AfterFlashFlag;
	UINT8   Enable;
	UINT8	Update;
	UINT64  Ep0;
	UINT64  Ep1;
	UINT32  PrSize;
} EP_DATA;

#define AMI_EP_GUID \
    {0x73dad563, 0x8f27, 0x42af, 0x91, 0x8f, 0x86, 0x51, 0xeb, 0x0a, 0x93, 0xef}

#define	ENCRYPTION_SET1 0xc485b3d9d4a309b5
#define	ENCRYPTION_SET2 0x63b4ef2c1d3da345

/**
    This function is a hook called after some control
    modified in the setup utility by user. This
    function is available as ELINK.

    @param VOID

    @retval VOID

**/

VOID
AmiSgxSavedConfigChanges (
    VOID
)
{
    EFI_STATUS		Status;
    UINTN			VariableSize;
    UINT32			EpAttributes = 0;
    CPU_SETUP       CpuSetup;
    EP_DATA			EpData;
    EFI_GUID      	gAmiEpGuid = AMI_EP_GUID;
    UINTN         	EpSize = sizeof(EP_DATA);
    UINT64			EncryptSet1 = ENCRYPTION_SET1;
    UINT64			EncryptSet2 = ENCRYPTION_SET2;
    CPU_SETUP_SGX_EPOCH_DATA SgxEpochSetupData;

    VariableSize = sizeof(CPU_SETUP);
    Status = gRT->GetVariable(L"CpuSetup", &gCpuSetupVariableGuid, NULL, &VariableSize, &CpuSetup);
    if(EFI_ERROR(Status)) return;
    
    VariableSize = sizeof(CPU_SETUP_SGX_EPOCH_DATA);
    Status = gRT->GetVariable (
                      L"CpuSetupSgxEpochData",
                      &gCpuSetupVariableGuid,
                      NULL,
                      &VariableSize,
                      &SgxEpochSetupData
                      );
    if(EFI_ERROR(Status)) return;

    if ((!EFI_ERROR (Status)) && CpuSetup.EnableSgx != 0) {
		Status = gRT->GetVariable(L"Ep", &gAmiEpGuid, &EpAttributes, &EpSize, &EpData);
		if (!EFI_ERROR (Status)) {
			if ((EpData.Enable != CpuSetup.EnableSgx) || ((EpData.Ep0 ^ EncryptSet1) != SgxEpochSetupData.SgxEpoch0) ||
			   ((EpData.Ep1 ^ EncryptSet2) != SgxEpochSetupData.SgxEpoch1) || (EpData.Update != CpuSetup.EpochUpdate) ||
			   (EpData.PrSize != CpuSetup.PrmrrSize)) {
				EpData.Enable = CpuSetup.EnableSgx;
				EpData.Ep0 = SgxEpochSetupData.SgxEpoch0 ^ EncryptSet1;
				EpData.Ep1 = SgxEpochSetupData.SgxEpoch1 ^ EncryptSet2;
				EpData.Update = CpuSetup.EpochUpdate;
				EpData.PrSize = CpuSetup.PrmrrSize;
				gRT->SetVariable(L"Ep", &gAmiEpGuid, EpAttributes, sizeof(EP_DATA), &EpData);
			}
		}
		else {
			EpData.AfterFlashFlag = 0;
			EpData.Enable = CpuSetup.EnableSgx;
			EpData.Ep0 = SgxEpochSetupData.SgxEpoch0 ^ EncryptSet1;
			EpData.Ep1 = SgxEpochSetupData.SgxEpoch1 ^ EncryptSet2;
			EpData.Update = CpuSetup.EpochUpdate;
			EpData.PrSize = CpuSetup.PrmrrSize;
			Status = gRT->SetVariable (
				 L"Ep",
				 &gAmiEpGuid,
				 EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
				 EpSize,
				 &EpData
			);
		}
    }
    else {
    	Status = gRT->GetVariable(L"Ep", &gAmiEpGuid, &EpAttributes, &EpSize, &EpData);
    	if (!EFI_ERROR (Status)) {
    	    gRT->SetVariable (
				 L"Ep",
				 &gAmiEpGuid,
				 EpAttributes,
				 0,
				 &EpData
    		);
    	}
    }
	
}