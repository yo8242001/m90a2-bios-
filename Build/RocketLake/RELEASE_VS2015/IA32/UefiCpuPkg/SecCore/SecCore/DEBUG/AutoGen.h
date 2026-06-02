/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_1BA0062E_C779_4582_8566_336AE8F78F09
#define _AUTOGENH_1BA0062E_C779_4582_8566_336AE8F78F09

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x1BA0062E, 0xC779, 0x4582, {0x85, 0x66, 0x33, 0x6A, 0xE8, 0xF7, 0x8F, 0x09}}

// Guids
extern EFI_GUID gEfiFirmwarePerformanceGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gFspHeaderFileGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gMemoryConfigVariableGuid;
extern EFI_GUID gS3MemoryVariableGuid;
extern EFI_GUID gEfiAcpiVariableCompatiblityGuid;
extern EFI_GUID gIntelFsp2PkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiSecPlatformInformationPpiGuid;
extern EFI_GUID gEfiSecPlatformInformation2PpiGuid;
extern EFI_GUID gEfiTemporaryRamDonePpiGuid;
extern EFI_GUID gPeiSecPerformancePpiGuid;
extern EFI_GUID gEfiPeiCoreFvLocationPpiGuid;
extern EFI_GUID gRepublishSecPpiPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gWdtPpiGuid;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gTopOfTemporaryRamPpiGuid;
extern EFI_GUID gFspTempRamExitPpiGuid;
extern EFI_GUID gFsptUpdLocationPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdPeiTemporaryRamStackSize  1052U
#define _PCD_SIZE_PcdPeiTemporaryRamStackSize 4
#define _PCD_GET_MODE_SIZE_PcdPeiTemporaryRamStackSize  _PCD_SIZE_PcdPeiTemporaryRamStackSize 
#define _PCD_VALUE_PcdPeiTemporaryRamStackSize  0U
extern const  UINT32  _gPcd_FixedAtBuild_PcdPeiTemporaryRamStackSize;
#define _PCD_GET_MODE_32_PcdPeiTemporaryRamStackSize  _gPcd_FixedAtBuild_PcdPeiTemporaryRamStackSize
//#define _PCD_SET_MODE_32_PcdPeiTemporaryRamStackSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


#ifdef __cplusplus
}
#endif

#endif
