/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_899407D7_99FE_43d8_9A21_79EC328CAC21
#define _AUTOGENH_899407D7_99FE_43d8_9A21_79EC328CAC21

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x899407D7, 0x99FE, 0x43d8, {0x9A, 0x21, 0x79, 0xEC, 0x32, 0x8C, 0xAC, 0x21}}

// Guids
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gAmiTseSetupEnterGuid;
extern EFI_GUID gCpuPcieHobGuid;
extern EFI_GUID gTcssHobGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gSiSetupVariableGuid;
extern EFI_GUID gChipsetInitHobGuid;
extern EFI_GUID gAmiChipsetVariableGuid;
extern EFI_GUID gVmdInfoHobGuid;
extern EFI_GUID gIpuDataHobGuid;
extern EFI_GUID gPchInfoHobGuid;
extern EFI_GUID gDTbtInfoHobGuid;
extern EFI_GUID gFspInfoGuid;
extern EFI_GUID gGraphicsDxeConfigGuid;
extern EFI_GUID gSetupEnterGuid;
extern EFI_GUID gWdtPersistentDataGuid;
extern EFI_GUID gSystemConfigGuid;
extern EFI_GUID gMeInfoSetupGuid;
extern EFI_GUID gIccGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gBootStateGuid;
extern EFI_GUID gAmiTseNVRAMUpdateGuid;
extern EFI_GUID gPchPcieStorageDetectHobGuid;
extern EFI_GUID gScsInfoHobGuid;
extern EFI_GUID gTxtInfoHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gCpuDataHobGuid;
extern EFI_GUID gAmiWrapperSetupVariableGuid;
extern EFI_GUID gEfiImageSecurityDatabaseGuid;
extern EFI_GUID gEfiCertX509Sha256Guid;
extern EFI_GUID gEfiCertX509Sha384Guid;
extern EFI_GUID gEfiCertX509Sha512Guid;
extern EFI_GUID gEfiCertSha256Guid;
extern EFI_GUID gEfiCertX509Guid;
extern EFI_GUID gEfiCertRsa2048Guid;
extern EFI_GUID gEfiHashAlgorithmSha256Guid;
extern EFI_GUID gAmiDeploymentModeNvGuid;
extern EFI_GUID gAmiVendorKeysNvGuid;
extern EFI_GUID gAmiSigOwherGuid;
extern EFI_GUID gTcgInternalflagGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gLenovoGlobalSmiFlashSaveVarGuid;
extern EFI_GUID gLEMHddSecurityConfigVariableGuid;
extern EFI_GUID gEfiIfrTianoGuid;
extern EFI_GUID gAcpiDebugFeaturePkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gLenovoPkgTokenSpaceGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gEdkiiPerformanceMeasurementProtocolGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gAmiChipsetPkgTokenSpaceGuid;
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
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gEfiEventLegacyBootGuid;
extern EFI_GUID gEfiAcpi20TableGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gMeFwHobGuid;
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gMeFirmwareVersionHobGuid;
extern EFI_GUID gLenovoGlobalVariableGuid;
extern EFI_GUID gChassisIntrudeDetHobGuid;
extern EFI_GUID gEfiFileInfoGuid;
extern EFI_GUID gEdkiiIfrBitVarstoreGuid;
extern EFI_GUID gEfiStatusCodeDataTypeStringGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gMeDxeConfigGuid;
extern EFI_GUID gMeEopDoneHobGuid;
extern EFI_GUID gMePreMemPolicyHobGuid;
extern EFI_GUID gMePolicyHobGuid;
extern EFI_GUID gEfiFileSystemInfoGuid;
extern EFI_GUID gEfiNetworkStackSetupGuid;
extern EFI_GUID gEfiDxeServicesTableGuid;
extern EFI_GUID gEfiCertPkcs7Guid;
extern EFI_GUID gAmiPkFileGuid;
extern EFI_GUID gAmiKekFileGuid;
extern EFI_GUID gAmiDbFileGuid;
extern EFI_GUID gAmiDbxFileGuid;
extern EFI_GUID gAmiDbtFileGuid;
extern EFI_GUID gAmiDbrFileGuid;
extern EFI_GUID gEfiManufactureModeVarGuid;

