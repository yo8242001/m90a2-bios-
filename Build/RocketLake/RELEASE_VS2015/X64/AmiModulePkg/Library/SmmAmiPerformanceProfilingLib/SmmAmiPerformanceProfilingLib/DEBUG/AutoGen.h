/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_E1D842DF_8FA5_456c_B150_847B625AECF3
#define _AUTOGENH_E1D842DF_8FA5_456c_B150_847B625AECF3

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gAmiPerformanceProfilingGuid;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_AmiPcdPerformanceProfilingSupport  572U
extern const BOOLEAN _gPcd_FixedAtBuild_AmiPcdPerformanceProfilingSupport;
#define _PCD_GET_MODE_BOOL_AmiPcdPerformanceProfilingSupport  _gPcd_FixedAtBuild_AmiPcdPerformanceProfilingSupport
//#define _PCD_SET_MODE_BOOL_AmiPcdPerformanceProfilingSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD


#ifdef __cplusplus
}
#endif

#endif
