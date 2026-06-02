/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_56BBC314_B442_4D5A_BA5C_D842DAFDBB24
#define _AUTOGENH_56BBC314_B442_4D5A_BA5C_D842DAFDBB24

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x56BBC314, 0xB442, 0x4D5A, {0xBA, 0x5C, 0xD8, 0x42, 0xDA, 0xFD, 0xBB, 0x24}}

// Guids
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gFastBootFunctionEnabledHobGuid;
extern EFI_GUID gDebugConfigHobGuid;
extern EFI_GUID gTcoWdtHobGuid;
extern EFI_GUID gFastBootExceptionInfoHobGuid;
extern EFI_GUID gDebugConfigVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gSysFwUpdateProgressGuid;
extern EFI_GUID gFvTsnMacAddressGuid;
extern EFI_GUID gMeDisabledEventHobGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiSecurityPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gEdkiiS3SmmInitDoneGuid;
extern EFI_GUID gEdkiiMicrocodePatchHobGuid;
extern EFI_GUID gOverclockingPreMemConfigGuid;
extern EFI_GUID gCpuPowerMgmtVrConfigGuid;
extern EFI_GUID gCpuTestConfigGuid;
extern EFI_GUID gCpuPowerMgmtPsysConfigGuid;
extern EFI_GUID gEdkiiFpdtExtendedFirmwarePerformanceGuid;
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gMeFwHobGuid;
extern EFI_GUID gMePreMemPolicyHobGuid;
extern EFI_GUID gMePolicyHobGuid;
extern EFI_GUID gAmtPolicyHobGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gAmtPeiConfigGuid;
extern EFI_GUID gMeFirmwareVersionHobGuid;
extern EFI_GUID gMeSavedPmconHobGuid;
extern EFI_GUID gTxtInfoHobGuid;
extern EFI_GUID gCpuSgxConfigGuid;
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gCpuTxtPreMemConfigGuid;
extern EFI_GUID gCpuConfigGuid;
extern EFI_GUID gCpuPowerMgmtBasicConfigGuid;
extern EFI_GUID gCpuConfigLibPreMemConfigGuid;
extern EFI_GUID gCpuInitDataHobGuid;
extern EFI_GUID gCpuPowerMgmtCustomConfigGuid;
extern EFI_GUID gCpuPowerMgmtTestConfigGuid;
extern EFI_GUID gTcssHobGuid;
extern EFI_GUID gSaConfigHobGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gTxtPrivateBaseHobGuid;
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gTxtAcmInfoTableGuid;
extern EFI_GUID gBiosGuardConfigGuid;
extern EFI_GUID gIntelSmbiosDataHobGuid;
extern EFI_GUID gHtBistHobGuid;
extern EFI_GUID gSmramCpuDataHeaderGuid;
extern EFI_GUID gPeiAcpiCpuDataGuid;
extern EFI_GUID gEdkiiCpuFeaturesSetDoneGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
extern EFI_GUID gGpioLibUnlockHobGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gAmiChipsetPkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gPcieRpPreMemConfigGuid;
extern EFI_GUID gSiPreMemConfigGuid;
extern EFI_GUID gPciePreMemConfigGuid;
extern EFI_GUID gHybridStorageConfigGuid;
extern EFI_GUID gHybridStorageHobGuid;
extern EFI_GUID gCpuPcieHobGuid;
extern EFI_GUID gPchPcieConfigGuid;
extern EFI_GUID gVtdConfigGuid;
extern EFI_GUID gPciImrHobGuid;
extern EFI_GUID gPmConfigGuid;
extern EFI_GUID gFivrConfigGuid;
extern EFI_GUID gSiConfigGuid;
extern EFI_GUID gP2sbConfigGuid;
extern EFI_GUID gPchGeneralConfigGuid;
extern EFI_GUID gInterruptConfigGuid;
extern EFI_GUID gIoApicConfigGuid;
extern EFI_GUID gTraceHubDataHobGuid;
extern EFI_GUID gIshPreMemConfigGuid;
extern EFI_GUID gSpiConfigGuid;
extern EFI_GUID gCpuDmiPreMemConfigGuid;
extern EFI_GUID gHostBridgePeiPreMemConfigGuid;
extern EFI_GUID gHostBridgePeiConfigGuid;
extern EFI_GUID gSerialIoConfigGuid;
extern EFI_GUID gHybridGraphicsConfigGuid;
extern EFI_GUID gSaPciePeiPreMemConfigGuid;
extern EFI_GUID gSaPciePeiConfigGuid;
extern EFI_GUID gCpuPcieRpPrememConfigGuid;
extern EFI_GUID gCpuPcieRpConfigGuid;
extern EFI_GUID gTcssPeiConfigGuid;
extern EFI_GUID gTcssPeiPreMemConfigGuid;
extern EFI_GUID gGnaConfigGuid;
extern EFI_GUID gPsfConfigGuid;
extern EFI_GUID gIntelSiliconPkgTokenSpaceGuid;
extern EFI_GUID gThcConfigGuid;
extern EFI_GUID gPchTraceHubPreMemConfigGuid;
extern EFI_GUID gCpuTraceHubPreMemConfigGuid;
extern EFI_GUID gWatchDogPreMemConfigGuid;
extern EFI_GUID gUsbConfigGuid;
extern EFI_GUID gUsb2PhyConfigGuid;
extern EFI_GUID gUsb3HsioConfigGuid;
extern EFI_GUID gSmbusPreMemConfigGuid;
extern EFI_GUID gSdCardConfigGuid;
extern EFI_GUID gEmmcConfigGuid;
extern EFI_GUID gUfsConfigGuid;
extern EFI_GUID gSataConfigGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gIshConfigGuid;
extern EFI_GUID gIehConfigGuid;
extern EFI_GUID gHdAudioConfigGuid;
extern EFI_GUID gHdAudioPreMemConfigGuid;
extern EFI_GUID gGbeConfigGuid;
extern EFI_GUID gEspiConfigGuid;
extern EFI_GUID gDciPreMemConfigGuid;
extern EFI_GUID gCnviConfigGuid;
extern EFI_GUID gThermalConfigGuid;
extern EFI_GUID gRtcConfigGuid;
extern EFI_GUID gPeiITbtConfigGuid;
extern EFI_GUID gGraphicsPeiPreMemConfigGuid;
extern EFI_GUID gGraphicsPeiConfigGuid;
extern EFI_GUID gSaMiscPeiPreMemConfigGuid;
extern EFI_GUID gSaMiscPeiConfigGuid;
extern EFI_GUID gCpuPciePeiPreMemConfigGuid;
extern EFI_GUID gPramPreMemConfigGuid;
extern EFI_GUID gMemoryConfigGuid;
extern EFI_GUID gMemoryConfigNoCrcGuid;
extern EFI_GUID gTwoLmPreMemConfigGuid;
extern EFI_GUID gRstConfigGuid;
extern EFI_GUID gFlashProtectionConfigGuid;
extern EFI_GUID gLockDownConfigGuid;
extern EFI_GUID gSerialIrqConfigGuid;
extern EFI_GUID gHsioConfigGuid;
extern EFI_GUID gPchGeneralPreMemConfigGuid;
extern EFI_GUID gLpcPreMemConfigGuid;
extern EFI_GUID gHsioPciePreMemConfigGuid;
extern EFI_GUID gHsioSataPreMemConfigGuid;
extern EFI_GUID gAdrConfigGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gMeEopDoneHobGuid;
extern EFI_GUID gMeDidSentHobGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gFirmwareBootMediaHobGuid;
extern EFI_GUID gPlatformInitFvLocationGuid;
extern EFI_GUID gBootStateAfterCapsuleGuid;
extern EFI_GUID gLenovoGlobalVariableGuid;
extern EFI_GUID gDTbtInfoHobGuid;
extern EFI_GUID gSiSetupVariableGuid;
extern EFI_GUID gMeBiosExtensionSetupGuid;
extern EFI_GUID gAmtForcePushPetPolicyGuid;
extern EFI_GUID gMemoryConfigVariableGuid;
extern EFI_GUID gS3MemoryVariableGuid;
extern EFI_GUID gEfiCapsuleVendorGuid;
extern EFI_GUID gBiosGuardModuleGuid;
extern EFI_GUID gBiosGuardModuleGuidRKLS;
extern EFI_GUID gBiosGuardHobGuid;
extern EFI_GUID gEfiMemoryTypeInformationGuid;
extern EFI_GUID gEfiMemoryOverwriteControlDataGuid;
extern EFI_GUID gTianoLogoGuid;
extern EFI_GUID gTxtApStartupPeiFileGuid;
extern EFI_GUID gTxtBiosAcmPeiFileGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gVmdPeiConfigGuid;
extern EFI_GUID gEfiFmpCapsuleGuid;
extern EFI_GUID gSkipBiosLockForSysFwUpdateGuid;
extern EFI_GUID gVmdInfoHobGuid;
extern EFI_GUID gScsEmmcSoftwareTuningVariableGuid;
extern EFI_GUID gFmpDevicePlatformMonolithicGuid;
extern EFI_GUID gFmpDevicePlatformBiosGuid;
extern EFI_GUID gFmpDevicePlatformMeGuid;
extern EFI_GUID gFmpDevicePlatformBtGAcmGuid;
extern EFI_GUID gFmpDevicePlatformuCodeGuid;
extern EFI_GUID gSaDataHobGuid;
extern EFI_GUID gTelemetryPeiConfigGuid;
extern EFI_GUID gTsnConfigGuid;
extern EFI_GUID gFusaConfigGuid;
extern EFI_GUID gTraceHubConfigVariableGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;
extern EFI_GUID gStartupAcmPeiFileGuid;
extern EFI_GUID gElixirSpringsPatchGuid;
extern EFI_GUID gLzmaCustomDecompressGuid;
extern EFI_GUID gWdtPersistentDataGuid;
extern EFI_GUID gBiosIdGuid;
extern EFI_GUID gAmiChipsetVariableGuid;
extern EFI_GUID gAmiCpuInternalInfoHobGuid;
extern EFI_GUID gPchConfigHobGuid;
extern EFI_GUID gFspHobGuid;
extern EFI_GUID gAmiTcgPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gSiPreMemPolicyReadyPpiGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gEfiPeiResetPpiGuid;
extern EFI_GUID gEfiPeiMasterBootModePpiGuid;
extern EFI_GUID gEfiPeiVirtualBlockIoPpiGuid;
extern EFI_GUID gEfiPeiDeviceRecoveryModulePpiGuid;
extern EFI_GUID gEfiPeiRecoveryModulePpiGuid;
extern EFI_GUID gEfiPeiBootInRecoveryModePpiGuid;
extern EFI_GUID gEfiPeiVirtualBlockIo2PpiGuid;
extern EFI_GUID gSiPreMemDefaultPolicyInitPpiGuid;
extern EFI_GUID gPeiFvCnvDispatchFlagPpiGuid;
extern EFI_GUID gWdtPpiGuid;
extern EFI_GUID gMeBeforeDidSentPpiGuid;
extern EFI_GUID gAmiSbGpioConfigDonePpiGuid;
extern EFI_GUID gPatchConfigurationDataPreMemPpiGuid;
extern EFI_GUID gEdkiiPeiShadowMicrocodePpiGuid;
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gHeciPpiGuid;
extern EFI_GUID gMbpSensitivePpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gEfiPeiMpServicesPpiGuid;
extern EFI_GUID gPeiTxtMemoryUnlockedPpiGuid;
extern EFI_GUID gPeiTxtReadyToRunMemoryInitPpiGuid;
extern EFI_GUID gPeiTpmInitializedPpiGuid;
extern EFI_GUID gPeiTpmInitializationDonePpiGuid;
extern EFI_GUID gEfiSecPlatformInformationPpiGuid;
extern EFI_GUID gCompatibleMemoryInitPpiGuid;
extern EFI_GUID gSiPolicyReadyPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gEdkiiPlatformSpecificResetHandlerPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gPeiDTbtPolicyPpiGuid;
extern EFI_GUID gFspmArchConfigPpiGuid;
extern EFI_GUID gReadyForGopConfigPpiGuid;
extern EFI_GUID gAmiPeiSbCustomPpiGuid;
extern EFI_GUID gAmiPeiNbCustomPpiGuid;
extern EFI_GUID gSiDefaultPolicyInitPpiGuid;
extern EFI_GUID gEfiPeiStallPpiGuid;
extern EFI_GUID gAmiPeiEndOfMemDetectGuid;
extern EFI_GUID gAmiPeiBeforeMrcGuid;
extern EFI_GUID gAmiPeiAfterMrcGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gBoardModuleTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspModeSelection  783U
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection  _PCD_SIZE_PcdFspModeSelection 
#define _PCD_VALUE_PcdFspModeSelection  0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdNct677FPresent  871U
#define _PCD_SIZE_PcdNct677FPresent 1
#define _PCD_GET_MODE_SIZE_PcdNct677FPresent  _PCD_SIZE_PcdNct677FPresent 
#define _PCD_VALUE_PcdNct677FPresent  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdNct677FPresent;
#define _PCD_GET_MODE_BOOL_PcdNct677FPresent  _gPcd_FixedAtBuild_PcdNct677FPresent
//#define _PCD_SET_MODE_BOOL_PcdNct677FPresent  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEcExtraIoBase  860U
#define _PCD_SIZE_PcdEcExtraIoBase 2
#define _PCD_GET_MODE_SIZE_PcdEcExtraIoBase  _PCD_SIZE_PcdEcExtraIoBase 
#define _PCD_VALUE_PcdEcExtraIoBase  0x6A0U
extern const  UINT16  _gPcd_FixedAtBuild_PcdEcExtraIoBase;
#define _PCD_GET_MODE_16_PcdEcExtraIoBase  _gPcd_FixedAtBuild_PcdEcExtraIoBase
//#define _PCD_SET_MODE_16_PcdEcExtraIoBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformInitPreMem  320U
#define _PCD_GET_MODE_BOOL_PcdPlatformInitPreMem  LibPcdGetBool(_PCD_TOKEN_PcdPlatformInitPreMem)
#define _PCD_GET_MODE_SIZE_PcdPlatformInitPreMem  LibPcdGetSize(_PCD_TOKEN_PcdPlatformInitPreMem)
#define _PCD_SET_MODE_BOOL_PcdPlatformInitPreMem(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPlatformInitPreMem, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPlatformInitPreMem(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPlatformInitPreMem, (Value))

