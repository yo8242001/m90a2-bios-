/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_99E953B2_C55E_42C6_8B00_75DAB34C9B6E
#define _AUTOGENH_99E953B2_C55E_42C6_8B00_75DAB34C9B6E

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gSiPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdTraceHubDebugLibMaster  869U
extern const UINT32 _gPcd_FixedAtBuild_PcdTraceHubDebugLibMaster;
#define _PCD_GET_MODE_32_PcdTraceHubDebugLibMaster  _gPcd_FixedAtBuild_PcdTraceHubDebugLibMaster
//#define _PCD_SET_MODE_32_PcdTraceHubDebugLibMaster  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTraceHubDebugLibMaster 0x48
#define _PCD_SIZE_PcdTraceHubDebugLibMaster 4
#define _PCD_GET_MODE_SIZE_PcdTraceHubDebugLibMaster _PCD_SIZE_PcdTraceHubDebugLibMaster
#define _PCD_TOKEN_PcdTraceHubDebugLibChannel  868U
extern const UINT32 _gPcd_FixedAtBuild_PcdTraceHubDebugLibChannel;
#define _PCD_GET_MODE_32_PcdTraceHubDebugLibChannel  _gPcd_FixedAtBuild_PcdTraceHubDebugLibChannel
//#define _PCD_SET_MODE_32_PcdTraceHubDebugLibChannel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTraceHubDebugLibChannel 0xE
#define _PCD_SIZE_PcdTraceHubDebugLibChannel 4
#define _PCD_GET_MODE_SIZE_PcdTraceHubDebugLibChannel _PCD_SIZE_PcdTraceHubDebugLibChannel


#ifdef __cplusplus
}
#endif

#endif
