/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_9DCDB409_EAC6_482B_8B6E_4E8E7FFBAFE2
#define _AUTOGENH_9DCDB409_EAC6_482B_8B6E_4E8E7FFBAFE2

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gCpuInitDataHobGuid;
extern EFI_GUID gOverclockingPreMemConfigGuid;
extern EFI_GUID gCpuPowerMgmtBasicConfigGuid;
extern EFI_GUID gCpuPowerMgmtCustomConfigGuid;
extern EFI_GUID gCpuPowerMgmtPsysConfigGuid;
extern EFI_GUID gCpuPowerMgmtTestConfigGuid;
extern EFI_GUID gTcssHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gEfiPeiMpServicesPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gSiPkgTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_PcdITbtEnable  942U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdITbtEnable;
#define _PCD_GET_MODE_BOOL_PcdITbtEnable  _gPcd_FixedAtBuild_PcdITbtEnable
//#define _PCD_SET_MODE_BOOL_PcdITbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdITbtEnable 0
#define _PCD_SIZE_PcdITbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdITbtEnable _PCD_SIZE_PcdITbtEnable
#define _PCD_TOKEN_PcdSoftwareGuardEnable  996U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSoftwareGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdSoftwareGuardEnable  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdSoftwareGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSoftwareGuardEnable 0
#define _PCD_SIZE_PcdSoftwareGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdSoftwareGuardEnable _PCD_SIZE_PcdSoftwareGuardEnable

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress  2097154U
#define _PCD_TOKEN_PcdSiPciExpressBaseAddress  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress
#define _PCD_GET_MODE_64_PcdSiPciExpressBaseAddress  LibPcdGetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdSiPciExpressBaseAddress LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_SET_MODE_64_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_TOKEN_PcdItbmSmi  946U
extern const UINT8 _gPcd_FixedAtBuild_PcdItbmSmi;
#define _PCD_GET_MODE_8_PcdItbmSmi  _gPcd_FixedAtBuild_PcdItbmSmi
//#define _PCD_SET_MODE_8_PcdItbmSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdItbmSmi 0x28
#define _PCD_SIZE_PcdItbmSmi 1
#define _PCD_GET_MODE_SIZE_PcdItbmSmi _PCD_SIZE_PcdItbmSmi

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )

#define __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdSiPciExpressBaseAddress(GuidPtr)   __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) : __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
