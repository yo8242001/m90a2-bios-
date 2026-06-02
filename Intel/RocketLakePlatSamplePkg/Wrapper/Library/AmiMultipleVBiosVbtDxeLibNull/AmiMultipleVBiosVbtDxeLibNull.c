//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiMultipleVBiosVbtDxeLibNull.c
    This file provides to support multiple VBIOS and VBT library functions

*/

#include <Token.h>
#include <Library/PcdLib.h>
#include <Library/HobLib.h>
#include <Library/DebugLib.h>
#include <Library/AmiMultipleVBiosVbtDxeLib.h>

/**
    This function is updated PcdIntelGraphicsVBiosFileGuid and 
    PcdIntelGraphicsVbtFileGuid to support multiple VBIOS and 
    VBT configurations.
    
    The function will update PcdIntelGraphicsVBiosFileGuid 
    or PcdIntelGraphicsVbtFileGuid according to the BoardId
    if the input parameter is NullGuid.

    @param VbiosFileGuid - The GUID of the FFS which contains VBIOS
    @param VbtFileGuid - The GUID of the FFS which contains VBT

    @retval VOID
**/

VOID
AmiUpdatePcdIntelVBiosVbtFileGuid (
  VOID
)
{

}

