/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_EC98FF95_242C_4513_B1BC_69FA24111C58
#define _AUTOGENH_EC98FF95_242C_4513_B1BC_69FA24111C58

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xEC98FF95, 0x242C, 0x4513, {0xB1, 0xBC, 0x69, 0xFA, 0x24, 0x11, 0x1C, 0x58}}

// Guids
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gAcpiDebugFeaturePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiVTUTF8Guid;
extern EFI_GUID gEfiVT100Guid;
extern EFI_GUID gEfiVT100PlusGuid;
extern EFI_GUID gEfiPcAnsiGuid;
extern EFI_GUID gEfiUartDevicePathGuid;
extern EFI_GUID gEfiSasDevicePathGuid;
extern EFI_GUID gEfiVirtualDiskGuid;
extern EFI_GUID gEfiVirtualCdGuid;
extern EFI_GUID gEfiPersistentVirtualDiskGuid;
extern EFI_GUID gEfiPersistentVirtualCdGuid;
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gEfiEventLegacyBootGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gEfiAcpi20TableGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gEfiFileInfoGuid;

// Protocols
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gEfiSmmSwDispatch2ProtocolGuid;
extern EFI_GUID gEfiSmmEndOfDxeProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;
extern EFI_GUID gEfiDriverBindingProtocolGuid;
extern EFI_GUID gEfiSimpleTextOutProtocolGuid;
extern EFI_GUID gEfiGraphicsOutputProtocolGuid;
extern EFI_GUID gEfiHiiFontProtocolGuid;
extern EFI_GUID gEfiSimpleFileSystemProtocolGuid;
extern EFI_GUID gEfiUgaDrawProtocolGuid;
extern EFI_GUID gEfiComponentNameProtocolGuid;
extern EFI_GUID gEfiComponentName2ProtocolGuid;
extern EFI_GUID gEfiDriverConfigurationProtocolGuid;
extern EFI_GUID gEfiDriverConfiguration2ProtocolGuid;
extern EFI_GUID gEfiDriverDiagnosticsProtocolGuid;
extern EFI_GUID gEfiDriverDiagnostics2ProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiLoadFileProtocolGuid;
extern EFI_GUID gEfiLoadFile2ProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdAcpiDebugFeatureActive  382U
#define _PCD_GET_MODE_BOOL_PcdAcpiDebugFeatureActive  LibPcdGetBool(_PCD_TOKEN_PcdAcpiDebugFeatureActive)
#define _PCD_GET_MODE_SIZE_PcdAcpiDebugFeatureActive  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDebugFeatureActive)
#define _PCD_SET_MODE_BOOL_PcdAcpiDebugFeatureActive(Value)  LibPcdSetBool(_PCD_TOKEN_PcdAcpiDebugFeatureActive, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAcpiDebugFeatureActive(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdAcpiDebugFeatureActive, (Value))

#define _PCD_TOKEN_PcdAcpiDebugBufferSize  545U
#define _PCD_SIZE_PcdAcpiDebugBufferSize 4
#define _PCD_GET_MODE_SIZE_PcdAcpiDebugBufferSize  _PCD_SIZE_PcdAcpiDebugBufferSize 
#define _PCD_VALUE_PcdAcpiDebugBufferSize  0x10000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdAcpiDebugBufferSize;
#define _PCD_GET_MODE_32_PcdAcpiDebugBufferSize  _gPcd_FixedAtBuild_PcdAcpiDebugBufferSize
//#define _PCD_SET_MODE_32_PcdAcpiDebugBufferSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiDebugAddress  381U
#define _PCD_GET_MODE_32_PcdAcpiDebugAddress  LibPcdGet32(_PCD_TOKEN_PcdAcpiDebugAddress)
#define _PCD_GET_MODE_SIZE_PcdAcpiDebugAddress  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDebugAddress)
#define _PCD_SET_MODE_32_PcdAcpiDebugAddress(Value)  LibPcdSet32(_PCD_TOKEN_PcdAcpiDebugAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdAcpiDebugAddress(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAcpiDebugAddress, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
InitializeAcpiDebugDxe (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
