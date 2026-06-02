/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_8F4B8F82_9B91_4028_86E6_F4DB7D4C1DFF
#define _AUTOGENH_8F4B8F82_9B91_4028_86E6_F4DB7D4C1DFF

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x8F4B8F82, 0x9B91, 0x4028, {0x86, 0xE6, 0xF4, 0xDB, 0x7D, 0x4C, 0x1D, 0xFF}}

// Guids
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gEfiMemoryTypeInformationGuid;
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gEfiCapsuleVendorGuid;
extern EFI_GUID gEfiBootManagerPolicyConsoleGuid;
extern EFI_GUID gEfiBootManagerPolicyNetworkGuid;
extern EFI_GUID gEfiBootManagerPolicyConnectAllGuid;
extern EFI_GUID gEfiDiskInfoIdeInterfaceGuid;
extern EFI_GUID gEfiDiskInfoAhciInterfaceGuid;
extern EFI_GUID gAmiBdsConnectPolicyExternalOptionRomGuid;
extern EFI_GUID gAmiTseEventBeforeBootGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiIntelFrameworkModulePkgTokenSpaceGuid;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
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
extern EFI_GUID gEfiEventLegacyBootGuid;
extern EFI_GUID gEfiAcpi20TableGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gEdkiiIfrBitVarstoreGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gEfiFileInfoGuid;
extern EFI_GUID gEfiDxeServicesTableGuid;
extern EFI_GUID gEdkiiPerformanceMeasurementProtocolGuid;
extern EFI_GUID gEdkiiStatusCodeDataTypeVariableGuid;
extern EFI_GUID gEfiDiskInfoScsiInterfaceGuid;
extern EFI_GUID gEfiDiskInfoSdMmcInterfaceGuid;
extern EFI_GUID gMeDataHobGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gAmtMebxDataGuid;
extern EFI_GUID gBootStateGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gEfiFmpCapsuleGuid;
extern EFI_GUID gEfiManufactureModeVarGuid;
extern EFI_GUID gLenovoGlobalVariableGuid;
extern EFI_GUID gWindowsUxCapsuleGuid;
extern EFI_GUID gChassisIntrudeDetHobGuid;
extern EFI_GUID gEfiSecurityPkgTokenSpaceGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;
extern EFI_GUID gEfiVariableGuid;
extern EFI_GUID gAmiUsbPkgTokenSpaceGuid;
extern EFI_GUID gAmiCsmThunkDriverGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gLEMFastbootBeforeTseHandshakeGuid;
extern EFI_GUID gLenovoDmVariableGuid;
extern EFI_GUID gLenovoRaidCongigTableGuid;
extern EFI_GUID gExBootManagerGuid;

