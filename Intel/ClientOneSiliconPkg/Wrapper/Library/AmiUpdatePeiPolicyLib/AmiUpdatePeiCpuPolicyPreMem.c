//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************


/** @file  CpuPolicyInitPei.c
	PeiCpuPolicyInitList eLink interface & its default child procedure
	for setting up PEI_CPU_PLATFORM_POLICY_PPI.
**/


#include <Token.h>
#include <Efi.h>
#include <Pei.h>
#include "Setup.h"
#include <Library/DebugLib.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Txt.h>
#include <TxtInfoHob.h>
#include <Ppi/SiPolicy.h>
#include <CpuCspLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/CpuPlatformLib.h>
#include <Library/AmiBoardInfoLib.h>
#include <Library/AmiUpdatePeiPolicyLib.h>
#include <Library/AmiOemUpdatePeiPolicyLib.h>
#include <PolicyUpdateMacro.h>
#if FixedPcdGetBool(PcdFspModeSelection) == 1
#include <FspmUpd.h>
#endif

/**
    Ami override policy function. 

    @param PeiServices pointer to PEI services
    @param SiCpuPolicyPpi pointer to CPU Pet policy

    @retval EFI_STATUS Return EFI status.
**/

VOID
AmiPeiPreMemCpuPolicyInit(	
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN OUT SI_PREMEM_POLICY_PPI *SiPreMemPolicyPpi
)
{ 
  EFI_STATUS                    Status;
  CPU_TXT_PREMEM_CONFIG         *CpuTxtPreMemConfig = NULL;
  VOID                          *FspmUpd = NULL;
#if TCG_SUPPORT || TCG2Support  
  VOID                          *TpmInitialize;
#endif
  
  Status = EFI_SUCCESS;
  
#if FixedPcdGetBool(PcdFspModeSelection) == 1
  FspmUpd = (FSPM_UPD *) PcdGet32 (PcdFspmUpdDataAddress);
  ASSERT (FspmUpd != NULL);
#else
  Status = GetConfigBlock ((VOID *) SiPreMemPolicyPpi, &gCpuTxtPreMemConfigGuid, (VOID *) &CpuTxtPreMemConfig);
  ASSERT_EFI_ERROR (Status);  
#endif
  
#if BOOT_GUARD_ACM_SUPPORT
  //
  // TXT Policy overwrite
  //  
  // cppcheck-suppress nullPointer
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.BiosAcmBase,  CpuTxtPreMemConfig->BiosAcmBase,   (UINTN) FV_BOOT_GUARD_ACM_BASE);
#else
  // cppcheck-suppress nullPointer
  UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.BiosAcmBase,  CpuTxtPreMemConfig->BiosAcmBase,   (UINTN) 0);  
#endif
  
#if TCG_SUPPORT || TCG2Support
    Status = (*PeiServices)->LocatePpi(
                           PeiServices,
                           &gPeiTpmInitializedPpiGuid,
                           0,
                           NULL,
                           (VOID **)&TpmInitialize
                           );
    if (EFI_ERROR (Status)) {
       //CpuTxtPreMemConfig->IsTPMPresence = TPM_INIT_FAILED;
      // cppcheck-suppress nullPointer
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.IsTPMPresence,  CpuTxtPreMemConfig->IsTPMPresence,   (UINT32) TPM_INIT_FAILED);
    } else {
      //CpuTxtPreMemConfig->IsTPMPresence = 0;
      // cppcheck-suppress nullPointer
      UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.IsTPMPresence,  CpuTxtPreMemConfig->IsTPMPresence,   0);
    }
#endif
}

/**
    This function will call CPU PEI pre-memory policy override function. 

    @param PeiServices pointer to PEI services
    @param SiCpuPolicyPpi pointer to CPU Pet policy

    @retval EFI_STATUS Return EFI status.
**/

EFI_STATUS
EFIAPI
AmiUpdatePeiCpuPolicyPreMem(
    IN OUT  SI_PREMEM_POLICY_PPI *SiPreMemPolicyPpi
)
{
    EFI_STATUS                  Status;
    CONST EFI_PEI_SERVICES      **PeiServices;
    UINT16                      BoardId;
    VOID                        *FspmUpd = NULL;
    
    DEBUG((DEBUG_INFO, "AmiUpdatePeiCpuPolicyPreMem Start.\n"));
#if FixedPcdGetBool(PcdFspModeSelection) == 1
    FspmUpd = (FSPM_UPD *) PcdGet32 (PcdFspmUpdDataAddress);
    ASSERT (FspmUpd != NULL);
#endif
  
    PeiServices = GetPeiServicesTablePointer();
    
    Status = AmiGetBoardInfo(&BoardId);
    ASSERT_EFI_ERROR (Status);

    AmiPeiPreMemCpuPolicyInit(PeiServices, SiPreMemPolicyPpi);
    
    AmiOemUpdatePeiCpuPolicyPreMem(PeiServices, SiPreMemPolicyPpi, FspmUpd, BoardId);
    
    DEBUG((DEBUG_INFO, "AmiUpdatePeiCpuPolicyPreMem end.\n"));

    return EFI_SUCCESS;
}
