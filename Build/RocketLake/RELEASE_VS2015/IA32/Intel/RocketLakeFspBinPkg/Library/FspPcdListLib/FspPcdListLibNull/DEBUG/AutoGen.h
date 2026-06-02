/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_C5D4D79E_3D5C_4EB6_899E_6F1563CB0B32
#define _AUTOGENH_C5D4D79E_3D5C_4EB6_899E_6F1563CB0B32

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gUefiCpuPkgTokenSpaceGuid;
extern GUID gSiPkgTokenSpaceGuid;
extern GUID gEfiMdeModulePkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern GUID gUefiCpuPkgTokenSpaceGuid;
extern GUID gSiPkgTokenSpaceGuid;
extern GUID gEfiMdeModulePkgTokenSpaceGuid;

// PCD definitions

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber  2U
#define _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber
#define _PCD_GET_MODE_32_PcdCpuMaxLogicalProcessorNumber  LibPcdGetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_GET_MODE_SIZE_PcdCpuMaxLogicalProcessorNumber LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_SET_MODE_32_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))
#define _PCD_SET_MODE_32_S_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress  2097154U
#define _PCD_TOKEN_PcdSiPciExpressBaseAddress  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress
#define _PCD_GET_MODE_64_PcdSiPciExpressBaseAddress  LibPcdGetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdSiPciExpressBaseAddress LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_SET_MODE_64_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength  2097153U
#define _PCD_TOKEN_PcdPciExpressRegionLength  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength
#define _PCD_GET_MODE_32_PcdPciExpressRegionLength  LibPcdGetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_GET_MODE_SIZE_PcdPciExpressRegionLength LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_SET_MODE_32_PcdPciExpressRegionLength(Value)  LibPcdSetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_SET_MODE_32_S_PcdPciExpressRegionLength(Value)  LibPcdSetEx32S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))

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

#define _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdAcpiS3Enable  17825792U
#define _PCD_TOKEN_PcdAcpiS3Enable  _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdAcpiS3Enable
#define _PCD_GET_MODE_BOOL_PcdAcpiS3Enable  LibPcdGetExBool(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable)
#define _PCD_GET_MODE_SIZE_PcdAcpiS3Enable LibPcdGetExSize(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable)
#define _PCD_SET_MODE_BOOL_PcdAcpiS3Enable(Value)  LibPcdSetExBool(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAcpiS3Enable(Value)  LibPcdSetExBoolS(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress  1610612752U
#define _PCD_TOKEN_PcdCpuS3DataAddress  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress
#define _PCD_GET_MODE_64_PcdCpuS3DataAddress  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress)
#define _PCD_GET_MODE_SIZE_PcdCpuS3DataAddress LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress)
#define _PCD_SET_MODE_64_PcdCpuS3DataAddress(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuS3DataAddress(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress, (Value))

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

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesCapability  24U
#define _PCD_TOKEN_PcdCpuFeaturesCapability  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesCapability
#define _PCD_GET_MODE_PTR_PcdCpuFeaturesCapability  LibPcdGetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability)
#define _PCD_GET_MODE_SIZE_PcdCpuFeaturesCapability LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability)
#define _PCD_SET_MODE_PTR_PcdCpuFeaturesCapability(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdCpuFeaturesCapability(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability, (SizeOfBuffer), (Buffer))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber:0 \
  )

#define __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )

#define __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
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

#define __PCD_PcdAcpiS3Enable_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gEfiMdeModulePkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdAcpiS3Enable:0 \
  )

#define __PCD_PcdCpuS3DataAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress:0 \
  )

#define __PCD_PcdCpuFeaturesSetting_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesSetting:0 \
  )

#define __PCD_PcdCpuProcTraceMemSize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceMemSize:0 \
  )

#define __PCD_PcdCpuProcTraceOutputScheme_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceOutputScheme:0 \
  )

#define __PCD_PcdCpuFeaturesCapability_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesCapability:0 \
  )

#define __PCD_PcdCpuMaxLogicalProcessorNumber_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuMaxLogicalProcessorNumber(GuidPtr)   __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr) : __PCD_PcdCpuMaxLogicalProcessorNumber_VAL_CMP(GuidPtr)  

#define __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdSiPciExpressBaseAddress(GuidPtr)   __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) : __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  

#define __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
  )
#define _PCD_TOKEN_EX_PcdPciExpressRegionLength(GuidPtr)   __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) ? __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) : __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  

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

#define __PCD_PcdAcpiS3Enable_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gEfiMdeModulePkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdAcpiS3Enable:0 \
  )
#define _PCD_TOKEN_EX_PcdAcpiS3Enable(GuidPtr)   __PCD_PcdAcpiS3Enable_ADDR_CMP(GuidPtr) ? __PCD_PcdAcpiS3Enable_ADDR_CMP(GuidPtr) : __PCD_PcdAcpiS3Enable_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuS3DataAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuS3DataAddress(GuidPtr)   __PCD_PcdCpuS3DataAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuS3DataAddress_ADDR_CMP(GuidPtr) : __PCD_PcdCpuS3DataAddress_VAL_CMP(GuidPtr)  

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

#define __PCD_PcdCpuFeaturesCapability_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesCapability:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuFeaturesCapability(GuidPtr)   __PCD_PcdCpuFeaturesCapability_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuFeaturesCapability_ADDR_CMP(GuidPtr) : __PCD_PcdCpuFeaturesCapability_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
