/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_57E56594_CE95_46ad_9531_3C49310CA7CE
#define _AUTOGENH_57E56594_CE95_46ad_9531_3C49310CA7CE

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x57E56594, 0xCE95, 0x46ad, {0x95, 0x31, 0x3C, 0x49, 0x31, 0x0C, 0xA7, 0xCE}}

// Guids
extern EFI_GUID gEfiCapsuleVendorGuid;
extern EFI_GUID gLenovoGlobalVariableGuid;
extern EFI_GUID gExBootManagerGuid;
extern EFI_GUID gLEMRomIdFFSGuid;
extern EFI_GUID gAmiSmbiosNvramGuid;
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
extern EFI_GUID gEfiPldmTokenGuid;
extern EFI_GUID gAmiTseSetupEnterGuid;
extern EFI_GUID gChassisIntrudeDetHobGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gAmiCryptoPkgTokenSpaceGuid;
extern EFI_GUID gEfiFileInfoGuid;
extern EFI_GUID gEfiHashAlgorithmSha256Guid;
extern EFI_GUID gEfiManufactureModeVarGuid;

// Protocols
extern EFI_GUID gEfiSmmVariableProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gEfiSmmSwDispatch2ProtocolGuid;
extern EFI_GUID gSmramRomHoleK0ProtocolGuid;
extern EFI_GUID gEfiLEMPostFlagSmmProtocolGuid;
extern EFI_GUID gSmmLemRomLayoutProtocolGuid;
extern EFI_GUID gRomHoleReplacementSmmProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;
extern EFI_GUID gEfiSmmStatusCodeProtocolGuid;
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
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
extern EFI_GUID gEfiHiiDatabaseProtocolGuid;
extern EFI_GUID gEfiHiiConfigRoutingProtocolGuid;
extern EFI_GUID gEfiFirmwareVolumeBlockProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gAmiPostManagerProtocolGuid;
extern EFI_GUID gMemInfoProtocolGuid;
extern EFI_GUID gAmiSmmBufferValidationProtocolGuid;
extern EFI_GUID gFlashSmmProtocolGuid;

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
AmiOFBDEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
