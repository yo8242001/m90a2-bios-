/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_B00F6090_7739_4830_B906_E0032D388987
#define _AUTOGENH_B00F6090_7739_4830_B906_E0032D388987

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gEdkiiS3SmmInitDoneGuid;
extern EFI_GUID gEdkiiMicrocodePatchHobGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEdkiiPeiShadowMicrocodePpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;

// PCD definitions

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber  2U
#define _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber
#define _PCD_GET_MODE_32_PcdCpuMaxLogicalProcessorNumber  LibPcdGetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_GET_MODE_SIZE_PcdCpuMaxLogicalProcessorNumber LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_SET_MODE_32_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))
#define _PCD_SET_MODE_32_S_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))
#define _PCD_TOKEN_PcdCpuBootLogicalProcessorNumber  1026U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuBootLogicalProcessorNumber;
#define _PCD_GET_MODE_32_PcdCpuBootLogicalProcessorNumber  _gPcd_FixedAtBuild_PcdCpuBootLogicalProcessorNumber
//#define _PCD_SET_MODE_32_PcdCpuBootLogicalProcessorNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuBootLogicalProcessorNumber 0
#define _PCD_SIZE_PcdCpuBootLogicalProcessorNumber 4
#define _PCD_GET_MODE_SIZE_PcdCpuBootLogicalProcessorNumber _PCD_SIZE_PcdCpuBootLogicalProcessorNumber
#define _PCD_TOKEN_PcdCpuApInitTimeOutInMicroSeconds  1023U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuApInitTimeOutInMicroSeconds;
#define _PCD_GET_MODE_32_PcdCpuApInitTimeOutInMicroSeconds  _gPcd_FixedAtBuild_PcdCpuApInitTimeOutInMicroSeconds
//#define _PCD_SET_MODE_32_PcdCpuApInitTimeOutInMicroSeconds  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuApInitTimeOutInMicroSeconds 50000
#define _PCD_SIZE_PcdCpuApInitTimeOutInMicroSeconds 4
#define _PCD_GET_MODE_SIZE_PcdCpuApInitTimeOutInMicroSeconds _PCD_SIZE_PcdCpuApInitTimeOutInMicroSeconds
#define _PCD_TOKEN_PcdCpuApStackSize  1024U
extern const UINT32 _gPcd_FixedAtBuild_PcdCpuApStackSize;
#define _PCD_GET_MODE_32_PcdCpuApStackSize  _gPcd_FixedAtBuild_PcdCpuApStackSize
//#define _PCD_SET_MODE_32_PcdCpuApStackSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuApStackSize 0x8000
#define _PCD_SIZE_PcdCpuApStackSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuApStackSize _PCD_SIZE_PcdCpuApStackSize

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress  5U
#define _PCD_TOKEN_PcdCpuMicrocodePatchAddress  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchAddress  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress)
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchAddress LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress)
#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchAddress(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuMicrocodePatchAddress(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize  6U
#define _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchRegionSize  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize)
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchRegionSize LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize)
#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchRegionSize(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuMicrocodePatchRegionSize(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode  1610645510U
#define _PCD_TOKEN_PcdCpuApLoopMode  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode
#define _PCD_GET_MODE_8_PcdCpuApLoopMode  LibPcdGetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode)
#define _PCD_GET_MODE_SIZE_PcdCpuApLoopMode LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode)
#define _PCD_SET_MODE_8_PcdCpuApLoopMode(Value)  LibPcdSetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuApLoopMode(Value)  LibPcdSetEx8S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApTargetCstate  7U
#define _PCD_TOKEN_PcdCpuApTargetCstate  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApTargetCstate
#define _PCD_GET_MODE_8_PcdCpuApTargetCstate  LibPcdGetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate)
#define _PCD_GET_MODE_SIZE_PcdCpuApTargetCstate LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate)
#define _PCD_SET_MODE_8_PcdCpuApTargetCstate(Value)  LibPcdSetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuApTargetCstate(Value)  LibPcdSetEx8S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdSevEsIsEnabled  1610612758U
#define _PCD_TOKEN_PcdSevEsIsEnabled  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdSevEsIsEnabled
#define _PCD_GET_MODE_BOOL_PcdSevEsIsEnabled  LibPcdGetExBool(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdSevEsIsEnabled)
#define _PCD_GET_MODE_SIZE_PcdSevEsIsEnabled LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdSevEsIsEnabled)
#define _PCD_SET_MODE_BOOL_PcdSevEsIsEnabled(Value)  LibPcdSetExBool(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdSevEsIsEnabled, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSevEsIsEnabled(Value)  LibPcdSetExBoolS(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdSevEsIsEnabled, (Value))
#define _PCD_TOKEN_PcdSevEsWorkAreaBase  1053U
extern const UINT32 _gPcd_FixedAtBuild_PcdSevEsWorkAreaBase;
#define _PCD_GET_MODE_32_PcdSevEsWorkAreaBase  _gPcd_FixedAtBuild_PcdSevEsWorkAreaBase
//#define _PCD_SET_MODE_32_PcdSevEsWorkAreaBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSevEsWorkAreaBase 0x0
#define _PCD_SIZE_PcdSevEsWorkAreaBase 4
#define _PCD_GET_MODE_SIZE_PcdSevEsWorkAreaBase _PCD_SIZE_PcdSevEsWorkAreaBase

