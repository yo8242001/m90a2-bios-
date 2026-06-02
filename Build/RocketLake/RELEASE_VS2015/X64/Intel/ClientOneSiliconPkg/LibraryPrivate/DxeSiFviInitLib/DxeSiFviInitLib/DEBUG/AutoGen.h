/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_0740E977_2315_449E_A1C6_4DC6A1CACBD8
#define _AUTOGENH_0740E977_2315_449E_A1C6_4DC6A1CACBD8

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gPchConfigHobGuid;
extern GUID gPchInfoHobGuid;
extern GUID gSiPkgTokenSpaceGuid;

// Protocols
extern GUID gMebxProtocolGuid;
extern GUID gEfiPciIoProtocolGuid;
extern GUID gEfiComponentName2ProtocolGuid;
extern GUID gEfiDriverSupportedEfiVersionProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern GUID gSiPkgTokenSpaceGuid;

// PCD definitions

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress  2097154U
#define _PCD_TOKEN_PcdSiPciExpressBaseAddress  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress
#define _PCD_GET_MODE_64_PcdSiPciExpressBaseAddress  LibPcdGetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdSiPciExpressBaseAddress LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_SET_MODE_64_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_TOKEN_PcdSiliconInitVersionMajor  849U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitVersionMajor;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionMajor  _gPcd_FixedAtBuild_PcdSiliconInitVersionMajor
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionMajor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitVersionMajor 0x0B
#define _PCD_SIZE_PcdSiliconInitVersionMajor 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionMajor _PCD_SIZE_PcdSiliconInitVersionMajor
#define _PCD_TOKEN_PcdSiliconInitVersionMinor  850U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitVersionMinor;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionMinor  _gPcd_FixedAtBuild_PcdSiliconInitVersionMinor
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionMinor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitVersionMinor 0x01
#define _PCD_SIZE_PcdSiliconInitVersionMinor 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionMinor _PCD_SIZE_PcdSiliconInitVersionMinor
#define _PCD_TOKEN_PcdSiliconInitVersionRevision  851U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitVersionRevision;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionRevision  _gPcd_FixedAtBuild_PcdSiliconInitVersionRevision
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionRevision  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitVersionRevision 0x30
#define _PCD_SIZE_PcdSiliconInitVersionRevision 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionRevision _PCD_SIZE_PcdSiliconInitVersionRevision
#define _PCD_TOKEN_PcdSiliconInitVersionBuild  848U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitVersionBuild;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionBuild  _gPcd_FixedAtBuild_PcdSiliconInitVersionBuild
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionBuild  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitVersionBuild 0x30
#define _PCD_SIZE_PcdSiliconInitVersionBuild 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionBuild _PCD_SIZE_PcdSiliconInitVersionBuild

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
