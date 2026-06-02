//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file

EnhancePeiVariable main file

**/
#include <PiPei.h>
#include "EnhancePeiVariable.h"

/**
    Module entry point
    This entry will determine the nvram region.

    @param FileHandle   Handle of the file being invoked.
    @param PeiServices  Describes the list of possible PEI Services.

    @retval EFI_STATUS  based on result

**/
EFI_STATUS
EFIAPI
EnhancePeiVariableEntry(
    IN  EFI_PEI_FILE_HANDLE     FileHandle,
    IN  CONST EFI_PEI_SERVICES  **PeiServices
)
{
    EFI_STATUS                      Status;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI *VariablePpi;

    Status = PeiServicesLocatePpi(
                &gEfiPeiReadOnlyVariable2PpiGuid,
                0,
                NULL,
                (VOID**)&VariablePpi );
    if( EFI_ERROR(Status) )
        return Status;

#if defined(NVRAM_VERSION) && (NVRAM_VERSION >= 9)
    if( (((VARIABLE_PPI*)VariablePpi)->InfoCount != 0) )
#else
    if( (((VARIABLE_PPI*)VariablePpi)->InfoCount != 0) ||
        (((VARIABLE_PPI*)VariablePpi)->MainInfo != NULL) )
#endif
    {
        // If Nvram region is available, cache specfic variables
        CacheVariablePeiEntry( FileHandle, PeiServices );
    }
    else
    {
        // If Nvram region is not available, try to find StdDefault in FV_BB
#if defined(GET_FROM_STD_DEFAULT) && (GET_FROM_STD_DEFAULT == 1)
        GetVarFromStdDefaultPeiEntry( FileHandle, PeiServices );
#endif
    }

    return EFI_SUCCESS;
}