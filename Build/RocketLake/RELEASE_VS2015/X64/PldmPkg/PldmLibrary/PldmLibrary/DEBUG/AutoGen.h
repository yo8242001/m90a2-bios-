/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_00000000_0000_0000_0000_000000000000
#define _AUTOGENH_00000000_0000_0000_0000_000000000000

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gAmiTseSetupEnterGuid;
extern GUID gEfiPldmTokenGuid;
extern GUID gEfiGlobalVariableGuid;

// Protocols
extern GUID gEfiHiiDatabaseProtocolGuid;
extern GUID gEfiHiiConfigRoutingProtocolGuid;
extern GUID gEfiFirmwareVolumeBlockProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdPldmDonotLoadPasswordForDefaults  712U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdPldmDonotLoadPasswordForDefaults;
#define _PCD_GET_MODE_BOOL_PcdPldmDonotLoadPasswordForDefaults  _gPcd_FixedAtBuild_PcdPldmDonotLoadPasswordForDefaults
//#define _PCD_SET_MODE_BOOL_PcdPldmDonotLoadPasswordForDefaults  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPldmDonotLoadPasswordForDefaults 1
#define _PCD_SIZE_PcdPldmDonotLoadPasswordForDefaults 1
#define _PCD_GET_MODE_SIZE_PcdPldmDonotLoadPasswordForDefaults _PCD_SIZE_PcdPldmDonotLoadPasswordForDefaults
#define _PCD_TOKEN_PcdDoSystemResetForPldm  709U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdDoSystemResetForPldm;
#define _PCD_GET_MODE_BOOL_PcdDoSystemResetForPldm  _gPcd_FixedAtBuild_PcdDoSystemResetForPldm
//#define _PCD_SET_MODE_BOOL_PcdDoSystemResetForPldm  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdDoSystemResetForPldm 0
#define _PCD_SIZE_PcdDoSystemResetForPldm 1
#define _PCD_GET_MODE_SIZE_PcdDoSystemResetForPldm _PCD_SIZE_PcdDoSystemResetForPldm
#define _PCD_TOKEN_PcdBootOrderPreserveSupport  707U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdBootOrderPreserveSupport;
#define _PCD_GET_MODE_BOOL_PcdBootOrderPreserveSupport  _gPcd_FixedAtBuild_PcdBootOrderPreserveSupport
//#define _PCD_SET_MODE_BOOL_PcdBootOrderPreserveSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdBootOrderPreserveSupport 0
#define _PCD_SIZE_PcdBootOrderPreserveSupport 1
#define _PCD_GET_MODE_SIZE_PcdBootOrderPreserveSupport _PCD_SIZE_PcdBootOrderPreserveSupport
#define _PCD_TOKEN_PcdLegacyDevOrderPreserveSupport  710U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdLegacyDevOrderPreserveSupport;
#define _PCD_GET_MODE_BOOL_PcdLegacyDevOrderPreserveSupport  _gPcd_FixedAtBuild_PcdLegacyDevOrderPreserveSupport
//#define _PCD_SET_MODE_BOOL_PcdLegacyDevOrderPreserveSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdLegacyDevOrderPreserveSupport 0
#define _PCD_SIZE_PcdLegacyDevOrderPreserveSupport 1
#define _PCD_GET_MODE_SIZE_PcdLegacyDevOrderPreserveSupport _PCD_SIZE_PcdLegacyDevOrderPreserveSupport
#define _PCD_TOKEN_PcdPasswordPreserveSupport  711U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdPasswordPreserveSupport;
#define _PCD_GET_MODE_BOOL_PcdPasswordPreserveSupport  _gPcd_FixedAtBuild_PcdPasswordPreserveSupport
//#define _PCD_SET_MODE_BOOL_PcdPasswordPreserveSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPasswordPreserveSupport 0
#define _PCD_SIZE_PcdPasswordPreserveSupport 1
#define _PCD_GET_MODE_SIZE_PcdPasswordPreserveSupport _PCD_SIZE_PcdPasswordPreserveSupport
#define _PCD_TOKEN_PcdBootVariablesPreserveSupport  708U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdBootVariablesPreserveSupport;
#define _PCD_GET_MODE_BOOL_PcdBootVariablesPreserveSupport  _gPcd_FixedAtBuild_PcdBootVariablesPreserveSupport
//#define _PCD_SET_MODE_BOOL_PcdBootVariablesPreserveSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdBootVariablesPreserveSupport 0
#define _PCD_SIZE_PcdBootVariablesPreserveSupport 1
#define _PCD_GET_MODE_SIZE_PcdBootVariablesPreserveSupport _PCD_SIZE_PcdBootVariablesPreserveSupport


#ifdef __cplusplus
}
#endif

#endif
