/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_BD8324AD_1B4B_4CF8_AB89_D1607CA2AF2E
#define _AUTOGENH_BD8324AD_1B4B_4CF8_AB89_D1607CA2AF2E

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gHtBistHobGuid;
extern EFI_GUID gSmramCpuDataHeaderGuid;
extern EFI_GUID gPeiAcpiCpuDataGuid;
extern EFI_GUID gCpuInitDataHobGuid;
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gOverclockingPreMemConfigGuid;
extern EFI_GUID gCpuConfigGuid;
extern EFI_GUID gCpuPowerMgmtVrConfigGuid;
extern EFI_GUID gCpuPowerMgmtPsysConfigGuid;
extern EFI_GUID gCpuPowerMgmtBasicConfigGuid;
extern EFI_GUID gCpuPowerMgmtCustomConfigGuid;
extern EFI_GUID gCpuPowerMgmtTestConfigGuid;
extern EFI_GUID gCpuTestConfigGuid;
extern EFI_GUID gCpuSgxConfigGuid;
extern EFI_GUID gBiosGuardConfigGuid;
extern EFI_GUID gCpuConfigLibPreMemConfigGuid;
extern EFI_GUID gEdkiiCpuFeaturesSetDoneGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiMasterBootModePpiGuid;
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gEfiSecPlatformInformationPpiGuid;
extern EFI_GUID gWdtPpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gEfiPeiMpServicesPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_PcdSoftwareGuardEnable  996U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSoftwareGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdSoftwareGuardEnable  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdSoftwareGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSoftwareGuardEnable 0
#define _PCD_SIZE_PcdSoftwareGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdSoftwareGuardEnable _PCD_SIZE_PcdSoftwareGuardEnable
#define _PCD_TOKEN_PcdTmeLibSupported  1007U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdTmeLibSupported;
#define _PCD_GET_MODE_BOOL_PcdTmeLibSupported  _gPcd_FixedAtBuild_PcdTmeLibSupported
//#define _PCD_SET_MODE_BOOL_PcdTmeLibSupported  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTmeLibSupported 0
#define _PCD_SIZE_PcdTmeLibSupported 1
#define _PCD_GET_MODE_SIZE_PcdTmeLibSupported _PCD_SIZE_PcdTmeLibSupported
#define _PCD_TOKEN_PcdOverclockEnable  950U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdOverclockEnable;
#define _PCD_GET_MODE_BOOL_PcdOverclockEnable  _gPcd_FixedAtBuild_PcdOverclockEnable
//#define _PCD_SET_MODE_BOOL_PcdOverclockEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdOverclockEnable 1
#define _PCD_SIZE_PcdOverclockEnable 1
#define _PCD_GET_MODE_SIZE_PcdOverclockEnable _PCD_SIZE_PcdOverclockEnable
#define _PCD_TOKEN_PcdFspBinaryEnable  936U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdFspBinaryEnable;
#define _PCD_GET_MODE_BOOL_PcdFspBinaryEnable  _gPcd_FixedAtBuild_PcdFspBinaryEnable
//#define _PCD_SET_MODE_BOOL_PcdFspBinaryEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspBinaryEnable 0
#define _PCD_SIZE_PcdFspBinaryEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspBinaryEnable _PCD_SIZE_PcdFspBinaryEnable
#define _PCD_TOKEN_PcdEmbeddedEnable  932U
extern const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEmbeddedEnable 0x0
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable _PCD_SIZE_PcdEmbeddedEnable

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesSetting  25U
#define _PCD_TOKEN_PcdCpuFeaturesSetting  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesSetting
#define _PCD_GET_MODE_PTR_PcdCpuFeaturesSetting  LibPcdGetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting)
#define _PCD_GET_MODE_SIZE_PcdCpuFeaturesSetting LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting)
#define _PCD_SET_MODE_PTR_PcdCpuFeaturesSetting(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdCpuFeaturesSetting(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceMemSize  1610612754U
#define _PCD_TOKEN_PcdCpuProcTraceMemSize  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceMemSize
#define _PCD_GET_MODE_32_PcdCpuProcTraceMemSize  LibPcdGetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceMemSize)
#define _PCD_GET_MODE_SIZE_PcdCpuProcTraceMemSize LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceMemSize)
#define _PCD_SET_MODE_32_PcdCpuProcTraceMemSize(Value)  LibPcdSetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceMemSize, (Value))
#define _PCD_SET_MODE_32_S_PcdCpuProcTraceMemSize(Value)  LibPcdSetEx32S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceMemSize, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceOutputScheme  1610612757U
#define _PCD_TOKEN_PcdCpuProcTraceOutputScheme  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceOutputScheme
#define _PCD_GET_MODE_8_PcdCpuProcTraceOutputScheme  LibPcdGetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceOutputScheme)
#define _PCD_GET_MODE_SIZE_PcdCpuProcTraceOutputScheme LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceOutputScheme)
#define _PCD_SET_MODE_8_PcdCpuProcTraceOutputScheme(Value)  LibPcdSetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceOutputScheme, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuProcTraceOutputScheme(Value)  LibPcdSetEx8S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceOutputScheme, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdCpuFeaturesSetting_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesSetting:0 \
  )

#define __PCD_PcdCpuProcTraceMemSize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceMemSize:0 \
  )

#define __PCD_PcdCpuProcTraceOutputScheme_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceOutputScheme:0 \
  )

#define __PCD_PcdCpuFeaturesSetting_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesSetting:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuFeaturesSetting(GuidPtr)   __PCD_PcdCpuFeaturesSetting_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuFeaturesSetting_ADDR_CMP(GuidPtr) : __PCD_PcdCpuFeaturesSetting_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuProcTraceMemSize_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceMemSize:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuProcTraceMemSize(GuidPtr)   __PCD_PcdCpuProcTraceMemSize_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuProcTraceMemSize_ADDR_CMP(GuidPtr) : __PCD_PcdCpuProcTraceMemSize_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuProcTraceOutputScheme_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceOutputScheme:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuProcTraceOutputScheme(GuidPtr)   __PCD_PcdCpuProcTraceOutputScheme_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuProcTraceOutputScheme_ADDR_CMP(GuidPtr) : __PCD_PcdCpuProcTraceOutputScheme_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
