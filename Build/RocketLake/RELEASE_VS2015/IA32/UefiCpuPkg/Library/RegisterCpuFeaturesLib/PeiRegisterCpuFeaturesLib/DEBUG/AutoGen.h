/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_D8855DB3_8348_41B5_BDA4_385351767D41
#define _AUTOGENH_D8855DB3_8348_41B5_BDA4_385351767D41

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEdkiiPeiMpServices2PpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;

// PCD definitions

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress  1610612752U
#define _PCD_TOKEN_PcdCpuS3DataAddress  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress
#define _PCD_GET_MODE_64_PcdCpuS3DataAddress  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress)
#define _PCD_GET_MODE_SIZE_PcdCpuS3DataAddress LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress)
#define _PCD_SET_MODE_64_PcdCpuS3DataAddress(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuS3DataAddress(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress, (Value))
#define _PCD_TOKEN_PcdCpuFeaturesSupport  1029U
extern const UINT8 _gPcd_FixedAtBuild_PcdCpuFeaturesSupport[];
#define _PCD_GET_MODE_PTR_PcdCpuFeaturesSupport  (VOID *)_gPcd_FixedAtBuild_PcdCpuFeaturesSupport
//#define _PCD_SET_MODE_PTR_PcdCpuFeaturesSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuFeaturesSupport (VOID *)_gPcd_FixedAtBuild_PcdCpuFeaturesSupport
#define _PCD_SIZE_PcdCpuFeaturesSupport 8
#define _PCD_GET_MODE_SIZE_PcdCpuFeaturesSupport _PCD_SIZE_PcdCpuFeaturesSupport

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesCapability  24U
#define _PCD_TOKEN_PcdCpuFeaturesCapability  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesCapability
#define _PCD_GET_MODE_PTR_PcdCpuFeaturesCapability  LibPcdGetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability)
#define _PCD_GET_MODE_SIZE_PcdCpuFeaturesCapability LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability)
#define _PCD_SET_MODE_PTR_PcdCpuFeaturesCapability(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdCpuFeaturesCapability(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesSetting  25U
#define _PCD_TOKEN_PcdCpuFeaturesSetting  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesSetting
#define _PCD_GET_MODE_PTR_PcdCpuFeaturesSetting  LibPcdGetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting)
#define _PCD_GET_MODE_SIZE_PcdCpuFeaturesSetting LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting)
#define _PCD_SET_MODE_PTR_PcdCpuFeaturesSetting(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdCpuFeaturesSetting(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting, (SizeOfBuffer), (Buffer))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdCpuS3DataAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress:0 \
  )

#define __PCD_PcdCpuFeaturesCapability_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesCapability:0 \
  )

#define __PCD_PcdCpuFeaturesSetting_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesSetting:0 \
  )

#define __PCD_PcdCpuS3DataAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuS3DataAddress(GuidPtr)   __PCD_PcdCpuS3DataAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuS3DataAddress_ADDR_CMP(GuidPtr) : __PCD_PcdCpuS3DataAddress_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuFeaturesCapability_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesCapability:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuFeaturesCapability(GuidPtr)   __PCD_PcdCpuFeaturesCapability_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuFeaturesCapability_ADDR_CMP(GuidPtr) : __PCD_PcdCpuFeaturesCapability_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuFeaturesSetting_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesSetting:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuFeaturesSetting(GuidPtr)   __PCD_PcdCpuFeaturesSetting_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuFeaturesSetting_ADDR_CMP(GuidPtr) : __PCD_PcdCpuFeaturesSetting_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
