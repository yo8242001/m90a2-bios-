//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiOemUpdateDxePchPolicy.c
    AmiOemUpdateDxePchPolicy library to update Cpu policy during Dxe.

**/

#include <Protocol/PchPolicy.h>

/**
    Oem hook library to update Pch policy during Dxe

    @param PchPolicy The pointer to get PCH Policy protocol instance
    @param BoardId      An unsigned integer represent the board id.
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiOemUpdateDxePchPolicy( 
    IN OUT  PCH_POLICY_PROTOCOL *PchPolicy,
    IN UINT16                       BoardId
)
{
    return EFI_SUCCESS;
}

