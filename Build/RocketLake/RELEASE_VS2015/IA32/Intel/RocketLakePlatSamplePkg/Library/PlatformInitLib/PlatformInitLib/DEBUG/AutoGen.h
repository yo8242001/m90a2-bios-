/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_6EEFDBD1_3C96_4882_830D_B76F5D74D4B1
#define _AUTOGENH_6EEFDBD1_3C96_4882_830D_B76F5D74D4B1

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gSiPkgTokenSpaceGuid;
extern GUID gBoardModuleTokenSpaceGuid;
extern GUID gPlatformModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdAcpiBaseAddress  905U
extern const UINT16 _gPcd_FixedAtBuild_PcdAcpiBaseAddress;
#define _PCD_GET_MODE_16_PcdAcpiBaseAddress  _gPcd_FixedAtBuild_PcdAcpiBaseAddress
//#define _PCD_SET_MODE_16_PcdAcpiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdAcpiBaseAddress 0x1800
#define _PCD_SIZE_PcdAcpiBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdAcpiBaseAddress _PCD_SIZE_PcdAcpiBaseAddress
#define _PCD_TOKEN_PcdLpcIoDecodeRange  612U
extern const UINT16 _gPcd_FixedAtBuild_PcdLpcIoDecodeRange;
#define _PCD_GET_MODE_16_PcdLpcIoDecodeRange  _gPcd_FixedAtBuild_PcdLpcIoDecodeRange
//#define _PCD_SET_MODE_16_PcdLpcIoDecodeRange  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdLpcIoDecodeRange 0x0010
#define _PCD_SIZE_PcdLpcIoDecodeRange 2
#define _PCD_GET_MODE_SIZE_PcdLpcIoDecodeRange _PCD_SIZE_PcdLpcIoDecodeRange
#define _PCD_TOKEN_PchLpcIoEnableDecoding  619U
extern const UINT16 _gPcd_FixedAtBuild_PchLpcIoEnableDecoding;
#define _PCD_GET_MODE_16_PchLpcIoEnableDecoding  _gPcd_FixedAtBuild_PchLpcIoEnableDecoding
//#define _PCD_SET_MODE_16_PchLpcIoEnableDecoding  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PchLpcIoEnableDecoding 0x3c03
#define _PCD_SIZE_PchLpcIoEnableDecoding 2
#define _PCD_GET_MODE_SIZE_PchLpcIoEnableDecoding _PCD_SIZE_PchLpcIoEnableDecoding
#define _PCD_TOKEN_PcdNct677FPresent  871U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdNct677FPresent;
#define _PCD_GET_MODE_BOOL_PcdNct677FPresent  _gPcd_FixedAtBuild_PcdNct677FPresent
//#define _PCD_SET_MODE_BOOL_PcdNct677FPresent  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdNct677FPresent 0
#define _PCD_SIZE_PcdNct677FPresent 1
#define _PCD_GET_MODE_SIZE_PcdNct677FPresent _PCD_SIZE_PcdNct677FPresent


#ifdef __cplusplus
}
#endif

#endif