#define _PCD_TOKEN_PcdBiosVersion  18U
#define _PCD_GET_MODE_PTR_PcdBiosVersion  LibPcdGetPtr(_PCD_TOKEN_PcdBiosVersion)
#define _PCD_GET_MODE_SIZE_PcdBiosVersion  LibPcdGetSize(_PCD_TOKEN_PcdBiosVersion)
#define _PCD_SET_MODE_PTR_PcdBiosVersion(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdBiosVersion, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdBiosVersion(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdBiosVersion, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdReleaseDate  221U
#define _PCD_GET_MODE_PTR_PcdReleaseDate  LibPcdGetPtr(_PCD_TOKEN_PcdReleaseDate)
#define _PCD_GET_MODE_SIZE_PcdReleaseDate  LibPcdGetSize(_PCD_TOKEN_PcdReleaseDate)
#define _PCD_SET_MODE_PTR_PcdReleaseDate(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdReleaseDate, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdReleaseDate(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdReleaseDate, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdReleaseTime  222U
#define _PCD_GET_MODE_PTR_PcdReleaseTime  LibPcdGetPtr(_PCD_TOKEN_PcdReleaseTime)
#define _PCD_GET_MODE_SIZE_PcdReleaseTime  LibPcdGetSize(_PCD_TOKEN_PcdReleaseTime)
#define _PCD_SET_MODE_PTR_PcdReleaseTime(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdReleaseTime, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdReleaseTime(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdReleaseTime, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdEcPresent  72U
#define _PCD_GET_MODE_BOOL_PcdEcPresent  LibPcdGetBool(_PCD_TOKEN_PcdEcPresent)
#define _PCD_GET_MODE_SIZE_PcdEcPresent  LibPcdGetSize(_PCD_TOKEN_PcdEcPresent)
#define _PCD_SET_MODE_BOOL_PcdEcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdEcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdEcPresent, (Value))

