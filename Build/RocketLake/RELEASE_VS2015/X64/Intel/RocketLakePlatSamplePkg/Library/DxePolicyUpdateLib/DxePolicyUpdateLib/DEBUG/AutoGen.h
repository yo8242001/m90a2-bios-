/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_690B3786_D215_4ABB_9EF2_7A80128560E0
#define _AUTOGENH_690B3786_D215_4ABB_9EF2_7A80128560E0

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gEfiGlobalVariableGuid;
extern GUID gBootStateGuid;
extern GUID gEfiEndOfDxeEventGroupGuid;
extern GUID gMeInfoSetupGuid;
extern GUID gMeBiosPayloadHobGuid;
extern GUID gSetupVariableGuid;
extern GUID gSaSetupVariableGuid;
extern GUID gMeSetupVariableGuid;
extern GUID gMeDxeConfigGuid;
extern GUID gAmtDxeConfigGuid;
extern GUID gDxeITbtConfigGuid;
extern GUID gMePolicyHobGuid;
extern GUID gCpuSetupVariableGuid;
extern GUID gEfiHobListGuid;
extern GUID gPchSetupVariableGuid;
extern GUID gEmmcDxeConfigGuid;
extern GUID gScsEmmcSoftwareTuningVariableGuid;
extern GUID gPchPcieRpDxeConfigGuid;
extern GUID gVtdDxeConfigGuid;
extern GUID gCpuSmmGuid;
extern GUID gDTbtInfoHobGuid;
extern GUID gITbtInfoHobGuid;
extern GUID gEfiMdePkgTokenSpaceGuid;
extern GUID gBoardModuleTokenSpaceGuid;
extern GUID gSiPkgTokenSpaceGuid;

// Protocols
extern GUID gHeciProtocolGuid;
extern GUID gDxeDTbtPolicyProtocolGuid;
extern GUID gEmmcDriverStrengthProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdPciExpressBaseAddress  684U
extern const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciExpressBaseAddress 0xE0000000
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress _PCD_SIZE_PcdPciExpressBaseAddress
#define _PCD_TOKEN_PcdSpdAddressOverride  236U
#define _PCD_GET_MODE_BOOL_PcdSpdAddressOverride  LibPcdGetBool(_PCD_TOKEN_PcdSpdAddressOverride)
#define _PCD_GET_MODE_SIZE_PcdSpdAddressOverride  LibPcdGetSize(_PCD_TOKEN_PcdSpdAddressOverride)
#define _PCD_SET_MODE_BOOL_PcdSpdAddressOverride(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSpdAddressOverride, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSpdAddressOverride(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSpdAddressOverride, (Value))
#define _PCD_TOKEN_PcdPpamEnable  832U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdPpamEnable;
#define _PCD_GET_MODE_BOOL_PcdPpamEnable  _gPcd_FixedAtBuild_PcdPpamEnable
//#define _PCD_SET_MODE_BOOL_PcdPpamEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPpamEnable 1
#define _PCD_SIZE_PcdPpamEnable 1
#define _PCD_GET_MODE_SIZE_PcdPpamEnable _PCD_SIZE_PcdPpamEnable
#define _PCD_TOKEN_PcdSpsStateSaveEnable  866U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSpsStateSaveEnable;
#define _PCD_GET_MODE_BOOL_PcdSpsStateSaveEnable  _gPcd_FixedAtBuild_PcdSpsStateSaveEnable
//#define _PCD_SET_MODE_BOOL_PcdSpsStateSaveEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSpsStateSaveEnable 0
#define _PCD_SIZE_PcdSpsStateSaveEnable 1
#define _PCD_GET_MODE_SIZE_PcdSpsStateSaveEnable _PCD_SIZE_PcdSpsStateSaveEnable
#define _PCD_TOKEN_PcdSpaEnable  862U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSpaEnable;
#define _PCD_GET_MODE_BOOL_PcdSpaEnable  _gPcd_FixedAtBuild_PcdSpaEnable
//#define _PCD_SET_MODE_BOOL_PcdSpaEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSpaEnable 0
#define _PCD_SIZE_PcdSpaEnable 1
#define _PCD_GET_MODE_SIZE_PcdSpaEnable _PCD_SIZE_PcdSpaEnable


#ifdef __cplusplus
}
#endif

#endif
