/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_68992CB0_A3A5_4f73_9370_93A3559F84C8
#define _AUTOGENH_68992CB0_A3A5_4f73_9370_93A3559F84C8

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
#define _PCD_TOKEN_PcdCpuPcieEnable  808U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCpuPcieEnable;
#define _PCD_GET_MODE_BOOL_PcdCpuPcieEnable  _gPcd_FixedAtBuild_PcdCpuPcieEnable
//#define _PCD_SET_MODE_BOOL_PcdCpuPcieEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuPcieEnable 1
#define _PCD_SIZE_PcdCpuPcieEnable 1
#define _PCD_GET_MODE_SIZE_PcdCpuPcieEnable _PCD_SIZE_PcdCpuPcieEnable


#ifdef __cplusplus
}
#endif

#endif