#define _PCD_TOKEN_PcdDTbtEnable  853U
#define _PCD_SIZE_PcdDTbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdDTbtEnable  _PCD_SIZE_PcdDTbtEnable 
#define _PCD_VALUE_PcdDTbtEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdDTbtEnable;
#define _PCD_GET_MODE_BOOL_PcdDTbtEnable  _gPcd_FixedAtBuild_PcdDTbtEnable
//#define _PCD_SET_MODE_BOOL_PcdDTbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdRamDebugEnable  882U
#define _PCD_SIZE_PcdRamDebugEnable 1
#define _PCD_GET_MODE_SIZE_PcdRamDebugEnable  _PCD_SIZE_PcdRamDebugEnable 
#define _PCD_VALUE_PcdRamDebugEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdRamDebugEnable;
#define _PCD_GET_MODE_BOOL_PcdRamDebugEnable  _gPcd_FixedAtBuild_PcdRamDebugEnable
//#define _PCD_SET_MODE_BOOL_PcdRamDebugEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialPortEnable  884U
#define _PCD_SIZE_PcdSerialPortEnable 1
#define _PCD_GET_MODE_SIZE_PcdSerialPortEnable  _PCD_SIZE_PcdSerialPortEnable 
#define _PCD_VALUE_PcdSerialPortEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSerialPortEnable;
#define _PCD_GET_MODE_BOOL_PcdSerialPortEnable  _gPcd_FixedAtBuild_PcdSerialPortEnable
//#define _PCD_SET_MODE_BOOL_PcdSerialPortEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdUsb3SerialStatusCodeEnable  899U
#define _PCD_SIZE_PcdUsb3SerialStatusCodeEnable 1
#define _PCD_GET_MODE_SIZE_PcdUsb3SerialStatusCodeEnable  _PCD_SIZE_PcdUsb3SerialStatusCodeEnable 
#define _PCD_VALUE_PcdUsb3SerialStatusCodeEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdUsb3SerialStatusCodeEnable;
#define _PCD_GET_MODE_BOOL_PcdUsb3SerialStatusCodeEnable  _gPcd_FixedAtBuild_PcdUsb3SerialStatusCodeEnable
//#define _PCD_SET_MODE_BOOL_PcdUsb3SerialStatusCodeEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartEnable  968U
#define _PCD_SIZE_PcdSerialIoUartEnable 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartEnable  _PCD_SIZE_PcdSerialIoUartEnable 
#define _PCD_VALUE_PcdSerialIoUartEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSerialIoUartEnable;
#define _PCD_GET_MODE_BOOL_PcdSerialIoUartEnable  _gPcd_FixedAtBuild_PcdSerialIoUartEnable
//#define _PCD_SET_MODE_BOOL_PcdSerialIoUartEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPcieWwanEnable  191U
#define _PCD_GET_MODE_BOOL_PcdPcieWwanEnable  LibPcdGetBool(_PCD_TOKEN_PcdPcieWwanEnable)
#define _PCD_GET_MODE_SIZE_PcdPcieWwanEnable  LibPcdGetSize(_PCD_TOKEN_PcdPcieWwanEnable)
#define _PCD_SET_MODE_BOOL_PcdPcieWwanEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieWwanEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieWwanEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieWwanEnable, (Value))

