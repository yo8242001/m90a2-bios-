/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_b04a2b5b_5ec9_411f_8bd9_a65628f70ddf
#define _AUTOGENH_b04a2b5b_5ec9_411f_8bd9_a65628f70ddf

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gEfiPeiMasterBootModePpiGuid;
extern EFI_GUID gEfiPeiBootInRecoveryModePpiGuid;
extern EFI_GUID gFlashUpdBootModePpiGuid;
extern EFI_GUID gAmiPeiEndOfMemDetectGuid;
extern EFI_GUID gAmiPeiAfterMrcGuid;
extern EFI_GUID gEfiPeiCapsulePpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdBiosGuardEnable  914U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdBiosGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdBiosGuardEnable  _gPcd_FixedAtBuild_PcdBiosGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdBiosGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdBiosGuardEnable 1
#define _PCD_SIZE_PcdBiosGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdBiosGuardEnable _PCD_SIZE_PcdBiosGuardEnable
#define _PCD_TOKEN_PcdRecoveryImageName  592U
extern const UINT8 _gPcd_FixedAtBuild_PcdRecoveryImageName[];
#define _PCD_GET_MODE_PTR_PcdRecoveryImageName  _gPcd_FixedAtBuild_PcdRecoveryImageName
//#define _PCD_SET_MODE_PTR_PcdRecoveryImageName  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdRecoveryImageName _gPcd_FixedAtBuild_PcdRecoveryImageName
#define _PCD_SIZE_PcdRecoveryImageName 13
#define _PCD_GET_MODE_SIZE_PcdRecoveryImageName _PCD_SIZE_PcdRecoveryImageName
#define _PCD_TOKEN_PcdAmiBiosGuard  2U
#define _PCD_GET_MODE_8_PcdAmiBiosGuard  LibPcdGet8(_PCD_TOKEN_PcdAmiBiosGuard)
#define _PCD_GET_MODE_SIZE_PcdAmiBiosGuard  LibPcdGetSize(_PCD_TOKEN_PcdAmiBiosGuard)
#define _PCD_SET_MODE_8_PcdAmiBiosGuard(Value)  LibPcdSet8(_PCD_TOKEN_PcdAmiBiosGuard, (Value))
#define _PCD_SET_MODE_8_S_PcdAmiBiosGuard(Value)  LibPcdSet8S(_PCD_TOKEN_PcdAmiBiosGuard, (Value))


#ifdef __cplusplus
}
#endif

#endif
