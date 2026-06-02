/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_314EE04C_1106_4DC6_ACBC_CF19C0DBC5CC
#define _AUTOGENH_314EE04C_1106_4DC6_ACBC_CF19C0DBC5CC

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x314EE04C, 0x1106, 0x4DC6, {0xAC, 0xBC, 0xCF, 0x19, 0xC0, 0xDB, 0xC5, 0xCC}}

// Guids
extern EFI_GUID gEfiSmmSmramMemoryGuid;
extern EFI_GUID gAttemptUsbFirstHotkeyInfoHobGuid;
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gTcssHobGuid;
extern EFI_GUID gPmcCrashLogDataBufferHobGuid;
extern EFI_GUID gCpuCrashLogDataBufferHobGuid;
extern EFI_GUID gPlatformInitFvLocationGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gAmiBoardIdHobGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gEfiSecurityPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;
extern EFI_GUID gIntelSiliconPkgTokenSpaceGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gEdkiiS3SmmInitDoneGuid;
extern EFI_GUID gEdkiiMicrocodePatchHobGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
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
extern EFI_GUID gCpuTxtPreMemConfigGuid;
extern EFI_GUID gCpuConfigGuid;
extern EFI_GUID gCpuPowerMgmtBasicConfigGuid;
extern EFI_GUID gCpuConfigLibPreMemConfigGuid;
extern EFI_GUID gCpuInitDataHobGuid;
extern EFI_GUID gCpuPowerMgmtCustomConfigGuid;
extern EFI_GUID gCpuPowerMgmtTestConfigGuid;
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
extern EFI_GUID gMeEopDoneHobGuid;
extern EFI_GUID gMeDidSentHobGuid;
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
extern EFI_GUID gGpioCheckConflictHobGuid;
extern EFI_GUID gGpioLibUnlockHobGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gAmiChipsetPkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gFirmwareBootMediaHobGuid;
extern EFI_GUID gBootStateAfterCapsuleGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gDTbtInfoHobGuid;
extern EFI_GUID gLenovoGlobalVariableGuid;
extern EFI_GUID gSiSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gTxtApStartupPeiFileGuid;
extern EFI_GUID gTxtBiosAcmPeiFileGuid;
extern EFI_GUID gStartupAcmPeiFileGuid;
extern EFI_GUID gBiosGuardHobGuid;
extern EFI_GUID gElixirSpringsPatchGuid;
extern EFI_GUID gMeBiosExtensionSetupGuid;
extern EFI_GUID gAmtForcePushPetPolicyGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gMemoryConfigVariableGuid;
extern EFI_GUID gS3MemoryVariableGuid;
extern EFI_GUID gEfiCapsuleVendorGuid;
extern EFI_GUID gBiosGuardModuleGuid;
extern EFI_GUID gBiosGuardModuleGuidRKLS;
extern EFI_GUID gEfiMemoryTypeInformationGuid;
extern EFI_GUID gEfiMemoryOverwriteControlDataGuid;
extern EFI_GUID gDebugConfigVariableGuid;
extern EFI_GUID gTianoLogoGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gVmdPeiConfigGuid;
extern EFI_GUID gEfiFmpCapsuleGuid;
extern EFI_GUID gSkipBiosLockForSysFwUpdateGuid;
extern EFI_GUID gVmdInfoHobGuid;
extern EFI_GUID gScsEmmcSoftwareTuningVariableGuid;
extern EFI_GUID gSysFwUpdateProgressGuid;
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
extern EFI_GUID gLzmaCustomDecompressGuid;
extern EFI_GUID gIntelFsp2PkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetVariableGuid;
extern EFI_GUID gAmiCpuInternalInfoHobGuid;
extern EFI_GUID gPchConfigHobGuid;
extern EFI_GUID gFspHobGuid;
extern EFI_GUID gAmiTcgPkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiFirmwareVolumeBlock2ProtocolGuid;

