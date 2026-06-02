/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_5EB8CC9C_1D16_4b7b_BED1_AD76DE748033
#define _AUTOGENH_5EB8CC9C_1D16_4b7b_BED1_AD76DE748033

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gCpuTraceHubPreMemConfigGuid;
extern EFI_GUID gPchTraceHubPreMemConfigGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gTraceHubDataHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdCpuTraceHubMtbBarBase  923U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarBase;
#define _PCD_GET_MODE_32_PcdCpuTraceHubMtbBarBase  _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarBase
//#define _PCD_SET_MODE_32_PcdCpuTraceHubMtbBarBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuTraceHubMtbBarBase 0xfad00000
#define _PCD_SIZE_PcdCpuTraceHubMtbBarBase 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubMtbBarBase _PCD_SIZE_PcdCpuTraceHubMtbBarBase


#ifdef __cplusplus
}
#endif

#endif
