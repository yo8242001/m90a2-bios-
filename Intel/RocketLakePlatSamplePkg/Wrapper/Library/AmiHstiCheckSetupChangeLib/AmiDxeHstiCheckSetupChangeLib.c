//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Setup.h>
#include <Library/HobLib.h>

#ifdef ENHANCE_PEI_VARIABLE_FLAG
#include <NVRAM.h>
#include <CacheVariablePei.h>

static EFI_GUID mCacheVariableHobGuid = CACHE_VARIABLE_HOB_GUID;

/**
  This code checks if variable header is valid or not.

  @param  Variable  Pointer to the Variable Header.

  @retval TRUE      Variable header is valid.
  @retval FALSE     Variable header is not valid.

**/
STATIC
BOOLEAN
IsValidVariableHeader (
  IN  GUID_NVAR   *Variable
  )
{
  if (Variable == NULL || (Variable->Nvar.signature != NVAR_SIGNATURE)) {
    return FALSE;
  }

  return TRUE;
}


/**
  This code gets the size of data of variable.

  @param  Variable  Pointer to the Variable Header.

  @return Size of variable in bytes in type UINTN.

**/
STATIC
UINTN
DataSizeOfVariable (
  IN  GUID_NVAR   *Variable
  )
{
  UINTN     Size;
  
  Size = Variable->Nvar.size - ((sizeof(GUID_NVAR) - sizeof(GUID_NVAR_RAW_DATA)));
  Size -= AsciiStrSize (&Variable->NvarRawData.CachedVariableName);
  
  return Size;
}

/**
  This code gets the pointer to the variable data.

  @param   Variable  Pointer to the Variable Header.

  @return  A UINT8* pointer to Variable Data.

**/
STATIC
UINT8 *
GetVariableDataPtr (
  IN  GUID_NVAR   *Variable
  )
{ 
  UINTN Value;

  Value = (UINTN) &Variable->NvarRawData.CachedVariableName;
  Value += AsciiStrSize (&Variable->NvarRawData.CachedVariableName);
  
  return (UINT8 *) Value;  
}

/**
  This code gets the pointer to the next variable header.

  @param  Variable  Pointer to the Variable Header.

  @return  A GUID_NVAR* pointer to next variable header.

**/
STATIC
GUID_NVAR *
GetNextVariablePtr (
  IN  GUID_NVAR   *Variable
  )
{
  UINTN Value;

  if (!IsValidVariableHeader (Variable)) {
    return NULL;
  }

  Value = (UINTN) Variable;
  Value += Variable->Nvar.size;

  return (GUID_NVAR*) Value;
}

/**
  Find variable from default variable HOB.

  @param[in]  VariableName      A Null-terminated string that is the name of the vendor's
                                variable.
  @param[in]  VendorGuid        A unique identifier for the vendor.

  @return Pointer to variable header, NULL if not found.

**/
GUID_NVAR *
FindVariableFromHob (
  IN CHAR16                     *VariableName,
  IN EFI_GUID                   *VendorGuid
  )
{
  EFI_HOB_GUID_TYPE             *GuidHob;
  GUID_NVAR                     *GuidNvarPtr;
  CHAR8                         VariableString[32];
  GUID_NVAR                     *CurrPtr;

  GuidNvarPtr = NULL;

  GuidHob = GetFirstGuidHob (&mCacheVariableHobGuid);
  if (GuidHob != NULL) {
    GuidNvarPtr = (GUID_NVAR *) GET_GUID_HOB_DATA (GuidHob);
  }
  //ASSERT (GuidNvarPtr != NULL);
  if (GuidNvarPtr == NULL) {
    return NULL;
  }
  
  UnicodeStrToAsciiStrS(VariableName, VariableString, sizeof(VariableString));
  
  for (CurrPtr = GuidNvarPtr; IsValidVariableHeader (CurrPtr); CurrPtr = GetNextVariablePtr (CurrPtr)) {
    if (CompareGuid (VendorGuid, &CurrPtr->NvarGuid)) {
      if (CompareMem (VariableString, &CurrPtr->NvarRawData.CachedVariableName, AsciiStrSize(VariableString)) == 0) {
        return CurrPtr;
      }
    }
  } 
  return NULL; 
}
#endif

