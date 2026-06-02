/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_C118F50D_391D_45f4_B3D3_11BC931AA56D
#define _AUTOGENH_C118F50D_391D_45f4_B3D3_11BC931AA56D

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xC118F50D, 0x391D, 0x45f4, {0xB3, 0xD3, 0x11, 0xBC, 0x93, 0x1A, 0xA5, 0x6D}}

// Guids
extern GUID gEfiMdePkgTokenSpaceGuid;
extern GUID gSiPkgTokenSpaceGuid;
extern GUID gPlatformModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern GUID gSiPkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdPciExpressBaseAddress  684U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength  2097153U
#define _PCD_TOKEN_PcdPciExpressRegionLength  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength
#define _PCD_GET_MODE_32_PcdPciExpressRegionLength  LibPcdGetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_GET_MODE_SIZE_PcdPciExpressRegionLength LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_SET_MODE_32_PcdPciExpressRegionLength(Value)  LibPcdSetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_SET_MODE_32_S_PcdPciExpressRegionLength(Value)  LibPcdSetEx32S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))

#define _PCD_TOKEN_PcdAcpiBaseAddress  798U
#define _PCD_SIZE_PcdAcpiBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdAcpiBaseAddress  _PCD_SIZE_PcdAcpiBaseAddress 
#define _PCD_VALUE_PcdAcpiBaseAddress  0x1800U
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiBaseAddress;
#define _PCD_GET_MODE_16_PcdAcpiBaseAddress  _gPcd_FixedAtBuild_PcdAcpiBaseAddress
//#define _PCD_SET_MODE_16_PcdAcpiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTcoBaseAddress  867U
#define _PCD_SIZE_PcdTcoBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdTcoBaseAddress  _PCD_SIZE_PcdTcoBaseAddress 
#define _PCD_VALUE_PcdTcoBaseAddress  0x400U
extern const  UINT16  _gPcd_FixedAtBuild_PcdTcoBaseAddress;
#define _PCD_GET_MODE_16_PcdTcoBaseAddress  _gPcd_FixedAtBuild_PcdTcoBaseAddress
//#define _PCD_SET_MODE_16_PcdTcoBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdApicLocalAddress  761U
#define _PCD_SIZE_PcdApicLocalAddress 8
#define _PCD_GET_MODE_SIZE_PcdApicLocalAddress  _PCD_SIZE_PcdApicLocalAddress 
#define _PCD_VALUE_PcdApicLocalAddress  0xFEE00000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdApicLocalAddress;
#define _PCD_GET_MODE_64_PcdApicLocalAddress  _gPcd_FixedAtBuild_PcdApicLocalAddress
//#define _PCD_SET_MODE_64_PcdApicLocalAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdApicIoAddress  759U
#define _PCD_SIZE_PcdApicIoAddress 8
#define _PCD_GET_MODE_SIZE_PcdApicIoAddress  _PCD_SIZE_PcdApicIoAddress 
#define _PCD_VALUE_PcdApicIoAddress  0xFEC00000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdApicIoAddress;
#define _PCD_GET_MODE_64_PcdApicIoAddress  _gPcd_FixedAtBuild_PcdApicIoAddress
//#define _PCD_SET_MODE_64_PcdApicIoAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiEnableSwSmi  758U
#define _PCD_SIZE_PcdAcpiEnableSwSmi 1
#define _PCD_GET_MODE_SIZE_PcdAcpiEnableSwSmi  _PCD_SIZE_PcdAcpiEnableSwSmi 
#define _PCD_VALUE_PcdAcpiEnableSwSmi  0xF0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiEnableSwSmi;
#define _PCD_GET_MODE_8_PcdAcpiEnableSwSmi  _gPcd_FixedAtBuild_PcdAcpiEnableSwSmi
//#define _PCD_SET_MODE_8_PcdAcpiEnableSwSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiDisableSwSmi  757U
#define _PCD_SIZE_PcdAcpiDisableSwSmi 1
#define _PCD_GET_MODE_SIZE_PcdAcpiDisableSwSmi  _PCD_SIZE_PcdAcpiDisableSwSmi 
#define _PCD_VALUE_PcdAcpiDisableSwSmi  0xF1U
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiDisableSwSmi;
#define _PCD_GET_MODE_8_PcdAcpiDisableSwSmi  _gPcd_FixedAtBuild_PcdAcpiDisableSwSmi
//#define _PCD_SET_MODE_8_PcdAcpiDisableSwSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdApicIoIdPch  760U
#define _PCD_SIZE_PcdApicIoIdPch 1
#define _PCD_GET_MODE_SIZE_PcdApicIoIdPch  _PCD_SIZE_PcdApicIoIdPch 
#define _PCD_VALUE_PcdApicIoIdPch  0x02U
extern const  UINT8  _gPcd_FixedAtBuild_PcdApicIoIdPch;
#define _PCD_GET_MODE_8_PcdApicIoIdPch  _gPcd_FixedAtBuild_PcdApicIoIdPch
//#define _PCD_SET_MODE_8_PcdApicIoIdPch  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSwSmiDTbtEnumerate  788U
#define _PCD_SIZE_PcdSwSmiDTbtEnumerate 1
#define _PCD_GET_MODE_SIZE_PcdSwSmiDTbtEnumerate  _PCD_SIZE_PcdSwSmiDTbtEnumerate 
#define _PCD_VALUE_PcdSwSmiDTbtEnumerate  0xF7U
extern const  UINT8  _gPcd_FixedAtBuild_PcdSwSmiDTbtEnumerate;
#define _PCD_GET_MODE_8_PcdSwSmiDTbtEnumerate  _gPcd_FixedAtBuild_PcdSwSmiDTbtEnumerate
//#define _PCD_SET_MODE_8_PcdSwSmiDTbtEnumerate  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdITbtEnable  826U
#define _PCD_SIZE_PcdITbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdITbtEnable  _PCD_SIZE_PcdITbtEnable 
#define _PCD_VALUE_PcdITbtEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdITbtEnable;
#define _PCD_GET_MODE_BOOL_PcdITbtEnable  _gPcd_FixedAtBuild_PcdITbtEnable
//#define _PCD_SET_MODE_BOOL_PcdITbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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
