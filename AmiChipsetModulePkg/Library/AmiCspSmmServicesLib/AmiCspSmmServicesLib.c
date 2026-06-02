//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiCspSmmServicesLib.c
    South Bridge Csp Smm Services Library implementation

*/
#include <Library/UefiLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>


EFI_STATUS
EFIAPI
AmiGetSmmConfigurationTable (
    IN  EFI_GUID              *TableGuid,
    OUT VOID                  **Table
)
{
    EFI_CONFIGURATION_TABLE   *CfgTable;
    UINTN                     Index;

    ASSERT (TableGuid != NULL);
    ASSERT (Table != NULL);
    ASSERT (gSmst != NULL);
    
    CfgTable = gSmst->SmmConfigurationTable;
    *Table = NULL;
    
    for (Index = 0; Index < gSmst->NumberOfTableEntries; Index++) {
      if (CompareGuid (TableGuid, &(CfgTable[Index].VendorGuid))) {
        *Table = CfgTable[Index].VendorTable;
        return EFI_SUCCESS;
      }
    }
    
    return EFI_NOT_FOUND;
}

EFI_STATUS CspInitSmmHandler(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable,
    IN EFI_STATUS       (*InSmmFunction)(EFI_HANDLE ImageHandle, EFI_SYSTEM_TABLE *SystemTable)
)
{
    return InSmmFunction(ImageHandle,SystemTable);
}

/**
    This function is the Constructor for this library. This function
    converts gRT to AmiSmmRsTable in SMM.

    @param ImageHandle Image handle
    @param SystemTable pointer to the UEFI System Table

    @retval Return Status based on errors generated while get AmiSmmRsTable.

**/
EFI_STATUS
EFIAPI
AmiCspSmmServicesLibConstructor (
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
    )
{
    EFI_STATUS          Status;
    VOID                *SmmRsTable;

    Status = AmiGetSmmConfigurationTable(&gAmiSmmRsTableGuid, (VOID**)&SmmRsTable);
    if ((!EFI_ERROR(Status)) && (SmmRsTable != NULL)) {
      gRT = SmmRsTable;
    }

    return Status;
}