// Protocols
extern EFI_GUID gEfiHiiPackageListProtocolGuid;
extern EFI_GUID gEfiHiiStringProtocolGuid;
extern EFI_GUID gEfiHiiDatabaseProtocolGuid;
extern EFI_GUID gEfiLoadedImageDevicePathProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiHiiConfigAccessProtocolGuid;
extern EFI_GUID gEfiHiiConfigRoutingProtocolGuid;
extern EFI_GUID gEfiPciRootBridgeIoProtocolGuid;
extern EFI_GUID gMemInfoProtocolGuid;
extern EFI_GUID gEfiMpServiceProtocolGuid;
extern EFI_GUID gDxeAmtPolicyGuid;
extern EFI_GUID gEfiDiskInfoProtocolGuid;
extern EFI_GUID gEfiSmbiosProtocolGuid;
extern EFI_GUID gPchSpiProtocolGuid;
extern EFI_GUID gCpuInfoProtocolGuid;
extern EFI_GUID gSaPolicyProtocolGuid;
extern EFI_GUID gDxeMePolicyGuid;
extern EFI_GUID gAmtWrapperProtocolGuid;
extern EFI_GUID gPlatformConfigChangeProtocolGuid;
extern EFI_GUID gEdkiiPlatformSpecificResetFilterProtocolGuid;
extern EFI_GUID gEfiComponentNameProtocolGuid;
extern EFI_GUID gEfiComponentName2ProtocolGuid;
extern EFI_GUID gEfiDriverBindingProtocolGuid;
extern EFI_GUID gEfiEdidDiscoveredProtocolGuid;
extern EFI_GUID gEfiGraphicsOutputProtocolGuid;
extern EFI_GUID gAmiCmosAccessDxeProtocolGuid;
extern EFI_GUID gEfiBlockIoProtocolGuid;
extern EFI_GUID gSdioBusInitProtocolGuid;
extern EFI_GUID gAmiPostManagerProtocolGuid;
extern EFI_GUID gEfiSimpleFileSystemProtocolGuid;
extern EFI_GUID gAmiDigitalSignatureProtocolGuid;
extern EFI_GUID gAmiDeviceGuardSecBootApiGuid;
extern EFI_GUID gEfiLegacyBiosProtocolGuid;
extern EFI_GUID gEdkiiVariableLockProtocolGuid;
extern EFI_GUID gEfiNvmExpressPassThruProtocolGuid;
extern EFI_GUID gEfiPciIoProtocolGuid;
extern EFI_GUID gEfiLEMDiskRelated2ProtocolGuid;
extern EFI_GUID gEfiLEMPostFlagProtocolGuid;
extern EFI_GUID gEfiLEMSataPortOverride2ProtocolGuid;
extern EFI_GUID gCollectBootInfoProtocolGuid;
extern EFI_GUID gSetupItemLinkageTseProtocolGuid;
extern EFI_GUID gEsaInterfacesForTseProtocolGuid;
extern EFI_GUID gAmiSmbiosProtocolGuid;
extern EFI_GUID gMiscFunctionPortingProtocolGuid;
extern EFI_GUID gLEMDeviceInfoProtocolGuid;
extern EFI_GUID gEfiStatusCodeRuntimeProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gEfiSimpleTextOutProtocolGuid;
extern EFI_GUID gEfiHiiFontProtocolGuid;
extern EFI_GUID gEfiUgaDrawProtocolGuid;
extern EFI_GUID gEfiDriverConfigurationProtocolGuid;
extern EFI_GUID gEfiDriverConfiguration2ProtocolGuid;
extern EFI_GUID gEfiDriverDiagnosticsProtocolGuid;
extern EFI_GUID gEfiDriverDiagnostics2ProtocolGuid;
extern EFI_GUID gEfiHiiImageProtocolGuid;
extern EFI_GUID gHeciAccessProtocolGuid;
extern EFI_GUID gHeciProtocolGuid;
extern EFI_GUID gHeciControlProtocolGuid;
extern EFI_GUID gHeciAccessSmmProtocolGuid;
extern EFI_GUID gHeciControlSmmProtocolGuid;
extern EFI_GUID gSmmHeciProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiLoadFileProtocolGuid;
extern EFI_GUID gEfiLoadFile2ProtocolGuid;
extern EFI_GUID gEfiFormBrowser2ProtocolGuid;
extern EFI_GUID gPlatformMeHookProtocolGuid;
extern EFI_GUID gWdtProtocolGuid;
extern EFI_GUID gMeEopDoneProtocolGuid;
extern EFI_GUID gEsaFileBrowserProtocolGuid;

