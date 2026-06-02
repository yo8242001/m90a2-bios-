/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_A2DF5376_C2ED_49C0_90FF_8B173B0FD066
#define _AUTOGENH_A2DF5376_C2ED_49C0_90FF_8B173B0FD066

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xA2DF5376, 0xC2ED, 0x49C0, {0x90, 0xFF, 0x8B, 0x17, 0x3B, 0x0F, 0xD0, 0x66}}

// Guids
extern EFI_GUID gAmiTseSetupEnterGuid;
extern EFI_GUID gAmiTseAfterFirstBootOptionGuid;
extern EFI_GUID gAmiTseEventBeforeBootGuid;
extern EFI_GUID gAmiTseEventAfterBootGuid;
extern EFI_GUID gAmiTseBootOrderChangeGuid;
extern EFI_GUID gAmiTseNVRAMUpdateGuid;
extern EFI_GUID gAmiTsePasswordPromptEnterGuid;
extern EFI_GUID gAmiTsePasswordPromptExitGuid;
extern EFI_GUID gAmiTseUserPasswordValidGuid;
extern EFI_GUID gAmiTseAdminPasswordValidGuid;
extern EFI_GUID gAmiTseInvalidPasswordGuid;
extern EFI_GUID gAmiTseBeforeTimeOutGuid;
extern EFI_GUID gAmiTseAfterTimeOutGuid;
extern EFI_GUID gAmiTseOemTSEVarGuid;
extern EFI_GUID gAmiTseOemPortingVar1Guid;
extern EFI_GUID gAmiTseOemPortingVar2Guid;
extern EFI_GUID gAmiTseOemPortingVar3Guid;
extern EFI_GUID gAmiTseOemPortingVar4Guid;
extern EFI_GUID gAmiTseOemPortingVar5Guid;
extern EFI_GUID gAmiTseOemPortingGuid1;
extern EFI_GUID gAmiTseOemPortingGuid2;
extern EFI_GUID gDTbtInfoHobGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gAmtDxeConfigGuid;
extern EFI_GUID gAmtMebxDataGuid;
extern EFI_GUID gAmtPolicyHobGuid;
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gSetupCompleteRedrawGuid;
extern EFI_GUID gEvaluateDefaults4FirstBootGuid;
extern EFI_GUID gPlatformRecoveryOrderGuid;
extern EFI_GUID gNvramPreserveStatusGuid;
extern EFI_GUID gAmiTseEventBeforeLegacyBootGuid;
extern EFI_GUID gAmiTseEventAfterLegacyBootGuid;
extern EFI_GUID gAmiTseProcessCapsuleGuid;
extern EFI_GUID gEfiImageSecurityDatabaseGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gEfiCertX509Guid;
extern EFI_GUID gEfiCertRsa2048Guid;
extern EFI_GUID gEfiHashAlgorithmSha256Guid;
extern EFI_GUID gAmiDeploymentModeNvGuid;
extern EFI_GUID gAmiVendorKeysNvGuid;
extern EFI_GUID gAmiSigOwherGuid;
extern EFI_GUID gTcgInternalflagGuid;
extern EFI_GUID gAmiPpiGuid;
extern EFI_GUID gLenovoPasswordUpdateGuid;
extern EFI_GUID gLenovoPkgTokenSpaceGuid;
extern EFI_GUID gAmiTseSetupVarGuid;
extern EFI_GUID gLenovoGlobalSmiFlashSaveVarGuid;
extern EFI_GUID gLEMPostErrorDetectGuid;
extern EFI_GUID gEfiManufactureModeVarGuid;
extern EFI_GUID gLEMHddSecurityConfigVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gLenovoGlobalVariableGuid;
extern EFI_GUID gLemTseSetupSaveAndResetEventGuid;
extern EFI_GUID gLemTseSetupPressESCResetEventGuid;
extern EFI_GUID gAmiRecoveryImageHobGuid;
extern EFI_GUID gExBootManagerGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gEfiIntelFrameworkModulePkgTokenSpaceGuid;
extern EFI_GUID gAmiTsePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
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
extern EFI_GUID gEdkiiPerformanceMeasurementProtocolGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gAmiChipsetPkgTokenSpaceGuid;
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gEfiEventLegacyBootGuid;
extern EFI_GUID gEfiAcpi20TableGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gChassisIntrudeDetHobGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gMeFwHobGuid;
extern EFI_GUID gMeFirmwareVersionHobGuid;
extern EFI_GUID gEdkiiIfrBitVarstoreGuid;
extern EFI_GUID gEfiFileInfoGuid;
extern EFI_GUID gEfiDxeServicesTableGuid;
extern EFI_GUID gEfiFileSystemInfoGuid;
extern EFI_GUID gSiSetupVariableGuid;
extern EFI_GUID gEfiStatusCodeDataTypeStringGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gMeDxeConfigGuid;
extern EFI_GUID gMeEopDoneHobGuid;
extern EFI_GUID gMePreMemPolicyHobGuid;
extern EFI_GUID gMePolicyHobGuid;
extern EFI_GUID gEfiConsoleOutDeviceGuid;
extern EFI_GUID gEfiCertPkcs7Guid;
extern EFI_GUID gAmiPkFileGuid;
extern EFI_GUID gAmiKekFileGuid;
extern EFI_GUID gAmiDbFileGuid;
extern EFI_GUID gAmiDbxFileGuid;
extern EFI_GUID gAmiDbtFileGuid;
extern EFI_GUID gAmiDbrFileGuid;
extern EFI_GUID gEfiCertX509Sha256Guid;
extern EFI_GUID gEfiCertX509Sha384Guid;
extern EFI_GUID gEfiCertX509Sha512Guid;
extern EFI_GUID gEfiCertSha256Guid;
extern EFI_GUID gTcgEfiGlobalVariableGuid;
extern EFI_GUID TcgPasswordAuthenticationGuid;
extern EFI_GUID gLenovoDmVariableGuid;
extern EFI_GUID gEfiCapsuleVendorGuid;
extern EFI_GUID gEfiMemoryTypeInformationGuid;
extern EFI_GUID gEdkiiStatusCodeDataTypeVariableGuid;
extern EFI_GUID gEfiDiskInfoAhciInterfaceGuid;
extern EFI_GUID gEfiDiskInfoIdeInterfaceGuid;
extern EFI_GUID gEfiDiskInfoScsiInterfaceGuid;
extern EFI_GUID gEfiDiskInfoSdMmcInterfaceGuid;

