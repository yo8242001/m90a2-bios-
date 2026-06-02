/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_FAF79E9F_4D40_4F02_8AC9_4B5512708F7F
#define _AUTOGENH_FAF79E9F_4D40_4F02_8AC9_4B5512708F7F

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xFAF79E9F, 0x4D40, 0x4F02, {0x8A, 0xC9, 0x4B, 0x55, 0x12, 0x70, 0x8F, 0x7F}}

// Guids
extern EFI_GUID gBiosGuardHobGuid;
extern EFI_GUID gBiosGuardModuleGuid;
extern EFI_GUID gBiosGuardConfigGuid;
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gSaConfigHobGuid;
extern EFI_GUID gFspHobGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gAmiCryptoPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gSiPolicyReadyPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdFspWrapperEnable  937U
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable  _PCD_SIZE_PcdFspWrapperEnable 
#define _PCD_VALUE_PcdFspWrapperEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspModeSelection  783U
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection  _PCD_SIZE_PcdFspModeSelection 
#define _PCD_VALUE_PcdFspModeSelection  0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdBiosGuardEnable  914U
#define _PCD_SIZE_PcdBiosGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdBiosGuardEnable  _PCD_SIZE_PcdBiosGuardEnable 
#define _PCD_VALUE_PcdBiosGuardEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdBiosGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdBiosGuardEnable  _gPcd_FixedAtBuild_PcdBiosGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdBiosGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspsUpdDataAddress  305U
#define _PCD_GET_MODE_32_PcdFspsUpdDataAddress  LibPcdGet32(_PCD_TOKEN_PcdFspsUpdDataAddress)
#define _PCD_GET_MODE_SIZE_PcdFspsUpdDataAddress  LibPcdGetSize(_PCD_TOKEN_PcdFspsUpdDataAddress)
#define _PCD_SET_MODE_32_PcdFspsUpdDataAddress(Value)  LibPcdSet32(_PCD_TOKEN_PcdFspsUpdDataAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspsUpdDataAddress(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFspsUpdDataAddress, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
BiosGuardPolicyOverrideEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
