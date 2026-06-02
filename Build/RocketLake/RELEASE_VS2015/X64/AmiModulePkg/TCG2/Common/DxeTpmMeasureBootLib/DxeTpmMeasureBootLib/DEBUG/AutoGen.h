/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_6C60C7D0_922A_4b7c_87D7_E503EDD73BBF
#define _AUTOGENH_6C60C7D0_922A_4b7c_87D7_E503EDD73BBF

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gAmiTcgPkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiTcgProtocolGuid;
extern EFI_GUID gEfiTcgPlatformProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiBlockIoProtocolGuid;
extern EFI_GUID gEfiDiskIoProtocolGuid;
extern EFI_GUID gEfiDevicePathToTextProtocolGuid;
extern EFI_GUID gEfiSmmAccess2ProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gEfiPartitionInfoProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdAmiGptPolicy  387U
#define _PCD_GET_MODE_BOOL_PcdAmiGptPolicy  LibPcdGetBool(_PCD_TOKEN_PcdAmiGptPolicy)
#define _PCD_GET_MODE_SIZE_PcdAmiGptPolicy  LibPcdGetSize(_PCD_TOKEN_PcdAmiGptPolicy)
#define _PCD_SET_MODE_BOOL_PcdAmiGptPolicy(Value)  LibPcdSetBool(_PCD_TOKEN_PcdAmiGptPolicy, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAmiGptPolicy(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdAmiGptPolicy, (Value))

EFI_STATUS
EFIAPI
DxeTpmMeasureBootLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );

EFI_STATUS
EFIAPI
DxeTpmMeasureBootLibDestructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


#ifdef __cplusplus
}
#endif

#endif
