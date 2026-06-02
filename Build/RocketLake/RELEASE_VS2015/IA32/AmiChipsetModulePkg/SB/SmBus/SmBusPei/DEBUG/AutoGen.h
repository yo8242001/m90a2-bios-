/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_9EA28D33_0175_4788_BEA8_6950516030A5
#define _AUTOGENH_9EA28D33_0175_4788_BEA8_6950516030A5

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x9EA28D33, 0x0175, 0x4788, {0xBE, 0xA8, 0x69, 0x50, 0x51, 0x60, 0x30, 0xA5}}

// Guids
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;

// PPIs
extern EFI_GUID gEfiPeiSmbus2PpiGuid;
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

#define _PCD_TOKEN_PcdSmbusArpSupport  549U
#define _PCD_SIZE_PcdSmbusArpSupport 1
#define _PCD_GET_MODE_SIZE_PcdSmbusArpSupport  _PCD_SIZE_PcdSmbusArpSupport 
#define _PCD_VALUE_PcdSmbusArpSupport  0x0
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSmbusArpSupport;
#define _PCD_GET_MODE_BOOL_PcdSmbusArpSupport  _gPcd_FixedAtBuild_PcdSmbusArpSupport
//#define _PCD_SET_MODE_BOOL_PcdSmbusArpSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
SmBusPeiEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
