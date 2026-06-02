/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_B8249E78_E052_4fbf_A541_4AD1EB1F34E7
#define _AUTOGENH_B8249E78_E052_4fbf_A541_4AD1EB1F34E7

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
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
#define _PCD_TOKEN_PcdCpuTraceHubMtbBarSize  924U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarSize;
#define _PCD_GET_MODE_32_PcdCpuTraceHubMtbBarSize  _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarSize
//#define _PCD_SET_MODE_32_PcdCpuTraceHubMtbBarSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuTraceHubMtbBarSize 0x100000
#define _PCD_SIZE_PcdCpuTraceHubMtbBarSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubMtbBarSize _PCD_SIZE_PcdCpuTraceHubMtbBarSize
#define _PCD_TOKEN_PcdCpuTraceHubSwBarBase  927U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarBase;
#define _PCD_GET_MODE_32_PcdCpuTraceHubSwBarBase  _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarBase
//#define _PCD_SET_MODE_32_PcdCpuTraceHubSwBarBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuTraceHubSwBarBase 0xfc000000
#define _PCD_SIZE_PcdCpuTraceHubSwBarBase 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubSwBarBase _PCD_SIZE_PcdCpuTraceHubSwBarBase
#define _PCD_TOKEN_PcdCpuTraceHubSwBarSize  928U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarSize;
#define _PCD_GET_MODE_32_PcdCpuTraceHubSwBarSize  _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarSize
//#define _PCD_SET_MODE_32_PcdCpuTraceHubSwBarSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuTraceHubSwBarSize 0x800000
#define _PCD_SIZE_PcdCpuTraceHubSwBarSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubSwBarSize _PCD_SIZE_PcdCpuTraceHubSwBarSize
#define _PCD_TOKEN_PcdCpuTraceHubRtitBarBase  925U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubRtitBarBase;
#define _PCD_GET_MODE_32_PcdCpuTraceHubRtitBarBase  _gPcd_FixedAtBuild_PcdCpuTraceHubRtitBarBase
//#define _PCD_SET_MODE_32_PcdCpuTraceHubRtitBarBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuTraceHubRtitBarBase 0xfacfc000
#define _PCD_SIZE_PcdCpuTraceHubRtitBarBase 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubRtitBarBase _PCD_SIZE_PcdCpuTraceHubRtitBarBase
#define _PCD_TOKEN_PcdCpuTraceHubRtitBarSize  926U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubRtitBarSize;
#define _PCD_GET_MODE_32_PcdCpuTraceHubRtitBarSize  _gPcd_FixedAtBuild_PcdCpuTraceHubRtitBarSize
//#define _PCD_SET_MODE_32_PcdCpuTraceHubRtitBarSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuTraceHubRtitBarSize 0x4000
#define _PCD_SIZE_PcdCpuTraceHubRtitBarSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubRtitBarSize _PCD_SIZE_PcdCpuTraceHubRtitBarSize
#define _PCD_TOKEN_PcdCpuTraceHubFwBarBase  921U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubFwBarBase;
#define _PCD_GET_MODE_32_PcdCpuTraceHubFwBarBase  _gPcd_FixedAtBuild_PcdCpuTraceHubFwBarBase
//#define _PCD_SET_MODE_32_PcdCpuTraceHubFwBarBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuTraceHubFwBarBase 0xfae00000
#define _PCD_SIZE_PcdCpuTraceHubFwBarBase 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubFwBarBase _PCD_SIZE_PcdCpuTraceHubFwBarBase
#define _PCD_TOKEN_PcdCpuTraceHubFwBarSize  922U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubFwBarSize;
#define _PCD_GET_MODE_32_PcdCpuTraceHubFwBarSize  _gPcd_FixedAtBuild_PcdCpuTraceHubFwBarSize
//#define _PCD_SET_MODE_32_PcdCpuTraceHubFwBarSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuTraceHubFwBarSize 0x200000
#define _PCD_SIZE_PcdCpuTraceHubFwBarSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubFwBarSize _PCD_SIZE_PcdCpuTraceHubFwBarSize


#ifdef __cplusplus
}
#endif

#endif