/**
  Get variable from default variable HOB.

  @param[in]      VariableName  A Null-terminated string that is the name of the vendor's
                                variable.
  @param[in]      VendorGuid    A unique identifier for the vendor.
  @param[out]     Attributes    If not NULL, a pointer to the memory location to return the
                                attributes bitmask for the variable.
  @param[in, out] DataSize      On input, the size in bytes of the return Data buffer.
                                On output the size of data returned in Data.
  @param[out]     Data          The buffer to return the contents of the variable.

  @retval EFI_SUCCESS           The function completed successfully.
  @retval EFI_NOT_FOUND         The variable was not found.
  @retval EFI_BUFFER_TOO_SMALL  The DataSize is too small for the result.
  @retval EFI_INVALID_PARAMETER VariableName is NULL.
  @retval EFI_INVALID_PARAMETER VendorGuid is NULL.
  @retval EFI_INVALID_PARAMETER DataSize is NULL.
  @retval EFI_INVALID_PARAMETER The DataSize is not too small and Data is NULL.

**/
EFI_STATUS
EFIAPI
GetVariableFromHob (
  IN     CHAR16                 *VariableName,
  IN     EFI_GUID               *VendorGuid,
  OUT    UINT32                 *Attributes, OPTIONAL
  IN OUT UINTN                  *DataSize,
  OUT    VOID                   *Data
  )
{
#ifdef ENHANCE_PEI_VARIABLE_FLAG
  GUID_NVAR                     *Variable;
  UINTN                         VarDataSize;

  if ((VariableName == NULL) || (VendorGuid == NULL) || (DataSize == NULL)) {
    return EFI_INVALID_PARAMETER;
  }

  Variable = FindVariableFromHob (VariableName, VendorGuid);
  if (Variable == NULL) {
    return EFI_NOT_FOUND;
  }

  //
  // Get data size
  //
  VarDataSize = DataSizeOfVariable (Variable);
  if (*DataSize >= VarDataSize) {
    if (Data == NULL) {
      return EFI_INVALID_PARAMETER;
    }

    CopyMem (Data, GetVariableDataPtr (Variable), VarDataSize);

    if (Attributes != NULL) {
      *Attributes = EFI_VARIABLE_NON_VOLATILE | EFI_VARIABLE_BOOTSERVICE_ACCESS;        
      if (Variable->Nvar.flags & NVRAM_FLAG_RUNTIME) {
        *Attributes |= EFI_VARIABLE_RUNTIME_ACCESS;
      }
    }
    *DataSize = VarDataSize;
    return EFI_SUCCESS;
  } else {
    *DataSize = VarDataSize;
    return EFI_BUFFER_TOO_SMALL;
  }
#else
  return EFI_NOT_FOUND;  
#endif  
}

/**
  Compare SetupVaraible date with CacheVariableHob.

  @retval TRUE      SetupVariable is changed during boot.
  @retval FALSE     SetupVariable is not changed during boot.

**/
BOOLEAN
IsSetupVariableChanged(VOID)
{
    EFI_STATUS  Status;
    SETUP_DATA  SetupDataPtrHob, SetupData;
    UINTN       VariableSize= sizeof(SETUP_DATA);
    UINT32      HobAttributes =0;

    Status = GetVariableFromHob(L"Setup", &gSetupVariableGuid, &HobAttributes, &VariableSize, &SetupDataPtrHob);
    if (Status == EFI_BUFFER_TOO_SMALL) {
        return TRUE;
    }
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_ERROR, "Error!! Fail to get SetupVariable from CacheVariableHob\n"));
        return FALSE;
    }
    
    Status = gRT->GetVariable (L"Setup", &gSetupVariableGuid, NULL, &VariableSize, &SetupData);
    if (Status == EFI_BUFFER_TOO_SMALL) {
        return TRUE;
    }
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_ERROR, "Error!! Fail to get SetupVariable\n"));
        return FALSE;
    }
    
    if (CompareMem(&SetupDataPtrHob, &SetupData, VariableSize)) {
        DEBUG((DEBUG_INFO, "AmiDxeHstiCheckSetupChangeLib : SetupData is changed.\n"));
        return TRUE;
    } else {
        DEBUG((DEBUG_INFO, "AmiDxeHstiCheckSetupChangeLib : SetupData is not changed.\n"));
        return FALSE;
    }
}
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
