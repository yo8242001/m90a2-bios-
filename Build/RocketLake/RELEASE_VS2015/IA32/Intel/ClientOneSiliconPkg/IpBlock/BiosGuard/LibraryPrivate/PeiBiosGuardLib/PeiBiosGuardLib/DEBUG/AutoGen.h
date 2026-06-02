/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_BBE5B085_6924_4B2C_9410_A6FB38C62F88
#define _AUTOGENH_BBE5B085_6924_4B2C_9410_A6FB38C62F88

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gBiosGuardConfigGuid;
extern EFI_GUID gIntelSmbiosDataHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gSiPreMemPolicyPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSoftwareGuardEnable  996U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSoftwareGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdSoftwareGuardEnable  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdSoftwareGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSoftwareGuardEnable 0
#define _PCD_SIZE_PcdSoftwareGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdSoftwareGuardEnable _PCD_SIZE_PcdSoftwareGuardEnable
#define _PCD_TOKEN_PcdFviSmbiosType  938U
extern const UINT8 _gPcd_FixedAtBuild_PcdFviSmbiosType;
#define _PCD_GET_MODE_8_PcdFviSmbiosType  _gPcd_FixedAtBuild_PcdFviSmbiosType
//#define _PCD_SET_MODE_8_PcdFviSmbiosType  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFviSmbiosType 0xDD
#define _PCD_SIZE_PcdFviSmbiosType 1
#define _PCD_GET_MODE_SIZE_PcdFviSmbiosType _PCD_SIZE_PcdFviSmbiosType


#ifdef __cplusplus
}
#endif

#endif
