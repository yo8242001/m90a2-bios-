/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_6C00DEFD_E633_48B3_9836_0A92A4F334A4
#define _AUTOGENH_6C00DEFD_E633_48B3_9836_0A92A4F334A4

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gSiPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdAbove4GBMmioBase  903U
extern const UINT64 _gPcd_FixedAtBuild_PcdAbove4GBMmioBase;
#define _PCD_GET_MODE_64_PcdAbove4GBMmioBase  _gPcd_FixedAtBuild_PcdAbove4GBMmioBase
//#define _PCD_SET_MODE_64_PcdAbove4GBMmioBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdAbove4GBMmioBase 0x0000004000000000
#define _PCD_SIZE_PcdAbove4GBMmioBase 8
#define _PCD_GET_MODE_SIZE_PcdAbove4GBMmioBase _PCD_SIZE_PcdAbove4GBMmioBase
#define _PCD_TOKEN_PcdAbove4GBMmioSize  904U
extern const UINT64 _gPcd_FixedAtBuild_PcdAbove4GBMmioSize;
#define _PCD_GET_MODE_64_PcdAbove4GBMmioSize  _gPcd_FixedAtBuild_PcdAbove4GBMmioSize
//#define _PCD_SET_MODE_64_PcdAbove4GBMmioSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdAbove4GBMmioSize 0x0000004000000000
#define _PCD_SIZE_PcdAbove4GBMmioSize 8
#define _PCD_GET_MODE_SIZE_PcdAbove4GBMmioSize _PCD_SIZE_PcdAbove4GBMmioSize


#ifdef __cplusplus
}
#endif

#endif