#define _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdGhcbBase  196615U
#define _PCD_TOKEN_PcdGhcbBase  _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdGhcbBase
#define _PCD_GET_MODE_64_PcdGhcbBase  LibPcdGetEx64(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdGhcbBase)
#define _PCD_GET_MODE_SIZE_PcdGhcbBase LibPcdGetExSize(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdGhcbBase)
#define _PCD_SET_MODE_64_PcdGhcbBase(Value)  LibPcdSetEx64(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdGhcbBase, (Value))
#define _PCD_SET_MODE_64_S_PcdGhcbBase(Value)  LibPcdSetEx64S(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdGhcbBase, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber:0 \
  )

#define __PCD_PcdCpuMicrocodePatchAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress:0 \
  )

#define __PCD_PcdCpuMicrocodePatchRegionSize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize:0 \
  )

#define __PCD_PcdCpuApLoopMode_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode:0 \
  )

#define __PCD_PcdCpuApTargetCstate_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApTargetCstate:0 \
  )

#define __PCD_PcdSevEsIsEnabled_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdSevEsIsEnabled:0 \
  )

#define __PCD_PcdGhcbBase_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gEfiMdeModulePkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdGhcbBase:0 \
  )

#define __PCD_PcdCpuMaxLogicalProcessorNumber_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuMaxLogicalProcessorNumber(GuidPtr)   __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr) : __PCD_PcdCpuMaxLogicalProcessorNumber_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuMicrocodePatchAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuMicrocodePatchAddress(GuidPtr)   __PCD_PcdCpuMicrocodePatchAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuMicrocodePatchAddress_ADDR_CMP(GuidPtr) : __PCD_PcdCpuMicrocodePatchAddress_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuMicrocodePatchRegionSize_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuMicrocodePatchRegionSize(GuidPtr)   __PCD_PcdCpuMicrocodePatchRegionSize_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuMicrocodePatchRegionSize_ADDR_CMP(GuidPtr) : __PCD_PcdCpuMicrocodePatchRegionSize_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuApLoopMode_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuApLoopMode(GuidPtr)   __PCD_PcdCpuApLoopMode_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuApLoopMode_ADDR_CMP(GuidPtr) : __PCD_PcdCpuApLoopMode_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuApTargetCstate_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApTargetCstate:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuApTargetCstate(GuidPtr)   __PCD_PcdCpuApTargetCstate_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuApTargetCstate_ADDR_CMP(GuidPtr) : __PCD_PcdCpuApTargetCstate_VAL_CMP(GuidPtr)  

#define __PCD_PcdSevEsIsEnabled_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdSevEsIsEnabled:0 \
  )
#define _PCD_TOKEN_EX_PcdSevEsIsEnabled(GuidPtr)   __PCD_PcdSevEsIsEnabled_ADDR_CMP(GuidPtr) ? __PCD_PcdSevEsIsEnabled_ADDR_CMP(GuidPtr) : __PCD_PcdSevEsIsEnabled_VAL_CMP(GuidPtr)  

#define __PCD_PcdGhcbBase_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gEfiMdeModulePkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdGhcbBase:0 \
  )
#define _PCD_TOKEN_EX_PcdGhcbBase(GuidPtr)   __PCD_PcdGhcbBase_ADDR_CMP(GuidPtr) ? __PCD_PcdGhcbBase_ADDR_CMP(GuidPtr) : __PCD_PcdGhcbBase_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
