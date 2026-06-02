//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiUpdatePeiPolicy.c
    This file provides services for policy update in PEI phase.

**/

#include <Library/AmiUpdatePeiPolicyLib.h>
#include <Token.h>

EFI_STATUS
EFIAPI 
AmiUpdatePeiPolicyPreMem (
    IN OUT  SI_PREMEM_POLICY_PPI  *SiPreMemPolicyPpi
)
{   
    AmiUpdatePeiCpuPolicyPreMem(SiPreMemPolicyPpi);
    AmiUpdatePeiPchPolicyPreMem(SiPreMemPolicyPpi);
	AmiUpdatePeiSaPolicyPreMem(SiPreMemPolicyPpi);

    return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
AmiUpdatePeiPolicy (
    IN OUT  SI_POLICY_PPI  *SiPolicyPpi
)
{
	AmiUpdatePeiCpuPolicy(SiPolicyPpi);
    AmiUpdatePeiPchPolicy(SiPolicyPpi);
	AmiUpdatePeiSaPolicy(SiPolicyPpi);
	
    return EFI_SUCCESS;
}
