/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_B41956E1_7CA2_42db_9562_168389F0F066
#define _AUTOGENH_B41956E1_7CA2_42db_9562_168389F0F066

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xB41956E1, 0x7CA2, 0x42db, {0x95, 0x62, 0x16, 0x83, 0x89, 0xF0, 0xF0, 0x66}}

// Guids
extern EFI_GUID gSkipTpmStartupGuid;
extern EFI_GUID gHandleTpmS3ResumeFailure;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
extern EFI_GUID gIntelFitPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
extern EFI_GUID gGpioLibUnlockHobGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gAmiChipsetPkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gAmiPostManagerProtocolGuid;

// PPIs
extern EFI_GUID gEfiPeiMasterBootModePpiGuid;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gAmiPeiEndOfMemDetectGuid;
extern EFI_GUID gEfiPeiBootInRecoveryModePpiGuid;
extern EFI_GUID gEndOfSiInitPpiGuid;
extern EFI_GUID gIntelFitPkgVerifyFailGuid;
extern EFI_GUID gIntelFitPkgVerifyFailFvMainGuid;
extern EFI_GUID gIntelFitPkgVerifyFailFvAreaGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_AmiPcdForceShutdownOnFailedRecovery  572U
#define _PCD_SIZE_AmiPcdForceShutdownOnFailedRecovery 1
#define _PCD_GET_MODE_SIZE_AmiPcdForceShutdownOnFailedRecovery  _PCD_SIZE_AmiPcdForceShutdownOnFailedRecovery 
#define _PCD_VALUE_AmiPcdForceShutdownOnFailedRecovery  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_AmiPcdForceShutdownOnFailedRecovery;
#define _PCD_GET_MODE_BOOL_AmiPcdForceShutdownOnFailedRecovery  _gPcd_FixedAtBuild_AmiPcdForceShutdownOnFailedRecovery
//#define _PCD_SET_MODE_BOOL_AmiPcdForceShutdownOnFailedRecovery  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdBtgHeapSize  303U
#define _PCD_GET_MODE_32_PcdBtgHeapSize  LibPcdGet32(_PCD_TOKEN_PcdBtgHeapSize)
#define _PCD_GET_MODE_SIZE_PcdBtgHeapSize  LibPcdGetSize(_PCD_TOKEN_PcdBtgHeapSize)
#define _PCD_SET_MODE_32_PcdBtgHeapSize(Value)  LibPcdSet32(_PCD_TOKEN_PcdBtgHeapSize, (Value))
#define _PCD_SET_MODE_32_S_PcdBtgHeapSize(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBtgHeapSize, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
BootGuardPeiEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
