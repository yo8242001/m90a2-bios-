/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_5be741de_bdd5_4317_89d0_4d72a334619c
#define _AUTOGENH_5be741de_bdd5_4317_89d0_4d72a334619c

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gIntelSiliconPkgTokenSpaceGuid;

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


#ifdef __cplusplus
}
#endif

#endif
