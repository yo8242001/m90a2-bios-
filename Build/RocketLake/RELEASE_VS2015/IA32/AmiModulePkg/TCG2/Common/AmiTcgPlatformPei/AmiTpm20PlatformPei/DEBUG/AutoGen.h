/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_0D8039FF_49E9_4cc9_A806_BB7C31B0BCB0
#define _AUTOGENH_0D8039FF_49E9_4cc9_A806_BB7C31B0BCB0

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x0D8039FF, 0x49E9, 0x4cc9, {0xA8, 0x06, 0xBB, 0x7C, 0x31, 0xB0, 0xBC, 0xB0}}

// Guids
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gSkipTpmStartupGuid;
extern EFI_GUID gTpm20HobGuid;
extern EFI_GUID amiFVhoblistguid;
extern EFI_GUID gHandleTpmS3ResumeFailure;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gMeDataHobGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gAmiRomLayoutFfsFileGuid;
extern EFI_GUID gAmiRomLayoutGuid;
extern EFI_GUID gMeSetupVariableGuid;

// PPIs
extern EFI_GUID gAmiTreePpiGuid;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gAmiHashLogExtendExGuid;
extern EFI_GUID gTcgPeiPolicyGuid;
extern EFI_GUID AmiPeiHashInterfaceProtocolGuid;
extern EFI_GUID gEfiPeiReset2PpiGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
AmiTpm20PlatformPeiEntry (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
