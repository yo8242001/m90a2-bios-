//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file

PrepareCachedNvramBuffer function main file

**/
#include "PrepareCachedNvramInc.h"

static VARIABLES_TO_BE_CACHED  gVariableToBeCachedList[] = 
{
    VARIABLE_TO_BE_CACHED_LIST
    {NULL, {0,0,0,0,0,0,0,0,0,0,0}}
};

/**
    PrepareCachedNvramBuffer() will cache variables in gVariableToBeCachedList.
    Using read variable ppi to get variables and preparing nvram region in cache.

    @param VariablePpi          Pointer to the EFI_PEI_READ_ONLY_VARIABLE2_PPI
    @param CachedNvramBuffer    Pointer to the nvram address on cache
    @param CachedNvarmSize      Pointer to the nvram size on cache

    @retval EFI_STATUS          Based on result

**/
EFI_STATUS
PrepareCachedNvramBuffer(
    IN  VOID    *VariablePpi,
    IN  VOID    **CachedNvramBuffer,
    IN  UINTN   *CachedNvarmSize
)
{
    EFI_STATUS                      Status;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI *ReadVariablePpi;
    UINTN                           CachedRegionSize;
    UINT32                          Index;
    UINT8                           *TempData;
    UINTN                           TempSize;
    UINT32                          TempAttr;
    UINT8                           *CachedRegion;
    GUID_NVAR                       *GuidNvarPtr;

    ReadVariablePpi = (EFI_PEI_READ_ONLY_VARIABLE2_PPI*)VariablePpi;

    // Calculate total size to store cached variables
    CachedRegionSize = 0;
    for( Index = 0; gVariableToBeCachedList[Index].CachedVariableName != NULL; Index++ )
    {
        TempSize = 0;
        TempData = NULL;
        Status = ReadVariablePpi->GetVariable(
                                ReadVariablePpi,
                                gVariableToBeCachedList[Index].CachedVariableName,
                                &gVariableToBeCachedList[Index].CachedVariableGuid,
                                NULL,
                                &TempSize,
                                TempData );
        if( Status == EFI_BUFFER_TOO_SMALL )
        {
            CachedRegionSize += (sizeof(GUID_NVAR) - sizeof(GUID_NVAR_RAW_DATA));
            CachedRegionSize += (StrSize( gVariableToBeCachedList[Index].CachedVariableName ) / sizeof(CHAR16));
            CachedRegionSize += TempSize;
        }
    }

    if( CachedRegionSize == 0x00 )
    {
        *CachedNvarmSize = CachedRegionSize;

        return EFI_SUCCESS;
    }

    CachedRegion = NULL;
    CachedRegion = (UINT8*)BuildGuidHob( &gCacheVariableHobGuid, CachedRegionSize );
    if( CachedRegion == NULL )
        return EFI_BUFFER_TOO_SMALL;

    GuidNvarPtr = (GUID_NVAR*)CachedRegion;
    for( Index = 0; gVariableToBeCachedList[Index].CachedVariableName != NULL; Index++ )
    {
        TempData = (UINT8*)( &GuidNvarPtr->NvarRawData.CachedVariableName +
                    (StrSize( gVariableToBeCachedList[Index].CachedVariableName ) / sizeof(CHAR16)) );
        TempSize = CachedRegionSize;
        Status = ReadVariablePpi->GetVariable(
                                ReadVariablePpi,
                                gVariableToBeCachedList[Index].CachedVariableName,
                                &gVariableToBeCachedList[Index].CachedVariableGuid,
                                &TempAttr,
                                &TempSize,
                                TempData );
        if( !EFI_ERROR(Status) )
        {
            // Initalize NVAR header
            GuidNvarPtr->Nvar.signature = NVAR_SIGNATURE;
            GuidNvarPtr->Nvar.size = 0;
            GuidNvarPtr->Nvar.size += (sizeof(GUID_NVAR) - sizeof(GUID_NVAR_RAW_DATA));
            GuidNvarPtr->Nvar.size += (VAR_SIZE_TYPE)(StrSize( gVariableToBeCachedList[Index].CachedVariableName ) / sizeof(CHAR16));
            GuidNvarPtr->Nvar.size += (VAR_SIZE_TYPE)TempSize;
            GuidNvarPtr->Nvar.next = 0xFFFFFF;
            GuidNvarPtr->Nvar.flags = NVRAM_FLAG_VALID | NVRAM_FLAG_GUID | NVRAM_FLAG_ASCII_NAME;
            if( TempAttr & EFI_VARIABLE_RUNTIME_ACCESS )
                GuidNvarPtr->Nvar.flags |= NVRAM_FLAG_RUNTIME;

            CopyGuid( &GuidNvarPtr->NvarGuid, &gVariableToBeCachedList[Index].CachedVariableGuid );

            UnicodeStrToAsciiStr( gVariableToBeCachedList[Index].CachedVariableName, &GuidNvarPtr->NvarRawData.CachedVariableName );

            GuidNvarPtr = (GUID_NVAR*)(&GuidNvarPtr->NvarRawData.CachedVariableName + AsciiStrSize( &GuidNvarPtr->NvarRawData.CachedVariableName ) + TempSize);
        }
    }

    *CachedNvramBuffer = CachedRegion;
    *CachedNvarmSize = CachedRegionSize;

    return EFI_SUCCESS;
}