// PPIs
extern EFI_GUID gHeciAccessPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gHeciPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdAcpiDebugAddress  381U
#define _PCD_GET_MODE_32_PcdAcpiDebugAddress  LibPcdGet32(_PCD_TOKEN_PcdAcpiDebugAddress)
#define _PCD_GET_MODE_SIZE_PcdAcpiDebugAddress  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDebugAddress)
#define _PCD_SET_MODE_32_PcdAcpiDebugAddress(Value)  LibPcdSet32(_PCD_TOKEN_PcdAcpiDebugAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdAcpiDebugAddress(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAcpiDebugAddress, (Value))

#define _PCD_TOKEN_PcdPlatformType  212U
#define _PCD_GET_MODE_8_PcdPlatformType  LibPcdGet8(_PCD_TOKEN_PcdPlatformType)
#define _PCD_GET_MODE_SIZE_PcdPlatformType  LibPcdGetSize(_PCD_TOKEN_PcdPlatformType)
#define _PCD_SET_MODE_8_PcdPlatformType(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformType, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformType, (Value))

#define _PCD_TOKEN_PcdBoardType  34U
#define _PCD_GET_MODE_8_PcdBoardType  LibPcdGet8(_PCD_TOKEN_PcdBoardType)
#define _PCD_GET_MODE_SIZE_PcdBoardType  LibPcdGetSize(_PCD_TOKEN_PcdBoardType)
#define _PCD_SET_MODE_8_PcdBoardType(Value)  LibPcdSet8(_PCD_TOKEN_PcdBoardType, (Value))
#define _PCD_SET_MODE_8_S_PcdBoardType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBoardType, (Value))

#define _PCD_TOKEN_PcdDockAttached  61U
#define _PCD_GET_MODE_BOOL_PcdDockAttached  LibPcdGetBool(_PCD_TOKEN_PcdDockAttached)
#define _PCD_GET_MODE_SIZE_PcdDockAttached  LibPcdGetSize(_PCD_TOKEN_PcdDockAttached)
#define _PCD_SET_MODE_BOOL_PcdDockAttached(Value)  LibPcdSetBool(_PCD_TOKEN_PcdDockAttached, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdDockAttached(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdDockAttached, (Value))

