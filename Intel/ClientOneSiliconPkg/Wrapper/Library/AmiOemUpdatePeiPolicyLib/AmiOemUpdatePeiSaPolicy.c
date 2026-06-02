//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file AmiOemSaPolicyUpdatePeiLibNull.c
    AmiOemPchPolicyUpdatePeiLib library to update Sa policy during Pei.

**/

#include <Ppi/SiPolicy.h>

/**
    Oem hook library to update Sa policy during PreMem

    @param PeiServices  An indirect pointer to the PEI Services Table published by the PEI Foundation.
    @param PchPolicy    The SI PreMem Policy instance
    @param BoardId      An unsigned integer represent the board id
	@param FspsUpd      Pointer to Fsp-M Upd data
    @retval EFI_SUCCESS Update complete.
                     
**/

EFI_STATUS
EFIAPI
AmiOemUpdatePeiSaPolicyPreMem( 
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_PREMEM_POLICY_PPI *SiPreMemPolicy,
	IN OUT VOID                 *FspmUpd,
    IN UINT16                   BoardId	
)
{
    return EFI_SUCCESS;
}

/**
    Oem hook library to update Sa policy during Pei

    @param PeiServices  An indirect pointer to the PEI Services Table published by the PEI Foundation.
    @param PchPolicy    The SI PreMem Policy instance
    @param BoardId      An unsigned integer represent the board id
	@param FspsUpd      Pointer to Fsp-S Upd data
    @retval EFI_SUCCESS Update complete
                     
**/

EFI_STATUS
EFIAPI
AmiOemUpdatePeiSaPolicy( 
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_POLICY_PPI        *SiPolicy,
    IN OUT VOID                 *FspsUpd,
    IN UINT16                   BoardId    
)
{
    return EFI_SUCCESS;
}

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
