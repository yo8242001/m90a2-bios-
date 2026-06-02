//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
// Revision History
// ----------------
//
// 1. Create component, Duly Du / Chali Gu
//
//**********************************************************************
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:	LenovoServiceSwSmi.c
//
// Description:
//
//<AMI_FHDR_END>
//******************************************************************************

//----------------------------------------------------------------------
// Includes
#include <AmiDxeLib.h>
#include <Token.h>
#include <Protocol/FlashProtocol.h>
#include <Protocol/FirmwareVolumeBlock.h>
#include <LmServiceInSmm.h>
#include <Protocol/OemSmiDispatchProtocol.h>
#include "LenovoServiceSwSmi.h"


FLASH_PROTOCOL                  *gFlashSmm = NULL;

FVB_ADDRESS_TABLE *FvbTable = NULL;

EFI_OEM_SWSMI_DISPATCH_CONTEXT		LnvServiceSwSmiContext = {
		LENOVO_SERVICE_SW_SMI_VALUE,
		OemSwSmiValueWidthByte,
		LenovoServiceSwSmiHandler
};


/**
    Procedure:   LenovoServiceSwSmiHandler
    Description: The Entry point of SW SMI 534D3220.
    
    @param[in][out]EFI_OEM_SWSMI_CPU_STATE  *pOemSwSmiCpuState
    
    @retval EFI_STATUS
                   
    
**/
EFI_STATUS
LenovoServiceSwSmiHandler(
	IN OUT EFI_OEM_SWSMI_CPU_STATE	*pOemSwSmiCpuState
)
{
    UINT16      CpuAx = 0;
    UINT32      CpuEbx = 0;
    EFI_STATUS  Status = EFI_UNSUPPORTED;

    CpuEbx = pOemSwSmiCpuState->RegEBX;
    CpuAx = (UINT16)(pOemSwSmiCpuState->RegEAX);

    switch(CpuAx)
    {
        case LenovoPasswordHandler:
            Status = LenovoServicePasswordHandler(pOemSwSmiCpuState);
            break;
        case LenovoHDDSecurityHandler:
            if((UINT8)CpuEbx > SETUP_MAX_HDD_NUMBER) break;
            Status = LenovoServiceHDDSecurityHandler(pOemSwSmiCpuState);
            break;
        case EncryptArithmeticService:
            Status = LenovoServiceEncryptArithmeticHandler(pOemSwSmiCpuState);
            break;
        case FixedHDDInformation:
            if(CpuEbx > SETUP_MAX_HDD_NUMBER || CpuEbx > 9) break;
            Status = LenovoServiceFixedHDDInformationHandler(pOemSwSmiCpuState);
            break;
        case EepromWRService:
            Status = LenovoServiceEepromWRHandler(pOemSwSmiCpuState);
            break;
        case SpiPartUsageArchitecture:
            Status = LenovoServiceSpiPartUsageArchitectureHandler(pOemSwSmiCpuState);
            break;
        default:
            //Not Lenovo Service handler
            break;
    }

    if(Status == EFI_SUCCESS) {
    	pOemSwSmiCpuState->RegEAX = LENOVO_SERVICE_SW_SMI_SUCCESS;
    } else {
    	pOemSwSmiCpuState->RegEAX = LENOVO_SERVICE_SW_SMI_FAILURE;
    }

    if(EFI_ERROR(Status)) pOemSwSmiCpuState->RegEAX |= BIT30;   //BIT30 = 1 if SMI failed
    return Status;
}



/**
    Procedure:   InSmmFunction
    Description: Install Lenovo Service SMI Handlers.
    
    @param[in] EFI_HANDLE           ImageHandle
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
                   
    
**/
EFI_STATUS InSmmFunction(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    EFI_OEM_SWSMI_DISPATCH_PROTOCOL  *pOemSwSmiDispatch = NULL;
    EFI_SMM_BASE2_PROTOCOL           *pSmmBase2 = NULL;

	EFI_HANDLE							*HandleBuffer = NULL;
	UINTN								NumHandles = 0;
    EFI_FIRMWARE_VOLUME_BLOCK_PROTOCOL  *FvBlock = NULL;
    EFI_PHYSICAL_ADDRESS                Address = 0;
    UINTN                               i = 0;
    EFI_HANDLE							Handle;

    Status = InitAmiSmmLib( ImageHandle, SystemTable );

    Status = pBS->LocateProtocol(&gEfiSmmBase2ProtocolGuid, NULL, &pSmmBase2);
    if (EFI_ERROR(Status)) return EFI_SUCCESS;

    Status = pSmmBase->GetSmstLocation (pSmmBase2, &pSmst);
    if (EFI_ERROR(Status)) return EFI_SUCCESS;

    Status = pSmst->SmmLocateProtocol( \
                        &gEfiOemSwSmiDispatchProtocolGuid, NULL, &pOemSwSmiDispatch);
    if (EFI_ERROR(Status)) return EFI_SUCCESS;
    
    Status = pSmst->SmmLocateProtocol(&gFlashSmmProtocolGuid, NULL, &gFlashSmm);
    if (EFI_ERROR(Status)) Status = pBS->LocateProtocol(&gFlashSmmProtocolGuid,NULL, &gFlashSmm);
    if (EFI_ERROR(Status)) return Status;
    
	Status = pOemSwSmiDispatch->Register(	pOemSwSmiDispatch, \
											&LnvServiceSwSmiContext, \
											&Handle);

    //collect all valid FVB address
    Status = pBS->LocateHandleBuffer(ByProtocol,
                                    &gEfiFirmwareVolumeBlockProtocolGuid,
                                    NULL,
                                    &NumHandles,
                                    &HandleBuffer);
	if(EFI_ERROR(Status)) return Status;

    //allocate SMM data buffer for FvbTable
    pSmst->SmmAllocatePool(EfiRuntimeServicesData, (sizeof(UINT8) + NumHandles * sizeof(EFI_PHYSICAL_ADDRESS)), (VOID**)&FvbTable);
    FvbTable->NumberOfFv = 0;

    for (i = 0; i < NumHandles; ++i) {
        Status = pBS->HandleProtocol(HandleBuffer[i],
                                    &gEfiFirmwareVolumeBlockProtocolGuid,
                                    &FvBlock);
        if (EFI_ERROR(Status)) continue;

        Status = FvBlock->GetPhysicalAddress(FvBlock, &Address);
        if (Status == EFI_SUCCESS) {
            FvbTable->FvAddress[FvbTable->NumberOfFv] = Address;
            FvbTable->NumberOfFv++;
        }
    }

	pBS->FreePool(HandleBuffer);

    return Status;
}

/**
    Procedure:   LenovoServiceSwSmiEntryPoint
    Description: 
    
    @param[in] EFI_HANDLE           ImageHandle
    @param[in] EFI_SYSTEM_TABLE *SystemTable
    
    @retval EFI_STATUS
                   
    
**/
EFI_STATUS LenovoServiceSwSmiEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    InitAmiLib(ImageHandle,SystemTable);

    return InitSmmHandler(ImageHandle, SystemTable, InSmmFunction, NULL);
}

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