// PPIs
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gSiDefaultPolicyInitPpiGuid;
extern EFI_GUID gPeiGraphicsPlatformPpiGuid;
extern EFI_GUID gFspSiliconInitDonePpiGuid;
extern EFI_GUID gEdkiiPeiShadowMicrocodePpiGuid;
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gHeciPpiGuid;
extern EFI_GUID gMbpSensitivePpiGuid;
extern EFI_GUID gWdtPpiGuid;
extern EFI_GUID gEfiPeiMpServicesPpiGuid;
extern EFI_GUID gPeiTxtMemoryUnlockedPpiGuid;
extern EFI_GUID gPeiTxtReadyToRunMemoryInitPpiGuid;
extern EFI_GUID gPeiTpmInitializedPpiGuid;
extern EFI_GUID gPeiTpmInitializationDonePpiGuid;
extern EFI_GUID gEfiPeiMasterBootModePpiGuid;
extern EFI_GUID gEfiSecPlatformInformationPpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gCompatibleMemoryInitPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gEdkiiPlatformSpecificResetHandlerPpiGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gSiPolicyReadyPpiGuid;
extern EFI_GUID gSiPreMemPolicyReadyPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gPeiDTbtPolicyPpiGuid;
extern EFI_GUID gFspmArchConfigPpiGuid;
extern EFI_GUID gReadyForGopConfigPpiGuid;
extern EFI_GUID gAmiPeiSbCustomPpiGuid;
extern EFI_GUID gAmiPeiNbCustomPpiGuid;
extern EFI_GUID gSiPreMemDefaultPolicyInitPpiGuid;
extern EFI_GUID gEfiPeiStallPpiGuid;
extern EFI_GUID gAmiPeiEndOfMemDetectGuid;
extern EFI_GUID gAmiPeiBeforeMrcGuid;
extern EFI_GUID gAmiPeiAfterMrcGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gEfiSecurityPkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdFspModeSelection  783U
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection  _PCD_SIZE_PcdFspModeSelection 
#define _PCD_VALUE_PcdFspModeSelection  0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdITbtEnable  942U
#define _PCD_SIZE_PcdITbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdITbtEnable  _PCD_SIZE_PcdITbtEnable 
#define _PCD_VALUE_PcdITbtEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdITbtEnable;
#define _PCD_GET_MODE_BOOL_PcdITbtEnable  _gPcd_FixedAtBuild_PcdITbtEnable
//#define _PCD_SET_MODE_BOOL_PcdITbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiliconInitTempMemBaseAddr  980U
#define _PCD_SIZE_PcdSiliconInitTempMemBaseAddr 4
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempMemBaseAddr  _PCD_SIZE_PcdSiliconInitTempMemBaseAddr 
#define _PCD_VALUE_PcdSiliconInitTempMemBaseAddr  0xFE600000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr;
#define _PCD_GET_MODE_32_PcdSiliconInitTempMemBaseAddr  _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr
//#define _PCD_SET_MODE_32_PcdSiliconInitTempMemBaseAddr  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEmbeddedEnable  932U
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable  _PCD_SIZE_PcdEmbeddedEnable 
#define _PCD_VALUE_PcdEmbeddedEnable  0x0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEcPresent  72U
#define _PCD_GET_MODE_BOOL_PcdEcPresent  LibPcdGetBool(_PCD_TOKEN_PcdEcPresent)
#define _PCD_GET_MODE_SIZE_PcdEcPresent  LibPcdGetSize(_PCD_TOKEN_PcdEcPresent)
#define _PCD_SET_MODE_BOOL_PcdEcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdEcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdEcPresent, (Value))

#define _PCD_TOKEN_PcdBoardPmcPdEnable  31U
#define _PCD_GET_MODE_BOOL_PcdBoardPmcPdEnable  LibPcdGetBool(_PCD_TOKEN_PcdBoardPmcPdEnable)
#define _PCD_GET_MODE_SIZE_PcdBoardPmcPdEnable  LibPcdGetSize(_PCD_TOKEN_PcdBoardPmcPdEnable)
#define _PCD_SET_MODE_BOOL_PcdBoardPmcPdEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdBoardPmcPdEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdBoardPmcPdEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdBoardPmcPdEnable, (Value))

