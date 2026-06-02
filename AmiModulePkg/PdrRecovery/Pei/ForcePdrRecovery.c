//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file

PdrRecoveryPei force process function file

**/
#include "PdrRecoveryPei.h"

/**
    Function to decide whether process recovery process from platform data region.

    @param PeiServices  Describes the list of possible PEI Services.

    @retval BOOLEAN Returen TRUE if it needs to load BIOS image from platform data region.

**/
BOOLEAN
ForcePdrRecovery(
    IN  CONST EFI_PEI_SERVICES  **PeiServices
)
{
    //Customer can add the code here

    return FALSE;
}