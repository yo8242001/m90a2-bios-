/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_B235C6D1_9B3E_49DC_9028_50FCF751E54E
#define _AUTOGENH_B235C6D1_9B3E_49DC_9028_50FCF751E54E

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xB235C6D1, 0x9B3E, 0x49DC, {0x90, 0x28, 0x50, 0xFC, 0xF7, 0x51, 0xE5, 0x4E}}

// Guids
extern GUID gSiPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdCpuTraceHubMtbBarBase  813U
#define _PCD_SIZE_PcdCpuTraceHubMtbBarBase 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubMtbBarBase  _PCD_SIZE_PcdCpuTraceHubMtbBarBase 
#define _PCD_VALUE_PcdCpuTraceHubMtbBarBase  0xfad00000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarBase;
#define _PCD_GET_MODE_32_PcdCpuTraceHubMtbBarBase  _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarBase
//#define _PCD_SET_MODE_32_PcdCpuTraceHubMtbBarBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuTraceHubMtbBarSize  814U
#define _PCD_SIZE_PcdCpuTraceHubMtbBarSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubMtbBarSize  _PCD_SIZE_PcdCpuTraceHubMtbBarSize 
#define _PCD_VALUE_PcdCpuTraceHubMtbBarSize  0x100000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarSize;
#define _PCD_GET_MODE_32_PcdCpuTraceHubMtbBarSize  _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarSize
//#define _PCD_SET_MODE_32_PcdCpuTraceHubMtbBarSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuTraceHubSwBarBase  815U
#define _PCD_SIZE_PcdCpuTraceHubSwBarBase 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubSwBarBase  _PCD_SIZE_PcdCpuTraceHubSwBarBase 
#define _PCD_VALUE_PcdCpuTraceHubSwBarBase  0xfc000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarBase;
#define _PCD_GET_MODE_32_PcdCpuTraceHubSwBarBase  _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarBase
//#define _PCD_SET_MODE_32_PcdCpuTraceHubSwBarBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuTraceHubSwBarSize  816U
#define _PCD_SIZE_PcdCpuTraceHubSwBarSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubSwBarSize  _PCD_SIZE_PcdCpuTraceHubSwBarSize 
#define _PCD_VALUE_PcdCpuTraceHubSwBarSize  0x800000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarSize;
#define _PCD_GET_MODE_32_PcdCpuTraceHubSwBarSize  _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarSize
//#define _PCD_SET_MODE_32_PcdCpuTraceHubSwBarSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD


#ifdef __cplusplus
}
#endif

#endif
