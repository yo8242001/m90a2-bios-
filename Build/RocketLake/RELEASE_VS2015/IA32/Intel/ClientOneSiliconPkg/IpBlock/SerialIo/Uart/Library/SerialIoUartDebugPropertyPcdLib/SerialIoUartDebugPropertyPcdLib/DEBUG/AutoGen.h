/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_C6ABC07F_668D_42ED_A872_094E0AA1DF79
#define _AUTOGENH_C6ABC07F_668D_42ED_A872_094E0AA1DF79

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gSiPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSerialIoUartDebugEnable  965U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartDebugEnable;
#define _PCD_GET_MODE_8_PcdSerialIoUartDebugEnable  _gPcd_FixedAtBuild_PcdSerialIoUartDebugEnable
//#define _PCD_SET_MODE_8_PcdSerialIoUartDebugEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartDebugEnable 0
#define _PCD_SIZE_PcdSerialIoUartDebugEnable 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartDebugEnable _PCD_SIZE_PcdSerialIoUartDebugEnable
#define _PCD_TOKEN_PcdSerialIoUartNumber  971U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartNumber;
#define _PCD_GET_MODE_8_PcdSerialIoUartNumber  _gPcd_FixedAtBuild_PcdSerialIoUartNumber
//#define _PCD_SET_MODE_8_PcdSerialIoUartNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartNumber 2
#define _PCD_SIZE_PcdSerialIoUartNumber 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartNumber _PCD_SIZE_PcdSerialIoUartNumber
#define _PCD_TOKEN_PcdSerialIoUartMode  970U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartMode;
#define _PCD_GET_MODE_8_PcdSerialIoUartMode  _gPcd_FixedAtBuild_PcdSerialIoUartMode
//#define _PCD_SET_MODE_8_PcdSerialIoUartMode  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartMode 2
#define _PCD_SIZE_PcdSerialIoUartMode 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartMode _PCD_SIZE_PcdSerialIoUartMode
#define _PCD_TOKEN_PcdSerialIoUartBaudRate  962U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartBaudRate;
#define _PCD_GET_MODE_32_PcdSerialIoUartBaudRate  _gPcd_FixedAtBuild_PcdSerialIoUartBaudRate
//#define _PCD_SET_MODE_32_PcdSerialIoUartBaudRate  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartBaudRate 115200
#define _PCD_SIZE_PcdSerialIoUartBaudRate 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartBaudRate _PCD_SIZE_PcdSerialIoUartBaudRate
#define _PCD_TOKEN_PcdSerialIoUartParity  972U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartParity;
#define _PCD_GET_MODE_8_PcdSerialIoUartParity  _gPcd_FixedAtBuild_PcdSerialIoUartParity
//#define _PCD_SET_MODE_8_PcdSerialIoUartParity  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartParity 1
#define _PCD_SIZE_PcdSerialIoUartParity 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartParity _PCD_SIZE_PcdSerialIoUartParity
#define _PCD_TOKEN_PcdSerialIoUartDataBits  964U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartDataBits;
#define _PCD_GET_MODE_8_PcdSerialIoUartDataBits  _gPcd_FixedAtBuild_PcdSerialIoUartDataBits
//#define _PCD_SET_MODE_8_PcdSerialIoUartDataBits  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartDataBits 8
#define _PCD_SIZE_PcdSerialIoUartDataBits 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartDataBits _PCD_SIZE_PcdSerialIoUartDataBits
#define _PCD_TOKEN_PcdSerialIoUartStopBits  975U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartStopBits;
#define _PCD_GET_MODE_8_PcdSerialIoUartStopBits  _gPcd_FixedAtBuild_PcdSerialIoUartStopBits
//#define _PCD_SET_MODE_8_PcdSerialIoUartStopBits  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartStopBits 1
#define _PCD_SIZE_PcdSerialIoUartStopBits 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartStopBits _PCD_SIZE_PcdSerialIoUartStopBits
#define _PCD_TOKEN_PcdSerialIoUartAutoFlow  961U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartAutoFlow;
#define _PCD_GET_MODE_8_PcdSerialIoUartAutoFlow  _gPcd_FixedAtBuild_PcdSerialIoUartAutoFlow
//#define _PCD_SET_MODE_8_PcdSerialIoUartAutoFlow  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartAutoFlow 0
#define _PCD_SIZE_PcdSerialIoUartAutoFlow 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartAutoFlow _PCD_SIZE_PcdSerialIoUartAutoFlow
#define _PCD_TOKEN_PcdSerialIoUartRxPinMux  974U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartRxPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartRxPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartRxPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartRxPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartRxPinMux 0x0
#define _PCD_SIZE_PcdSerialIoUartRxPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartRxPinMux _PCD_SIZE_PcdSerialIoUartRxPinMux
#define _PCD_TOKEN_PcdSerialIoUartTxPinMux  977U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartTxPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartTxPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartTxPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartTxPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartTxPinMux 0x0
#define _PCD_SIZE_PcdSerialIoUartTxPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartTxPinMux _PCD_SIZE_PcdSerialIoUartTxPinMux
#define _PCD_TOKEN_PcdSerialIoUartRtsPinMux  973U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartRtsPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartRtsPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartRtsPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartRtsPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartRtsPinMux 0x0
#define _PCD_SIZE_PcdSerialIoUartRtsPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartRtsPinMux _PCD_SIZE_PcdSerialIoUartRtsPinMux
#define _PCD_TOKEN_PcdSerialIoUartCtsPinMux  963U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartCtsPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartCtsPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartCtsPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartCtsPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartCtsPinMux 0x0
#define _PCD_SIZE_PcdSerialIoUartCtsPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartCtsPinMux _PCD_SIZE_PcdSerialIoUartCtsPinMux
#define _PCD_TOKEN_PcdSerialIoUartDebugMmioBase  966U
extern const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartDebugMmioBase;
#define _PCD_GET_MODE_32_PcdSerialIoUartDebugMmioBase  _gPcd_FixedAtBuild_PcdSerialIoUartDebugMmioBase
//#define _PCD_SET_MODE_32_PcdSerialIoUartDebugMmioBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartDebugMmioBase 0xFE036000
#define _PCD_SIZE_PcdSerialIoUartDebugMmioBase 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartDebugMmioBase _PCD_SIZE_PcdSerialIoUartDebugMmioBase


#ifdef __cplusplus
}
#endif

#endif
