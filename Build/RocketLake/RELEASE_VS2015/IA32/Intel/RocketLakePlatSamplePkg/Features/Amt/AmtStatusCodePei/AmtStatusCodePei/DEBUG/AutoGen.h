/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_A6AEF1F6_F25A_4082_AF39_2229BCF5A6E1
#define _AUTOGENH_A6AEF1F6_F25A_4082_AF39_2229BCF5A6E1

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xA6AEF1F6, 0xF25A, 0x4082, {0xAF, 0x39, 0x22, 0x29, 0xBC, 0xF5, 0xA6, 0xE1}}

// Guids
extern EFI_GUID gAmtPetQueueHobGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gMeEopDoneHobGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gMeDidSentHobGuid;
extern EFI_GUID gAmtForcePushPetPolicyGuid;
extern EFI_GUID gAmtForcePushPetHobGuid;
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gAmtPeiConfigGuid;
extern EFI_GUID gAmtMebxDataGuid;

// PPIs
extern EFI_GUID gEfiPeiRscHandlerPpiGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gHeciPpiGuid;
extern EFI_GUID gEdkiiPlatformSpecificResetHandlerPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
AmtStatusInit (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
