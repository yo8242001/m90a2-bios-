/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_F2F1E69E_1432_43F4_AB32_7B4316AEA266
#define _AUTOGENH_F2F1E69E_1432_43F4_AB32_7B4316AEA266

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
#define _PCD_TOKEN_PcdSerialIoUartNumber  840U
extern const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartNumber;
#define _PCD_GET_MODE_8_PcdSerialIoUartNumber  _gPcd_FixedAtBuild_PcdSerialIoUartNumber
//#define _PCD_SET_MODE_8_PcdSerialIoUartNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSerialIoUartNumber 2
#define _PCD_SIZE_PcdSerialIoUartNumber 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartNumber _PCD_SIZE_PcdSerialIoUartNumber


#ifdef __cplusplus
}
#endif

#endif
