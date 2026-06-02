/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_55ffdd87_f6c2_49dd_a724_f197e60ab020
#define _AUTOGENH_55ffdd87_f6c2_49dd_a724_f197e60ab020

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x55ffdd87, 0xf6c2, 0x49dd, {0xa7, 0x24, 0xf1, 0x97, 0xe6, 0x0a, 0xb0, 0x20}}

// Guids
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gLenovoPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gLenovoKeyboardLayoutProtocolGuid;
extern EFI_GUID gEfiHiiDatabaseProtocolGuid;
extern EFI_GUID gEfiLEMPostFlagProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_LnvKeyboardLayoutSupported  435U
#define _PCD_GET_MODE_8_LnvKeyboardLayoutSupported  LibPcdGet8(_PCD_TOKEN_LnvKeyboardLayoutSupported)
#define _PCD_GET_MODE_SIZE_LnvKeyboardLayoutSupported  LibPcdGetSize(_PCD_TOKEN_LnvKeyboardLayoutSupported)
#define _PCD_SET_MODE_8_LnvKeyboardLayoutSupported(Value)  LibPcdSet8(_PCD_TOKEN_LnvKeyboardLayoutSupported, (Value))
#define _PCD_SET_MODE_8_S_LnvKeyboardLayoutSupported(Value)  LibPcdSet8S(_PCD_TOKEN_LnvKeyboardLayoutSupported, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
LEMKeyboardLayoutProtocolEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
