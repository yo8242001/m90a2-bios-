/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_BC327DBD_B982_4f55_9F79_056AD7E987C5
#define _AUTOGENH_BC327DBD_B982_4f55_9F79_056AD7E987C5

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xBC327DBD, 0xB982, 0x4f55, {0x9F, 0x79, 0x05, 0x6A, 0xD7, 0xE9, 0x87, 0xC5}}

// Guids
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gAmiNvramMainRomAreaGuid;
extern EFI_GUID gAmiNvramBackupRomAreaGuid;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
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
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gAmiChipsetPkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gEdkiiSmmPerformanceMeasurementProtocolGuid;
extern EFI_GUID gAmiSmmRsTableGuid;
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gEfiEventLegacyBootGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gEfiAcpi20TableGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gLenovoGlobalVariableGuid;
extern EFI_GUID gChassisIntrudeDetHobGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gEfiDxeServicesTableGuid;
extern EFI_GUID gEfiManufactureModeVarGuid;
extern EFI_GUID gAmiRomLayoutFfsFileGuid;
extern EFI_GUID gAmiRomLayoutGuid;
extern EFI_GUID gPlatformConfigChangeGuid;
extern EFI_GUID gBootStateGuid;
extern EFI_GUID MACNamesListVarDataGuid;
extern EFI_GUID gEfiCapsuleVendorGuid;
extern EFI_GUID gAmiSmbiosNvramGuid;
extern EFI_GUID gLenovoDmVariableGuid;
extern EFI_GUID gExBootManagerGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gAmiWrapperSetupVariableGuid;
extern EFI_GUID gAmiTseSetupVarGuid;

// Protocols
extern EFI_GUID gEfiSmmCpuProtocolGuid;
extern EFI_GUID gEfiSmmSwDispatch2ProtocolGuid;
extern EFI_GUID gAmiSmiFlashProtocolGuid;
extern EFI_GUID gAmiSmmCommunicationProtocolGuid;
extern EFI_GUID gAmiSmmFlashProtocolGuid;
extern EFI_GUID gAmiUsbSmmProtocolGuid;
extern EFI_GUID gEmul6064TrapProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;
extern EFI_GUID gEfiSmmStatusCodeProtocolGuid;
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiSmmAccess2ProtocolGuid;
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
extern EFI_GUID gAmiPostManagerProtocolGuid;
extern EFI_GUID gMemInfoProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiLEMPostFlagSmmProtocolGuid;
extern EFI_GUID gRomHoleReplacementSmmProtocolGuid;
extern EFI_GUID gAmiSmmBufferValidationProtocolGuid;
extern EFI_GUID gEfiSmmVariableProtocolGuid;
extern EFI_GUID gEfiSmmSxDispatch2ProtocolGuid;
extern EFI_GUID gAmiSmmNvramUpdateProtocolGuid;
extern EFI_GUID gFlashSmmProtocolGuid;
extern EFI_GUID gSmramRomHoleK0ProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_AmiPcdSmmCommInterfaceProperties  573U
#define _PCD_SIZE_AmiPcdSmmCommInterfaceProperties 4
#define _PCD_GET_MODE_SIZE_AmiPcdSmmCommInterfaceProperties  _PCD_SIZE_AmiPcdSmmCommInterfaceProperties 
#define _PCD_VALUE_AmiPcdSmmCommInterfaceProperties  3U
extern const  UINT32  _gPcd_FixedAtBuild_AmiPcdSmmCommInterfaceProperties;
#define _PCD_GET_MODE_32_AmiPcdSmmCommInterfaceProperties  _gPcd_FixedAtBuild_AmiPcdSmmCommInterfaceProperties
//#define _PCD_SET_MODE_32_AmiPcdSmmCommInterfaceProperties  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
SMIFlashDriverEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
