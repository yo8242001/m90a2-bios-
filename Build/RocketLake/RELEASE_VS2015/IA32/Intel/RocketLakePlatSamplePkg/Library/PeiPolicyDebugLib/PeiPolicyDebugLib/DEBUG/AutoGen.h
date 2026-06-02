/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_FDEA13BF_C85A_491F_B138_3252B6083CF3
#define _AUTOGENH_FDEA13BF_C85A_491F_B138_3252B6083CF3

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gCpuTestConfigGuid;
extern EFI_GUID gCpuPowerMgmtTestConfigGuid;
extern EFI_GUID gSiSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gCpuDmiPreMemConfigGuid;
extern EFI_GUID gSaPciePeiPreMemConfigGuid;
extern EFI_GUID gSaPciePeiConfigGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;

// PCD definitions

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode  1610645510U
#define _PCD_TOKEN_PcdCpuApLoopMode  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode
#define _PCD_GET_MODE_8_PcdCpuApLoopMode  LibPcdGetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode)
#define _PCD_GET_MODE_SIZE_PcdCpuApLoopMode LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode)
#define _PCD_SET_MODE_8_PcdCpuApLoopMode(Value)  LibPcdSetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuApLoopMode(Value)  LibPcdSetEx8S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode, (Value))
#define _PCD_TOKEN_PcdFspWrapperEnable  937U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspWrapperEnable 1
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable _PCD_SIZE_PcdFspWrapperEnable
#define _PCD_TOKEN_PcdFspModeSelection  783U
extern const UINT8 _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspModeSelection 0
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection _PCD_SIZE_PcdFspModeSelection
#define _PCD_TOKEN_PcdCpuPcieEnable  916U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCpuPcieEnable;
#define _PCD_GET_MODE_BOOL_PcdCpuPcieEnable  _gPcd_FixedAtBuild_PcdCpuPcieEnable
//#define _PCD_SET_MODE_BOOL_PcdCpuPcieEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuPcieEnable 1
#define _PCD_SIZE_PcdCpuPcieEnable 1
#define _PCD_GET_MODE_SIZE_PcdCpuPcieEnable _PCD_SIZE_PcdCpuPcieEnable

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdCpuApLoopMode_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode:0 \
  )

#define __PCD_PcdCpuApLoopMode_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuApLoopMode(GuidPtr)   __PCD_PcdCpuApLoopMode_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuApLoopMode_ADDR_CMP(GuidPtr) : __PCD_PcdCpuApLoopMode_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
