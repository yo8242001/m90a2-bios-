/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_C8409E12_0581_4647_AC78_03959CC92BD3
#define _AUTOGENH_C8409E12_0581_4647_AC78_03959CC92BD3

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gIvmProtocolGuid;
extern EFI_GUID gSdmProtocolGuid;
extern EFI_GUID gRtmProtocolGuid;
extern EFI_GUID gSvmProtocolGuid;
extern EFI_GUID gMeBiosPayloadHobGuid;

// Protocols
extern EFI_GUID gHeciProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

EFI_STATUS
EFIAPI
DxeBeihaiLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


#ifdef __cplusplus
}
#endif

#endif
