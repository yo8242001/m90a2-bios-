/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_17A269DE_7C35_4132_9EA0_A3EB5AB87F1E
#define _AUTOGENH_17A269DE_7C35_4132_9EA0_A3EB5AB87F1E

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x17A269DE, 0x7C35, 0x4132, {0x9E, 0xA0, 0xA3, 0xEB, 0x5A, 0xB8, 0x7F, 0x1E}}

// Guids
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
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
extern EFI_GUID gEfiPciIoProtocolGuid;
extern EFI_GUID gEfiNvmExpressPassThruProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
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

#define _PCD_TOKEN_PcdPlnDelayEnableGpio  408U
#define _PCD_GET_MODE_32_PcdPlnDelayEnableGpio  LibPcdGet32(_PCD_TOKEN_PcdPlnDelayEnableGpio)
#define _PCD_GET_MODE_SIZE_PcdPlnDelayEnableGpio  LibPcdGetSize(_PCD_TOKEN_PcdPlnDelayEnableGpio)
#define _PCD_SET_MODE_32_PcdPlnDelayEnableGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdPlnDelayEnableGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdPlnDelayEnableGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPlnDelayEnableGpio, (Value))

#define _PCD_TOKEN_PcdPlnDelaySelectionGpio  409U
#define _PCD_GET_MODE_32_PcdPlnDelaySelectionGpio  LibPcdGet32(_PCD_TOKEN_PcdPlnDelaySelectionGpio)
#define _PCD_GET_MODE_SIZE_PcdPlnDelaySelectionGpio  LibPcdGetSize(_PCD_TOKEN_PcdPlnDelaySelectionGpio)
#define _PCD_SET_MODE_32_PcdPlnDelaySelectionGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdPlnDelaySelectionGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdPlnDelaySelectionGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPlnDelaySelectionGpio, (Value))

#define _PCD_TOKEN_PcdM2SsdRootPort1Number  405U
#define _PCD_GET_MODE_8_PcdM2SsdRootPort1Number  LibPcdGet8(_PCD_TOKEN_PcdM2SsdRootPort1Number)
#define _PCD_GET_MODE_SIZE_PcdM2SsdRootPort1Number  LibPcdGetSize(_PCD_TOKEN_PcdM2SsdRootPort1Number)
#define _PCD_SET_MODE_8_PcdM2SsdRootPort1Number(Value)  LibPcdSet8(_PCD_TOKEN_PcdM2SsdRootPort1Number, (Value))
#define _PCD_SET_MODE_8_S_PcdM2SsdRootPort1Number(Value)  LibPcdSet8S(_PCD_TOKEN_PcdM2SsdRootPort1Number, (Value))

#define _PCD_TOKEN_PcdM2SsdRootPort2Number  406U
#define _PCD_GET_MODE_8_PcdM2SsdRootPort2Number  LibPcdGet8(_PCD_TOKEN_PcdM2SsdRootPort2Number)
#define _PCD_GET_MODE_SIZE_PcdM2SsdRootPort2Number  LibPcdGetSize(_PCD_TOKEN_PcdM2SsdRootPort2Number)
#define _PCD_SET_MODE_8_PcdM2SsdRootPort2Number(Value)  LibPcdSet8(_PCD_TOKEN_PcdM2SsdRootPort2Number, (Value))
#define _PCD_SET_MODE_8_S_PcdM2SsdRootPort2Number(Value)  LibPcdSet8S(_PCD_TOKEN_PcdM2SsdRootPort2Number, (Value))

#define _PCD_TOKEN_PcdM2SsdRootPort3Number  407U
#define _PCD_GET_MODE_8_PcdM2SsdRootPort3Number  LibPcdGet8(_PCD_TOKEN_PcdM2SsdRootPort3Number)
#define _PCD_GET_MODE_SIZE_PcdM2SsdRootPort3Number  LibPcdGetSize(_PCD_TOKEN_PcdM2SsdRootPort3Number)
#define _PCD_SET_MODE_8_PcdM2SsdRootPort3Number(Value)  LibPcdSet8(_PCD_TOKEN_PcdM2SsdRootPort3Number, (Value))
#define _PCD_SET_MODE_8_S_PcdM2SsdRootPort3Number(Value)  LibPcdSet8S(_PCD_TOKEN_PcdM2SsdRootPort3Number, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
PowerLostNotifyEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
