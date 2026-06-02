/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_b20e7a09_6785_453d_84e7_cd5c08c891a8
#define _AUTOGENH_b20e7a09_6785_453d_84e7_cd5c08c891a8

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gCpuSetupVariableGuid;

// Protocols
extern EFI_GUID gEfiSmmEndOfDxeProtocolGuid;
extern EFI_GUID gSmmResourceConfigProtocolGuid;
extern EFI_GUID gEfiPciIoProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

EFI_STATUS
EFIAPI
AmiPpamPlatformSmmLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


#ifdef __cplusplus
}
#endif

#endif
