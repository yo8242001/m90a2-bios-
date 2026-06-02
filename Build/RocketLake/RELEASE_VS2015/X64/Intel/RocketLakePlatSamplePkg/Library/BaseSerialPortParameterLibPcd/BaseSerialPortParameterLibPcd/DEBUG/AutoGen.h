/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_2FB8FBC3_B334_4df3_8B8C_C0F983FDAEEE
#define _AUTOGENH_2FB8FBC3_B334_4df3_8B8C_C0F983FDAEEE

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gEfiMdeModulePkgTokenSpaceGuid;
extern GUID gPlatformModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSerialBaudRate  648U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialBaudRate;
#define _PCD_GET_MODE_32_PcdSerialBaudRate  _gPcd_FixedAtBuild_PcdSerialBaudRate
//#define _PCD_SET_MODE_32_PcdSerialBaudRate  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialBaudRate 115200
#define _PCD_SIZE_PcdSerialBaudRate 4
#define _PCD_GET_MODE_SIZE_PcdSerialBaudRate _PCD_SIZE_PcdSerialBaudRate
#define _PCD_TOKEN_PcdStatusCodeFlags  787U
extern const UINT8 _gPcd_FixedAtBuild_PcdStatusCodeFlags;
#define _PCD_GET_MODE_8_PcdStatusCodeFlags  _gPcd_FixedAtBuild_PcdStatusCodeFlags
//#define _PCD_SET_MODE_8_PcdStatusCodeFlags  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdStatusCodeFlags 0x82
#define _PCD_SIZE_PcdStatusCodeFlags 1
#define _PCD_GET_MODE_SIZE_PcdStatusCodeFlags _PCD_SIZE_PcdStatusCodeFlags


#ifdef __cplusplus
}
#endif

#endif
