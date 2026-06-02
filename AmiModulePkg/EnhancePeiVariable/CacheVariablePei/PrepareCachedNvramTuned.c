//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file

PrepareCachedNvramBuffer function main file
Optimize methods to get variables

**/
#include "PrepareCachedNvramInc.h"

static VARIABLES_TO_BE_CACHED  gVariableToBeCachedList[] =
{
    VARIABLE_TO_BE_CACHED_LIST
    {NULL, {0,0,0,0,0,0,0,0,0,0,0}}
};

/**
    Calculate variable counts in gVariableToBeCachedList

    @param VOID

    @retval UINT8   Variable counts in gVariableToBeCachedList

**/
UINT8
GetCachedListCount(
    IN  VOID
)
{
    UINT8   Index;

    for( Index = 0x00; gVariableToBeCachedList[Index].CachedVariableName != NULL; Index++ );

    return Index;
}
/**
    Check all variables in gVariableToBeCachedList are cached already

    @param CacheState   Pointer to the cache state array
    @param ListCounts   Counts of cache state in array

    @retval BOOLEAN     TRUE - all variables in gVariableToBeCachedList are cached

**/
BOOLEAN
VariablesAreCached(
    IN  CACHE_STATE *CacheState,
    IN  UINT8       ListCounts
)
{
    UINT8   Index;

    for( Index = 0x00; Index < ListCounts; Index++ )
    {
        if( CacheState[Index].Found == FALSE )
            return FALSE;
    }

    return TRUE;
}
/**
    Check nvar is needed to be cached or not

    @param Nvar             Pointer to nvar
    @param NvInfo           Pointer to the nvar store info
    @param CacheState       Pointer to the cache state array
    @param ListCounts       Counts of cache state in array
    @param CacheStateIndex  Pointer to store match variable's index
    @param NvarNameSize     Pointer to store variable's name string size

    @retval BOOLEAN         TRUE - need to be cached

**/
BOOLEAN
NvarNeedToBeCached(
    IN  NVAR                *Nvar,
    IN  NVRAM_STORE_INFO    *NvInfo,
    IN  CACHE_STATE         *CacheState,
    IN  UINT8               ListCounts,
    OUT UINT8               *CacheStateIndex,
    OUT UINTN               *NvarNameSize
)
{
    UINT8   Index;

    for( Index = 0x00; Index < ListCounts; Index++ )
    {
        BOOLEAN Match;

        if( CacheState[Index].Found == TRUE )
            continue;

        Match = NvVarEq(
                    Nvar,
                    gVariableToBeCachedList[Index].CachedVariableName,
                    &gVariableToBeCachedList[Index].CachedVariableGuid,
                    NvarNameSize,
                    NvInfo );
        if( Match == TRUE )
        {
            *CacheStateIndex = Index;

            return Match;
        }
    }

    return FALSE;
}
/**
    Search all nvars in NvInfo, if nvar is match, records information in CacheState array

    @param NvInfo       Pointer to the nvram store info
    @param CacheState   Pointer to the cache state array
    @param ListCounts   Counts of cache state in array

    @retval VOID          Based on result

**/
VOID
FindInNvInfo(
    IN  NVRAM_STORE_INFO    *NvInfo,
    IN  CACHE_STATE         *CacheState,
    IN  UINT8               ListCounts
)
{
    NVAR    *Nvar;

    Nvar = NvGetFirstValid( NvInfo );
    
    for( ; Nvar != NULL; Nvar = NvGetNextValid( Nvar, NvInfo ) )
    {
        BOOLEAN NeedToCached;
        UINTN   NvarNameSize;
        UINT8   CacheIndex;

        CacheIndex = 0;
        NeedToCached = NvarNeedToBeCached( Nvar, NvInfo, CacheState, ListCounts, &CacheIndex, &NvarNameSize );
        if( NeedToCached == TRUE )
        {
            UINT8   *Data;
            UINTN   DataSize;
            UINT32  DataAttr;

            if( (Nvar == NULL) || (NvIsVariable( Nvar, NvInfo ) == FALSE) )
                continue;

            Data = NvGetData( Nvar, NvarNameSize, &DataSize, NvInfo );
            NvGetAttributesFromNvar( Nvar, NvInfo, &DataAttr );

            CacheState[CacheIndex].Found = TRUE;
            CacheState[CacheIndex].Nvar = Nvar;
            CacheState[CacheIndex].NvarNameSize = NvarNameSize;
            CacheState[CacheIndex].NvarData = (VOID*)Data;
            CacheState[CacheIndex].NvarDataSize = DataSize;
            CacheState[CacheIndex].NvarDataAttr = DataAttr;
        }

        if( VariablesAreCached( CacheState, ListCounts ) == TRUE )
            break;
    }
}
/**
    PrepareCachedNvramBuffer() will cache variables in gVariableToBeCachedList.
    Using nvram module's function to get variables and preparing nvram region in cache.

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
    UINT8           CachedListCount;
    UINTN           CachedRegionSize;
    VARIABLE_PPI    *AmiVariablePpi;
    UINT32          NvInfoCount;
    UINT32          Index;
    CACHE_STATE     *CacheState;
    VOID            *CachedRegion;
    GUID_NVAR       *GuidNvarPtr;

    // Initialize cache state array
    CachedListCount = GetCachedListCount();
    CachedRegionSize = sizeof(CACHE_STATE) * CachedListCount;
    CacheState = AllocateZeroPool( CachedRegionSize );
    if( CacheState == NULL )
        return EFI_BUFFER_TOO_SMALL;

    AmiVariablePpi = (VARIABLE_PPI*)VariablePpi;
    NvInfoCount = AmiVariablePpi->InfoCount;

    for( Index = 0x00; Index < NvInfoCount; Index++ )
    {
        NVRAM_STORE_INFO *NvInfo;

        NvInfo = &(AmiVariablePpi->NvramInfo[Index]);

        // Walkthrough NvInfo
        FindInNvInfo( NvInfo, CacheState, CachedListCount );

        // Check all listed variables are cached
        if( VariablesAreCached( CacheState, CachedListCount ) == TRUE )
            break;
    }

    // Calculate total size to store cached variables
    CachedRegionSize = 0;
    for( Index = 0x00; Index < CachedListCount; Index++ )
    {
        if( CacheState[Index].Found == FALSE )
            continue;

        CachedRegionSize += (sizeof(GUID_NVAR) - sizeof(GUID_NVAR_RAW_DATA));
        CachedRegionSize += CacheState[Index].NvarNameSize;
        CachedRegionSize += CacheState[Index].NvarDataSize;
    }

    if( CachedRegionSize == 0 )
    {
        *CachedNvarmSize = CachedRegionSize;

        return EFI_SUCCESS;
    }

    CachedRegion = NULL;
    CachedRegion = BuildGuidHob( &gCacheVariableHobGuid, CachedRegionSize );
    if( CachedRegion == NULL )
        return EFI_BUFFER_TOO_SMALL;

    GuidNvarPtr = (GUID_NVAR*)CachedRegion;
    for( Index = 0x00; Index < CachedListCount; Index++ )
    {
        UINT8   *TempData;

        if( CacheState[Index].Found == FALSE )
            continue;

        // Initalize NVAR header
        GuidNvarPtr->Nvar.signature = NVAR_SIGNATURE;
        GuidNvarPtr->Nvar.size = 0;
        GuidNvarPtr->Nvar.size += (sizeof(GUID_NVAR) - sizeof(GUID_NVAR_RAW_DATA));
        GuidNvarPtr->Nvar.size += (VAR_SIZE_TYPE)CacheState[Index].NvarNameSize;
        GuidNvarPtr->Nvar.size += (VAR_SIZE_TYPE)CacheState[Index].NvarDataSize;
        GuidNvarPtr->Nvar.next = 0xFFFFFF;
        GuidNvarPtr->Nvar.flags = NVRAM_FLAG_VALID | NVRAM_FLAG_GUID | NVRAM_FLAG_ASCII_NAME;
        if( CacheState[Index].NvarDataAttr & EFI_VARIABLE_RUNTIME_ACCESS )
            GuidNvarPtr->Nvar.flags |= NVRAM_FLAG_RUNTIME;

        CopyGuid( &GuidNvarPtr->NvarGuid, &gVariableToBeCachedList[Index].CachedVariableGuid );

        UnicodeStrToAsciiStr( gVariableToBeCachedList[Index].CachedVariableName, &GuidNvarPtr->NvarRawData.CachedVariableName );

        TempData = (UINT8*)( &GuidNvarPtr->NvarRawData.CachedVariableName +
                     CacheState[Index].NvarNameSize );

        CopyMem( TempData, CacheState[Index].NvarData, CacheState[Index].NvarDataSize );

        GuidNvarPtr = (GUID_NVAR*)((UINT8*)GuidNvarPtr + GuidNvarPtr->Nvar.size);
    }

    *CachedNvramBuffer = CachedRegion;
    *CachedNvarmSize = CachedRegionSize;

    return EFI_SUCCESS;
}