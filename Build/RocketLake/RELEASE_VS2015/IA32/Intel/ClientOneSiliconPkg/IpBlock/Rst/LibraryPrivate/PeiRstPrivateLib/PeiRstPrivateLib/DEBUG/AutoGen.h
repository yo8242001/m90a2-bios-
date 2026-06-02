/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_FD2B63E7_FBBF_4D77_8A52_6702112EFDC1
#define _AUTOGENH_FD2B63E7_FBBF_4D77_8A52_6702112EFDC1

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gPchPcieStorageDetectHobGuid;
extern EFI_GUID gPchRstHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSiliconInitTempMemBaseAddr  980U
extern const UINT32 _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr;
#define _PCD_GET_MODE_32_PcdSiliconInitTempMemBaseAddr  _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr
//#define _PCD_SET_MODE_32_PcdSiliconInitTempMemBaseAddr  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitTempMemBaseAddr 0xFE600000
#define _PCD_SIZE_PcdSiliconInitTempMemBaseAddr 4
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempMemBaseAddr _PCD_SIZE_PcdSiliconInitTempMemBaseAddr
#define _PCD_TOKEN_PcdSiliconInitTempPciBusMin  983U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMin;
#define _PCD_GET_MODE_8_PcdSiliconInitTempPciBusMin  _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMin
//#define _PCD_SET_MODE_8_PcdSiliconInitTempPciBusMin  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitTempPciBusMin 10
#define _PCD_SIZE_PcdSiliconInitTempPciBusMin 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempPciBusMin _PCD_SIZE_PcdSiliconInitTempPciBusMin
#define _PCD_TOKEN_PcdSiliconInitTempPciBusMax  982U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMax;
#define _PCD_GET_MODE_8_PcdSiliconInitTempPciBusMax  _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMax
//#define _PCD_SET_MODE_8_PcdSiliconInitTempPciBusMax  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitTempPciBusMax 18
#define _PCD_SIZE_PcdSiliconInitTempPciBusMax 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempPciBusMax _PCD_SIZE_PcdSiliconInitTempPciBusMax


#ifdef __cplusplus
}
#endif

#endif
