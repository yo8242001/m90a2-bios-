/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_72C99D7E_686B_4f5a_9EEC_6CB97BAF9B43
#define _AUTOGENH_72C99D7E_686B_4f5a_9EEC_6CB97BAF9B43

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gIntelSiliconPkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid  5U
#define _PCD_GET_MODE_PTR_PcdIntelGraphicsVBiosFileGuid  LibPcdGetPtr(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid)
#define _PCD_GET_MODE_SIZE_PcdIntelGraphicsVBiosFileGuid  LibPcdGetSize(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid)
#define _PCD_SET_MODE_PTR_PcdIntelGraphicsVBiosFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdIntelGraphicsVBiosFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_TOKEN_PcdIntelGraphicsVbtFileGuid  306U
#define _PCD_GET_MODE_PTR_PcdIntelGraphicsVbtFileGuid  LibPcdGetPtr(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid)
#define _PCD_GET_MODE_SIZE_PcdIntelGraphicsVbtFileGuid  LibPcdGetSize(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid)
#define _PCD_SET_MODE_PTR_PcdIntelGraphicsVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdIntelGraphicsVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_TOKEN_PcdCmlVbtFileGuid  318U
#define _PCD_GET_MODE_PTR_PcdCmlVbtFileGuid  LibPcdGetPtr(_PCD_TOKEN_PcdCmlVbtFileGuid)
#define _PCD_GET_MODE_SIZE_PcdCmlVbtFileGuid  LibPcdGetSize(_PCD_TOKEN_PcdCmlVbtFileGuid)
#define _PCD_SET_MODE_PTR_PcdCmlVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdCmlVbtFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdCmlVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdCmlVbtFileGuid, (SizeOfBuffer), (Buffer))


#ifdef __cplusplus
}
#endif

#endif
