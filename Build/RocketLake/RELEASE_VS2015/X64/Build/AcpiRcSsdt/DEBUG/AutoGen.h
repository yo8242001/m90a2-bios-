/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_7e374e25_8e01_4fee_87f2_390c23c606cd
#define _AUTOGENH_7e374e25_8e01_4fee_87f2_390c23c606cd

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x7e374e25, 0x8e01, 0x4fee, {0x87, 0xf2, 0x39, 0x0c, 0x23, 0xc6, 0x06, 0xcd}}

// Guids
extern GUID gPlatformModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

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

#define _PCD_TOKEN_PcdApicIoIdPch  760U
#define _PCD_SIZE_PcdApicIoIdPch 1
#define _PCD_GET_MODE_SIZE_PcdApicIoIdPch  _PCD_SIZE_PcdApicIoIdPch 
#define _PCD_VALUE_PcdApicIoIdPch  0x02U
extern const  UINT8  _gPcd_FixedAtBuild_PcdApicIoIdPch;
#define _PCD_GET_MODE_8_PcdApicIoIdPch  _gPcd_FixedAtBuild_PcdApicIoIdPch
//#define _PCD_SET_MODE_8_PcdApicIoIdPch  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD


#ifdef __cplusplus
}
#endif

#endif
