#include <Uefi.h>

/**
    Get specific variable data from CacheVariableHob

    @param VariableName Pointer variable name string
    @param VendorGuid Pointer to variable guid
    @param DataSize Pointer to variable size
    @param Data Pointer to variable data

    @retval EFI_STATUS

**/
EFI_STATUS
EFIAPI
GetCachedVariable(
    IN      CHAR16      *VariableName,
    IN      EFI_GUID    *VendorGuid,
    IN OUT  UINTN       *DataSize,
    OUT     VOID        *Data
);
/**
    Set specific variable data from CacheVariableHob

    @param VariableName Pointer variable name string
    @param VendorGuid Pointer to variable guid
    @param DataSize Variable size
    @param Data Pointer to variable data

    @retval EFI_STATUS

**/
EFI_STATUS
EFIAPI
SetCachedVariable(
    IN  CHAR16      *VariableName,
    IN  EFI_GUID    *VendorGuid,
    IN  UINTN       DataSize,
    IN  VOID        *Data
);