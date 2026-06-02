//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/**
 @file SaNvRamPeiHook.c
 Implementation of SaNvRamPeiHook function
*/

#include <Uefi.h>
#include <Token.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Library/PeiServicesLib.h>
#include <Guid/MemoryTypeInformation.h>
#include <Guid/AmiGlobalVariable.h>
#include <Library/HobLib.h>
#include <Ppi/ReadOnlyVariable2.h>


///
/// Memory Reserved should be between 125% to 150% of the Current required memory
/// otherwise BdsMisc.c would do a reset to make it 125% to avoid s4 resume issues.
///
GLOBAL_REMOVE_IF_UNREFERENCED EFI_MEMORY_TYPE_INFORMATION mDefaultMemoryTypeInformation[] = {
        { EfiRuntimeServicesCode,     FixedPcdGet32 (AmiPcdRuntimeServicesCodePages) },
        { EfiRuntimeServicesData,     FixedPcdGet32 (AmiPcdRuntimeServicesDataPages) },
        { EfiACPIMemoryNVS,           FixedPcdGet32 (AmiPcdAcpiMemoryNvsPages) },
        { EfiACPIReclaimMemory,       FixedPcdGet32 (AmiPcdAcpiReclaimMemoryPages) },
        { EfiReservedMemoryType,      FixedPcdGet32 (AmiPcdReservedMemoryTypePages) },
        { EfiMaxMemoryType,           0 }       // indicates the end of the table
};

EFI_STATUS
PeiSaGetVariable(
  IN CONST  EFI_PEI_READ_ONLY_VARIABLE2_PPI *PeiReadOnlyVarPpi,
  IN CONST  CHAR16                          *VariableName,
  IN CONST  EFI_GUID                        *VendorGuid,
  OUT       UINT32                          *Attributes,
  IN OUT    UINTN                           *DataSize,
  OUT       VOID                            *Data
)
{
    EFI_STATUS    Status;

    if ((!StrCmp(VariableName, EFI_MEMORY_TYPE_INFORMATION_VARIABLE_NAME)) &&
          (CompareGuid((EFI_GUID *)VendorGuid, &gEfiMemoryTypeInformationGuid))) {
        CONST EFI_PEI_SERVICES  **PeiServices;
        EFI_BOOT_MODE           BootMode;

        PeiServices = GetPeiServicesTablePointer();
        PeiServicesGetBootMode(&BootMode);

        Status = PeiReadOnlyVarPpi->GetVariable(
                     PeiReadOnlyVarPpi,
                     (BootMode == BOOT_ON_S4_RESUME)
                     ? L"PreviousMemoryTypeInformation"
                     : EFI_MEMORY_TYPE_INFORMATION_VARIABLE_NAME,
                     &gAmiGlobalVariableGuid,
                     Attributes,
                     DataSize,
                     Data
                     );
        if (EFI_ERROR (Status)) {
            EFI_PEI_HOB_POINTERS  Hob;
            Hob.Raw = GetFirstHob(EFI_HOB_TYPE_UNUSED);
            while ((Hob.Raw != NULL) && (!END_OF_HOB_LIST (Hob))) {
                if (CompareGuid(&gEfiMemoryTypeInformationGuid, &Hob.Guid->Name)) {
                    return Status;
                }
                Hob.Raw = GET_NEXT_HOB(Hob);
                Hob.Raw = GetNextHob(EFI_HOB_TYPE_UNUSED, Hob.Raw);
            }
            *DataSize = sizeof(mDefaultMemoryTypeInformation);
            (*PeiServices)->CopyMem(Data, mDefaultMemoryTypeInformation, *DataSize);
            return EFI_SUCCESS;
        } else {
            return Status;
        }
    }

    return EFI_UNSUPPORTED;
}
