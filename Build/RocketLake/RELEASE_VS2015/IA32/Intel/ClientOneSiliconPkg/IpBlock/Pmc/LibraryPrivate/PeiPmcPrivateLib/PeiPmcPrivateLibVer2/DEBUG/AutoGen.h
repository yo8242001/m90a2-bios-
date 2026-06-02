/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_042856A8_393B_40CA_948A_D7E885AC154D
#define _AUTOGENH_042856A8_393B_40CA_948A_D7E885AC154D

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gPmConfigGuid;
extern EFI_GUID gFivrConfigGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gPchSpiPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdEmbeddedEnable  932U
extern const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEmbeddedEnable 0x0
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable _PCD_SIZE_PcdEmbeddedEnable
#define _PCD_TOKEN_PcdSoftwareGuardEnable  996U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSoftwareGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdSoftwareGuardEnable  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdSoftwareGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSoftwareGuardEnable 0
#define _PCD_SIZE_PcdSoftwareGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdSoftwareGuardEnable _PCD_SIZE_PcdSoftwareGuardEnable


#ifdef __cplusplus
}
#endif

#endif
