/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_3dfe2e72_9f6d_4350_ba4f_20333b52b876
#define _AUTOGENH_3dfe2e72_9f6d_4350_ba4f_20333b52b876

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x3dfe2e72, 0x9f6d, 0x4350, {0xba, 0x4f, 0x20, 0x33, 0x3b, 0x52, 0xb8, 0x76}}

// Guids
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gTcssHobGuid;
extern EFI_GUID gMeInfoSetupGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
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
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;

// Protocols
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

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdITbtRootPortNumber  87U
#define _PCD_GET_MODE_8_PcdITbtRootPortNumber  LibPcdGet8(_PCD_TOKEN_PcdITbtRootPortNumber)
#define _PCD_GET_MODE_SIZE_PcdITbtRootPortNumber  LibPcdGetSize(_PCD_TOKEN_PcdITbtRootPortNumber)
#define _PCD_SET_MODE_8_PcdITbtRootPortNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdITbtRootPortNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdITbtRootPortNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdITbtRootPortNumber, (Value))

#define _PCD_TOKEN_PcdDTbtControllerNumber  57U
#define _PCD_GET_MODE_8_PcdDTbtControllerNumber  LibPcdGet8(_PCD_TOKEN_PcdDTbtControllerNumber)
#define _PCD_GET_MODE_SIZE_PcdDTbtControllerNumber  LibPcdGetSize(_PCD_TOKEN_PcdDTbtControllerNumber)
#define _PCD_SET_MODE_8_PcdDTbtControllerNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdDTbtControllerNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdDTbtControllerNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdDTbtControllerNumber, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
AmiSyncSetupDataEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
