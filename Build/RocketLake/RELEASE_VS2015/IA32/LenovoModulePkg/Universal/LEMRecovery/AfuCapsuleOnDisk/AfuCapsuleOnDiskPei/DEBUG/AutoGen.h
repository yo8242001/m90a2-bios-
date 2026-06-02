/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_E74E2F92_ED3B_435d_8A7D_BB29408E9B22
#define _AUTOGENH_E74E2F92_ED3B_435d_8A7D_BB29408E9B22

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xE74E2F92, 0xED3B, 0x435d, {0x8A, 0x7D, 0xBB, 0x29, 0x40, 0x8E, 0x9B, 0x22}}

// Guids
extern EFI_GUID gLenovoGlobalVariableGuid;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gAmiGlobalVariableGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gEfiPeiStallPpiGuid;
extern EFI_GUID gEfiLemPostFlagPpiGuid;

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

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
AfuCapsuleOnDiskPeiEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
