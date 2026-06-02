/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_2144216F_E30B_4826_9D62_C4CDEBE039A1
#define _AUTOGENH_2144216F_E30B_4826_9D62_C4CDEBE039A1

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gSiConfigGuid;
extern EFI_GUID gCpuDmiPreMemConfigGuid;
extern EFI_GUID gCpuPciePeiPreMemConfigGuid;
extern EFI_GUID gSaMiscPeiPreMemConfigGuid;
extern EFI_GUID gCpuDmiHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gSiPolicyPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdCpuPcieEnable  916U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCpuPcieEnable;
#define _PCD_GET_MODE_BOOL_PcdCpuPcieEnable  _gPcd_FixedAtBuild_PcdCpuPcieEnable
//#define _PCD_SET_MODE_BOOL_PcdCpuPcieEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuPcieEnable 1
#define _PCD_SIZE_PcdCpuPcieEnable 1
#define _PCD_GET_MODE_SIZE_PcdCpuPcieEnable _PCD_SIZE_PcdCpuPcieEnable
#define _PCD_TOKEN_PcdEmbeddedEnable  932U
extern const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEmbeddedEnable 0x0
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable _PCD_SIZE_PcdEmbeddedEnable


#ifdef __cplusplus
}
#endif

#endif
