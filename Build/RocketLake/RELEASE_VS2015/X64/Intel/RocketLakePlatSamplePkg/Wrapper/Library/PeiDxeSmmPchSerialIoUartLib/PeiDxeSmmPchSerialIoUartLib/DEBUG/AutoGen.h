/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_55463A54_FD0D_4e8e_8D57_D54FAAEFDC2F
#define _AUTOGENH_55463A54_FD0D_4e8e_8D57_D54FAAEFDC2F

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

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdUartDefaultDataBits  691U
extern const UINT8 _gPcd_FixedAtBuild_PcdUartDefaultDataBits;
#define _PCD_GET_MODE_8_PcdUartDefaultDataBits  _gPcd_FixedAtBuild_PcdUartDefaultDataBits
//#define _PCD_SET_MODE_8_PcdUartDefaultDataBits  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdUartDefaultDataBits 8
#define _PCD_SIZE_PcdUartDefaultDataBits 1
#define _PCD_GET_MODE_SIZE_PcdUartDefaultDataBits _PCD_SIZE_PcdUartDefaultDataBits
#define _PCD_TOKEN_PcdUartDefaultParity  692U
extern const UINT8 _gPcd_FixedAtBuild_PcdUartDefaultParity;
#define _PCD_GET_MODE_8_PcdUartDefaultParity  _gPcd_FixedAtBuild_PcdUartDefaultParity
//#define _PCD_SET_MODE_8_PcdUartDefaultParity  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdUartDefaultParity 1
#define _PCD_SIZE_PcdUartDefaultParity 1
#define _PCD_GET_MODE_SIZE_PcdUartDefaultParity _PCD_SIZE_PcdUartDefaultParity
#define _PCD_TOKEN_PcdUartDefaultStopBits  694U
extern const UINT8 _gPcd_FixedAtBuild_PcdUartDefaultStopBits;
#define _PCD_GET_MODE_8_PcdUartDefaultStopBits  _gPcd_FixedAtBuild_PcdUartDefaultStopBits
//#define _PCD_SET_MODE_8_PcdUartDefaultStopBits  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdUartDefaultStopBits 1
#define _PCD_SIZE_PcdUartDefaultStopBits 1
#define _PCD_GET_MODE_SIZE_PcdUartDefaultStopBits _PCD_SIZE_PcdUartDefaultStopBits
#define _PCD_TOKEN_PcdUartDefaultBaudRate  690U
extern const UINT64 _gPcd_FixedAtBuild_PcdUartDefaultBaudRate;
#define _PCD_GET_MODE_64_PcdUartDefaultBaudRate  _gPcd_FixedAtBuild_PcdUartDefaultBaudRate
//#define _PCD_SET_MODE_64_PcdUartDefaultBaudRate  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdUartDefaultBaudRate 115200
#define _PCD_SIZE_PcdUartDefaultBaudRate 8
#define _PCD_GET_MODE_SIZE_PcdUartDefaultBaudRate _PCD_SIZE_PcdUartDefaultBaudRate
#define _PCD_TOKEN_PcdSerialIoUartTimeOut  841U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartTimeOut;
#define _PCD_GET_MODE_32_PcdSerialIoUartTimeOut  _gPcd_FixedAtBuild_PcdSerialIoUartTimeOut
//#define _PCD_SET_MODE_32_PcdSerialIoUartTimeOut  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartTimeOut 1000000
#define _PCD_SIZE_PcdSerialIoUartTimeOut 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartTimeOut _PCD_SIZE_PcdSerialIoUartTimeOut
#define _PCD_TOKEN_PcdSerialIoUartLibSkipMmioCheck  839U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSerialIoUartLibSkipMmioCheck;
#define _PCD_GET_MODE_BOOL_PcdSerialIoUartLibSkipMmioCheck  _gPcd_FixedAtBuild_PcdSerialIoUartLibSkipMmioCheck
//#define _PCD_SET_MODE_BOOL_PcdSerialIoUartLibSkipMmioCheck  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartLibSkipMmioCheck 0
#define _PCD_SIZE_PcdSerialIoUartLibSkipMmioCheck 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartLibSkipMmioCheck _PCD_SIZE_PcdSerialIoUartLibSkipMmioCheck


#ifdef __cplusplus
}
#endif

#endif