#define _PCD_TOKEN_PcdWwanResetWorkaround  291U
#define _PCD_GET_MODE_BOOL_PcdWwanResetWorkaround  LibPcdGetBool(_PCD_TOKEN_PcdWwanResetWorkaround)
#define _PCD_GET_MODE_SIZE_PcdWwanResetWorkaround  LibPcdGetSize(_PCD_TOKEN_PcdWwanResetWorkaround)
#define _PCD_SET_MODE_BOOL_PcdWwanResetWorkaround(Value)  LibPcdSetBool(_PCD_TOKEN_PcdWwanResetWorkaround, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdWwanResetWorkaround(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdWwanResetWorkaround, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMem  277U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMem
#define _PCD_GET_MODE_32_PcdBoardGpioTableWwanOnEarlyPreMem  LibPcdGetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOnEarlyPreMem LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem)
#define _PCD_SET_MODE_32_PcdBoardGpioTableWwanOnEarlyPreMem(Value)  LibPcdSetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableWwanOnEarlyPreMem(Value)  LibPcdSetEx32S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMemSize  278U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMemSize
#define _PCD_GET_MODE_16_PcdBoardGpioTableWwanOnEarlyPreMemSize  LibPcdGetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOnEarlyPreMemSize LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize)
#define _PCD_SET_MODE_16_PcdBoardGpioTableWwanOnEarlyPreMemSize(Value)  LibPcdSetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableWwanOnEarlyPreMemSize(Value)  LibPcdSetEx16S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMem  279U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMem
#define _PCD_GET_MODE_32_PcdBoardGpioTableWwanOffEarlyPreMem  LibPcdGetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOffEarlyPreMem LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem)
#define _PCD_SET_MODE_32_PcdBoardGpioTableWwanOffEarlyPreMem(Value)  LibPcdSetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableWwanOffEarlyPreMem(Value)  LibPcdSetEx32S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMemSize  280U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMemSize
#define _PCD_GET_MODE_16_PcdBoardGpioTableWwanOffEarlyPreMemSize  LibPcdGetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOffEarlyPreMemSize LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize)
#define _PCD_SET_MODE_16_PcdBoardGpioTableWwanOffEarlyPreMemSize(Value)  LibPcdSetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableWwanOffEarlyPreMemSize(Value)  LibPcdSetEx16S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize, (Value))

