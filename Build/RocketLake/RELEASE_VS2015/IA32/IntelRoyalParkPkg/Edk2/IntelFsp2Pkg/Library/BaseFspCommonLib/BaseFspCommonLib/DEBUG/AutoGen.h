/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_38BE57E8_902C_485A_AB5E_D5AEC613194D
#define _AUTOGENH_38BE57E8_902C_485A_AB5E_D5AEC613194D

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gIntelFsp2PkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdGlobalDataPointerAddress  774U
extern const UINT32 _gPcd_FixedAtBuild_PcdGlobalDataPointerAddress;
#define _PCD_GET_MODE_32_PcdGlobalDataPointerAddress  _gPcd_FixedAtBuild_PcdGlobalDataPointerAddress
//#define _PCD_SET_MODE_32_PcdGlobalDataPointerAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdGlobalDataPointerAddress 0xFED00148
#define _PCD_SIZE_PcdGlobalDataPointerAddress 4
#define _PCD_GET_MODE_SIZE_PcdGlobalDataPointerAddress _PCD_SIZE_PcdGlobalDataPointerAddress


#ifdef __cplusplus
}
#endif

#endif
