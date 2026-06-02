/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_56F5007D_C6B3_47E3_9B58_619F321796EE
#define _AUTOGENH_56F5007D_C6B3_47E3_9B58_619F321796EE

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gSaDataHobGuid;
extern EFI_GUID gSaConfigHobGuid;
extern EFI_GUID gCpuPcieHobGuid;
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gCpuTxtPreMemConfigGuid;
extern EFI_GUID gCpuTraceHubPreMemConfigGuid;
extern EFI_GUID gSiConfigGuid;
extern EFI_GUID gTcssPeiPreMemConfigGuid;
extern EFI_GUID gVmdPeiConfigGuid;
extern EFI_GUID gTcssPeiConfigGuid;
extern EFI_GUID gTcssHobGuid;
extern EFI_GUID gSaPegHobGuid;
extern EFI_GUID gCpuPcieRpPrememConfigGuid;
extern EFI_GUID gTwoLmPreMemConfigGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gVtdDataHobGuid;
extern EFI_GUID gHostBridgeDataHobGuid;
extern EFI_GUID gTraceHubDataHobGuid;
extern EFI_GUID gTelemetryPeiConfigGuid;
extern EFI_GUID gTelemetryPeiPreMemConfigGuid;
extern EFI_GUID gHybridGraphicsConfigGuid;
extern EFI_GUID gSaPciePeiConfigGuid;
extern EFI_GUID gSaPciePeiPreMemConfigGuid;
extern EFI_GUID gGraphicsDataHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gWdtPpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gEnablePeiGraphicsPpiGuid;
extern EFI_GUID gEnableGen9PeiGraphicsPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gSiPkgTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_PcdMchBaseAddress  948U
extern const UINT64 _gPcd_FixedAtBuild_PcdMchBaseAddress;
#define _PCD_GET_MODE_64_PcdMchBaseAddress  _gPcd_FixedAtBuild_PcdMchBaseAddress
//#define _PCD_SET_MODE_64_PcdMchBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdMchBaseAddress 0xFED10000
#define _PCD_SIZE_PcdMchBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdMchBaseAddress _PCD_SIZE_PcdMchBaseAddress
#define _PCD_TOKEN_PcdITbtEnable  942U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdITbtEnable;
#define _PCD_GET_MODE_BOOL_PcdITbtEnable  _gPcd_FixedAtBuild_PcdITbtEnable
//#define _PCD_SET_MODE_BOOL_PcdITbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdITbtEnable 0
#define _PCD_SIZE_PcdITbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdITbtEnable _PCD_SIZE_PcdITbtEnable
#define _PCD_TOKEN_Pcd2lmEnable  902U
extern const BOOLEAN _gPcd_FixedAtBuild_Pcd2lmEnable;
#define _PCD_GET_MODE_BOOL_Pcd2lmEnable  _gPcd_FixedAtBuild_Pcd2lmEnable
//#define _PCD_SET_MODE_BOOL_Pcd2lmEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_Pcd2lmEnable 0
#define _PCD_SIZE_Pcd2lmEnable 1
#define _PCD_GET_MODE_SIZE_Pcd2lmEnable _PCD_SIZE_Pcd2lmEnable

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress  2097154U
#define _PCD_TOKEN_PcdSiPciExpressBaseAddress  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress
#define _PCD_GET_MODE_64_PcdSiPciExpressBaseAddress  LibPcdGetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdSiPciExpressBaseAddress LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_SET_MODE_64_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_TOKEN_PcdSaPciPrint  959U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSaPciPrint;
#define _PCD_GET_MODE_BOOL_PcdSaPciPrint  _gPcd_FixedAtBuild_PcdSaPciPrint
//#define _PCD_SET_MODE_BOOL_PcdSaPciPrint  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSaPciPrint 0
#define _PCD_SIZE_PcdSaPciPrint 1
#define _PCD_GET_MODE_SIZE_PcdSaPciPrint _PCD_SIZE_PcdSaPciPrint
#define _PCD_TOKEN_PcdPciReservedMemLimit  951U
extern const UINT32 _gPcd_FixedAtBuild_PcdPciReservedMemLimit;
#define _PCD_GET_MODE_32_PcdPciReservedMemLimit  _gPcd_FixedAtBuild_PcdPciReservedMemLimit
//#define _PCD_SET_MODE_32_PcdPciReservedMemLimit  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciReservedMemLimit 0x0000
#define _PCD_SIZE_PcdPciReservedMemLimit 4
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemLimit _PCD_SIZE_PcdPciReservedMemLimit
#define _PCD_TOKEN_PcdSiliconInitVersionMajor  985U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitVersionMajor;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionMajor  _gPcd_FixedAtBuild_PcdSiliconInitVersionMajor
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionMajor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitVersionMajor 0x0B
#define _PCD_SIZE_PcdSiliconInitVersionMajor 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionMajor _PCD_SIZE_PcdSiliconInitVersionMajor
#define _PCD_TOKEN_PcdSiliconInitVersionMinor  986U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitVersionMinor;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionMinor  _gPcd_FixedAtBuild_PcdSiliconInitVersionMinor
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionMinor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitVersionMinor 0x01
#define _PCD_SIZE_PcdSiliconInitVersionMinor 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionMinor _PCD_SIZE_PcdSiliconInitVersionMinor
#define _PCD_TOKEN_PcdSiliconInitVersionRevision  987U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitVersionRevision;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionRevision  _gPcd_FixedAtBuild_PcdSiliconInitVersionRevision
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionRevision  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitVersionRevision 0x30
#define _PCD_SIZE_PcdSiliconInitVersionRevision 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionRevision _PCD_SIZE_PcdSiliconInitVersionRevision
#define _PCD_TOKEN_PcdSiliconInitVersionBuild  984U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitVersionBuild;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionBuild  _gPcd_FixedAtBuild_PcdSiliconInitVersionBuild
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionBuild  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitVersionBuild 0x30
#define _PCD_SIZE_PcdSiliconInitVersionBuild 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionBuild _PCD_SIZE_PcdSiliconInitVersionBuild
#define _PCD_TOKEN_PcdFspBinaryEnable  936U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdFspBinaryEnable;
#define _PCD_GET_MODE_BOOL_PcdFspBinaryEnable  _gPcd_FixedAtBuild_PcdFspBinaryEnable
//#define _PCD_SET_MODE_BOOL_PcdFspBinaryEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspBinaryEnable 0
#define _PCD_SIZE_PcdFspBinaryEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspBinaryEnable _PCD_SIZE_PcdFspBinaryEnable
#define _PCD_TOKEN_PcdCpuPcieEnable  916U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCpuPcieEnable;
#define _PCD_GET_MODE_BOOL_PcdCpuPcieEnable  _gPcd_FixedAtBuild_PcdCpuPcieEnable
//#define _PCD_SET_MODE_BOOL_PcdCpuPcieEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuPcieEnable 1
#define _PCD_SIZE_PcdCpuPcieEnable 1
#define _PCD_GET_MODE_SIZE_PcdCpuPcieEnable _PCD_SIZE_PcdCpuPcieEnable
#define _PCD_TOKEN_PcdEmbeddedEnable  932U
extern const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEmbeddedEnable 0x0
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable _PCD_SIZE_PcdEmbeddedEnable
#define _PCD_TOKEN_PcdHgEnable  940U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdHgEnable;
#define _PCD_GET_MODE_BOOL_PcdHgEnable  _gPcd_FixedAtBuild_PcdHgEnable
//#define _PCD_SET_MODE_BOOL_PcdHgEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdHgEnable 1
#define _PCD_SIZE_PcdHgEnable 1
#define _PCD_GET_MODE_SIZE_PcdHgEnable _PCD_SIZE_PcdHgEnable

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )

#define __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdSiPciExpressBaseAddress(GuidPtr)   __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) : __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
