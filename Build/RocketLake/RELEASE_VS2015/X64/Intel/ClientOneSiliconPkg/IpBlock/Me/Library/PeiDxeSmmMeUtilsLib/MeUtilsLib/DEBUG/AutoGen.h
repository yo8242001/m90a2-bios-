/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_9a941b5d_72de_443b_9d89_d97a2de07c97
#define _AUTOGENH_9a941b5d_72de_443b_9d89_d97a2de07c97

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gMeFwHobGuid;
extern GUID gMeBiosPayloadHobGuid;
extern GUID gMeFirmwareVersionHobGuid;
extern GUID gEfiMdePkgTokenSpaceGuid;

// Protocols
extern GUID gHeciAccessProtocolGuid;
extern GUID gHeciProtocolGuid;
extern GUID gHeciControlProtocolGuid;
extern GUID gEfiSmmBase2ProtocolGuid;
extern GUID gHeciAccessSmmProtocolGuid;
extern GUID gHeciControlSmmProtocolGuid;
extern GUID gSmmHeciProtocolGuid;

// PPIs
extern GUID gHeciAccessPpiGuid;
extern GUID gHeciControlPpiGuid;
extern GUID gHeciPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdPciExpressBaseAddress  684U
extern const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciExpressBaseAddress 0xE0000000
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress _PCD_SIZE_PcdPciExpressBaseAddress

RETURN_STATUS
EFIAPI
MeUtilsLibConstructor (
  VOID
  );


#ifdef __cplusplus
}
#endif

#endif
