/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_9B3F28D5_10A6_46c8_BA72_BD40B847A71A
#define _AUTOGENH_9B3F28D5_10A6_46c8_BA72_BD40B847A71A

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x9B3F28D5, 0x10A6, 0x46c8, {0xBA, 0x72, 0xBD, 0x40, 0xB8, 0x47, 0xA7, 0x1A}}

// Guids
extern EFI_GUID gAmiTcmSignalguid;
extern EFI_GUID gAmiLegacyTpmguid;
extern EFI_GUID gEfiTcgMpDriverHobGuid;
extern EFI_GUID gEfiPeiTcgLogHobGuid;
extern EFI_GUID gEfiTcgWakeEventDataHobGuid;
extern EFI_GUID AmiMemoryPresentFunctionOverrideGuid;
extern EFI_GUID AmiSetPhysicalPresenceGuid;
extern EFI_GUID AmiVerifyTcgVariablesGuid;
extern EFI_GUID amiFVhoblistguid;
extern EFI_GUID gMpTpmFileGuid;
extern EFI_GUID gMpTcmFileGuid;
extern EFI_GUID ExtendedDataGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gSkipTpmStartupGuid;
extern EFI_GUID AmiPeiTcmInterfaceGuid;
extern EFI_GUID gAmiRomLayoutFfsFileGuid;
extern EFI_GUID gAmiRomLayoutGuid;
extern EFI_GUID gEdkiiFpdtExtendedFirmwarePerformanceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gAmiTcgPlatformPpiAfterMem;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gAmiTcgPlatformPpiBeforeMem;
extern EFI_GUID gTcgPeiPolicyGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gPeiTcgPpiGuid;
extern EFI_GUID gPeiTpmPpiGuid;
extern EFI_GUID gPeiTcmPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
AmiTcgPlatformPEI_EntryAfterMem (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
