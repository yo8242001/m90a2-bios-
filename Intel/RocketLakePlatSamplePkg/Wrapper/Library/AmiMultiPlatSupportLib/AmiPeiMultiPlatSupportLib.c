//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#include <PiPei.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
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
  Set variable to default variable HOB.

  @param[in] VariableName       A Null-terminated string that is the name of the vendor's
                                variable.
  @param[in] VendorGuid         A unique identifier for the vendor.
  @param[in] Attributes         If not NULL, a pointer to the memory location to set the
                                attributes bitmask for the variable.
  @param[in] DataSize           On input, the size in bytes of the return Data buffer.
                                On output the size of data returned in Data.
  @param[in] Data               The buffer to return the contents of the variable.

  @retval EFI_SUCCESS           The function completed successfully.
  @retval EFI_NOT_FOUND         The variable was not found.
  @retval EFI_INVALID_PARAMETER VariableName is NULL.
  @retval EFI_INVALID_PARAMETER VendorGuid is NULL.
  @retval EFI_INVALID_PARAMETER Attributes is not NULL, but attributes value is 0.
  @retval EFI_INVALID_PARAMETER DataSize is not equal to the variable data size.
  @retval EFI_INVALID_PARAMETER The DataSize is equal to the variable data size, but Data is NULL.

**/
EFI_STATUS
EFIAPI
SetVariableToHob (
  IN CHAR16                     *VariableName,
  IN EFI_GUID                   *VendorGuid,
  IN UINT32                     *Attributes, OPTIONAL
  IN UINTN                      DataSize,
  IN VOID                       *Data
  )
{
#ifdef ENHANCE_PEI_VARIABLE_FLAG
  GUID_NVAR                     *Variable;
  UINTN                         VarDataSize;

  if (VariableName == NULL || VariableName[0] == 0 || VendorGuid == NULL) {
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
  if (DataSize == VarDataSize) {
    if (Data == NULL) {
      return EFI_INVALID_PARAMETER;
    }

    if (Attributes != NULL) {
      if (*Attributes == 0) {
        return EFI_INVALID_PARAMETER;
      }
      if (*Attributes & EFI_VARIABLE_RUNTIME_ACCESS) {
        Variable->Nvar.flags |= NVRAM_FLAG_RUNTIME;          
      }
    }

    CopyMem (GetVariableDataPtr (Variable), Data, VarDataSize);

    return EFI_SUCCESS;
  } else {
    return EFI_INVALID_PARAMETER;
  }
#else
  return EFI_NOT_FOUND;
#endif  
}