#define _PCD_TOKEN_PcdPlatformType  212U
#define _PCD_GET_MODE_8_PcdPlatformType  LibPcdGet8(_PCD_TOKEN_PcdPlatformType)
#define _PCD_GET_MODE_SIZE_PcdPlatformType  LibPcdGetSize(_PCD_TOKEN_PcdPlatformType)
#define _PCD_SET_MODE_8_PcdPlatformType(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformType, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformType, (Value))

#define _PCD_TOKEN_PcdWwanBbrstGpio  284U
#define _PCD_GET_MODE_32_PcdWwanBbrstGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanBbrstGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanBbrstGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanBbrstGpio)
#define _PCD_SET_MODE_32_PcdWwanBbrstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanBbrstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanBbrstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanBbrstGpio, (Value))

#define _PCD_TOKEN_PcdCRBIdleByPass  298U
#define _PCD_GET_MODE_8_PcdCRBIdleByPass  LibPcdGet8(_PCD_TOKEN_PcdCRBIdleByPass)
#define _PCD_GET_MODE_SIZE_PcdCRBIdleByPass  LibPcdGetSize(_PCD_TOKEN_PcdCRBIdleByPass)
#define _PCD_SET_MODE_8_PcdCRBIdleByPass(Value)  LibPcdSet8(_PCD_TOKEN_PcdCRBIdleByPass, (Value))
#define _PCD_SET_MODE_8_S_PcdCRBIdleByPass(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCRBIdleByPass, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionCpuTemp  281U
#define _PCD_TOKEN_PcdEcFailSafeActionCpuTemp  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionCpuTemp
#define _PCD_GET_MODE_8_PcdEcFailSafeActionCpuTemp  LibPcdGetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp)
#define _PCD_GET_MODE_SIZE_PcdEcFailSafeActionCpuTemp LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp)
#define _PCD_SET_MODE_8_PcdEcFailSafeActionCpuTemp(Value)  LibPcdSetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp, (Value))
#define _PCD_SET_MODE_8_S_PcdEcFailSafeActionCpuTemp(Value)  LibPcdSetEx8S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionFanPwm  282U
#define _PCD_TOKEN_PcdEcFailSafeActionFanPwm  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionFanPwm
#define _PCD_GET_MODE_8_PcdEcFailSafeActionFanPwm  LibPcdGetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm)
#define _PCD_GET_MODE_SIZE_PcdEcFailSafeActionFanPwm LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm)
#define _PCD_SET_MODE_8_PcdEcFailSafeActionFanPwm(Value)  LibPcdSetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm, (Value))
#define _PCD_SET_MODE_8_S_PcdEcFailSafeActionFanPwm(Value)  LibPcdSetEx8S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm, (Value))