#define _PCD_TOKEN_PcdFspWrapperEnable  937U
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable  _PCD_SIZE_PcdFspWrapperEnable 
#define _PCD_VALUE_PcdFspWrapperEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gEfiSecurityPkgTokenSpaceGuid_PcdFirmwareDebuggerInitialized  65545U
#define _PCD_TOKEN_PcdFirmwareDebuggerInitialized  _PCD_TOKEN_gEfiSecurityPkgTokenSpaceGuid_PcdFirmwareDebuggerInitialized
#define _PCD_GET_MODE_BOOL_PcdFirmwareDebuggerInitialized  LibPcdGetExBool(&gEfiSecurityPkgTokenSpaceGuid, _PCD_TOKEN_PcdFirmwareDebuggerInitialized)
#define _PCD_GET_MODE_SIZE_PcdFirmwareDebuggerInitialized LibPcdGetExSize(&gEfiSecurityPkgTokenSpaceGuid, _PCD_TOKEN_PcdFirmwareDebuggerInitialized)
#define _PCD_SET_MODE_BOOL_PcdFirmwareDebuggerInitialized(Value)  LibPcdSetExBool(&gEfiSecurityPkgTokenSpaceGuid, _PCD_TOKEN_PcdFirmwareDebuggerInitialized, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdFirmwareDebuggerInitialized(Value)  LibPcdSetExBoolS(&gEfiSecurityPkgTokenSpaceGuid, _PCD_TOKEN_PcdFirmwareDebuggerInitialized, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableTouchPanel1  23U
#define _PCD_GET_MODE_32_PcdBoardGpioTableTouchPanel1  LibPcdGet32(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableTouchPanel1  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1)
#define _PCD_SET_MODE_32_PcdBoardGpioTableTouchPanel1(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableTouchPanel1(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableTouchPanel1Size  24U
#define _PCD_GET_MODE_16_PcdBoardGpioTableTouchPanel1Size  LibPcdGet16(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1Size)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableTouchPanel1Size  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1Size)
#define _PCD_SET_MODE_16_PcdBoardGpioTableTouchPanel1Size(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1Size, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableTouchPanel1Size(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1Size, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableTouchPanel2  25U
#define _PCD_GET_MODE_32_PcdBoardGpioTableTouchPanel2  LibPcdGet32(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableTouchPanel2  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2)
#define _PCD_SET_MODE_32_PcdBoardGpioTableTouchPanel2(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableTouchPanel2(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableTouchPanel2Size  26U
#define _PCD_GET_MODE_16_PcdBoardGpioTableTouchPanel2Size  LibPcdGet16(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2Size)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableTouchPanel2Size  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2Size)
#define _PCD_SET_MODE_16_PcdBoardGpioTableTouchPanel2Size(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2Size, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableTouchPanel2Size(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2Size, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableTsnDevice  27U
#define _PCD_GET_MODE_32_PcdBoardGpioTableTsnDevice  LibPcdGet32(_PCD_TOKEN_PcdBoardGpioTableTsnDevice)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableTsnDevice  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableTsnDevice)
#define _PCD_SET_MODE_32_PcdBoardGpioTableTsnDevice(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardGpioTableTsnDevice, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableTsnDevice(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardGpioTableTsnDevice, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableTsnDeviceSize  28U
#define _PCD_GET_MODE_16_PcdBoardGpioTableTsnDeviceSize  LibPcdGet16(_PCD_TOKEN_PcdBoardGpioTableTsnDeviceSize)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableTsnDeviceSize  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableTsnDeviceSize)
#define _PCD_SET_MODE_16_PcdBoardGpioTableTsnDeviceSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardGpioTableTsnDeviceSize, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableTsnDeviceSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardGpioTableTsnDeviceSize, (Value))

#define _PCD_TOKEN_PcdBoardId  29U
#define _PCD_GET_MODE_16_PcdBoardId  LibPcdGet16(_PCD_TOKEN_PcdBoardId)
#define _PCD_GET_MODE_SIZE_PcdBoardId  LibPcdGetSize(_PCD_TOKEN_PcdBoardId)
#define _PCD_SET_MODE_16_PcdBoardId(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardId, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardId(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardId, (Value))

