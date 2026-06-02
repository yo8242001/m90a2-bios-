/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_91DA89B7_6CB5_4471_A1D1_29B49261323E
#define _AUTOGENH_91DA89B7_6CB5_4471_A1D1_29B49261323E

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gAmiModulePkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_AmiPcdPcieProgrammingSupport  571U
extern const BOOLEAN _gPcd_FixedAtBuild_AmiPcdPcieProgrammingSupport;
#define _PCD_GET_MODE_BOOL_AmiPcdPcieProgrammingSupport  _gPcd_FixedAtBuild_AmiPcdPcieProgrammingSupport
//#define _PCD_SET_MODE_BOOL_AmiPcdPcieProgrammingSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdPcieProgrammingSupport 1
#define _PCD_SIZE_AmiPcdPcieProgrammingSupport 1
#define _PCD_GET_MODE_SIZE_AmiPcdPcieProgrammingSupport _PCD_SIZE_AmiPcdPcieProgrammingSupport


#ifdef __cplusplus
}
#endif

#endif
