/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_5A7840B6_6106_455B_AD98_55A777A67CBF
#define _AUTOGENH_5A7840B6_6106_455B_AD98_55A777A67CBF

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gHybridStorageConfigGuid;
extern EFI_GUID gHybridStorageHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSiliconInitTempPciBusMin  983U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMin;
#define _PCD_GET_MODE_8_PcdSiliconInitTempPciBusMin  _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMin
//#define _PCD_SET_MODE_8_PcdSiliconInitTempPciBusMin  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitTempPciBusMin 10
#define _PCD_SIZE_PcdSiliconInitTempPciBusMin 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempPciBusMin _PCD_SIZE_PcdSiliconInitTempPciBusMin
#define _PCD_TOKEN_PcdHybridStorageSupport  941U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdHybridStorageSupport;
#define _PCD_GET_MODE_BOOL_PcdHybridStorageSupport  _gPcd_FixedAtBuild_PcdHybridStorageSupport
//#define _PCD_SET_MODE_BOOL_PcdHybridStorageSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdHybridStorageSupport 1
#define _PCD_SIZE_PcdHybridStorageSupport 1
#define _PCD_GET_MODE_SIZE_PcdHybridStorageSupport _PCD_SIZE_PcdHybridStorageSupport


#ifdef __cplusplus
}
#endif

#endif
