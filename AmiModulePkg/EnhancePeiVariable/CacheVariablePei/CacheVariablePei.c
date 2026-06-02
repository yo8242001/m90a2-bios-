//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file

CacheVariablePei main file

**/
#include "Token.h"
#include <PiPei.h>

#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/HobLib.h>
#include <Library/PeiServicesLib.h>

#include <Ppi/ReadOnlyVariable2.h>

#include "../EnhancePeiVariable.h"

#include "CacheVariablePei.h"

EFI_STATUS
PrepareCachedNvramBuffer(
    IN  VOID    *VariablePpi,
    IN  VOID    **CachedNvramBuffer,
    IN  UINTN   *CachedNvarmSize
);

EFI_STATUS
EFIAPI
CacheVariableMemoryDiscoveredCallback(
    IN  EFI_PEI_SERVICES            **PeiServices,
    IN  EFI_PEI_NOTIFY_DESCRIPTOR   *NotifyDescriptor,
    IN  VOID                        *Ppi
);

EFI_GUID gCacheVariableHobGuid = CACHE_VARIABLE_HOB_GUID;

static EFI_PEI_NOTIFY_DESCRIPTOR gMemDiscoveredNotifyList = {
    (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
    &gEfiPeiMemoryDiscoveredPpiGuid,
    CacheVariableMemoryDiscoveredCallback
};

/**
    After memory is installed, cache as ram will be diabled.
    This callback will re-initialize cached region on memory.

    @param PeiServices      An indirect pointer to the EFI_PEI_SERVICES table
                            published by the PEI Foundation
    @param NotifyDescriptor Address of the notification descriptor data structure
    @param Ppi              Address of the PPI that was installed

    @retval EFI_STATUS based on result

**/
EFI_STATUS
EFIAPI
CacheVariableMemoryDiscoveredCallback(
    IN  EFI_PEI_SERVICES            **PeiServices,
    IN  EFI_PEI_NOTIFY_DESCRIPTOR   *NotifyDescriptor,
    IN  VOID                        *Ppi
)
{
    UINT8       *Hob;
    EFI_STATUS  Status;
    VOID        *ReadVariablePpi;

    Hob = NULL;
    Hob = (UINT8*)GetFirstGuidHob( &gCacheVariableHobGuid );
    if( Hob == NULL )
        return EFI_NOT_FOUND;

    Hob = GET_GUID_HOB_DATA(Hob);

    Status = PeiServicesLocatePpi(
                &gEfiPeiReadOnlyVariable2PpiGuid,
                0,
                NULL,
                &ReadVariablePpi );
    if( EFI_ERROR(Status) )
        return Status;

    ((VARIABLE_PPI*)ReadVariablePpi)->NvramInfo[0].NvramAddress = Hob;

    NvInitInfoBuffer( &(((VARIABLE_PPI*)ReadVariablePpi)->NvramInfo[0]), 0, NVRAM_STORE_FLAG_NON_VALATILE, NULL );

    return EFI_SUCCESS;
}
/**
    This entry will cache specific variables to generate nvram region.

    @param FileHandle   Handle of the file being invoked.
    @param PeiServices  Describes the list of possible PEI Services.

    @retval EFI_STATUS  based on result

**/
EFI_STATUS
CacheVariablePeiEntry(
    IN  EFI_PEI_FILE_HANDLE     FileHandle,
    IN  CONST EFI_PEI_SERVICES  **PeiServices
)
{
    EFI_STATUS          Status;
    VOID                *ReadVariablePpi;
    UINTN               CachedRegionSize;
    VOID                *CachedRegion;
    VARIABLE_PPI        *VariablePpi;
    NVRAM_STORE_INFO    CachedRegionInfo;

    Status = PeiServicesLocatePpi(
                &gEfiPeiReadOnlyVariable2PpiGuid,
                0,
                NULL,
                (VOID**)&ReadVariablePpi );
    if( EFI_ERROR(Status) )
        return Status;

    Status = PrepareCachedNvramBuffer( ReadVariablePpi, &CachedRegion, &CachedRegionSize );
    if( EFI_ERROR(Status) )
        return Status;

    if( CachedRegionSize == 0x00 )
        return EFI_SUCCESS;

    VariablePpi = (VARIABLE_PPI*)ReadVariablePpi;

    // Initialize cached variable region
    SetMem( &CachedRegionInfo, sizeof(CachedRegionInfo), 0 );
    CachedRegionInfo.NvramAddress = (UINT8*)CachedRegion;
    CachedRegionInfo.NvramSize = CachedRegionSize;

    NvInitInfoBuffer( &CachedRegionInfo, 0, NVRAM_STORE_FLAG_NON_VALATILE, NULL );

    // Add cached region to VARIABLE_PPI
    CopyMem( &VariablePpi->NvramInfo[2], &VariablePpi->NvramInfo[1], sizeof(NVRAM_STORE_INFO) );
    CopyMem( &VariablePpi->NvramInfo[1], &VariablePpi->NvramInfo[0], sizeof(NVRAM_STORE_INFO) );
    CopyMem( &VariablePpi->NvramInfo[0], &CachedRegionInfo, sizeof(NVRAM_STORE_INFO) );

    if( VariablePpi->InfoCount < 0x03 )
        VariablePpi->InfoCount++;

#if !defined(NVRAM_VERSION) || (defined(NVRAM_VERSION) && (NVRAM_VERSION < 9))
    VariablePpi->MainInfo = &VariablePpi->NvramInfo[0];
#endif

    PeiServicesNotifyPpi( &gMemDiscoveredNotifyList );

    return EFI_SUCCESS;
}