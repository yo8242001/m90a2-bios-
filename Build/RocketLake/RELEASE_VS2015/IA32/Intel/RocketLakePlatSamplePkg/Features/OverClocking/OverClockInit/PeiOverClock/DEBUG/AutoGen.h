/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_BD87C542_9CFF_4D4A_A890_02B6AF986F34
#define _AUTOGENH_BD87C542_9CFF_4D4A_A890_02B6AF986F34

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xBD87C542, 0x9CFF, 0x4D4A, {0xA8, 0x90, 0x02, 0xB6, 0xAF, 0x98, 0x6F, 0x34}}

// Guids
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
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

// PPIs
extern EFI_GUID gEfiPeiSmbus2PpiGuid;
extern EFI_GUID gWdtPpiGuid;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gPeiOverClockPpiGuid;
extern EFI_GUID gHeciPpiGuid;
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
extern EFI_GUID gEdkiiPlatformSpecificResetHandlerPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSmbusBaseAddress  993U
#define _PCD_SIZE_PcdSmbusBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdSmbusBaseAddress  _PCD_SIZE_PcdSmbusBaseAddress 
#define _PCD_VALUE_PcdSmbusBaseAddress  0xEFA0U
extern const  UINT16  _gPcd_FixedAtBuild_PcdSmbusBaseAddress;
#define _PCD_GET_MODE_16_PcdSmbusBaseAddress  _gPcd_FixedAtBuild_PcdSmbusBaseAddress
//#define _PCD_SET_MODE_16_PcdSmbusBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
PeiOverClockEntry (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