// Protocols
extern EFI_GUID gEfiBdsArchProtocolGuid;
extern EFI_GUID gAmiBdsAllDriversConnectedProtocolGuid;
extern EFI_GUID gAmiBdsConnectDriversProtocolGuid;
extern EFI_GUID gEfiLoadFileProtocolGuid;
extern EFI_GUID gEfiPciRootBridgeIoProtocolGuid;
extern EFI_GUID gEfiPciIoProtocolGuid;
extern EFI_GUID gEfiBlockIoProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiSimpleFileSystemProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiLegacyBiosProtocolGuid;
extern EFI_GUID gEfiDiskInfoProtocolGuid;
extern EFI_GUID gEfiUsbIoProtocolGuid;
extern EFI_GUID gEfiDxeSmmReadyToLockProtocolGuid;
extern EFI_GUID gEfiAcpiS3SaveProtocolGuid;
extern EFI_GUID gEfiBootManagerPolicyProtocolGuid;
extern EFI_GUID gAmiBdsConnectPolicyProtocolGuid;
extern EFI_GUID gEsrtManagementProtocolGuid;
extern EFI_GUID gEfiNvmExpressPassThruProtocolGuid;
extern EFI_GUID gAmiPauseProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gAmiResetRequestProtocolGuid;
extern EFI_GUID gAmiLegacyBootProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;
extern EFI_GUID gEfiDriverBindingProtocolGuid;
extern EFI_GUID gEfiSimpleTextOutProtocolGuid;
extern EFI_GUID gEfiGraphicsOutputProtocolGuid;
extern EFI_GUID gEfiHiiFontProtocolGuid;
extern EFI_GUID gEfiUgaDrawProtocolGuid;
extern EFI_GUID gEfiComponentNameProtocolGuid;
extern EFI_GUID gEfiComponentName2ProtocolGuid;
extern EFI_GUID gEfiDriverConfigurationProtocolGuid;
extern EFI_GUID gEfiDriverConfiguration2ProtocolGuid;
extern EFI_GUID gEfiDriverDiagnosticsProtocolGuid;
extern EFI_GUID gEfiDriverDiagnostics2ProtocolGuid;
extern EFI_GUID gEfiHiiStringProtocolGuid;
extern EFI_GUID gEfiHiiImageProtocolGuid;
extern EFI_GUID gEfiHiiDatabaseProtocolGuid;
extern EFI_GUID gEfiHiiConfigRoutingProtocolGuid;
extern EFI_GUID gEfiFormBrowser2ProtocolGuid;
extern EFI_GUID gEfiStatusCodeRuntimeProtocolGuid;
extern EFI_GUID gEfiLoadFile2ProtocolGuid;
extern EFI_GUID gEfiSimpleNetworkProtocolGuid;
extern EFI_GUID gEfiSimpleTextInProtocolGuid;
extern EFI_GUID gEfiBootLogoProtocolGuid;
extern EFI_GUID gEfiSimpleTextInputExProtocolGuid;
extern EFI_GUID gEdkiiVariableLockProtocolGuid;
extern EFI_GUID gEfiDriverHealthProtocolGuid;
extern EFI_GUID gEfiRamDiskProtocolGuid;
extern EFI_GUID gEfiDeferredImageLoadProtocolGuid;
extern EFI_GUID gEdkiiPlatformBootManagerProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gAlertStandardFormatProtocolGuid;
extern EFI_GUID gEfiDevicePathToTextProtocolGuid;
extern EFI_GUID gTrustedDeviceSetupExtensionProtocolGuid;
extern EFI_GUID gEfiSioProtocolGuid;
extern EFI_GUID gAmiDxeUsbHcdProtocolGuid;
extern EFI_GUID gAmiPlatformProcessCapsuleProtocolGuid;
extern EFI_GUID gEfiPlatformDriverOverrideProtocolGuid;
extern EFI_GUID gRstStatusProtocolGuid;
extern EFI_GUID gAmtWrapperProtocolGuid;
extern EFI_GUID gAmiConInStartedProtocolGuid;
extern EFI_GUID gTrustedDeviceSetupMainProtocolGuid;
extern EFI_GUID gEfiStorageSecurityCommandProtocolGuid;
extern EFI_GUID gEfiEdidOverrideProtocolGuid;
extern EFI_GUID gEfiUsbPolicyProtocolGuid;
extern EFI_GUID gEfiUsbProtocolGuid;
extern EFI_GUID gEfiSmmControl2ProtocolGuid;
extern EFI_GUID gEfiUsb2HcProtocolGuid;
extern EFI_GUID gOpromStartEndProtocolGuid;
extern EFI_GUID gAmiOpromPolicyProtocolGuid;
extern EFI_GUID gAmiCsmOpromPolicyProtocolGuid;
extern EFI_GUID gEfiBusSpecificDriverOverrideProtocolGuid;
extern EFI_GUID gBdsAllDriversConnectedProtocolGuid;
extern EFI_GUID gEfiPxeBaseCodeProtocolGuid;
extern EFI_GUID gEfiIdeControllerInitProtocolGuid;
extern EFI_GUID gEfiDiskIoProtocolGuid;
extern EFI_GUID gEfiSdioProtocolGuid;
extern EFI_GUID gEfiLEMSataPortOverride2ProtocolGuid;
extern EFI_GUID gEfiSataPortOverrideDummyProtocolGuid;
extern EFI_GUID gCollectBootInfoProtocolGuid;
extern EFI_GUID gEfiLEMDiskRelatedProtocolGuid;
extern EFI_GUID gEfiLEMSataPortOverrideProtocolGuid;
extern EFI_GUID gLEMBootOptionDispatchProtocolGuid;
extern EFI_GUID gEfiLEMPostFlagProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdResetOnMemoryTypeInformationChange  429U
#define _PCD_GET_MODE_BOOL_PcdResetOnMemoryTypeInformationChange  LibPcdGetBool(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange)
#define _PCD_GET_MODE_SIZE_PcdResetOnMemoryTypeInformationChange  LibPcdGetSize(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange)
#define _PCD_SET_MODE_BOOL_PcdResetOnMemoryTypeInformationChange(Value)  LibPcdSetBool(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdResetOnMemoryTypeInformationChange(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange, (Value))