// Protocols
extern EFI_GUID gEfiConsoleControlProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiUnicodeCollation2ProtocolGuid;
extern EFI_GUID gEfiUnicodeCollationProtocolGuid;
extern EFI_GUID gEfiOEMBadgingProtocolGuid;
extern EFI_GUID gEfiSimpleFileSystemProtocolGuid;
extern EFI_GUID gEfiBlockIoProtocolGuid;
extern EFI_GUID gEfiLegacyBiosProtocolGuid;
extern EFI_GUID gEfiFirmwareVolumeProtocolGuid;
extern EFI_GUID gEfiSimpleTextInProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gAmiPostManagerProtocolGuid;
extern EFI_GUID gTSEInvalidateBgrtStatusProtocolGuid;
extern EFI_GUID gEsaInterfacesForTseProtocolGuid;
extern EFI_GUID gDataSourceProtocolGuid;
extern EFI_GUID gTrustedDeviceSetupExtensionProtocolGuid;
extern EFI_GUID gDxeAmtPolicyGuid;
extern EFI_GUID gAlertStandardFormatProtocolGuid;
extern EFI_GUID gHeciProtocolGuid;
extern EFI_GUID gAmtWrapperProtocolGuid;
extern EFI_GUID gTSEScreenMgmtProtocolGuid;
extern EFI_GUID gEfiHiiDatabaseProtocolGuid;
extern EFI_GUID gEfiHiiStringProtocolGuid;
extern EFI_GUID gEfiHiiConfigRoutingProtocolGuid;
extern EFI_GUID gEfiFormBrowser2ProtocolGuid;
extern EFI_GUID gAmiDigitalSignatureProtocolGuid;
extern EFI_GUID gAmiDeviceGuardSecBootApiGuid;
extern EFI_GUID gTcgPlatformSetupPolicyGuid;
extern EFI_GUID gRomHoleReplacementProtocolGuid;
extern EFI_GUID gEfiLEMPostFlagProtocolGuid;
extern EFI_GUID gCollectBootInfoProtocolGuid;
extern EFI_GUID gTseInterfacesUsedOnLEMProtocolGuid;
extern EFI_GUID gLenovoKeyboardLayoutProtocolGuid;
extern EFI_GUID gLenovoGamingFunctionProtocolGuid;
extern EFI_GUID gAssetIDProtocolGuid;
extern EFI_GUID gEfiSimpleTextInputExProtocolGuid;
extern EFI_GUID gEfiSimpleTextOutProtocolGuid;
extern EFI_GUID gEfiUsbIoProtocolGuid;
extern EFI_GUID gEfiLEMDiskRelatedProtocolGuid;
extern EFI_GUID gEfiPciIoProtocolGuid;
extern EFI_GUID gEfiLenovoPasswordEncodeProtocolGuid;
extern EFI_GUID gLEMBeforeBootLaunchBootOptionEventGuid;
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiStatusCodeRuntimeProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gEfiDriverBindingProtocolGuid;
extern EFI_GUID gEfiGraphicsOutputProtocolGuid;
extern EFI_GUID gEfiHiiFontProtocolGuid;
extern EFI_GUID gEfiUgaDrawProtocolGuid;
extern EFI_GUID gEfiComponentNameProtocolGuid;
extern EFI_GUID gEfiComponentName2ProtocolGuid;
extern EFI_GUID gEfiDriverConfigurationProtocolGuid;
extern EFI_GUID gEfiDriverConfiguration2ProtocolGuid;
extern EFI_GUID gEfiDriverDiagnosticsProtocolGuid;
extern EFI_GUID gEfiDriverDiagnostics2ProtocolGuid;
extern EFI_GUID gEfiHiiImageProtocolGuid;
extern EFI_GUID gMemInfoProtocolGuid;
extern EFI_GUID gHeciAccessProtocolGuid;
extern EFI_GUID gHeciControlProtocolGuid;
extern EFI_GUID gHeciAccessSmmProtocolGuid;
extern EFI_GUID gHeciControlSmmProtocolGuid;
extern EFI_GUID gSmmHeciProtocolGuid;
extern EFI_GUID gEfiLoadFileProtocolGuid;
extern EFI_GUID gEfiLoadFile2ProtocolGuid;
extern EFI_GUID gEfiDevicePathFromTextProtocolGuid;
extern EFI_GUID gEfiFirmwareVolumeBlockProtocolGuid;
extern EFI_GUID gEfiSimplePointerProtocolGuid;
extern EFI_GUID gEfiTimestampProtocolGuid;
extern EFI_GUID gDxeMePolicyGuid;
extern EFI_GUID gPlatformMeHookProtocolGuid;
extern EFI_GUID gWdtProtocolGuid;
extern EFI_GUID gMeEopDoneProtocolGuid;
extern EFI_GUID gEsaFileBrowserProtocolGuid;
extern EFI_GUID gEfiDiskIoProtocolGuid;
extern EFI_GUID gEfiDriverHealthProtocolGuid;
extern EFI_GUID gAmiAhciBusProtocolGuid;
extern EFI_GUID gEfiDiskInfoProtocolGuid;
extern EFI_GUID gAmiHddSecurityEndProtocolGuid;
extern EFI_GUID gAmiHddSecurityProtocolGuid;
extern EFI_GUID gAmiHddPasswordVerifiedGuid;
extern EFI_GUID gAmiTcgStorageSecurityProtocolGuid;
extern EFI_GUID gEfiTrEEProtocolGuid;
extern EFI_GUID gEfiSmmControl2ProtocolGuid;
extern EFI_GUID gBdsAllDriversConnectedProtocolGuid;
extern EFI_GUID gLemPasswordStoreProtocolGuid;
extern EFI_GUID gLemPasswordTseStoreProtocolGuid;
extern EFI_GUID gEfiLenovoPasswordEncodeTseProtocolGuid;
extern EFI_GUID gSetupItemLinkageTseProtocolGuid;
extern EFI_GUID gAmiCpuInfoProtocolGuid;
extern EFI_GUID gAmiSmbiosProtocolGuid;
extern EFI_GUID gLEMHddPasswordStringProtocolGuid;
extern EFI_GUID gEfiLEMSataPortOverrideProtocolGuid;
extern EFI_GUID gLemHdpBackupToNvramProtocolGuid;
extern EFI_GUID gAmiNvmeControllerProtocolGuid;
extern EFI_GUID gEfiLEMDiskRelated2ProtocolGuid;
extern EFI_GUID gEfiLEMSataPortOverride2ProtocolGuid;
extern EFI_GUID gLEMFingerPrintProtocolGuid;
extern EFI_GUID gLemRomLayoutProtocolGuid;
extern EFI_GUID gEfiPciRootBridgeIoProtocolGuid;
extern EFI_GUID gEfiSimpleNetworkProtocolGuid;
extern EFI_GUID gEfiBootLogoProtocolGuid;
extern EFI_GUID gEdkiiVariableLockProtocolGuid;
extern EFI_GUID gEfiNvmExpressPassThruProtocolGuid;
extern EFI_GUID gEfiRamDiskProtocolGuid;
extern EFI_GUID gEfiDeferredImageLoadProtocolGuid;
extern EFI_GUID gEdkiiPlatformBootManagerProtocolGuid;

