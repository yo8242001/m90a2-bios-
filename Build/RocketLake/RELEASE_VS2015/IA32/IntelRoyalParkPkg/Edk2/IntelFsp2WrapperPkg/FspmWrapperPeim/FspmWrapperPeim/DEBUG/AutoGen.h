/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_9FAAD0FF_0E0C_4885_A738_BAB4E4FA1E66
#define _AUTOGENH_9FAAD0FF_0E0C_4885_A738_BAB4E4FA1E66

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x9FAAD0FF, 0x0E0C, 0x4885, {0xA7, 0x38, 0xBA, 0xB4, 0xE4, 0xFA, 0x1E, 0x66}}

// Guids
extern EFI_GUID gFspHobGuid;
extern EFI_GUID gFspApiPerformanceGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gMeEopDoneHobGuid;
extern EFI_GUID gPchGlobalResetGuid;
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
extern EFI_GUID gMeFwHobGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gTraceHubDataHobGuid;
extern EFI_GUID gIshPreMemConfigGuid;
extern EFI_GUID gOverclockingPreMemConfigGuid;
extern EFI_GUID gCpuPowerMgmtVrConfigGuid;
extern EFI_GUID gCpuTestConfigGuid;
extern EFI_GUID gCpuPowerMgmtPsysConfigGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
extern EFI_GUID gGpioLibUnlockHobGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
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
extern EFI_GUID gAmtPeiConfigGuid;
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
extern EFI_GUID gCpuConfigGuid;
extern EFI_GUID gBiosGuardConfigGuid;
extern EFI_GUID gCpuSgxConfigGuid;
extern EFI_GUID gCpuPowerMgmtBasicConfigGuid;
extern EFI_GUID gCpuPowerMgmtCustomConfigGuid;
extern EFI_GUID gCpuPowerMgmtTestConfigGuid;
extern EFI_GUID gCpuConfigLibPreMemConfigGuid;
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gCpuTxtPreMemConfigGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gFspHeaderFileGuid;
extern EFI_GUID gFspErrorInfoHobGuid;
extern EFI_GUID gStatusCodeDataTypeFspErrorGuid;
extern EFI_GUID gIntelFsp2PkgTokenSpaceGuid;
extern EFI_GUID gMemoryConfigVariableGuid;
extern EFI_GUID gS3MemoryVariableGuid;
extern EFI_GUID gEfiAcpiVariableCompatiblityGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gFspReservedMemoryResourceHobGuid;
extern EFI_GUID gEfiMemoryTypeInformationGuid;
extern EFI_GUID gPcdDataBaseHobGuid;
extern EFI_GUID gZeroGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gSiSetupVariableGuid;
extern EFI_GUID gEfiGraphicsInfoHobGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gSmbiosCacheInfoHobGuid;
extern EFI_GUID gSmbiosProcessorInfoHobGuid;
extern EFI_GUID gSiConfigHobGuid;
extern EFI_GUID gPeiFirmwarePerformanceGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gEfiGraphicsDeviceInfoHobGuid;
extern EFI_GUID gEdkiiFpdtExtendedFirmwarePerformanceGuid;
extern EFI_GUID gFspBootLoaderTolumHobGuid;

// PPIs
extern EFI_GUID gAmiPeiBeforeMrcGuid;
extern EFI_GUID gAmiPeiAfterMrcGuid;
extern EFI_GUID gAmiPeiEndOfMemDetectGuid;
extern EFI_GUID gEdkiiTcgPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoMeasurementExcludedPpiGuid;
extern EFI_GUID gCompatibleMemoryInitPpiGuid;
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gHeciPpiGuid;
extern EFI_GUID gEdkiiPlatformSpecificResetHandlerPpiGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gSiPolicyReadyPpiGuid;
extern EFI_GUID gSiPreMemPolicyReadyPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gWdtPpiGuid;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gEfiPeiCapsulePpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdFspmBaseAddress  784U
#define _PCD_SIZE_PcdFspmBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdFspmBaseAddress  _PCD_SIZE_PcdFspmBaseAddress 
#define _PCD_VALUE_PcdFspmBaseAddress  0xffe69000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFspmBaseAddress;
#define _PCD_GET_MODE_32_PcdFspmBaseAddress  _gPcd_FixedAtBuild_PcdFspmBaseAddress
//#define _PCD_SET_MODE_32_PcdFspmBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspmUpdDataAddress  304U
#define _PCD_GET_MODE_32_PcdFspmUpdDataAddress  LibPcdGet32(_PCD_TOKEN_PcdFspmUpdDataAddress)
#define _PCD_GET_MODE_SIZE_PcdFspmUpdDataAddress  LibPcdGetSize(_PCD_TOKEN_PcdFspmUpdDataAddress)
#define _PCD_SET_MODE_32_PcdFspmUpdDataAddress(Value)  LibPcdSet32(_PCD_TOKEN_PcdFspmUpdDataAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspmUpdDataAddress(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFspmUpdDataAddress, (Value))

#define _PCD_TOKEN_PcdFspModeSelection  783U
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection  _PCD_SIZE_PcdFspModeSelection 
#define _PCD_VALUE_PcdFspModeSelection  0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFsptBaseAddress  785U
#define _PCD_SIZE_PcdFsptBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdFsptBaseAddress  _PCD_SIZE_PcdFsptBaseAddress 
#define _PCD_VALUE_PcdFsptBaseAddress  0xfff39000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFsptBaseAddress;
#define _PCD_GET_MODE_32_PcdFsptBaseAddress  _gPcd_FixedAtBuild_PcdFsptBaseAddress
//#define _PCD_SET_MODE_32_PcdFsptBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspMeasurementConfig  782U
#define _PCD_SIZE_PcdFspMeasurementConfig 4
#define _PCD_GET_MODE_SIZE_PcdFspMeasurementConfig  _PCD_SIZE_PcdFspMeasurementConfig 
#define _PCD_VALUE_PcdFspMeasurementConfig  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFspMeasurementConfig;
#define _PCD_GET_MODE_32_PcdFspMeasurementConfig  _gPcd_FixedAtBuild_PcdFspMeasurementConfig
//#define _PCD_SET_MODE_32_PcdFspMeasurementConfig  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
FspmWrapperPeimEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
