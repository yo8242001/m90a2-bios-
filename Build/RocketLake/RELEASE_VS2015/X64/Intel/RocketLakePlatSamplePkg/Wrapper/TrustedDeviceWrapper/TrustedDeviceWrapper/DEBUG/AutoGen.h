/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_18ada37c_6478_4cf1_8e11_df1866b51244
#define _AUTOGENH_18ada37c_6478_4cf1_8e11_df1866b51244

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gChassisIntrudeDetHobGuid;
extern EFI_GUID gEfiSecurityPkgTokenSpaceGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gTrustedDeviceSetupMainProtocolGuid;
extern EFI_GUID gEfiPciIoProtocolGuid;
extern EFI_GUID gAmtWrapperProtocolGuid;
extern EFI_GUID gAlertStandardFormatProtocolGuid;
extern EFI_GUID gEfiStorageSecurityCommandProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSkipOpalPasswordPrompt  432U
#define _PCD_GET_MODE_BOOL_PcdSkipOpalPasswordPrompt  LibPcdGetBool(_PCD_TOKEN_PcdSkipOpalPasswordPrompt)
#define _PCD_GET_MODE_SIZE_PcdSkipOpalPasswordPrompt  LibPcdGetSize(_PCD_TOKEN_PcdSkipOpalPasswordPrompt)
#define _PCD_SET_MODE_BOOL_PcdSkipOpalPasswordPrompt(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSkipOpalPasswordPrompt, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSkipOpalPasswordPrompt(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSkipOpalPasswordPrompt, (Value))
#define _PCD_TOKEN_PcdTrustedConsoleInputDevicePath  741U
extern const UINT8 _gPcd_FixedAtBuild_PcdTrustedConsoleInputDevicePath[];
#define _PCD_GET_MODE_PTR_PcdTrustedConsoleInputDevicePath  (VOID *)_gPcd_FixedAtBuild_PcdTrustedConsoleInputDevicePath
//#define _PCD_SET_MODE_PTR_PcdTrustedConsoleInputDevicePath  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTrustedConsoleInputDevicePath (VOID *)_gPcd_FixedAtBuild_PcdTrustedConsoleInputDevicePath
#define _PCD_SIZE_PcdTrustedConsoleInputDevicePath 15
#define _PCD_GET_MODE_SIZE_PcdTrustedConsoleInputDevicePath _PCD_SIZE_PcdTrustedConsoleInputDevicePath
#define _PCD_TOKEN_PcdTrustedConsoleOutputDevicePath  742U
extern const UINT8 _gPcd_FixedAtBuild_PcdTrustedConsoleOutputDevicePath[];
#define _PCD_GET_MODE_PTR_PcdTrustedConsoleOutputDevicePath  (VOID *)_gPcd_FixedAtBuild_PcdTrustedConsoleOutputDevicePath
//#define _PCD_SET_MODE_PTR_PcdTrustedConsoleOutputDevicePath  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTrustedConsoleOutputDevicePath (VOID *)_gPcd_FixedAtBuild_PcdTrustedConsoleOutputDevicePath
#define _PCD_SIZE_PcdTrustedConsoleOutputDevicePath 22
#define _PCD_GET_MODE_SIZE_PcdTrustedConsoleOutputDevicePath _PCD_SIZE_PcdTrustedConsoleOutputDevicePath


#ifdef __cplusplus
}
#endif

#endif
