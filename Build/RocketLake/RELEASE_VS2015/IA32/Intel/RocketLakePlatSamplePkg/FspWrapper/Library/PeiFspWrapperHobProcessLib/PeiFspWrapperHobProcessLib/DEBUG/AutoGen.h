/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_C7B7070B_E5A8_4b86_9110_BDCA1095F496
#define _AUTOGENH_C7B7070B_E5A8_4b86_9110_BDCA1095F496

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gFspReservedMemoryResourceHobGuid;
extern EFI_GUID gEfiMemoryTypeInformationGuid;
extern EFI_GUID gPcdDataBaseHobGuid;
extern EFI_GUID gZeroGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gSiSetupVariableGuid;
extern EFI_GUID gEfiGraphicsInfoHobGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gSmbiosCacheInfoHobGuid;
extern EFI_GUID gSmbiosProcessorInfoHobGuid;
extern EFI_GUID gSiConfigHobGuid;
extern EFI_GUID gPeiFirmwarePerformanceGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gEfiGraphicsDeviceInfoHobGuid;
extern EFI_GUID gMeDidSentHobGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiCapsulePpiGuid;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_PcdPeiMinMemSize  786U
extern const UINT32 _gPcd_FixedAtBuild_PcdPeiMinMemSize;
#define _PCD_GET_MODE_32_PcdPeiMinMemSize  _gPcd_FixedAtBuild_PcdPeiMinMemSize
//#define _PCD_SET_MODE_32_PcdPeiMinMemSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPeiMinMemSize 0x10000000
#define _PCD_SIZE_PcdPeiMinMemSize 4
#define _PCD_GET_MODE_SIZE_PcdPeiMinMemSize _PCD_SIZE_PcdPeiMinMemSize
#define _PCD_TOKEN_PcdPeiRecoveryMinMemSize  787U
extern const UINT32 _gPcd_FixedAtBuild_PcdPeiRecoveryMinMemSize;
#define _PCD_GET_MODE_32_PcdPeiRecoveryMinMemSize  _gPcd_FixedAtBuild_PcdPeiRecoveryMinMemSize
//#define _PCD_SET_MODE_32_PcdPeiRecoveryMinMemSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPeiRecoveryMinMemSize 0x3000000
#define _PCD_SIZE_PcdPeiRecoveryMinMemSize 4
#define _PCD_GET_MODE_SIZE_PcdPeiRecoveryMinMemSize _PCD_SIZE_PcdPeiRecoveryMinMemSize
#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
extern const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciExpressBaseAddress 0xE0000000
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress _PCD_SIZE_PcdPciExpressBaseAddress

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength  2097153U
#define _PCD_TOKEN_PcdPciExpressRegionLength  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength
#define _PCD_GET_MODE_32_PcdPciExpressRegionLength  LibPcdGetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_GET_MODE_SIZE_PcdPciExpressRegionLength LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_SET_MODE_32_PcdPciExpressRegionLength(Value)  LibPcdSetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_SET_MODE_32_S_PcdPciExpressRegionLength(Value)  LibPcdSetEx32S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_TOKEN_PcdFspmUpdDataAddress  304U
#define _PCD_GET_MODE_32_PcdFspmUpdDataAddress  LibPcdGet32(_PCD_TOKEN_PcdFspmUpdDataAddress)
#define _PCD_GET_MODE_SIZE_PcdFspmUpdDataAddress  LibPcdGetSize(_PCD_TOKEN_PcdFspmUpdDataAddress)
#define _PCD_SET_MODE_32_PcdFspmUpdDataAddress(Value)  LibPcdSet32(_PCD_TOKEN_PcdFspmUpdDataAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspmUpdDataAddress(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFspmUpdDataAddress, (Value))
#define _PCD_TOKEN_PcdFspModeSelection  783U
extern const UINT8 _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspModeSelection 0
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection _PCD_SIZE_PcdFspModeSelection

#define _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress  4097U
#define _PCD_TOKEN_PcdFspsBaseAddress  _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress
#define _PCD_GET_MODE_32_PcdFspsBaseAddress  LibPcdGetEx32(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdFspsBaseAddress LibPcdGetExSize(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress)
#define _PCD_SET_MODE_32_PcdFspsBaseAddress(Value)  LibPcdSetEx32(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspsBaseAddress(Value)  LibPcdSetEx32S(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
  )

#define __PCD_PcdFspsBaseAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gIntelFsp2WrapperTokenSpaceGuid) ? _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress:0 \
  )

#define __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
  )
#define _PCD_TOKEN_EX_PcdPciExpressRegionLength(GuidPtr)   __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) ? __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) : __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  

#define __PCD_PcdFspsBaseAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gIntelFsp2WrapperTokenSpaceGuid) ? _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdFspsBaseAddress(GuidPtr)   __PCD_PcdFspsBaseAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdFspsBaseAddress_ADDR_CMP(GuidPtr) : __PCD_PcdFspsBaseAddress_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