#define _PCD_TOKEN_PcdPciExpressBaseAddress  684U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMchBaseAddress  830U
#define _PCD_SIZE_PcdMchBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdMchBaseAddress  _PCD_SIZE_PcdMchBaseAddress 
#define _PCD_VALUE_PcdMchBaseAddress  0xFED10000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdMchBaseAddress;
#define _PCD_GET_MODE_64_PcdMchBaseAddress  _gPcd_FixedAtBuild_PcdMchBaseAddress
//#define _PCD_SET_MODE_64_PcdMchBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDmiBaseAddress  767U
#define _PCD_SIZE_PcdDmiBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdDmiBaseAddress  _PCD_SIZE_PcdDmiBaseAddress 
#define _PCD_VALUE_PcdDmiBaseAddress  0xFEDA0000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdDmiBaseAddress;
#define _PCD_GET_MODE_64_PcdDmiBaseAddress  _gPcd_FixedAtBuild_PcdDmiBaseAddress
//#define _PCD_SET_MODE_64_PcdDmiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSmbiosOemTypeFirmwareVersionInfo  782U
#define _PCD_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo 1
#define _PCD_GET_MODE_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo  _PCD_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo 
#define _PCD_VALUE_PcdSmbiosOemTypeFirmwareVersionInfo  0xDDU
extern const  UINT8  _gPcd_FixedAtBuild_PcdSmbiosOemTypeFirmwareVersionInfo;
#define _PCD_GET_MODE_8_PcdSmbiosOemTypeFirmwareVersionInfo  _gPcd_FixedAtBuild_PcdSmbiosOemTypeFirmwareVersionInfo
//#define _PCD_SET_MODE_8_PcdSmbiosOemTypeFirmwareVersionInfo  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspWrapperEnable  822U
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable  _PCD_SIZE_PcdFspWrapperEnable 
#define _PCD_VALUE_PcdFspWrapperEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdBiosGuardEnable  806U
#define _PCD_SIZE_PcdBiosGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdBiosGuardEnable  _PCD_SIZE_PcdBiosGuardEnable 
#define _PCD_VALUE_PcdBiosGuardEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdBiosGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdBiosGuardEnable  _gPcd_FixedAtBuild_PcdBiosGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdBiosGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTxtEnable  870U
#define _PCD_SIZE_PcdTxtEnable 1
#define _PCD_GET_MODE_SIZE_PcdTxtEnable  _PCD_SIZE_PcdTxtEnable 
#define _PCD_VALUE_PcdTxtEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdTxtEnable;
#define _PCD_GET_MODE_BOOL_PcdTxtEnable  _gPcd_FixedAtBuild_PcdTxtEnable
//#define _PCD_SET_MODE_BOOL_PcdTxtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAmtEnable  804U
#define _PCD_SIZE_PcdAmtEnable 1
#define _PCD_GET_MODE_SIZE_PcdAmtEnable  _PCD_SIZE_PcdAmtEnable 
#define _PCD_VALUE_PcdAmtEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdAmtEnable;
#define _PCD_GET_MODE_BOOL_PcdAmtEnable  _gPcd_FixedAtBuild_PcdAmtEnable
//#define _PCD_SET_MODE_BOOL_PcdAmtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDTbtToPcieRegister  765U
#define _PCD_SIZE_PcdDTbtToPcieRegister 2
#define _PCD_GET_MODE_SIZE_PcdDTbtToPcieRegister  _PCD_SIZE_PcdDTbtToPcieRegister 
#define _PCD_VALUE_PcdDTbtToPcieRegister  0x0548U
extern const  UINT16  _gPcd_FixedAtBuild_PcdDTbtToPcieRegister;
#define _PCD_GET_MODE_16_PcdDTbtToPcieRegister  _gPcd_FixedAtBuild_PcdDTbtToPcieRegister
//#define _PCD_SET_MODE_16_PcdDTbtToPcieRegister  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPcieToDTbtRegister  772U
#define _PCD_SIZE_PcdPcieToDTbtRegister 2
#define _PCD_GET_MODE_SIZE_PcdPcieToDTbtRegister  _PCD_SIZE_PcdPcieToDTbtRegister 
#define _PCD_VALUE_PcdPcieToDTbtRegister  0x054CU
extern const  UINT16  _gPcd_FixedAtBuild_PcdPcieToDTbtRegister;
#define _PCD_GET_MODE_16_PcdPcieToDTbtRegister  _gPcd_FixedAtBuild_PcdPcieToDTbtRegister
//#define _PCD_SET_MODE_16_PcdPcieToDTbtRegister  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEcEspiFlashSharingMode  62U
#define _PCD_GET_MODE_8_PcdEcEspiFlashSharingMode  LibPcdGet8(_PCD_TOKEN_PcdEcEspiFlashSharingMode)
#define _PCD_GET_MODE_SIZE_PcdEcEspiFlashSharingMode  LibPcdGetSize(_PCD_TOKEN_PcdEcEspiFlashSharingMode)
#define _PCD_SET_MODE_8_PcdEcEspiFlashSharingMode(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcEspiFlashSharingMode, (Value))
#define _PCD_SET_MODE_8_S_PcdEcEspiFlashSharingMode(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcEspiFlashSharingMode, (Value))

