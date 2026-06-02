/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_62F55986_1E2E_4964_AF44_8974F5E21FCC
#define _AUTOGENH_62F55986_1E2E_4964_AF44_8974F5E21FCC

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gOutOfBandGuid;
extern GUID gSiPkgTokenSpaceGuid;

// Protocols
extern GUID gAmtWrapperProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdAmtEnable  804U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdAmtEnable;
#define _PCD_GET_MODE_BOOL_PcdAmtEnable  _gPcd_FixedAtBuild_PcdAmtEnable
//#define _PCD_SET_MODE_BOOL_PcdAmtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdAmtEnable 1
#define _PCD_SIZE_PcdAmtEnable 1
#define _PCD_GET_MODE_SIZE_PcdAmtEnable _PCD_SIZE_PcdAmtEnable


#ifdef __cplusplus
}
#endif

#endif
