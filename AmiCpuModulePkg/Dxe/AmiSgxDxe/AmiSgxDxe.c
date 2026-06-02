//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file AmiSgxDxe.c
    Initialze Sgx features information for flash use.

**/

#include <SetupVariable.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/DebugLib.h>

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
    This event is for if SGX setup items is not change in setup, then we will need to update 
    variable.
 
    @param Event Event that was triggered
    @param Context Point to calling context

    @retval VOID
**/

VOID
EFIAPI
EventUpdateVariable (
    IN EFI_EVENT      Event,
    IN VOID           *Context
)
{
	EFI_STATUS  	Status;
	EFI_GUID      	gAmiEpGuid = AMI_EP_GUID;
	EP_DATA			EpData;
	UINTN         	VariableSize;
	UINTN        	EpSize = sizeof(EP_DATA);
	UINT32      	EpAttributes = 0;
	UINT64			EncryptSet1 = ENCRYPTION_SET1;
	UINT64			EncryptSet2 = ENCRYPTION_SET2;
    CPU_SETUP       CpuSetup;
	CPU_SETUP_SGX_EPOCH_DATA SgxEpochSetupData;
	
	gBS->CloseEvent (Event);

	VariableSize = sizeof(CPU_SETUP);
	Status = gRT->GetVariable(
	                  L"CpuSetup",
	                  &gCpuSetupVariableGuid,
	                  NULL,
	                  &VariableSize,
	                  &CpuSetup);
	ASSERT_EFI_ERROR (Status);
	if(EFI_ERROR(Status)) return;
	
	VariableSize = sizeof(CPU_SETUP_SGX_EPOCH_DATA);
	Status = gRT->GetVariable (
	                  L"CpuSetupSgxEpochData",
	                  &gCpuSetupVariableGuid,
	                  NULL,
	                  &VariableSize,
	                  &SgxEpochSetupData
	                  );
	ASSERT_EFI_ERROR (Status);
	if(EFI_ERROR(Status)) return;
	
	Status = gRT->GetVariable(
	                  L"Ep",
	                  &gAmiEpGuid,
	                  &EpAttributes,
	                  &EpSize,
	                  &EpData);	
	if(!(EFI_ERROR(Status))) {
		//If SGX setup items is changed in DXE driver instead of in setup.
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
		//Create EP variable. 
		//EnableSGX is change by RC code, so we don't get EP variable which will create when user change setup item.
		//Cause SGX is changed to enabled, we'll need to create EP variable.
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
		ASSERT_EFI_ERROR (Status);
	}
}

/**
    Fill in Sgx features data. 
 
    @param VOID

    @retval VOID
**/

VOID InitSgxFeatures()
{
	EFI_STATUS  	Status;
	EFI_GUID      	gAmiEpGuid = AMI_EP_GUID;
	EP_DATA			EpData;
	UINTN         	VariableSize;
	UINTN        	EpSize = sizeof(EP_DATA);
	UINT32      	SetupAttributes = 0;
	UINT32      	SgxEpochAttributes = 0;
	UINT32      	EpAttributes = 0;
	UINT64			EncryptSet1 = ENCRYPTION_SET1;
  	UINT64			EncryptSet2 = ENCRYPTION_SET2;
  	EFI_EVENT		Event;
    CPU_SETUP       CpuSetup;
  	CPU_SETUP_SGX_EPOCH_DATA SgxEpochSetupData;
	
    VariableSize = sizeof(CPU_SETUP);
    Status = gRT->GetVariable(
                      L"CpuSetup",
                      &gCpuSetupVariableGuid,
                      &SetupAttributes,
                      &VariableSize,
                      &CpuSetup);
	ASSERT_EFI_ERROR (Status);
	if(EFI_ERROR(Status)) return;
	
	VariableSize = sizeof(CPU_SETUP_SGX_EPOCH_DATA);
    Status = gRT->GetVariable (
                      L"CpuSetupSgxEpochData",
                      &gCpuSetupVariableGuid,
                      &SgxEpochAttributes,
                      &VariableSize,
                      &SgxEpochSetupData
                      );
    ASSERT_EFI_ERROR (Status);
    if(EFI_ERROR(Status)) return;

    Status = gRT->GetVariable(
                      L"Ep",
                      &gAmiEpGuid,
                      &EpAttributes,
                      &EpSize,
                      &EpData);
    if(!(EFI_ERROR(Status)) && (EpData.AfterFlashFlag == 1)) {
        //After flash ROM, restore SGX setting.
        if ((CpuSetup.EnableSgx != EpData.Enable) || (SgxEpochSetupData.SgxEpoch0 != (EpData.Ep0 ^ EncryptSet1)) ||
           (SgxEpochSetupData.SgxEpoch1 != (EpData.Ep1 ^ EncryptSet2)) || (CpuSetup.EpochUpdate != EpData.Update) ||
           (CpuSetup.PrmrrSize != EpData.PrSize)) {
            CpuSetup.EnableSgx = EpData.Enable;
            SgxEpochSetupData.SgxEpoch0 = EpData.Ep0 ^ EncryptSet1;
            SgxEpochSetupData.SgxEpoch1 = EpData.Ep1 ^ EncryptSet2;
            CpuSetup.EpochUpdate = EpData.Update;
            CpuSetup.PrmrrSize = EpData.PrSize;
            
            Status = gRT->SetVariable(
                                L"CpuSetup",
                                &gCpuSetupVariableGuid,
                                SetupAttributes,
                                sizeof(CPU_SETUP),
                                &CpuSetup);
            ASSERT_EFI_ERROR (Status);
            
            Status = gRT->SetVariable(
                                L"CpuSetupSgxEpochData",
                                &gCpuSetupVariableGuid,
                                SgxEpochAttributes,
                                sizeof(CPU_SETUP_SGX_EPOCH_DATA),
                                &SgxEpochSetupData);
            ASSERT_EFI_ERROR (Status);
            
            //Reset to zero
            EpData.AfterFlashFlag = 0;
            Status = gRT->SetVariable(
                       L"Ep",
                       &gAmiEpGuid,
                       EpAttributes,
                       sizeof(EP_DATA),
                       &EpData);
            ASSERT_EFI_ERROR (Status);
        }
    }
    
    EfiCreateEventReadyToBootEx(TPL_CALLBACK, \
                                EventUpdateVariable, \
                                NULL, \
                                &Event );
}

/**
    DXE Entry Point for Ami CpuFeatures Driver.
 
    @param ImageHandle Image handle of the loaded driver
    @param EFI_SYSTEM_TABLE SystemTable - Pointer to the System Table 

    @retval EFI_STATUS Return EFI status
**/

EFI_STATUS EFIAPI AmiSgxDxeEntry(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{ 
    InitSgxFeatures();
    return EFI_SUCCESS;
}
