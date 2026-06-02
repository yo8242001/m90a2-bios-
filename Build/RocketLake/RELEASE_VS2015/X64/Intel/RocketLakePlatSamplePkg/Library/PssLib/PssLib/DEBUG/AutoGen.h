/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_4F884ABA_4E66_49E0_8C45_54C87D8868F3
#define _AUTOGENH_4F884ABA_4E66_49E0_8C45_54C87D8868F3

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdPssI2cBusNumber  215U
#define _PCD_GET_MODE_8_PcdPssI2cBusNumber  LibPcdGet8(_PCD_TOKEN_PcdPssI2cBusNumber)
#define _PCD_GET_MODE_SIZE_PcdPssI2cBusNumber  LibPcdGetSize(_PCD_TOKEN_PcdPssI2cBusNumber)
#define _PCD_SET_MODE_8_PcdPssI2cBusNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdPssI2cBusNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdPssI2cBusNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPssI2cBusNumber, (Value))
#define _PCD_TOKEN_PcdPssI2cSlaveAddress  216U
#define _PCD_GET_MODE_8_PcdPssI2cSlaveAddress  LibPcdGet8(_PCD_TOKEN_PcdPssI2cSlaveAddress)
#define _PCD_GET_MODE_SIZE_PcdPssI2cSlaveAddress  LibPcdGetSize(_PCD_TOKEN_PcdPssI2cSlaveAddress)
#define _PCD_SET_MODE_8_PcdPssI2cSlaveAddress(Value)  LibPcdSet8(_PCD_TOKEN_PcdPssI2cSlaveAddress, (Value))
#define _PCD_SET_MODE_8_S_PcdPssI2cSlaveAddress(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPssI2cSlaveAddress, (Value))
#define _PCD_TOKEN_PcdPciExpressBaseAddress  684U
extern const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciExpressBaseAddress 0xE0000000
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress _PCD_SIZE_PcdPciExpressBaseAddress


#ifdef __cplusplus
}
#endif

#endif
