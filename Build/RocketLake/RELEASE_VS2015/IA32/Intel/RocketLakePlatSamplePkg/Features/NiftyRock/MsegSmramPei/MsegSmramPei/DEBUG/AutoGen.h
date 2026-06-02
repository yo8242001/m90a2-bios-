/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_D2ABC888_AE13_4e3b_BCEE_5DE368FA4E72
#define _AUTOGENH_D2ABC888_AE13_4e3b_BCEE_5DE368FA4E72

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xD2ABC888, 0xAE13, 0x4e3b, {0xBC, 0xEE, 0x5D, 0xE3, 0x68, 0xFA, 0x4E, 0x72}}

// Guids
extern EFI_GUID gEfiSmmSmramMemoryGuid;
extern EFI_GUID gMsegSmramGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;

// PPIs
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

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdCpuMsegSize  1034U
#define _PCD_SIZE_PcdCpuMsegSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuMsegSize  _PCD_SIZE_PcdCpuMsegSize 
#define _PCD_VALUE_PcdCpuMsegSize  0xFA000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuMsegSize;
#define _PCD_GET_MODE_32_PcdCpuMsegSize  _gPcd_FixedAtBuild_PcdCpuMsegSize
//#define _PCD_SET_MODE_32_PcdCpuMsegSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
MsegSmramHobEntry (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
