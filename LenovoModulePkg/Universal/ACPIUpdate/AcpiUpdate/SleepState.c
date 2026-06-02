//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

//**********************************************************************
// $Header: /Alaska/Tools/template.c 6     1/13/10 2:13p Felixp $
//
// $Revision: 6 $
//
// $Date: 1/13/10 2:13p $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/Tools/template.c $
// 
// 6     1/13/10 2:13p Felixp
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name:  <This File's Name>
//
// Description:	
//
//<AMI_FHDR_END>
//**********************************************************************


#include <AcpiRes.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Acpi.h>
#include <LEMAcpi.h>

ACPI_SLEEPING_STATE_OPERATION_REGION      *mOsSleepStateTableAddr = NULL ;
/**
    Install the SleepStateTable

    @param void

    @retval EFI_SUCCESS  SleepStateTable has been installed successfully

**/
EFI_STATUS 
InstallSleepStateTable()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    ACPI_HDR                    *pDsdt;
    EFI_PHYSICAL_ADDRESS        DsdtAddress;
    
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Allocate SleepStateTable entry"));
    
    Status = gBS->AllocatePool(EfiACPIMemoryNVS, 
                             sizeof(ACPI_SLEEPING_STATE_OPERATION_REGION), 
                             &mOsSleepStateTableAddr);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Allocate SleepStateTable status = %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    MemSet(mOsSleepStateTableAddr, sizeof(ACPI_SLEEPING_STATE_OPERATION_REGION), 0);
    //Get Dsdt table head 
    Status = LibGetDsdt(&DsdtAddress, EFI_ACPI_TABLE_VERSION_NONE);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] LibGetDsdt Status = %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    pDsdt = (ACPI_HDR*)DsdtAddress;
    //Then Change Name Value to  SSSA defined in WarmResetFlagOS.asl
    Status = UpdateAslNameObject(pDsdt, "SSSA", (UINT64)mOsSleepStateTableAddr); 
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] UpdateAslNameObject Status = %r \n",Status));
    if(EFI_ERROR(Status)) return Status;
    
    //Don't forget to Checksum the DSDT table
    pDsdt->Checksum=0;
    pDsdt->Checksum=ChsumTbl((UINT8*)pDsdt,pDsdt->Length);
    Status = gRT->SetVariable(L"SleepStateMemAddr",
                             &gLenovoGlobalVariableGuid,
                             EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                             sizeof(UINTN),
                             &mOsSleepStateTableAddr);
    LEM_DEBUG (( DEBUG_VERBOSE , "[LEM] Set mOsSleepStateTableAddr %r \n",Status));
    return Status;
}

/**
    Entry for the SleepState

    @param void

    @retval EFI_SUCCESS  Always return EFI_SUCCESS

**/
EFI_STATUS SleepStateEntryPoint(
	IN EFI_HANDLE ImageHandle,
	IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS Status =  EFI_SUCCESS ;
    
    InitAmiLib(ImageHandle,SystemTable);
    
    Status = InstallSleepStateTable();
    
    return EFI_SUCCESS;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2010, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
