/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_588e657b_4f8e_4f6f_befc_71eb632063bd
#define _AUTOGENH_588e657b_4f8e_4f6f_befc_71eb632063bd

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gPchPcieConfigGuid;
extern EFI_GUID gVtdConfigGuid;
extern EFI_GUID gPciImrHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gSiPolicyPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSiliconInitTempPciBusMax  982U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMax;
#define _PCD_GET_MODE_8_PcdSiliconInitTempPciBusMax  _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMax
//#define _PCD_SET_MODE_8_PcdSiliconInitTempPciBusMax  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitTempPciBusMax 18
#define _PCD_SIZE_PcdSiliconInitTempPciBusMax 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempPciBusMax _PCD_SIZE_PcdSiliconInitTempPciBusMax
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
