/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_636298fc_98f1_4bfa_a6cf_7ac182d74b96
#define _AUTOGENH_636298fc_98f1_4bfa_a6cf_7ac182d74b96

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gEfiMemoryTypeInformationGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_AmiPcdRuntimeServicesCodePages  581U
extern const UINT32 _gPcd_FixedAtBuild_AmiPcdRuntimeServicesCodePages;
#define _PCD_GET_MODE_32_AmiPcdRuntimeServicesCodePages  _gPcd_FixedAtBuild_AmiPcdRuntimeServicesCodePages
//#define _PCD_SET_MODE_32_AmiPcdRuntimeServicesCodePages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdRuntimeServicesCodePages 256
#define _PCD_SIZE_AmiPcdRuntimeServicesCodePages 4
#define _PCD_GET_MODE_SIZE_AmiPcdRuntimeServicesCodePages _PCD_SIZE_AmiPcdRuntimeServicesCodePages
#define _PCD_TOKEN_AmiPcdRuntimeServicesDataPages  582U
extern const UINT32 _gPcd_FixedAtBuild_AmiPcdRuntimeServicesDataPages;
#define _PCD_GET_MODE_32_AmiPcdRuntimeServicesDataPages  _gPcd_FixedAtBuild_AmiPcdRuntimeServicesDataPages
//#define _PCD_SET_MODE_32_AmiPcdRuntimeServicesDataPages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdRuntimeServicesDataPages 120
#define _PCD_SIZE_AmiPcdRuntimeServicesDataPages 4
#define _PCD_GET_MODE_SIZE_AmiPcdRuntimeServicesDataPages _PCD_SIZE_AmiPcdRuntimeServicesDataPages
#define _PCD_TOKEN_AmiPcdAcpiMemoryNvsPages  565U
extern const UINT32 _gPcd_FixedAtBuild_AmiPcdAcpiMemoryNvsPages;
#define _PCD_GET_MODE_32_AmiPcdAcpiMemoryNvsPages  _gPcd_FixedAtBuild_AmiPcdAcpiMemoryNvsPages
//#define _PCD_SET_MODE_32_AmiPcdAcpiMemoryNvsPages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdAcpiMemoryNvsPages 256
#define _PCD_SIZE_AmiPcdAcpiMemoryNvsPages 4
#define _PCD_GET_MODE_SIZE_AmiPcdAcpiMemoryNvsPages _PCD_SIZE_AmiPcdAcpiMemoryNvsPages
#define _PCD_TOKEN_AmiPcdAcpiReclaimMemoryPages  566U
extern const UINT32 _gPcd_FixedAtBuild_AmiPcdAcpiReclaimMemoryPages;
#define _PCD_GET_MODE_32_AmiPcdAcpiReclaimMemoryPages  _gPcd_FixedAtBuild_AmiPcdAcpiReclaimMemoryPages
//#define _PCD_SET_MODE_32_AmiPcdAcpiReclaimMemoryPages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdAcpiReclaimMemoryPages 640
#define _PCD_SIZE_AmiPcdAcpiReclaimMemoryPages 4
#define _PCD_GET_MODE_SIZE_AmiPcdAcpiReclaimMemoryPages _PCD_SIZE_AmiPcdAcpiReclaimMemoryPages
#define _PCD_TOKEN_AmiPcdReservedMemoryTypePages  580U
extern const UINT32 _gPcd_FixedAtBuild_AmiPcdReservedMemoryTypePages;
#define _PCD_GET_MODE_32_AmiPcdReservedMemoryTypePages  _gPcd_FixedAtBuild_AmiPcdReservedMemoryTypePages
//#define _PCD_SET_MODE_32_AmiPcdReservedMemoryTypePages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdReservedMemoryTypePages 9472
#define _PCD_SIZE_AmiPcdReservedMemoryTypePages 4
#define _PCD_GET_MODE_SIZE_AmiPcdReservedMemoryTypePages _PCD_SIZE_AmiPcdReservedMemoryTypePages


#ifdef __cplusplus
}
#endif

#endif
