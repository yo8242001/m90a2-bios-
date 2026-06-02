/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_06768A8D_8152_403f_83C1_59584FD2B438
#define _AUTOGENH_06768A8D_8152_403f_83C1_59584FD2B438

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gDTbtInfoHobGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
extern const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciExpressBaseAddress 0xE0000000
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress _PCD_SIZE_PcdPciExpressBaseAddress
#define _PCD_TOKEN_PcdDTbtToPcieRegister  854U
extern const UINT16 _gPcd_FixedAtBuild_PcdDTbtToPcieRegister;
#define _PCD_GET_MODE_16_PcdDTbtToPcieRegister  _gPcd_FixedAtBuild_PcdDTbtToPcieRegister
//#define _PCD_SET_MODE_16_PcdDTbtToPcieRegister  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdDTbtToPcieRegister 0x0548
#define _PCD_SIZE_PcdDTbtToPcieRegister 2
#define _PCD_GET_MODE_SIZE_PcdDTbtToPcieRegister _PCD_SIZE_PcdDTbtToPcieRegister
#define _PCD_TOKEN_PcdPcieToDTbtRegister  874U
extern const UINT16 _gPcd_FixedAtBuild_PcdPcieToDTbtRegister;
#define _PCD_GET_MODE_16_PcdPcieToDTbtRegister  _gPcd_FixedAtBuild_PcdPcieToDTbtRegister
//#define _PCD_SET_MODE_16_PcdPcieToDTbtRegister  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPcieToDTbtRegister 0x054C
#define _PCD_SIZE_PcdPcieToDTbtRegister 2
#define _PCD_GET_MODE_SIZE_PcdPcieToDTbtRegister _PCD_SIZE_PcdPcieToDTbtRegister
#define _PCD_TOKEN_PcdTbtTempBusNumber  895U
extern const UINT8 _gPcd_FixedAtBuild_PcdTbtTempBusNumber;
#define _PCD_GET_MODE_8_PcdTbtTempBusNumber  _gPcd_FixedAtBuild_PcdTbtTempBusNumber
//#define _PCD_SET_MODE_8_PcdTbtTempBusNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTbtTempBusNumber 0x3F
#define _PCD_SIZE_PcdTbtTempBusNumber 1
#define _PCD_GET_MODE_SIZE_PcdTbtTempBusNumber _PCD_SIZE_PcdTbtTempBusNumber


#ifdef __cplusplus
}
#endif

#endif