// PPIs
extern EFI_GUID gHeciAccessPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gHeciPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdShellFile  597U
#define _PCD_VALUE_PcdShellFile  (VOID *)_gPcd_FixedAtBuild_PcdShellFile
extern const UINT8 _gPcd_FixedAtBuild_PcdShellFile[16];
#define _PCD_GET_MODE_PTR_PcdShellFile  (VOID *)_gPcd_FixedAtBuild_PcdShellFile
#define _PCD_SIZE_PcdShellFile 16
#define _PCD_GET_MODE_SIZE_PcdShellFile  _PCD_SIZE_PcdShellFile 
//#define _PCD_SET_MODE_PTR_PcdShellFile  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiTsePcdResetType  583U
#define _PCD_SIZE_AmiTsePcdResetType 1
#define _PCD_GET_MODE_SIZE_AmiTsePcdResetType  _PCD_SIZE_AmiTsePcdResetType 
#define _PCD_VALUE_AmiTsePcdResetType  0U
extern const  UINT8  _gPcd_FixedAtBuild_AmiTsePcdResetType;
#define _PCD_GET_MODE_8_AmiTsePcdResetType  _gPcd_FixedAtBuild_AmiTsePcdResetType
//#define _PCD_SET_MODE_8_AmiTsePcdResetType  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiTsePcdPasswordPolicy  582U
#define _PCD_SIZE_AmiTsePcdPasswordPolicy 1
#define _PCD_GET_MODE_SIZE_AmiTsePcdPasswordPolicy  _PCD_SIZE_AmiTsePcdPasswordPolicy 
#define _PCD_VALUE_AmiTsePcdPasswordPolicy  0U
extern const  UINT8  _gPcd_FixedAtBuild_AmiTsePcdPasswordPolicy;
#define _PCD_GET_MODE_8_AmiTsePcdPasswordPolicy  _gPcd_FixedAtBuild_AmiTsePcdPasswordPolicy
//#define _PCD_SET_MODE_8_AmiTsePcdPasswordPolicy  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdProgressCodeOsLoaderLoad  640U
#define _PCD_SIZE_PcdProgressCodeOsLoaderLoad 4
#define _PCD_GET_MODE_SIZE_PcdProgressCodeOsLoaderLoad  _PCD_SIZE_PcdProgressCodeOsLoaderLoad 
#define _PCD_VALUE_PcdProgressCodeOsLoaderLoad  0x03090001U
extern const  UINT32  _gPcd_FixedAtBuild_PcdProgressCodeOsLoaderLoad;
#define _PCD_GET_MODE_32_PcdProgressCodeOsLoaderLoad  _gPcd_FixedAtBuild_PcdProgressCodeOsLoaderLoad
//#define _PCD_SET_MODE_32_PcdProgressCodeOsLoaderLoad  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdProgressCodeOsLoaderStart  641U
#define _PCD_SIZE_PcdProgressCodeOsLoaderStart 4
#define _PCD_GET_MODE_SIZE_PcdProgressCodeOsLoaderStart  _PCD_SIZE_PcdProgressCodeOsLoaderStart 
#define _PCD_VALUE_PcdProgressCodeOsLoaderStart  0x03090002U
extern const  UINT32  _gPcd_FixedAtBuild_PcdProgressCodeOsLoaderStart;
#define _PCD_GET_MODE_32_PcdProgressCodeOsLoaderStart  _gPcd_FixedAtBuild_PcdProgressCodeOsLoaderStart
//#define _PCD_SET_MODE_32_PcdProgressCodeOsLoaderStart  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx  436U
#define _PCD_GET_MODE_16_LnvRequirePswAtReadyToBootEnterMebx  LibPcdGet16(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx)
#define _PCD_GET_MODE_SIZE_LnvRequirePswAtReadyToBootEnterMebx  LibPcdGetSize(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx)
#define _PCD_SET_MODE_16_LnvRequirePswAtReadyToBootEnterMebx(Value)  LibPcdSet16(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx, (Value))
#define _PCD_SET_MODE_16_S_LnvRequirePswAtReadyToBootEnterMebx(Value)  LibPcdSet16S(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx, (Value))

