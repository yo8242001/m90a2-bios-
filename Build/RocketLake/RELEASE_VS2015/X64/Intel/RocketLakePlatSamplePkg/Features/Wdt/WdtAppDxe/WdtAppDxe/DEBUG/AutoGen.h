/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_CE366D33_B057_4C03_8561_CAF17738B66F
#define _AUTOGENH_CE366D33_B057_4C03_8561_CAF17738B66F

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xCE366D33, 0xB057, 0x4C03, {0x85, 0x61, 0xCA, 0xF1, 0x77, 0x38, 0xB6, 0x6F}}

// Guids
extern EFI_GUID gWdtPersistentDataGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gWdtProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdWdtTimeoutValue  453U
#define _PCD_GET_MODE_8_PcdWdtTimeoutValue  LibPcdGet8(_PCD_TOKEN_PcdWdtTimeoutValue)
#define _PCD_GET_MODE_SIZE_PcdWdtTimeoutValue  LibPcdGetSize(_PCD_TOKEN_PcdWdtTimeoutValue)
#define _PCD_SET_MODE_8_PcdWdtTimeoutValue(Value)  LibPcdSet8(_PCD_TOKEN_PcdWdtTimeoutValue, (Value))
#define _PCD_SET_MODE_8_S_PcdWdtTimeoutValue(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWdtTimeoutValue, (Value))

#define _PCD_TOKEN_PcdWdtReloadTimer  452U
#define _PCD_GET_MODE_32_PcdWdtReloadTimer  LibPcdGet32(_PCD_TOKEN_PcdWdtReloadTimer)
#define _PCD_GET_MODE_SIZE_PcdWdtReloadTimer  LibPcdGetSize(_PCD_TOKEN_PcdWdtReloadTimer)
#define _PCD_SET_MODE_32_PcdWdtReloadTimer(Value)  LibPcdSet32(_PCD_TOKEN_PcdWdtReloadTimer, (Value))
#define _PCD_SET_MODE_32_S_PcdWdtReloadTimer(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWdtReloadTimer, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
WdtAppDxeEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