#define _PCD_TOKEN_PcdDTbtControllerNumber  57U
#define _PCD_GET_MODE_8_PcdDTbtControllerNumber  LibPcdGet8(_PCD_TOKEN_PcdDTbtControllerNumber)
#define _PCD_GET_MODE_SIZE_PcdDTbtControllerNumber  LibPcdGetSize(_PCD_TOKEN_PcdDTbtControllerNumber)
#define _PCD_SET_MODE_8_PcdDTbtControllerNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdDTbtControllerNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdDTbtControllerNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdDTbtControllerNumber, (Value))

#define _PCD_TOKEN_PcdITbtToPcieRegister  827U
#define _PCD_SIZE_PcdITbtToPcieRegister 1
#define _PCD_GET_MODE_SIZE_PcdITbtToPcieRegister  _PCD_SIZE_PcdITbtToPcieRegister 
#define _PCD_VALUE_PcdITbtToPcieRegister  0xECU
extern const  UINT8  _gPcd_FixedAtBuild_PcdITbtToPcieRegister;
#define _PCD_GET_MODE_8_PcdITbtToPcieRegister  _gPcd_FixedAtBuild_PcdITbtToPcieRegister
//#define _PCD_SET_MODE_8_PcdITbtToPcieRegister  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPcieToITbtRegister  831U
#define _PCD_SIZE_PcdPcieToITbtRegister 1
#define _PCD_GET_MODE_SIZE_PcdPcieToITbtRegister  _PCD_SIZE_PcdPcieToITbtRegister 
#define _PCD_VALUE_PcdPcieToITbtRegister  0xF0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdPcieToITbtRegister;
#define _PCD_GET_MODE_8_PcdPcieToITbtRegister  _gPcd_FixedAtBuild_PcdPcieToITbtRegister
//#define _PCD_SET_MODE_8_PcdPcieToITbtRegister  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdITbtRootPortNumber  87U
#define _PCD_GET_MODE_8_PcdITbtRootPortNumber  LibPcdGet8(_PCD_TOKEN_PcdITbtRootPortNumber)
#define _PCD_GET_MODE_SIZE_PcdITbtRootPortNumber  LibPcdGetSize(_PCD_TOKEN_PcdITbtRootPortNumber)
#define _PCD_SET_MODE_8_PcdITbtRootPortNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdITbtRootPortNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdITbtRootPortNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdITbtRootPortNumber, (Value))

#define _PCD_TOKEN_PcdITbtEnable  826U
#define _PCD_SIZE_PcdITbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdITbtEnable  _PCD_SIZE_PcdITbtEnable 
#define _PCD_VALUE_PcdITbtEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdITbtEnable;
#define _PCD_GET_MODE_BOOL_PcdITbtEnable  _gPcd_FixedAtBuild_PcdITbtEnable
//#define _PCD_SET_MODE_BOOL_PcdITbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdUpServerEnable  792U
#define _PCD_SIZE_PcdUpServerEnable 1
#define _PCD_GET_MODE_SIZE_PcdUpServerEnable  _PCD_SIZE_PcdUpServerEnable 
#define _PCD_VALUE_PcdUpServerEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdUpServerEnable;
#define _PCD_GET_MODE_BOOL_PcdUpServerEnable  _gPcd_FixedAtBuild_PcdUpServerEnable
//#define _PCD_SET_MODE_BOOL_PcdUpServerEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspModeSelection  728U
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection  _PCD_SIZE_PcdFspModeSelection 
#define _PCD_VALUE_PcdFspModeSelection  0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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
SetupEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );



#include "SetupStrDefs.h"


#ifdef __cplusplus
}
#endif

#endif