#define _PCD_TOKEN_PcdShellFile  597U
#define _PCD_VALUE_PcdShellFile  (VOID *)_gPcd_FixedAtBuild_PcdShellFile
extern const UINT8 _gPcd_FixedAtBuild_PcdShellFile[16];
#define _PCD_GET_MODE_PTR_PcdShellFile  (VOID *)_gPcd_FixedAtBuild_PcdShellFile
#define _PCD_SIZE_PcdShellFile 16
#define _PCD_GET_MODE_SIZE_PcdShellFile  _PCD_SIZE_PcdShellFile 
//#define _PCD_SET_MODE_PTR_PcdShellFile  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdBdsPolicyMask  563U
#define _PCD_SIZE_AmiPcdBdsPolicyMask 4
#define _PCD_GET_MODE_SIZE_AmiPcdBdsPolicyMask  _PCD_SIZE_AmiPcdBdsPolicyMask 
#define _PCD_VALUE_AmiPcdBdsPolicyMask  0U
extern const  UINT32  _gPcd_FixedAtBuild_AmiPcdBdsPolicyMask;
#define _PCD_GET_MODE_32_AmiPcdBdsPolicyMask  _gPcd_FixedAtBuild_AmiPcdBdsPolicyMask
//#define _PCD_SET_MODE_32_AmiPcdBdsPolicyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdBdsPolicyMaskOnRecoveryAndFlashUpdate  564U
#define _PCD_SIZE_AmiPcdBdsPolicyMaskOnRecoveryAndFlashUpdate 4
#define _PCD_GET_MODE_SIZE_AmiPcdBdsPolicyMaskOnRecoveryAndFlashUpdate  _PCD_SIZE_AmiPcdBdsPolicyMaskOnRecoveryAndFlashUpdate 
#define _PCD_VALUE_AmiPcdBdsPolicyMaskOnRecoveryAndFlashUpdate  0U
extern const  UINT32  _gPcd_FixedAtBuild_AmiPcdBdsPolicyMaskOnRecoveryAndFlashUpdate;
#define _PCD_GET_MODE_32_AmiPcdBdsPolicyMaskOnRecoveryAndFlashUpdate  _gPcd_FixedAtBuild_AmiPcdBdsPolicyMaskOnRecoveryAndFlashUpdate
//#define _PCD_SET_MODE_32_AmiPcdBdsPolicyMaskOnRecoveryAndFlashUpdate  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdLoadUnsignedEmbeddedApplications  567U
#define _PCD_SIZE_AmiPcdLoadUnsignedEmbeddedApplications 1
#define _PCD_GET_MODE_SIZE_AmiPcdLoadUnsignedEmbeddedApplications  _PCD_SIZE_AmiPcdLoadUnsignedEmbeddedApplications 
#define _PCD_VALUE_AmiPcdLoadUnsignedEmbeddedApplications  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_AmiPcdLoadUnsignedEmbeddedApplications;
#define _PCD_GET_MODE_BOOL_AmiPcdLoadUnsignedEmbeddedApplications  _gPcd_FixedAtBuild_AmiPcdLoadUnsignedEmbeddedApplications
//#define _PCD_SET_MODE_BOOL_AmiPcdLoadUnsignedEmbeddedApplications  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
BdsInit (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );



#include "BdsStrDefs.h"


#ifdef __cplusplus
}
#endif

#endif