#define _PCD_TOKEN_IsLnvPostDisplayInterface  433U
#define _PCD_GET_MODE_8_IsLnvPostDisplayInterface  LibPcdGet8(_PCD_TOKEN_IsLnvPostDisplayInterface)
#define _PCD_GET_MODE_SIZE_IsLnvPostDisplayInterface  LibPcdGetSize(_PCD_TOKEN_IsLnvPostDisplayInterface)
#define _PCD_SET_MODE_8_IsLnvPostDisplayInterface(Value)  LibPcdSet8(_PCD_TOKEN_IsLnvPostDisplayInterface, (Value))
#define _PCD_SET_MODE_8_S_IsLnvPostDisplayInterface(Value)  LibPcdSet8S(_PCD_TOKEN_IsLnvPostDisplayInterface, (Value))

#define _PCD_TOKEN_PcdForceTseMode  308U
#define _PCD_GET_MODE_BOOL_PcdForceTseMode  LibPcdGetBool(_PCD_TOKEN_PcdForceTseMode)
#define _PCD_GET_MODE_SIZE_PcdForceTseMode  LibPcdGetSize(_PCD_TOKEN_PcdForceTseMode)
#define _PCD_SET_MODE_BOOL_PcdForceTseMode(Value)  LibPcdSetBool(_PCD_TOKEN_PcdForceTseMode, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdForceTseMode(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdForceTseMode, (Value))

#define _PCD_TOKEN_IsLnvTdsInterface  434U
#define _PCD_GET_MODE_BOOL_IsLnvTdsInterface  LibPcdGetBool(_PCD_TOKEN_IsLnvTdsInterface)
#define _PCD_GET_MODE_SIZE_IsLnvTdsInterface  LibPcdGetSize(_PCD_TOKEN_IsLnvTdsInterface)
#define _PCD_SET_MODE_BOOL_IsLnvTdsInterface(Value)  LibPcdSetBool(_PCD_TOKEN_IsLnvTdsInterface, (Value))
#define _PCD_SET_MODE_BOOL_S_IsLnvTdsInterface(Value)  LibPcdSetBoolS(_PCD_TOKEN_IsLnvTdsInterface, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
MiniSetupApplication (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );



#include "EsaFullStrDefs.h"


#ifdef __cplusplus
}
#endif

#endif