#define _PCD_TOKEN_PcdStatusCodeUseSerial  297U
#define _PCD_GET_MODE_BOOL_PcdStatusCodeUseSerial  LibPcdGetBool(_PCD_TOKEN_PcdStatusCodeUseSerial)
#define _PCD_GET_MODE_SIZE_PcdStatusCodeUseSerial  LibPcdGetSize(_PCD_TOKEN_PcdStatusCodeUseSerial)
#define _PCD_SET_MODE_BOOL_PcdStatusCodeUseSerial(Value)  LibPcdSetBool(_PCD_TOKEN_PcdStatusCodeUseSerial, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdStatusCodeUseSerial(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdStatusCodeUseSerial, (Value))

#define _PCD_TOKEN_PcdStatusCodeUseTraceHub  1003U
#define _PCD_SIZE_PcdStatusCodeUseTraceHub 1
#define _PCD_GET_MODE_SIZE_PcdStatusCodeUseTraceHub  _PCD_SIZE_PcdStatusCodeUseTraceHub 
#define _PCD_VALUE_PcdStatusCodeUseTraceHub  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdStatusCodeUseTraceHub;
#define _PCD_GET_MODE_BOOL_PcdStatusCodeUseTraceHub  _gPcd_FixedAtBuild_PcdStatusCodeUseTraceHub
//#define _PCD_SET_MODE_BOOL_PcdStatusCodeUseTraceHub  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdResiliencyEnable  957U
#define _PCD_SIZE_PcdResiliencyEnable 1
#define _PCD_GET_MODE_SIZE_PcdResiliencyEnable  _PCD_SIZE_PcdResiliencyEnable 
#define _PCD_VALUE_PcdResiliencyEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdResiliencyEnable;
#define _PCD_GET_MODE_BOOL_PcdResiliencyEnable  _gPcd_FixedAtBuild_PcdResiliencyEnable
//#define _PCD_SET_MODE_BOOL_PcdResiliencyEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdBoardGpioTableWwanOnEarlyPreMem_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMem:0 \
  )