#define _PCD_TOKEN_PcdDiscreteBtModule  59U
#define _PCD_GET_MODE_8_PcdDiscreteBtModule  LibPcdGet8(_PCD_TOKEN_PcdDiscreteBtModule)
#define _PCD_GET_MODE_SIZE_PcdDiscreteBtModule  LibPcdGetSize(_PCD_TOKEN_PcdDiscreteBtModule)
#define _PCD_SET_MODE_8_PcdDiscreteBtModule(Value)  LibPcdSet8(_PCD_TOKEN_PcdDiscreteBtModule, (Value))
#define _PCD_SET_MODE_8_S_PcdDiscreteBtModule(Value)  LibPcdSet8S(_PCD_TOKEN_PcdDiscreteBtModule, (Value))

#define _PCD_TOKEN_PcdMipiCamGpioEnable  91U
#define _PCD_GET_MODE_BOOL_PcdMipiCamGpioEnable  LibPcdGetBool(_PCD_TOKEN_PcdMipiCamGpioEnable)
#define _PCD_GET_MODE_SIZE_PcdMipiCamGpioEnable  LibPcdGetSize(_PCD_TOKEN_PcdMipiCamGpioEnable)
#define _PCD_SET_MODE_BOOL_PcdMipiCamGpioEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMipiCamGpioEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMipiCamGpioEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMipiCamGpioEnable, (Value))

#define _PCD_TOKEN_PcdPlatformFlavor  210U
#define _PCD_GET_MODE_8_PcdPlatformFlavor  LibPcdGet8(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_GET_MODE_SIZE_PcdPlatformFlavor  LibPcdGetSize(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_SET_MODE_8_PcdPlatformFlavor(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformFlavor(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformFlavor, (Value))

#define _PCD_TOKEN_PcdPlatformType  212U
#define _PCD_GET_MODE_8_PcdPlatformType  LibPcdGet8(_PCD_TOKEN_PcdPlatformType)
#define _PCD_GET_MODE_SIZE_PcdPlatformType  LibPcdGetSize(_PCD_TOKEN_PcdPlatformType)
#define _PCD_SET_MODE_8_PcdPlatformType(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformType, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformType, (Value))

#define _PCD_TOKEN_PcdCnviEnGpio  42U
#define _PCD_GET_MODE_32_PcdCnviEnGpio  LibPcdGet32(_PCD_TOKEN_PcdCnviEnGpio)
#define _PCD_GET_MODE_SIZE_PcdCnviEnGpio  LibPcdGetSize(_PCD_TOKEN_PcdCnviEnGpio)
#define _PCD_SET_MODE_32_PcdCnviEnGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdCnviEnGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdCnviEnGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdCnviEnGpio, (Value))

#define _PCD_TOKEN_PcdCnviEnGpioPolarity  43U
#define _PCD_GET_MODE_BOOL_PcdCnviEnGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdCnviEnGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdCnviEnGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdCnviEnGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdCnviEnGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdCnviEnGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdCnviEnGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdCnviEnGpioPolarity, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableCnvd  21U
#define _PCD_GET_MODE_32_PcdBoardGpioTableCnvd  LibPcdGet32(_PCD_TOKEN_PcdBoardGpioTableCnvd)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableCnvd  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableCnvd)
#define _PCD_SET_MODE_32_PcdBoardGpioTableCnvd(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardGpioTableCnvd, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableCnvd(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardGpioTableCnvd, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableCnvdSize  22U
#define _PCD_GET_MODE_16_PcdBoardGpioTableCnvdSize  LibPcdGet16(_PCD_TOKEN_PcdBoardGpioTableCnvdSize)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableCnvdSize  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableCnvdSize)
#define _PCD_SET_MODE_16_PcdBoardGpioTableCnvdSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardGpioTableCnvdSize, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableCnvdSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardGpioTableCnvdSize, (Value))

