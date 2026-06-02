/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_a3a209d9_2de3_403b_9c6c_db3cdc5ecfcd
#define _AUTOGENH_a3a209d9_2de3_403b_9c6c_db3cdc5ecfcd

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xa3a209d9, 0x2de3, 0x403b, {0x9c, 0x6c, 0xdb, 0x3c, 0xdc, 0x5e, 0xcf, 0xcd}}

// Guids
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gLenovoPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;

// PPIs
extern EFI_GUID gHeciPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdForceTseMode  308U
#define _PCD_GET_MODE_BOOL_PcdForceTseMode  LibPcdGetBool(_PCD_TOKEN_PcdForceTseMode)
#define _PCD_GET_MODE_SIZE_PcdForceTseMode  LibPcdGetSize(_PCD_TOKEN_PcdForceTseMode)
#define _PCD_SET_MODE_BOOL_PcdForceTseMode(Value)  LibPcdSetBool(_PCD_TOKEN_PcdForceTseMode, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdForceTseMode(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdForceTseMode, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
LnvSolPeiInit (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
