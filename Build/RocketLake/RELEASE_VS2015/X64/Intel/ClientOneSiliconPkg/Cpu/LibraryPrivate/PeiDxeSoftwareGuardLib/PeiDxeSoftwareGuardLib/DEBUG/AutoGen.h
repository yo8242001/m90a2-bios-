/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_5F0201A6_1915_4DB1_A614_82A13A5CF7D9
#define _AUTOGENH_5F0201A6_1915_4DB1_A614_82A13A5CF7D9

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gTxtInfoHobGuid;
extern GUID gCpuSgxConfigGuid;
extern GUID gCpuSecurityPreMemConfigGuid;
extern GUID gCpuTxtPreMemConfigGuid;
extern GUID gSiPkgTokenSpaceGuid;

// PPIs
extern GUID gSiPolicyPpiGuid;
extern GUID gSiPreMemPolicyPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSoftwareGuardEnable  860U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSoftwareGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdSoftwareGuardEnable  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdSoftwareGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSoftwareGuardEnable 0
#define _PCD_SIZE_PcdSoftwareGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdSoftwareGuardEnable _PCD_SIZE_PcdSoftwareGuardEnable


#ifdef __cplusplus
}
#endif

#endif