#define __PCD_PcdBoardGpioTableWwanOnEarlyPreMemSize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMemSize:0 \
  )

#define __PCD_PcdBoardGpioTableWwanOffEarlyPreMem_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMem:0 \
  )

#define __PCD_PcdBoardGpioTableWwanOffEarlyPreMemSize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMemSize:0 \
  )

#define __PCD_PcdEcFailSafeActionCpuTemp_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionCpuTemp:0 \
  )

#define __PCD_PcdEcFailSafeActionFanPwm_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionFanPwm:0 \
  )

#define __PCD_PcdBoardGpioTableWwanOnEarlyPreMem_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMem:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardGpioTableWwanOnEarlyPreMem(GuidPtr)   __PCD_PcdBoardGpioTableWwanOnEarlyPreMem_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardGpioTableWwanOnEarlyPreMem_ADDR_CMP(GuidPtr) : __PCD_PcdBoardGpioTableWwanOnEarlyPreMem_VAL_CMP(GuidPtr)  

#define __PCD_PcdBoardGpioTableWwanOnEarlyPreMemSize_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMemSize:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardGpioTableWwanOnEarlyPreMemSize(GuidPtr)   __PCD_PcdBoardGpioTableWwanOnEarlyPreMemSize_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardGpioTableWwanOnEarlyPreMemSize_ADDR_CMP(GuidPtr) : __PCD_PcdBoardGpioTableWwanOnEarlyPreMemSize_VAL_CMP(GuidPtr)  

#define __PCD_PcdBoardGpioTableWwanOffEarlyPreMem_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMem:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardGpioTableWwanOffEarlyPreMem(GuidPtr)   __PCD_PcdBoardGpioTableWwanOffEarlyPreMem_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardGpioTableWwanOffEarlyPreMem_ADDR_CMP(GuidPtr) : __PCD_PcdBoardGpioTableWwanOffEarlyPreMem_VAL_CMP(GuidPtr)  

#define __PCD_PcdBoardGpioTableWwanOffEarlyPreMemSize_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMemSize:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardGpioTableWwanOffEarlyPreMemSize(GuidPtr)   __PCD_PcdBoardGpioTableWwanOffEarlyPreMemSize_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardGpioTableWwanOffEarlyPreMemSize_ADDR_CMP(GuidPtr) : __PCD_PcdBoardGpioTableWwanOffEarlyPreMemSize_VAL_CMP(GuidPtr)  

#define __PCD_PcdEcFailSafeActionCpuTemp_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionCpuTemp:0 \
  )
#define _PCD_TOKEN_EX_PcdEcFailSafeActionCpuTemp(GuidPtr)   __PCD_PcdEcFailSafeActionCpuTemp_ADDR_CMP(GuidPtr) ? __PCD_PcdEcFailSafeActionCpuTemp_ADDR_CMP(GuidPtr) : __PCD_PcdEcFailSafeActionCpuTemp_VAL_CMP(GuidPtr)  

#define __PCD_PcdEcFailSafeActionFanPwm_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionFanPwm:0 \
  )
#define _PCD_TOKEN_EX_PcdEcFailSafeActionFanPwm(GuidPtr)   __PCD_PcdEcFailSafeActionFanPwm_ADDR_CMP(GuidPtr) ? __PCD_PcdEcFailSafeActionFanPwm_ADDR_CMP(GuidPtr) : __PCD_PcdEcFailSafeActionFanPwm_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
PlatformInitAdvancedPreMemEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
