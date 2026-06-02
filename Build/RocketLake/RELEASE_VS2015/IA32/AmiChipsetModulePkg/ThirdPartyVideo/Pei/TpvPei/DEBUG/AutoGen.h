/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_0E2DAF63_8A4F_4026_A899_DE2D7F46E5EC
#define _AUTOGENH_0E2DAF63_8A4F_4026_A899_DE2D7F46E5EC

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x0E2DAF63, 0x8A4F, 0x4026, {0xA8, 0x99, 0xDE, 0x2D, 0x7F, 0x46, 0xE5, 0xEC}}

// Guids
extern EFI_GUID gSaMiscPeiPreMemConfigGuid;
extern EFI_GUID gHybridGraphicsInfoHobGuid;
extern EFI_GUID gHybridGraphicsConfigGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gAmiChipsetPkgTokenSpaceGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
extern EFI_GUID gGpioLibUnlockHobGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gEdkiiS3SmmInitDoneGuid;
extern EFI_GUID gEdkiiMicrocodePatchHobGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gTxtInfoHobGuid;
extern EFI_GUID gCpuSgxConfigGuid;
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gCpuTxtPreMemConfigGuid;
extern EFI_GUID gCpuTestConfigGuid;
extern EFI_GUID gCpuConfigGuid;
extern EFI_GUID gCpuPowerMgmtBasicConfigGuid;
extern EFI_GUID gCpuConfigLibPreMemConfigGuid;
extern EFI_GUID gBiosGuardConfigGuid;
extern EFI_GUID gIntelSmbiosDataHobGuid;
extern EFI_GUID gSaConfigHobGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gTxtPrivateBaseHobGuid;
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gTxtAcmInfoTableGuid;
extern EFI_GUID gHtBistHobGuid;
extern EFI_GUID gSmramCpuDataHeaderGuid;
extern EFI_GUID gPeiAcpiCpuDataGuid;
extern EFI_GUID gCpuInitDataHobGuid;
extern EFI_GUID gOverclockingPreMemConfigGuid;
extern EFI_GUID gCpuPowerMgmtVrConfigGuid;
extern EFI_GUID gCpuPowerMgmtPsysConfigGuid;
extern EFI_GUID gCpuPowerMgmtCustomConfigGuid;
extern EFI_GUID gCpuPowerMgmtTestConfigGuid;
extern EFI_GUID gEdkiiCpuFeaturesSetDoneGuid;
extern EFI_GUID gTcssHobGuid;
extern EFI_GUID gFspErrorInfoHobGuid;
extern EFI_GUID gStatusCodeDataTypeFspErrorGuid;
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
extern EFI_GUID gHostBridgePeiPreMemConfigGuid;
extern EFI_GUID gHostBridgePeiConfigGuid;
extern EFI_GUID gHostBridgeDataHobGuid;
extern EFI_GUID gGraphicsDataHobGuid;
extern EFI_GUID gCpuPcieHobGuid;
extern EFI_GUID gCpuPcieRpPrememConfigGuid;
extern EFI_GUID gPchPcieConfigGuid;
extern EFI_GUID gVtdConfigGuid;
extern EFI_GUID gPciImrHobGuid;
extern EFI_GUID gTraceHubDataHobGuid;
extern EFI_GUID gEfiGraphicsInfoHobGuid;
extern EFI_GUID gEfiGraphicsDeviceInfoHobGuid;
extern EFI_GUID gSaFspErrorTypeCallerId;
extern EFI_GUID gSaFspErrorTypePeiGopInit;
extern EFI_GUID gSaFspErrorTypePeiGopGetMode;
extern EFI_GUID gGraphicsPeiPreMemConfigGuid;
extern EFI_GUID gGraphicsPeiConfigGuid;
extern EFI_GUID gSaMiscPeiConfigGuid;
extern EFI_GUID gCpuPciePeiPreMemConfigGuid;
extern EFI_GUID gSaPciePeiConfigGuid;
extern EFI_GUID gPramPreMemConfigGuid;
extern EFI_GUID gMemoryConfigGuid;
extern EFI_GUID gMemoryConfigNoCrcGuid;
extern EFI_GUID gTcssPeiPreMemConfigGuid;
extern EFI_GUID gTcssPeiConfigGuid;
extern EFI_GUID gCpuPcieRpConfigGuid;
extern EFI_GUID gTwoLmPreMemConfigGuid;
extern EFI_GUID gSiConfigGuid;
extern EFI_GUID gIpuPreMemConfigGuid;
extern EFI_GUID gVtdPmrInfoDataHobGuid;
extern EFI_GUID gCpuDmiPreMemConfigGuid;
extern EFI_GUID gCpuDmiHobGuid;
extern EFI_GUID gSchemaListGuid;
extern EFI_GUID gEqPhase3SchemaGuid;
extern EFI_GUID gScoreSchemaGuid;
extern EFI_GUID gPortMarginGuid;
extern EFI_GUID gLaneMarginGuid;
extern EFI_GUID gJitterTolerenceGuid;
extern EFI_GUID gVocMarginGuid;
extern EFI_GUID gPchGeneralConfigGuid;
extern EFI_GUID gSaPciePeiPreMemConfigGuid;
extern EFI_GUID gSaDataHobGuid;
extern EFI_GUID gCpuTraceHubPreMemConfigGuid;
extern EFI_GUID gVmdPeiConfigGuid;
extern EFI_GUID gSaPegHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gVtdDataHobGuid;
extern EFI_GUID gTelemetryPeiConfigGuid;
extern EFI_GUID gTelemetryPeiPreMemConfigGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gPcieRpPreMemConfigGuid;
extern EFI_GUID gSiPreMemConfigGuid;
extern EFI_GUID gPciePreMemConfigGuid;
extern EFI_GUID gHybridStorageConfigGuid;
extern EFI_GUID gHybridStorageHobGuid;
extern EFI_GUID gInterruptConfigGuid;
extern EFI_GUID gIoApicConfigGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gThermalConfigGuid;
extern EFI_GUID gP2sbConfigGuid;
extern EFI_GUID gPmConfigGuid;
extern EFI_GUID gFivrConfigGuid;
extern EFI_GUID gMeEopDoneHobGuid;
extern EFI_GUID gMeDidSentHobGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gHdAudioPreMemConfigGuid;
extern EFI_GUID gMeEDebugHobGuid;
extern EFI_GUID gHdAudioConfigGuid;
extern EFI_GUID gAdrConfigGuid;
extern EFI_GUID gPchPcieStorageDetectHobGuid;
extern EFI_GUID gPchRstHobGuid;
extern EFI_GUID gIehConfigGuid;
extern EFI_GUID gSerialIoConfigGuid;
extern EFI_GUID gIshConfigGuid;
extern EFI_GUID gDciPreMemConfigGuid;
extern EFI_GUID gLpcPreMemConfigGuid;
extern EFI_GUID gSerialIrqConfigGuid;
extern EFI_GUID gEspiConfigGuid;
extern EFI_GUID gEfiSmbusArpMapGuid;
extern EFI_GUID gRtcConfigGuid;
extern EFI_GUID gCnviConfigHobGuid;
extern EFI_GUID gIshPreMemConfigGuid;
extern EFI_GUID gGbeConfigGuid;
extern EFI_GUID gPsfConfigGuid;
extern EFI_GUID gI2c0MasterGuid;
extern EFI_GUID gI2c1MasterGuid;
extern EFI_GUID gI2c2MasterGuid;
extern EFI_GUID gI2c3MasterGuid;
extern EFI_GUID gI2c4MasterGuid;
extern EFI_GUID gI2c5MasterGuid;
extern EFI_GUID gWatchDogPreMemConfigGuid;
extern EFI_GUID gSataConfigGuid;
extern EFI_GUID gRstConfigGuid;
extern EFI_GUID gFlashProtectionConfigGuid;
extern EFI_GUID gLockDownConfigGuid;
extern EFI_GUID gSpiConfigGuid;
extern EFI_GUID gThcConfigGuid;
extern EFI_GUID gCnviConfigGuid;
extern EFI_GUID gHsioConfigGuid;
extern EFI_GUID gPchGeneralPreMemConfigGuid;
extern EFI_GUID gPchTraceHubPreMemConfigGuid;
extern EFI_GUID gSmbusPreMemConfigGuid;
extern EFI_GUID gHsioPciePreMemConfigGuid;
extern EFI_GUID gHsioSataPreMemConfigGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gPchDeviceTableHobGuid;
extern EFI_GUID gChipsetInitHobGuid;
extern EFI_GUID gPchConfigHobGuid;
extern EFI_GUID gPchInfoHobGuid;
extern EFI_GUID gUsb2PhyConfigGuid;
extern EFI_GUID gUsb3HsioConfigGuid;
extern EFI_GUID gUsbConfigGuid;
extern EFI_GUID gUfsConfigGuid;
extern EFI_GUID gScsInfoHobGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gAmiSbGpioConfigDonePpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gEdkiiPeiShadowMicrocodePpiGuid;
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gPeiTxtMemoryUnlockedPpiGuid;
extern EFI_GUID gPeiTxtReadyToRunMemoryInitPpiGuid;
extern EFI_GUID gPeiTpmInitializedPpiGuid;
extern EFI_GUID gPeiTpmInitializationDonePpiGuid;
extern EFI_GUID gEfiPeiMpServicesPpiGuid;
extern EFI_GUID gEfiPeiMasterBootModePpiGuid;
extern EFI_GUID gEfiSecPlatformInformationPpiGuid;
extern EFI_GUID gWdtPpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gCompatibleMemoryInitPpiGuid;
extern EFI_GUID gHeciPpiGuid;
extern EFI_GUID gMbpSensitivePpiGuid;
extern EFI_GUID gEfiPeiGraphicsPpiGuid;
extern EFI_GUID gPeiGraphicsFramebufferReadyPpiGuid;
extern EFI_GUID gEnablePeiGraphicsPpiGuid;
extern EFI_GUID gEnableGen9PeiGraphicsPpiGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gEdkiiPlatformSpecificResetHandlerPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gPchHsioChipsetInitSusTblDataPpiGuid;
extern EFI_GUID gEfiPeiSmbus2PpiGuid;
extern EFI_GUID gEfiPeiI2cMasterPpiGuid;
extern EFI_GUID gEdkiiPlatformSpecificResetNotificationPpiGuid;
extern EFI_GUID gPeiSmmControlPpiGuid;
extern EFI_GUID gMeBeforeDidSentPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdFspWrapperEnable  937U
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable  _PCD_SIZE_PcdFspWrapperEnable 
#define _PCD_VALUE_PcdFspWrapperEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspModeSelection  783U
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection  _PCD_SIZE_PcdFspModeSelection 
#define _PCD_VALUE_PcdFspModeSelection  0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdHgEnable  940U
#define _PCD_SIZE_PcdHgEnable 1
#define _PCD_GET_MODE_SIZE_PcdHgEnable  _PCD_SIZE_PcdHgEnable 
#define _PCD_VALUE_PcdHgEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdHgEnable;
#define _PCD_GET_MODE_BOOL_PcdHgEnable  _gPcd_FixedAtBuild_PcdHgEnable
//#define _PCD_SET_MODE_BOOL_PcdHgEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
TpvPeiInit (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
