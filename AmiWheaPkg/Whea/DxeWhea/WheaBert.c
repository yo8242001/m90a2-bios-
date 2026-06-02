//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093      **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
//**********************************************************************
// $Header: /Alaska/SOURCE/Modules/Whea/WheaBert.c 5     4/19/10 11:48p Niranjanin $Revision: 1 $
//
// $Date: 4/19/10 11:48p $
//**********************************************************************
// Revision History
// ----------------
// 
// 1     4/13/07 5:14p Koti
//
//**********************************************************************
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:  WheaBert.c
//
// Description:
//  Fills the Boot Error Region Table 
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

# include "WheaInit.h"

extern WHEA_MODULE_PRIVATE_DATA *mWheaData;

WHEA_BERT_ACPI_TABLE BertAcpiTable = {
  {BERT_SIG,sizeof(WHEA_BERT_ACPI_TABLE),1,0,"AMI",0x545245422E494D41,0,0x2E494D41,0},
  {sizeof (WHEA_BOOT_ERROR_REGION_TABLE),0}
};


WHEA_BOOT_ERROR_REGION_TABLE WheaBootErrRegTbl = {
  0x00000000, sizeof(WHEA_BOOT_ERROR_REGION_TABLE), 0, 0, 3
};





//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name :  WheaBertInit
//
// Description:
//  Allocate NVS memory for Boot error region table and provides the pointer to BERT
//  ACPI table.Copy BERT ACPI table to boot memory space.Updates the ACPI table 
//  address in WHEA private data structure which is shared by a protocol interface
//
// Input:
//  VOID
//
// Output:
//  EFI_STATUS 
//  Status       - If allocate pool fails
//   EFI_SUCCESS - Success otherwise
// Notes:
//
//----------------------------------------------------------------------------
//<AMI_PHDR_END>
EFI_STATUS
WheaBertInit(
)

{

  EFI_STATUS                 Status;
  UINT8                     *BertPtr;
  WHEA_BERT_ACPI_TABLE      *BertAcpiTablePtr;

  Status = gBS->AllocatePool (EfiACPIMemoryNVS, sizeof (WHEA_BOOT_ERROR_REGION_TABLE),(VOID**)&BertPtr);
  if (EFI_ERROR(Status)) {
     return EFI_OUT_OF_RESOURCES;
   } 
  gBS->SetMem (BertPtr, sizeof (WHEA_BOOT_ERROR_REGION_TABLE), 0);
  gBS->CopyMem (BertPtr, &WheaBootErrRegTbl, sizeof (WHEA_BOOT_ERROR_REGION_TABLE));


  BertAcpiTable.BertContext.BootErrRegPtr = (UINT64)((UINTN)BertPtr);

  //
  //Copy BERT ACPI table to boot memory space
  //
  Status = gBS->AllocatePool (EfiBootServicesData, sizeof(WHEA_BERT_ACPI_TABLE), (VOID**)&BertAcpiTablePtr);
  if (EFI_ERROR(Status)) {
    return Status;
  }
  gBS->CopyMem (BertAcpiTablePtr, &BertAcpiTable, sizeof(WHEA_BERT_ACPI_TABLE));

  mWheaData->Bert = BertAcpiTablePtr;

  return EFI_SUCCESS;

}


//**********************************************************************//
//**********************************************************************//
//**                                                                  **//
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **//
//**                                                                  **//
//**                       All Rights Reserved.                       **//
//**                                                                  **//
//**        5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093      **//
//**                                                                  **//
//**                       Phone: (770)-246-8600                      **//
//**                                                                  **//
//**********************************************************************//
//**********************************************************************//
