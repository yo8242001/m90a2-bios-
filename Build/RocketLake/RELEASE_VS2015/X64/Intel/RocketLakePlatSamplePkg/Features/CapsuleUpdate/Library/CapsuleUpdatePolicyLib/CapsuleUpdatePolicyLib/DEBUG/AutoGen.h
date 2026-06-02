/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_93FAE102_694E_45CD_A5EE_4294E18D8EA6
#define _AUTOGENH_93FAE102_694E_45CD_A5EE_4294E18D8EA6

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gSetupVariableGuid;
extern GUID gPlatformModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdLowBatteryCheck  769U
extern const UINT8 _gPcd_FixedAtBuild_PcdLowBatteryCheck;
#define _PCD_GET_MODE_8_PcdLowBatteryCheck  _gPcd_FixedAtBuild_PcdLowBatteryCheck
//#define _PCD_SET_MODE_8_PcdLowBatteryCheck  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdLowBatteryCheck 25
#define _PCD_SIZE_PcdLowBatteryCheck 1
#define _PCD_GET_MODE_SIZE_PcdLowBatteryCheck _PCD_SIZE_PcdLowBatteryCheck


#ifdef __cplusplus
}
#endif

#endif
