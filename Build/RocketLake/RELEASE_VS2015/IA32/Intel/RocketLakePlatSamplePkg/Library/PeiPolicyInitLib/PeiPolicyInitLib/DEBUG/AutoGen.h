/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_B494DF39_A5F8_48A1_B2D0_EF523AD91C55
#define _AUTOGENH_B494DF39_A5F8_48A1_B2D0_EF523AD91C55

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gHybridGraphicsConfigGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gSiPreMemDefaultPolicyInitPpiGuid;
extern EFI_GUID gSiDefaultPolicyInitPpiGuid;
extern EFI_GUID gEfiPeiMpServicesPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
extern const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciExpressBaseAddress 0xE0000000
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress _PCD_SIZE_PcdPciExpressBaseAddress
#define _PCD_TOKEN_PcdDumpDefaultSiliconPolicy  319U
#define _PCD_GET_MODE_BOOL_PcdDumpDefaultSiliconPolicy  LibPcdGetBool(_PCD_TOKEN_PcdDumpDefaultSiliconPolicy)
#define _PCD_GET_MODE_SIZE_PcdDumpDefaultSiliconPolicy  LibPcdGetSize(_PCD_TOKEN_PcdDumpDefaultSiliconPolicy)
#define _PCD_SET_MODE_BOOL_PcdDumpDefaultSiliconPolicy(Value)  LibPcdSetBool(_PCD_TOKEN_PcdDumpDefaultSiliconPolicy, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdDumpDefaultSiliconPolicy(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdDumpDefaultSiliconPolicy, (Value))
#define _PCD_TOKEN_PcdFspWrapperEnable  937U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspWrapperEnable 1
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable _PCD_SIZE_PcdFspWrapperEnable
#define _PCD_TOKEN_PcdAmtEnable  911U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdAmtEnable;
#define _PCD_GET_MODE_BOOL_PcdAmtEnable  _gPcd_FixedAtBuild_PcdAmtEnable
//#define _PCD_SET_MODE_BOOL_PcdAmtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdAmtEnable 1
#define _PCD_SIZE_PcdAmtEnable 1
#define _PCD_GET_MODE_SIZE_PcdAmtEnable _PCD_SIZE_PcdAmtEnable
#define _PCD_TOKEN_PcdFspModeSelection  783U
extern const UINT8 _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspModeSelection 0
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection _PCD_SIZE_PcdFspModeSelection


#ifdef __cplusplus
}
#endif

#endif
