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

#ifndef __AMI_UPDATE_PEI_POLICY_LIB_H__  // To Avoid this header get compiled twice
#define __AMI_UPDATE_PEI_POLICY_LIB_H__

#include <PolicyUpdateMacro.h>
#include <Library/SiPolicyLib.h>
#include <Library/BaseLib.h>
#include <Efi.h>

#include <CpuPolicyCommon.h>
#include <CpuInfoHob.h>
#include <CpuRegs.h>
#include <Library/CpuPlatformLib.h>
#include <SetupVariable.h>

#ifdef __cplusplus
extern "C" {
#endif

//=== AMI Update Policy ===//
EFI_STATUS
EFIAPI 
AmiUpdatePeiPolicyPreMem (
    IN OUT  SI_PREMEM_POLICY_PPI  *SiPreMemPolicyPpi
);

EFI_STATUS
EFIAPI
AmiUpdatePeiPolicy (
    IN OUT  SI_POLICY_PPI  *SiPolicyPpi
);

//========== CPU =========//
EFI_STATUS
EFIAPI
AmiUpdatePeiCpuPolicyPreMem( 
    IN OUT  SI_PREMEM_POLICY_PPI  *SiPreMemPolicyPpi
);

EFI_STATUS
EFIAPI
AmiUpdatePeiCpuPolicy(
    IN OUT  SI_POLICY_PPI  *SiPolicyPpi
);


//========== PCH =========//
EFI_STATUS
EFIAPI
AmiUpdatePeiSaPolicyPreMem ( 
  IN OUT  VOID          *SiPreMemPolicyPpi
  );

EFI_STATUS
EFIAPI
AmiUpdatePeiSaPolicy (
  IN OUT  VOID          *SiPolicyPpi
  );


//========== SA  =========//
EFI_STATUS
EFIAPI
AmiUpdatePeiPchPolicyPreMem (
  IN OUT SI_PREMEM_POLICY_PPI   *SiPreMemPolicyPpi
  );

EFI_STATUS
EFIAPI
AmiUpdatePeiPchPolicy ( 
  IN OUT SI_POLICY_PPI          *SiPolicy
  );  
  
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif 
