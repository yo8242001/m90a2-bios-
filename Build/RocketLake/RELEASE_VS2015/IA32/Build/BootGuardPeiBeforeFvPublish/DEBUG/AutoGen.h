/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_3B032DA4_7F33_465B_96B0_655987E7F31C
#define _AUTOGENH_3B032DA4_7F33_465B_96B0_655987E7F31C

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
extern EFI_GUID gIntelFitPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiBootInRecoveryModePpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gIntelFitPkgVerifyFailGuid;
extern EFI_GUID gIntelFitPkgVerifyFailFvAmGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gIntelFitPkgTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_AmiPcdForceShutdownOnFailedRecovery  572U
extern const BOOLEAN _gPcd_FixedAtBuild_AmiPcdForceShutdownOnFailedRecovery;
#define _PCD_GET_MODE_BOOL_AmiPcdForceShutdownOnFailedRecovery  _gPcd_FixedAtBuild_AmiPcdForceShutdownOnFailedRecovery
//#define _PCD_SET_MODE_BOOL_AmiPcdForceShutdownOnFailedRecovery  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdForceShutdownOnFailedRecovery 0
#define _PCD_SIZE_AmiPcdForceShutdownOnFailedRecovery 1
#define _PCD_GET_MODE_SIZE_AmiPcdForceShutdownOnFailedRecovery _PCD_SIZE_AmiPcdForceShutdownOnFailedRecovery
#define _PCD_TOKEN_PcdBtgHeapSize  303U
#define _PCD_GET_MODE_32_PcdBtgHeapSize  LibPcdGet32(_PCD_TOKEN_PcdBtgHeapSize)
#define _PCD_GET_MODE_SIZE_PcdBtgHeapSize  LibPcdGetSize(_PCD_TOKEN_PcdBtgHeapSize)
#define _PCD_SET_MODE_32_PcdBtgHeapSize(Value)  LibPcdSet32(_PCD_TOKEN_PcdBtgHeapSize, (Value))
#define _PCD_SET_MODE_32_S_PcdBtgHeapSize(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBtgHeapSize, (Value))

#define _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdFaultTolerancePublishOriFvFlag  536870949U
#define _PCD_TOKEN_PcdFaultTolerancePublishOriFvFlag  _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdFaultTolerancePublishOriFvFlag
#define _PCD_GET_MODE_8_PcdFaultTolerancePublishOriFvFlag  LibPcdGetEx8(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdFaultTolerancePublishOriFvFlag)
#define _PCD_GET_MODE_SIZE_PcdFaultTolerancePublishOriFvFlag LibPcdGetExSize(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdFaultTolerancePublishOriFvFlag)
#define _PCD_SET_MODE_8_PcdFaultTolerancePublishOriFvFlag(Value)  LibPcdSetEx8(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdFaultTolerancePublishOriFvFlag, (Value))
#define _PCD_SET_MODE_8_S_PcdFaultTolerancePublishOriFvFlag(Value)  LibPcdSetEx8S(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdFaultTolerancePublishOriFvFlag, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdFaultTolerancePublishOriFvFlag_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gIntelFitPkgTokenSpaceGuid) ? _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdFaultTolerancePublishOriFvFlag:0 \
  )

#define __PCD_PcdFaultTolerancePublishOriFvFlag_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gIntelFitPkgTokenSpaceGuid) ? _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdFaultTolerancePublishOriFvFlag:0 \
  )
#define _PCD_TOKEN_EX_PcdFaultTolerancePublishOriFvFlag(GuidPtr)   __PCD_PcdFaultTolerancePublishOriFvFlag_ADDR_CMP(GuidPtr) ? __PCD_PcdFaultTolerancePublishOriFvFlag_ADDR_CMP(GuidPtr) : __PCD_PcdFaultTolerancePublishOriFvFlag_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