#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPciReservedIobase  819U
#define _PCD_SIZE_PcdPciReservedIobase 2
#define _PCD_GET_MODE_SIZE_PcdPciReservedIobase  _PCD_SIZE_PcdPciReservedIobase 
#define _PCD_VALUE_PcdPciReservedIobase  0x2000U
extern const  UINT16  _gPcd_FixedAtBuild_PcdPciReservedIobase;
#define _PCD_GET_MODE_16_PcdPciReservedIobase  _gPcd_FixedAtBuild_PcdPciReservedIobase
//#define _PCD_SET_MODE_16_PcdPciReservedIobase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPciReservedIoLimit  818U
#define _PCD_SIZE_PcdPciReservedIoLimit 2
#define _PCD_GET_MODE_SIZE_PcdPciReservedIoLimit  _PCD_SIZE_PcdPciReservedIoLimit 
#define _PCD_VALUE_PcdPciReservedIoLimit  0xFFFFU
extern const  UINT16  _gPcd_FixedAtBuild_PcdPciReservedIoLimit;
#define _PCD_GET_MODE_16_PcdPciReservedIoLimit  _gPcd_FixedAtBuild_PcdPciReservedIoLimit
//#define _PCD_SET_MODE_16_PcdPciReservedIoLimit  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPciReservedMemBase  311U
#define _PCD_GET_MODE_32_PcdPciReservedMemBase  LibPcdGet32(_PCD_TOKEN_PcdPciReservedMemBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemBase)
#define _PCD_SET_MODE_32_PcdPciReservedMemBase(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedMemBase, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedMemBase(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedMemBase, (Value))

#define _PCD_TOKEN_PcdPciReservedMemLimit  312U
#define _PCD_GET_MODE_32_PcdPciReservedMemLimit  LibPcdGet32(_PCD_TOKEN_PcdPciReservedMemLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemLimit)
#define _PCD_SET_MODE_32_PcdPciReservedMemLimit(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedMemLimit, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedMemLimit(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedMemLimit, (Value))

#define _PCD_TOKEN_PcdPciReservedMemAbove4GBBase  309U
#define _PCD_GET_MODE_64_PcdPciReservedMemAbove4GBBase  LibPcdGet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemAbove4GBBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase)
#define _PCD_SET_MODE_64_PcdPciReservedMemAbove4GBBase(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedMemAbove4GBBase(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase, (Value))

#define _PCD_TOKEN_PcdPciReservedMemAbove4GBLimit  310U
#define _PCD_GET_MODE_64_PcdPciReservedMemAbove4GBLimit  LibPcdGet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemAbove4GBLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit)
#define _PCD_SET_MODE_64_PcdPciReservedMemAbove4GBLimit(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedMemAbove4GBLimit(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit, (Value))

#define _PCD_TOKEN_PcdPciSegmentCount  317U
#define _PCD_GET_MODE_8_PcdPciSegmentCount  LibPcdGet8(_PCD_TOKEN_PcdPciSegmentCount)
#define _PCD_GET_MODE_SIZE_PcdPciSegmentCount  LibPcdGetSize(_PCD_TOKEN_PcdPciSegmentCount)
#define _PCD_SET_MODE_8_PcdPciSegmentCount(Value)  LibPcdSet8(_PCD_TOKEN_PcdPciSegmentCount, (Value))
#define _PCD_SET_MODE_8_S_PcdPciSegmentCount(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPciSegmentCount, (Value))

#define _PCD_TOKEN_PcdFoxLanEnableGpio  76U
#define _PCD_GET_MODE_32_PcdFoxLanEnableGpio  LibPcdGet32(_PCD_TOKEN_PcdFoxLanEnableGpio)
#define _PCD_GET_MODE_SIZE_PcdFoxLanEnableGpio  LibPcdGetSize(_PCD_TOKEN_PcdFoxLanEnableGpio)
#define _PCD_SET_MODE_32_PcdFoxLanEnableGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdFoxLanEnableGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdFoxLanEnableGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFoxLanEnableGpio, (Value))

#define _PCD_TOKEN_PcdFoxLanWakeGpio  77U
#define _PCD_GET_MODE_32_PcdFoxLanWakeGpio  LibPcdGet32(_PCD_TOKEN_PcdFoxLanWakeGpio)
#define _PCD_GET_MODE_SIZE_PcdFoxLanWakeGpio  LibPcdGetSize(_PCD_TOKEN_PcdFoxLanWakeGpio)
#define _PCD_SET_MODE_32_PcdFoxLanWakeGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdFoxLanWakeGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdFoxLanWakeGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFoxLanWakeGpio, (Value))

