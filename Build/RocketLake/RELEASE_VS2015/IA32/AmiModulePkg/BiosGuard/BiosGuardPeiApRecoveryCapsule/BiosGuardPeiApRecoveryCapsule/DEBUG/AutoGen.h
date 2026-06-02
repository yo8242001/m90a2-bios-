/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_C776AEA2_AA27_446e_975B_E0BEA9078BD9
#define _AUTOGENH_C776AEA2_AA27_446e_975B_E0BEA9078BD9

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xC776AEA2, 0xAA27, 0x446e, {0x97, 0x5B, 0xE0, 0xBE, 0xA9, 0x07, 0x8B, 0xD9}}

// Guids
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gCpuSetupVariableGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gEfiPeiMasterBootModePpiGuid;
extern EFI_GUID gEfiPeiBootInRecoveryModePpiGuid;
extern EFI_GUID gFlashUpdBootModePpiGuid;
extern EFI_GUID gEfiPeiCapsulePpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gAmiPeiEndOfMemDetectGuid;
extern EFI_GUID gAmiPeiAfterMrcGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdRecoveryImageName  592U
#define _PCD_VALUE_PcdRecoveryImageName  _gPcd_FixedAtBuild_PcdRecoveryImageName
extern const UINT8 _gPcd_FixedAtBuild_PcdRecoveryImageName[26];
#define _PCD_GET_MODE_PTR_PcdRecoveryImageName  _gPcd_FixedAtBuild_PcdRecoveryImageName
#define _PCD_SIZE_PcdRecoveryImageName 13
#define _PCD_GET_MODE_SIZE_PcdRecoveryImageName  _PCD_SIZE_PcdRecoveryImageName 
//#define _PCD_SET_MODE_PTR_PcdRecoveryImageName  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAmiBiosGuard  2U
#define _PCD_GET_MODE_8_PcdAmiBiosGuard  LibPcdGet8(_PCD_TOKEN_PcdAmiBiosGuard)
#define _PCD_GET_MODE_SIZE_PcdAmiBiosGuard  LibPcdGetSize(_PCD_TOKEN_PcdAmiBiosGuard)
#define _PCD_SET_MODE_8_PcdAmiBiosGuard(Value)  LibPcdSet8(_PCD_TOKEN_PcdAmiBiosGuard, (Value))
#define _PCD_SET_MODE_8_S_PcdAmiBiosGuard(Value)  LibPcdSet8S(_PCD_TOKEN_PcdAmiBiosGuard, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
BiosGuardPeiApRecoveryCapsuleEntry (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
