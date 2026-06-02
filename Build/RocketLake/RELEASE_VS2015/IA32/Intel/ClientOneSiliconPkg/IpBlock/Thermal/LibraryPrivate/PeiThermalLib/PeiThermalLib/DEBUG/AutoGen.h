/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_44279AF9_77F3_4770_9952_CAFF9C60B15B
#define _AUTOGENH_44279AF9_77F3_4770_9952_CAFF9C60B15B

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gThermalConfigGuid;
extern GUID gSiPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdTmeLibSupported  1007U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdTmeLibSupported;
#define _PCD_GET_MODE_BOOL_PcdTmeLibSupported  _gPcd_FixedAtBuild_PcdTmeLibSupported
//#define _PCD_SET_MODE_BOOL_PcdTmeLibSupported  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTmeLibSupported 0
#define _PCD_SIZE_PcdTmeLibSupported 1
#define _PCD_GET_MODE_SIZE_PcdTmeLibSupported _PCD_SIZE_PcdTmeLibSupported


#ifdef __cplusplus
}
#endif

#endif
