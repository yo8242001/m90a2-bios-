//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file
  PEI instance of the DebugPrintErrorLevelLib library class.

  Debug Print Error Level library instance that retrieves the current error 
  level from user configuration. This generic library instance sets/configures
  the setting of the debug print error level mask for the module
**/

#include <Library/DebugLib.h>
#include <Library/PcdLib.h>
#include <Library/PeiServicesLib.h>
#include <Ppi/AmiDebugPrintErrorLevelService.h>

/**
  The function returns AmiDebugPrintErrorLevelService PPI instance

  @retval AmiDebugPrintErrorLevelService instance or NULL if service is not available
 */
AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI*
GetAmiDebugPrintErrorLevelServicePpiInstance (VOID)
{
    EFI_STATUS  Status;
    AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI *AmiDebugPrintServicePpi = NULL;
    EFI_PEI_PPI_DESCRIPTOR *Dummy;

    Status = PeiServicesLocatePpi(&gAmiDebugPrintErrorLevelServicePpiGuid, 0, &Dummy, (VOID**)&AmiDebugPrintServicePpi);

    return AmiDebugPrintServicePpi;
}

/**
  Returns the debug print error level mask for the current module.

  @return  Debug print error level mask for the current module.
**/
UINT32
EFIAPI
GetDebugPrintErrorLevel (
  VOID
  )
{
    AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI *AmiDebugPrintServicePpi = GetAmiDebugPrintErrorLevelServicePpiInstance();
    UINT32                                  PrintErrorLevel = PcdGet32 (PcdDebugPrintErrorLevel);

    if (AmiDebugPrintServicePpi) {
        EFI_STATUS      Status;
        // Retrieve the current debug print error level mask for the module from User configuration
        Status = AmiDebugPrintServicePpi->GetPrintErrorLevel (AmiDebugPrintServicePpi, &gEfiCallerIdGuid, &PrintErrorLevel);
    }

    return PrintErrorLevel;
}

/**
  Sets/Configure the debug print error level mask for the current module.

  @param   ErrorLevel     Debug Print Error Level mask to be Set/Configured for the current module

  @retval  TRUE           The debug print error level mask was sucessfully set.
  @retval  FALSE          The debug print error level mask could not be set.
**/
BOOLEAN
EFIAPI
SetDebugPrintErrorLevel (
  UINT32  ErrorLevel
  )
{
    AMI_DEBUG_PRINT_ERROR_LEVEL_SERVICE_PPI *AmiDebugPrintServicePpi = GetAmiDebugPrintErrorLevelServicePpiInstance();

    if (AmiDebugPrintServicePpi) {
        EFI_STATUS      Status;
        // Set User Error Level for this module
        Status = AmiDebugPrintServicePpi->SetPrintErrorLevel (AmiDebugPrintServicePpi, &gEfiCallerIdGuid, ErrorLevel);
        if (!EFI_ERROR(Status)) {
            return TRUE;
        }
    } 

    return FALSE;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
