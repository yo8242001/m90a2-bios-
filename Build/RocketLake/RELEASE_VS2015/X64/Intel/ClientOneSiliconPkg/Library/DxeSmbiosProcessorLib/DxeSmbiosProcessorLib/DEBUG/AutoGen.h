/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_5F59B483_73A4_4507_AC11_A1D26EFA187B
#define _AUTOGENH_5F59B483_73A4_4507_AC11_A1D26EFA187B

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gSmbiosProcessorInfoHobGuid;
extern EFI_GUID gSmbiosCacheInfoHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiSmbiosProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSmbiosDefaultSocketDesignation  856U
extern const UINT8 _gPcd_FixedAtBuild_PcdSmbiosDefaultSocketDesignation[];
#define _PCD_GET_MODE_PTR_PcdSmbiosDefaultSocketDesignation  _gPcd_FixedAtBuild_PcdSmbiosDefaultSocketDesignation
//#define _PCD_SET_MODE_PTR_PcdSmbiosDefaultSocketDesignation  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSmbiosDefaultSocketDesignation _gPcd_FixedAtBuild_PcdSmbiosDefaultSocketDesignation
#define _PCD_SIZE_PcdSmbiosDefaultSocketDesignation 5
#define _PCD_GET_MODE_SIZE_PcdSmbiosDefaultSocketDesignation _PCD_SIZE_PcdSmbiosDefaultSocketDesignation
#define _PCD_TOKEN_PcdSmbiosDefaultSerialNumber  855U
extern const UINT8 _gPcd_FixedAtBuild_PcdSmbiosDefaultSerialNumber[];
#define _PCD_GET_MODE_PTR_PcdSmbiosDefaultSerialNumber  _gPcd_FixedAtBuild_PcdSmbiosDefaultSerialNumber
//#define _PCD_SET_MODE_PTR_PcdSmbiosDefaultSerialNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSmbiosDefaultSerialNumber _gPcd_FixedAtBuild_PcdSmbiosDefaultSerialNumber
#define _PCD_SIZE_PcdSmbiosDefaultSerialNumber 23
#define _PCD_GET_MODE_SIZE_PcdSmbiosDefaultSerialNumber _PCD_SIZE_PcdSmbiosDefaultSerialNumber
#define _PCD_TOKEN_PcdSmbiosDefaultAssetTag  853U
extern const UINT8 _gPcd_FixedAtBuild_PcdSmbiosDefaultAssetTag[];
#define _PCD_GET_MODE_PTR_PcdSmbiosDefaultAssetTag  _gPcd_FixedAtBuild_PcdSmbiosDefaultAssetTag
//#define _PCD_SET_MODE_PTR_PcdSmbiosDefaultAssetTag  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSmbiosDefaultAssetTag _gPcd_FixedAtBuild_PcdSmbiosDefaultAssetTag
#define _PCD_SIZE_PcdSmbiosDefaultAssetTag 23
#define _PCD_GET_MODE_SIZE_PcdSmbiosDefaultAssetTag _PCD_SIZE_PcdSmbiosDefaultAssetTag
#define _PCD_TOKEN_PcdSmbiosDefaultPartNumber  854U
extern const UINT8 _gPcd_FixedAtBuild_PcdSmbiosDefaultPartNumber[];
#define _PCD_GET_MODE_PTR_PcdSmbiosDefaultPartNumber  _gPcd_FixedAtBuild_PcdSmbiosDefaultPartNumber
//#define _PCD_SET_MODE_PTR_PcdSmbiosDefaultPartNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSmbiosDefaultPartNumber _gPcd_FixedAtBuild_PcdSmbiosDefaultPartNumber
#define _PCD_SIZE_PcdSmbiosDefaultPartNumber 23
#define _PCD_GET_MODE_SIZE_PcdSmbiosDefaultPartNumber _PCD_SIZE_PcdSmbiosDefaultPartNumber


#ifdef __cplusplus
}
#endif

#endif