#define _PCD_TOKEN_PcdPciReservedPMemBase  315U
#define _PCD_GET_MODE_32_PcdPciReservedPMemBase  LibPcdGet32(_PCD_TOKEN_PcdPciReservedPMemBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemBase)
#define _PCD_SET_MODE_32_PcdPciReservedPMemBase(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedPMemBase, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedPMemBase(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedPMemBase, (Value))

#define _PCD_TOKEN_PcdPciReservedPMemLimit  316U
#define _PCD_GET_MODE_32_PcdPciReservedPMemLimit  LibPcdGet32(_PCD_TOKEN_PcdPciReservedPMemLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemLimit)
#define _PCD_SET_MODE_32_PcdPciReservedPMemLimit(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedPMemLimit, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedPMemLimit(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedPMemLimit, (Value))

#define _PCD_TOKEN_PcdPciReservedPMemAbove4GBBase  313U
#define _PCD_GET_MODE_64_PcdPciReservedPMemAbove4GBBase  LibPcdGet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemAbove4GBBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase)
#define _PCD_SET_MODE_64_PcdPciReservedPMemAbove4GBBase(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedPMemAbove4GBBase(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase, (Value))

#define _PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit  314U
#define _PCD_GET_MODE_64_PcdPciReservedPMemAbove4GBLimit  LibPcdGet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemAbove4GBLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit)
#define _PCD_SET_MODE_64_PcdPciReservedPMemAbove4GBLimit(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedPMemAbove4GBLimit(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit, (Value))

#define _PCD_TOKEN_PcdEcSmiGpio  73U
#define _PCD_GET_MODE_32_PcdEcSmiGpio  LibPcdGet32(_PCD_TOKEN_PcdEcSmiGpio)
#define _PCD_GET_MODE_SIZE_PcdEcSmiGpio  LibPcdGetSize(_PCD_TOKEN_PcdEcSmiGpio)
#define _PCD_SET_MODE_32_PcdEcSmiGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdEcSmiGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdEcSmiGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdEcSmiGpio, (Value))

#define _PCD_TOKEN_PcdEcLowPowerExitGpio  69U
#define _PCD_GET_MODE_32_PcdEcLowPowerExitGpio  LibPcdGet32(_PCD_TOKEN_PcdEcLowPowerExitGpio)
#define _PCD_GET_MODE_SIZE_PcdEcLowPowerExitGpio  LibPcdGetSize(_PCD_TOKEN_PcdEcLowPowerExitGpio)
#define _PCD_SET_MODE_32_PcdEcLowPowerExitGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdEcLowPowerExitGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdEcLowPowerExitGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdEcLowPowerExitGpio, (Value))

#define _PCD_TOKEN_PcdVTdPolicyPropertyMask  307U
#define _PCD_GET_MODE_8_PcdVTdPolicyPropertyMask  LibPcdGet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_GET_MODE_SIZE_PcdVTdPolicyPropertyMask  LibPcdGetSize(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_SET_MODE_8_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))
#define _PCD_SET_MODE_8_S_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8S(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdFirmwareDebuggerInitialized_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gEfiSecurityPkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiSecurityPkgTokenSpaceGuid_PcdFirmwareDebuggerInitialized:0 \
  )

#define __PCD_PcdFirmwareDebuggerInitialized_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gEfiSecurityPkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiSecurityPkgTokenSpaceGuid_PcdFirmwareDebuggerInitialized:0 \
  )
#define _PCD_TOKEN_EX_PcdFirmwareDebuggerInitialized(GuidPtr)   __PCD_PcdFirmwareDebuggerInitialized_ADDR_CMP(GuidPtr) ? __PCD_PcdFirmwareDebuggerInitialized_ADDR_CMP(GuidPtr) : __PCD_PcdFirmwareDebuggerInitialized_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
PlatformInitAdvancedPostMemEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
