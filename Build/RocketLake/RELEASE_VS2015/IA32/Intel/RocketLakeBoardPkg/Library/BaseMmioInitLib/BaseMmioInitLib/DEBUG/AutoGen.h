/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_75ADFA4D_1F37_49AB_A3F5_05EE7D7452B7
#define _AUTOGENH_75ADFA4D_1F37_49AB_A3F5_05EE7D7452B7

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gEfiMdePkgTokenSpaceGuid;
extern GUID gSiPkgTokenSpaceGuid;
extern GUID gMinPlatformPkgTokenSpaceGuid;
extern GUID gPlatformModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern GUID gSiPkgTokenSpaceGuid;

// PCD definitions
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
#define _PCD_TOKEN_PcdLocalApicAddress  814U
extern const UINT32 _gPcd_FixedAtBuild_PcdLocalApicAddress;
#define _PCD_GET_MODE_32_PcdLocalApicAddress  _gPcd_FixedAtBuild_PcdLocalApicAddress
//#define _PCD_SET_MODE_32_PcdLocalApicAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdLocalApicAddress 0xFEE00000
#define _PCD_SIZE_PcdLocalApicAddress 4
#define _PCD_GET_MODE_SIZE_PcdLocalApicAddress _PCD_SIZE_PcdLocalApicAddress
#define _PCD_TOKEN_PcdLocalApicMmioSize  815U
extern const UINT32 _gPcd_FixedAtBuild_PcdLocalApicMmioSize;
#define _PCD_GET_MODE_32_PcdLocalApicMmioSize  _gPcd_FixedAtBuild_PcdLocalApicMmioSize
//#define _PCD_SET_MODE_32_PcdLocalApicMmioSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdLocalApicMmioSize 0x1000
#define _PCD_SIZE_PcdLocalApicMmioSize 4
#define _PCD_GET_MODE_SIZE_PcdLocalApicMmioSize _PCD_SIZE_PcdLocalApicMmioSize
#define _PCD_TOKEN_PcdMchBaseAddress  948U
extern const UINT64 _gPcd_FixedAtBuild_PcdMchBaseAddress;
#define _PCD_GET_MODE_64_PcdMchBaseAddress  _gPcd_FixedAtBuild_PcdMchBaseAddress
//#define _PCD_SET_MODE_64_PcdMchBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdMchBaseAddress 0xFED10000
#define _PCD_SIZE_PcdMchBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdMchBaseAddress _PCD_SIZE_PcdMchBaseAddress
#define _PCD_TOKEN_PcdMchMmioSize  949U
extern const UINT32 _gPcd_FixedAtBuild_PcdMchMmioSize;
#define _PCD_GET_MODE_32_PcdMchMmioSize  _gPcd_FixedAtBuild_PcdMchMmioSize
//#define _PCD_SET_MODE_32_PcdMchMmioSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdMchMmioSize 0x10000
#define _PCD_SIZE_PcdMchMmioSize 4
#define _PCD_GET_MODE_SIZE_PcdMchMmioSize _PCD_SIZE_PcdMchMmioSize
#define _PCD_TOKEN_PcdDmiBaseAddress  858U
extern const UINT64 _gPcd_FixedAtBuild_PcdDmiBaseAddress;
#define _PCD_GET_MODE_64_PcdDmiBaseAddress  _gPcd_FixedAtBuild_PcdDmiBaseAddress
//#define _PCD_SET_MODE_64_PcdDmiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdDmiBaseAddress 0xFEDA0000
#define _PCD_SIZE_PcdDmiBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdDmiBaseAddress _PCD_SIZE_PcdDmiBaseAddress
#define _PCD_TOKEN_PcdDmiMmioSize  859U
extern const UINT32 _gPcd_FixedAtBuild_PcdDmiMmioSize;
#define _PCD_GET_MODE_32_PcdDmiMmioSize  _gPcd_FixedAtBuild_PcdDmiMmioSize
//#define _PCD_SET_MODE_32_PcdDmiMmioSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdDmiMmioSize 0x1000
#define _PCD_SIZE_PcdDmiMmioSize 4
#define _PCD_GET_MODE_SIZE_PcdDmiMmioSize _PCD_SIZE_PcdDmiMmioSize
#define _PCD_TOKEN_PcdEpBaseAddress  862U
extern const UINT64 _gPcd_FixedAtBuild_PcdEpBaseAddress;
#define _PCD_GET_MODE_64_PcdEpBaseAddress  _gPcd_FixedAtBuild_PcdEpBaseAddress
//#define _PCD_SET_MODE_64_PcdEpBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEpBaseAddress 0xFEDA1000
#define _PCD_SIZE_PcdEpBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdEpBaseAddress _PCD_SIZE_PcdEpBaseAddress
#define _PCD_TOKEN_PcdEpMmioSize  863U
extern const UINT32 _gPcd_FixedAtBuild_PcdEpMmioSize;
#define _PCD_GET_MODE_32_PcdEpMmioSize  _gPcd_FixedAtBuild_PcdEpMmioSize
//#define _PCD_SET_MODE_32_PcdEpMmioSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEpMmioSize 0x1000
#define _PCD_SIZE_PcdEpMmioSize 4
#define _PCD_GET_MODE_SIZE_PcdEpMmioSize _PCD_SIZE_PcdEpMmioSize

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
  )

#define __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
  )
#define _PCD_TOKEN_EX_PcdPciExpressRegionLength(GuidPtr)   __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) ? __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) : __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
