//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file

CachedVariableLib main file

**/

#include "CachedVariableLibInc.h"

static EFI_GUID gCacheVariableHobGuid = CACHE_VARIABLE_HOB_GUID;

/**
    Check valid NVAR header

    @param GuidNvar Pointer to nvar

    @retval TRUE Header is valid
    @retval FALSE Header is invalid

**/
BOOLEAN
IsValidNvarHeader(
    IN  GUID_NVAR   *GuidNvar
)
{
    if( GuidNvar == NULL || (GuidNvar->Nvar.signature != NVAR_SIGNATURE) )
        return FALSE;

    return TRUE;
}
/**
    Calculate NVAR's data size

    @param GuidNvar Pointer to nvar

    @retval UINTN Data's size

**/
UINTN
GuidNvarDataSize(
    IN  GUID_NVAR   *GuidNvar
)
{
    UINTN Size;
  
    Size = GuidNvar->Nvar.size - ( OFFSET_OF(GUID_NVAR, NvarRawData) );
    Size -= AsciiStrSize( &GuidNvar->NvarRawData.CachedVariableName );

    return Size;
}
/**
    Get pointer of NVAR's data 

    @param GuidNvar Pointer to nvar

    @retval VOID Pointer of data

**/
VOID*
GetGuidNvarData(
    IN  GUID_NVAR   *GuidNvar
)
{ 
    VOID *Data;

    Data = (VOID*)( (UINTN)&GuidNvar->NvarRawData.CachedVariableName +
                    AsciiStrSize( &GuidNvar->NvarRawData.CachedVariableName ));

    return Data;  
}
/**
    Get pointer of next NVAR

    @param GuidNvar Pointer to nvar

    @retval GUID_NVAR* Pointer of next NVAR

**/
GUID_NVAR*
GetNextGuidNvar(
    IN  GUID_NVAR   *GuidNvar
)
{
    GUID_NVAR *NextNvar;

    if( IsValidNvarHeader( GuidNvar ) == FALSE )
    {
        return NULL;
    }

    NextNvar = (GUID_NVAR*)((UINTN)GuidNvar + GuidNvar->Nvar.size);

    return NextNvar;
}
/**
    Find specific NVAR from CacheVariableHob

    @param VariableName Pointer variable name string
    @param VendorGuid Pointer to variable guid

    @retval GUID_NVAR* Pointer of NVAR

**/
GUID_NVAR*
FindNvarFromHob(
    IN  CHAR16      *VariableName,
    IN  EFI_GUID    *VendorGuid
)
{
    EFI_HOB_GUID_TYPE   *GuidHob;
    GUID_NVAR           *GuidNvar;
    CHAR8               CharVariableName[NAME_BUFFER_SIZE];
    GUID_NVAR           *TargetNvar;

    GuidHob = GetFirstGuidHob( &gCacheVariableHobGuid );
    if( GuidHob == NULL )
        return NULL;

    GuidNvar = (GUID_NVAR*)GET_GUID_HOB_DATA(GuidHob);

    UnicodeStrToAsciiStrS( VariableName, CharVariableName, NAME_BUFFER_SIZE );

    for( TargetNvar = GuidNvar; IsValidNvarHeader( TargetNvar ); TargetNvar = GetNextGuidNvar(TargetNvar) )
    {
        if( CompareGuid( VendorGuid, &TargetNvar->NvarGuid ) == TRUE )
        {
            if( AsciiStrCmp( CharVariableName, &TargetNvar->NvarRawData.CachedVariableName ) == 0 )
            {
                return TargetNvar;
            }
        }
    }

    return NULL; 
}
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
)
{
    GUID_NVAR   *GuidNvar;
    UINTN       VarDataSize;

    if( (VariableName == NULL) || (VendorGuid == NULL) || (DataSize == NULL) )
        return EFI_INVALID_PARAMETER;

    GuidNvar = FindNvarFromHob( VariableName, VendorGuid );
    if( GuidNvar == NULL )
        return EFI_NOT_FOUND;

    VarDataSize = GuidNvarDataSize( GuidNvar );
    if( *DataSize >= VarDataSize )
    {
        if( Data == NULL )
            return EFI_INVALID_PARAMETER;

        CopyMem( Data, GetGuidNvarData( GuidNvar ), VarDataSize );
        *DataSize = VarDataSize;

        return EFI_SUCCESS;
    }
    else
    {
        *DataSize = VarDataSize;
        return EFI_BUFFER_TOO_SMALL;
    }

    return EFI_NOT_FOUND;
}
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
)
{
    GUID_NVAR   *GuidNvar;
    UINTN       VarDataSize;

    if( (VariableName == NULL) || (VendorGuid == NULL) )
        return EFI_INVALID_PARAMETER;

    if( VariableName[0] == 0x00 )
        return EFI_INVALID_PARAMETER;

    GuidNvar = FindNvarFromHob( VariableName, VendorGuid );
    if( GuidNvar == NULL )
        return EFI_NOT_FOUND;

    VarDataSize = GuidNvarDataSize( GuidNvar );
    if( DataSize == VarDataSize )
    {
        if( Data == NULL )
            return EFI_INVALID_PARAMETER;

        CopyMem( GetGuidNvarData( GuidNvar ), Data, VarDataSize );

        return EFI_SUCCESS;
    }
    else
        return EFI_INVALID_PARAMETER;

    return EFI_NOT_FOUND;
}