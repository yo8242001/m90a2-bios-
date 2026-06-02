//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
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
// $Header: /Alaska/SOURCE/Modules/Whea/WheaHest.c 9     8/29/11 9:36a Manishj $
//
// $Revision: 9 $
//
// $Date: 8/29/11 9:36a $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/SOURCE/Modules/Whea/WheaHest.c $
// 
// 9     8/29/11 9:36a Manishj
// [TAG]  		EIP60781
// [Description]  	Poll intervall set to ZERO for WHEA / APEI HEST Generic
// Hardware Error Source Structure
// [Files]  		WheaBoard.sdl
// WheaHest.c
// 
// 8     7/25/11 2:08a Manishj
// [TAG]  		EIP63203
// [Category]  	Bug Fix
// [Severity]  	Minor
// [Symptom]  	Redhat Linux 6.1 reports APEI: Can not request iomem region
// <0000000079b3003e-0000000079b3003f> for GARs.
// [RootCause]  	Use of memory type as EfiACPIMemoryNVS to allocate memory
// for error records and addresses in the ERST.
// [Solution]  	Change memory type allocated error records and addresses
// in the ERST is changed from EfiACPIMemoryNVS to EfiReservedMemoryType.
// This resolved the error message. 
// [Files]  		WheaHest.c
// WheaErst.h
// WheaErst.c
// WheaEinj.c
// Whea.h
// 
// 1     4/13/07 5:14p Koti
//
//**********************************************************************
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:  WheaHest.c
//
// Description:
//  Provides the error source enumeration thereby enabling the platform to describe
//  its error sources to the OS.Updates the Hardware Error Source ACPI Table 
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#include "WheaInit.h"

extern WHEA_MODULE_PRIVATE_DATA *mWheaData;

WHEA_HEST_ACPI_TABLE HestTable = {

  //AcpiHeader
  {HEST_SIG, sizeof(WHEA_HEST_ACPI_TABLE),ACPI_REV1, 0, "AMI", 0x545345482E494D41, 0,0x2E494D41, 0},

  0x0 //ErrorSourceCount

};


//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name : WheaHestInit
//
// Description:
//  Reserve NVS memory for Error data. The address holds the error status block. 
// Error Status addresses for Uncorrected error and correctable error block is set.
// copies the HEST table to boot memory space
//
// Input: None
//
// Output:
// EFI_STATUS
// Status, EFI_OUT_OF_RESOURCES - Out of resources if allocate pool fails
// EFI_SUCCESS - otherwise
//
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

EFI_STATUS
WheaHestInit(
)
{

  EFI_STATUS Status;
  WHEA_HEST_ACPI_TABLE *HestTablePtr;


  //
  //Reserve memory for Error data 
  //
  Status = gBS->AllocatePool(EfiReservedMemoryType, MAX_ERROR_BLOCK_SIZE, &mWheaData->ErrorStatusBlock );
  if (EFI_ERROR(Status)) {
    return EFI_OUT_OF_RESOURCES;
  } 

  gBS->SetMem (mWheaData->ErrorStatusBlock, MAX_ERROR_BLOCK_SIZE, 0);
  //
  //Copy HEST ACPI table to boot memory space
  //
  Status = gBS->AllocatePool (EfiBootServicesData, sizeof(WHEA_HEST_ACPI_TABLE), (VOID**)&HestTablePtr);
  if (EFI_ERROR(Status)) {
    return Status;
  }

  gBS->SetMem (HestTablePtr, sizeof(WHEA_HEST_ACPI_TABLE), 0);

  gBS->CopyMem(HestTablePtr, &HestTable, sizeof(WHEA_HEST_ACPI_TABLE));
 
  mWheaData->Hest = HestTablePtr;

  return EFI_SUCCESS;

}



//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
