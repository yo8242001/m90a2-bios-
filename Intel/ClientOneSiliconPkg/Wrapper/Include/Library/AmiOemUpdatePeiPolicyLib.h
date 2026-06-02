//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

#ifndef __AMI_OEM_UPDATE_PEI_POLICY_LIB_H__  // To Avoid this header get compiled twice
#define __AMI_OEM_UPDATE_PEI_POLICY_LIB_H__

#include <PiPei.h>
#include <PolicyUpdateMacro.h>

#ifdef __cplusplus
extern "C" {
#endif


//=== CPU ===//
EFI_STATUS
EFIAPI
AmiOemUpdatePeiCpuPolicyPreMem( 
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_PREMEM_POLICY_PPI *SiPreMemPolicy,
    IN VOID                     *FspmUpd, 
    IN UINT16                   BoardId
);

EFI_STATUS
EFIAPI
AmiOemUpdatePeiCpuPolicy( 
    IN CONST EFI_PEI_SERVICES     **PeiServices,
    IN OUT SI_POLICY_PPI    *SiPolicy,
    IN VOID                 *FspmUpd,
    IN UINT16               BoardId
);


//=== PCH ===//
EFI_STATUS
EFIAPI
AmiOemUpdatePeiPchPolicyPreMem(
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_PREMEM_POLICY_PPI *SiPreMemPolicy,
    IN VOID                     *FspmUpd,    
    IN UINT16                   BoardId
);

EFI_STATUS
EFIAPI
AmiOemUpdatePeiPchPolicy( 
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_POLICY_PPI        *SiPolicy,
    IN VOID                     *FspsUpd,    
    IN UINT16                   BoardId
);


//=== SA ===//
EFI_STATUS
EFIAPI
AmiOemUpdatePeiSaPolicyPreMem( 
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_PREMEM_POLICY_PPI *SiPreMemPolicy,
    IN OUT VOID                 *FspmUpd,
    IN UINT16                   BoardId
);

EFI_STATUS
EFIAPI
AmiOemUpdatePeiSaPolicy( 
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_POLICY_PPI        *SiPolicy,
    IN OUT VOID                 *FspsUpd,
    IN UINT16                   BoardId
);
  
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif 
