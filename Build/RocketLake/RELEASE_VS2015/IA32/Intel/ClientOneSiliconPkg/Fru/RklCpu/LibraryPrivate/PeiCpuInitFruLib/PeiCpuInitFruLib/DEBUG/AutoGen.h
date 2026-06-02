/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_992F5DFA_28ED_46B1_AE55_31AA4F33EE11
#define _AUTOGENH_992F5DFA_28ED_46B1_AE55_31AA4F33EE11

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gSiPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdResiliencyEnable  957U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdResiliencyEnable;
#define _PCD_GET_MODE_BOOL_PcdResiliencyEnable  _gPcd_FixedAtBuild_PcdResiliencyEnable
//#define _PCD_SET_MODE_BOOL_PcdResiliencyEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdResiliencyEnable 0
#define _PCD_SIZE_PcdResiliencyEnable 1
#define _PCD_GET_MODE_SIZE_PcdResiliencyEnable _PCD_SIZE_PcdResiliencyEnable


#ifdef __cplusplus
}
#endif

#endif
