/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_EEEE611D_F78F_4FB9_B868_55907F169280
#define _AUTOGENH_EEEE611D_F78F_4FB9_B868_55907F169280

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xEEEE611D, 0xF78F, 0x4FB9, {0xB8, 0x68, 0x55, 0x90, 0x7F, 0x16, 0x92, 0x80}}

// Guids
extern EFI_GUID gEfiMemoryTypeInformationGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
extern EFI_GUID gGpioLibUnlockHobGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetPkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gBootStateAfterCapsuleGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gSiSetupVariableGuid;
extern EFI_GUID gDebugConfigVariableGuid;
extern EFI_GUID gFastBootExceptionInfoHobGuid;
extern EFI_GUID gBootStateGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gChassisIntrudeDetHobGuid;
extern EFI_GUID gBiosIdGuid;
extern EFI_GUID gBoardDetectGuid;
extern EFI_GUID gBoardPreMemInitGuid;
extern EFI_GUID gBoardPostMemInitGuid;
extern EFI_GUID gBoardNotificationInitGuid;
extern EFI_GUID gBiosInfoRecoveryGuid;
extern EFI_GUID gFspNonVolatileStorageHobGuid;
extern EFI_GUID gEfiMemoryOverwriteControlDataGuid;
extern EFI_GUID gIntelFsp2PkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gEfiPeiMasterBootModePpiGuid;
extern EFI_GUID gEfiPeiBootInRecoveryModePpiGuid;
extern EFI_GUID gPlatformInitTempRamExitPpiGuid;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gPeiBaseMemoryTestPpiGuid;
extern EFI_GUID gPeiPlatformMemorySizePpiGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gAmiPeiSbCustomPpiGuid;
extern EFI_GUID gAmiPeiEndOfMemDetectGuid;
extern EFI_GUID gPeiCapsulePpiGuid;
extern EFI_GUID gEfiPeiBootInNonS3ModePpiGuid;
extern EFI_GUID gPeiFvCnvDispatchFlagPpiGuid;
extern EFI_GUID gPatchConfigurationDataPreMemPpiGuid;
extern EFI_GUID gSetupVariablesReadyPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdPlatformEfiAcpiReclaimMemorySize  823U
#define _PCD_SIZE_PcdPlatformEfiAcpiReclaimMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiAcpiReclaimMemorySize  _PCD_SIZE_PcdPlatformEfiAcpiReclaimMemorySize 
#define _PCD_VALUE_PcdPlatformEfiAcpiReclaimMemorySize  0x280U
extern const  UINT32  _gPcd_FixedAtBuild_PcdPlatformEfiAcpiReclaimMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiAcpiReclaimMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiAcpiReclaimMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiAcpiReclaimMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformEfiAcpiNvsMemorySize  822U
#define _PCD_SIZE_PcdPlatformEfiAcpiNvsMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiAcpiNvsMemorySize  _PCD_SIZE_PcdPlatformEfiAcpiNvsMemorySize 
#define _PCD_VALUE_PcdPlatformEfiAcpiNvsMemorySize  0x100U
extern const  UINT32  _gPcd_FixedAtBuild_PcdPlatformEfiAcpiNvsMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiAcpiNvsMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiAcpiNvsMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiAcpiNvsMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformEfiReservedMemorySize  824U
#define _PCD_SIZE_PcdPlatformEfiReservedMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiReservedMemorySize  _PCD_SIZE_PcdPlatformEfiReservedMemorySize 
#define _PCD_VALUE_PcdPlatformEfiReservedMemorySize  0x2500U
extern const  UINT32  _gPcd_FixedAtBuild_PcdPlatformEfiReservedMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiReservedMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiReservedMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiReservedMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformEfiRtDataMemorySize  826U
#define _PCD_SIZE_PcdPlatformEfiRtDataMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiRtDataMemorySize  _PCD_SIZE_PcdPlatformEfiRtDataMemorySize 
#define _PCD_VALUE_PcdPlatformEfiRtDataMemorySize  0x78U
extern const  UINT32  _gPcd_FixedAtBuild_PcdPlatformEfiRtDataMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiRtDataMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiRtDataMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiRtDataMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformEfiRtCodeMemorySize  825U
#define _PCD_SIZE_PcdPlatformEfiRtCodeMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiRtCodeMemorySize  _PCD_SIZE_PcdPlatformEfiRtCodeMemorySize 
#define _PCD_VALUE_PcdPlatformEfiRtCodeMemorySize  0x100U
extern const  UINT32  _gPcd_FixedAtBuild_PcdPlatformEfiRtCodeMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiRtCodeMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiRtCodeMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiRtCodeMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspWrapperBootMode  813U
#define _PCD_SIZE_PcdFspWrapperBootMode 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperBootMode  _PCD_SIZE_PcdFspWrapperBootMode 
#define _PCD_VALUE_PcdFspWrapperBootMode  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFspWrapperBootMode;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperBootMode  _gPcd_FixedAtBuild_PcdFspWrapperBootMode
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperBootMode  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdStopAfterDebugInit  827U
#define _PCD_SIZE_PcdStopAfterDebugInit 1
#define _PCD_GET_MODE_SIZE_PcdStopAfterDebugInit  _PCD_SIZE_PcdStopAfterDebugInit 
#define _PCD_VALUE_PcdStopAfterDebugInit  ((BOOLEAN)0U)
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdStopAfterDebugInit;
#define _PCD_GET_MODE_BOOL_PcdStopAfterDebugInit  _gPcd_FixedAtBuild_PcdStopAfterDebugInit
//#define _PCD_SET_MODE_BOOL_PcdStopAfterDebugInit  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdStopAfterMemInit  828U
#define _PCD_SIZE_PcdStopAfterMemInit 1
#define _PCD_GET_MODE_SIZE_PcdStopAfterMemInit  _PCD_SIZE_PcdStopAfterMemInit 
#define _PCD_VALUE_PcdStopAfterMemInit  ((BOOLEAN)0U)
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdStopAfterMemInit;
#define _PCD_GET_MODE_BOOL_PcdStopAfterMemInit  _gPcd_FixedAtBuild_PcdStopAfterMemInit
//#define _PCD_SET_MODE_BOOL_PcdStopAfterMemInit  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
PlatformInitPreMemEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
