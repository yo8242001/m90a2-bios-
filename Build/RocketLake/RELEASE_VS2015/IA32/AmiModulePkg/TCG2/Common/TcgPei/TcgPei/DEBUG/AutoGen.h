/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_34989D8E_930A_4a95_AB04_2E6CFDFF6631
#define _AUTOGENH_34989D8E_930A_4a95_AB04_2E6CFDFF6631

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x34989D8E, 0x930A, 0x4a95, {0xAB, 0x04, 0x2E, 0x6C, 0xFD, 0xFF, 0x66, 0x31}}

// Guids
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID AmiTcgResetVarHobGuid;
extern EFI_GUID gAmiLegacyTpmguid;
extern EFI_GUID gEfiTcgMpDriverHobGuid;
extern EFI_GUID gEfiTcgMADriverHobGuid;
extern EFI_GUID gEfiPeiTcgLogHobGuid;
extern EFI_GUID gAmiTcmSignalguid;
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
extern EFI_GUID gMeDataHobGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gSkipTpmStartupGuid;
extern EFI_GUID AmiPeiTcmInterfaceGuid;

// PPIs
extern EFI_GUID gPeiTcgPpiGuid;
extern EFI_GUID gPeiTpmPpiGuid;
extern EFI_GUID gAmiPlatformSecurityChipGuid;
extern EFI_GUID gTcgPeiPolicyGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gPeiTcmPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
CommonTcgPeiEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
