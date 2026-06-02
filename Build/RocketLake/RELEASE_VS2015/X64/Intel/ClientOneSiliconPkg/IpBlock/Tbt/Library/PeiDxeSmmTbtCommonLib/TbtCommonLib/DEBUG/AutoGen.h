/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_5F03614E_CB56_40B1_9989_A09E25BBA294
#define _AUTOGENH_5F03614E_CB56_40B1_9989_A09E25BBA294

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
#define _PCD_TOKEN_PcdITbtEnable  826U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdITbtEnable;
#define _PCD_GET_MODE_BOOL_PcdITbtEnable  _gPcd_FixedAtBuild_PcdITbtEnable
//#define _PCD_SET_MODE_BOOL_PcdITbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdITbtEnable 0
#define _PCD_SIZE_PcdITbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdITbtEnable _PCD_SIZE_PcdITbtEnable
#define _PCD_TOKEN_PcdITbtToPcieRegister  827U
extern const UINT8 _gPcd_FixedAtBuild_PcdITbtToPcieRegister;
#define _PCD_GET_MODE_8_PcdITbtToPcieRegister  _gPcd_FixedAtBuild_PcdITbtToPcieRegister
//#define _PCD_SET_MODE_8_PcdITbtToPcieRegister  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdITbtToPcieRegister 0xEC
#define _PCD_SIZE_PcdITbtToPcieRegister 1
#define _PCD_GET_MODE_SIZE_PcdITbtToPcieRegister _PCD_SIZE_PcdITbtToPcieRegister


#ifdef __cplusplus
}
#endif

#endif
