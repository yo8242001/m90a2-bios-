/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_15B985C5_7103_4F35_B59D_2235FC5F3FFE
#define _AUTOGENH_15B985C5_7103_4F35_B59D_2235FC5F3FFE

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x15B985C5, 0x7103, 0x4F35, {0xB5, 0x9D, 0x22, 0x35, 0xFC, 0x5F, 0x3F, 0xFE}}

// Guids
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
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
extern EFI_GUID gEdkiiPerformanceMeasurementProtocolGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gEfiFileInfoGuid;

// Protocols
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gPlatformNvsAreaProtocolGuid;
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
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiLoadFileProtocolGuid;
extern EFI_GUID gEfiLoadFile2ProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdAcpiDefaultOemId  426U
#define _PCD_GET_MODE_PTR_PcdAcpiDefaultOemId  LibPcdGetPtr(_PCD_TOKEN_PcdAcpiDefaultOemId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemId)
#define _PCD_SET_MODE_PTR_PcdAcpiDefaultOemId(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdAcpiDefaultOemId, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdAcpiDefaultOemId(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdAcpiDefaultOemId, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdUsbTypeCSupport  274U
#define _PCD_GET_MODE_BOOL_PcdUsbTypeCSupport  LibPcdGetBool(_PCD_TOKEN_PcdUsbTypeCSupport)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCSupport  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCSupport)
#define _PCD_SET_MODE_BOOL_PcdUsbTypeCSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdUsbTypeCSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdUsbTypeCSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdUsbTypeCSupport, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort1  266U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort1  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort1)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort1  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort1)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort1(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort1, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort1(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort1, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort1Pch  267U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort1Pch  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort1Pch)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort1Pch  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort1Pch)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort1Pch(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort1Pch, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort1Pch(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort1Pch, (Value))

#define _PCD_TOKEN_PcdUsbCPort1Properties  258U
#define _PCD_GET_MODE_8_PcdUsbCPort1Properties  LibPcdGet8(_PCD_TOKEN_PcdUsbCPort1Properties)
#define _PCD_GET_MODE_SIZE_PcdUsbCPort1Properties  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPort1Properties)
#define _PCD_SET_MODE_8_PcdUsbCPort1Properties(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbCPort1Properties, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbCPort1Properties(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbCPort1Properties, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort2  268U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort2  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort2)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort2  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort2)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort2(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort2, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort2(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort2, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort2Pch  269U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort2Pch  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort2Pch)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort2Pch  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort2Pch)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort2Pch(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort2Pch, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort2Pch(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort2Pch, (Value))

#define _PCD_TOKEN_PcdUsbCPort2Properties  259U
#define _PCD_GET_MODE_8_PcdUsbCPort2Properties  LibPcdGet8(_PCD_TOKEN_PcdUsbCPort2Properties)
#define _PCD_GET_MODE_SIZE_PcdUsbCPort2Properties  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPort2Properties)
#define _PCD_SET_MODE_8_PcdUsbCPort2Properties(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbCPort2Properties, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbCPort2Properties(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbCPort2Properties, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort3  270U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort3  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort3)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort3  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort3)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort3(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort3, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort3(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort3, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort3Pch  271U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort3Pch  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort3Pch)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort3Pch  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort3Pch)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort3Pch(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort3Pch, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort3Pch(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort3Pch, (Value))

#define _PCD_TOKEN_PcdUsbCPort3Properties  260U
#define _PCD_GET_MODE_8_PcdUsbCPort3Properties  LibPcdGet8(_PCD_TOKEN_PcdUsbCPort3Properties)
#define _PCD_GET_MODE_SIZE_PcdUsbCPort3Properties  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPort3Properties)
#define _PCD_SET_MODE_8_PcdUsbCPort3Properties(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbCPort3Properties, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbCPort3Properties(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbCPort3Properties, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort4  272U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort4  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort4)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort4  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort4)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort4(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort4, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort4(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort4, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort4Pch  273U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort4Pch  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort4Pch)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort4Pch  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort4Pch)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort4Pch(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort4Pch, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort4Pch(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort4Pch, (Value))

#define _PCD_TOKEN_PcdUsbCPort4Properties  261U
#define _PCD_GET_MODE_8_PcdUsbCPort4Properties  LibPcdGet8(_PCD_TOKEN_PcdUsbCPort4Properties)
#define _PCD_GET_MODE_SIZE_PcdUsbCPort4Properties  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPort4Properties)
#define _PCD_SET_MODE_8_PcdUsbCPort4Properties(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbCPort4Properties, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbCPort4Properties(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbCPort4Properties, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort5  420U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort5  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort5)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort5  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort5)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort5(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort5, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort5(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort5, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort5Pch  421U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort5Pch  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort5Pch)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort5Pch  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort5Pch)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort5Pch(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort5Pch, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort5Pch(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort5Pch, (Value))

#define _PCD_TOKEN_PcdUsbCPort5Properties  418U
#define _PCD_GET_MODE_8_PcdUsbCPort5Properties  LibPcdGet8(_PCD_TOKEN_PcdUsbCPort5Properties)
#define _PCD_GET_MODE_SIZE_PcdUsbCPort5Properties  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPort5Properties)
#define _PCD_SET_MODE_8_PcdUsbCPort5Properties(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbCPort5Properties, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbCPort5Properties(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbCPort5Properties, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort6  422U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort6  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort6)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort6  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort6)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort6(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort6, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort6(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort6, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort6Pch  423U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort6Pch  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort6Pch)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort6Pch  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort6Pch)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort6Pch(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort6Pch, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort6Pch(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort6Pch, (Value))

#define _PCD_TOKEN_PcdUsbCPort6Properties  419U
#define _PCD_GET_MODE_8_PcdUsbCPort6Properties  LibPcdGet8(_PCD_TOKEN_PcdUsbCPort6Properties)
#define _PCD_GET_MODE_SIZE_PcdUsbCPort6Properties  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPort6Properties)
#define _PCD_SET_MODE_8_PcdUsbCPort6Properties(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbCPort6Properties, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbCPort6Properties(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbCPort6Properties, (Value))

#define _PCD_TOKEN_PcdTypeCPortsSupported  254U
#define _PCD_GET_MODE_8_PcdTypeCPortsSupported  LibPcdGet8(_PCD_TOKEN_PcdTypeCPortsSupported)
#define _PCD_GET_MODE_SIZE_PcdTypeCPortsSupported  LibPcdGetSize(_PCD_TOKEN_PcdTypeCPortsSupported)
#define _PCD_SET_MODE_8_PcdTypeCPortsSupported(Value)  LibPcdSet8(_PCD_TOKEN_PcdTypeCPortsSupported, (Value))
#define _PCD_SET_MODE_8_S_PcdTypeCPortsSupported(Value)  LibPcdSet8S(_PCD_TOKEN_PcdTypeCPortsSupported, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
UsbTypeCEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
