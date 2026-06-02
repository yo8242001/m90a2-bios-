/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_8a019746_dc32_4ec7_a560_ca579d350077
#define _AUTOGENH_8a019746_dc32_4ec7_a560_ca579d350077

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gDTbtInfoHobGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdDTbtToPcieRegister  765U
extern const UINT16 _gPcd_FixedAtBuild_PcdDTbtToPcieRegister;
#define _PCD_GET_MODE_16_PcdDTbtToPcieRegister  _gPcd_FixedAtBuild_PcdDTbtToPcieRegister
//#define _PCD_SET_MODE_16_PcdDTbtToPcieRegister  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdDTbtToPcieRegister 0x0548
#define _PCD_SIZE_PcdDTbtToPcieRegister 2
#define _PCD_GET_MODE_SIZE_PcdDTbtToPcieRegister _PCD_SIZE_PcdDTbtToPcieRegister
#define _PCD_TOKEN_PcdPcieToDTbtRegister  772U
extern const UINT16 _gPcd_FixedAtBuild_PcdPcieToDTbtRegister;
#define _PCD_GET_MODE_16_PcdPcieToDTbtRegister  _gPcd_FixedAtBuild_PcdPcieToDTbtRegister
//#define _PCD_SET_MODE_16_PcdPcieToDTbtRegister  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPcieToDTbtRegister 0x054C
#define _PCD_SIZE_PcdPcieToDTbtRegister 2
#define _PCD_GET_MODE_SIZE_PcdPcieToDTbtRegister _PCD_SIZE_PcdPcieToDTbtRegister


#ifdef __cplusplus
}
#endif

#endif
