/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_0D244DF9_6CE3_4133_A1CF_53200AB663AC
#define _AUTOGENH_0D244DF9_6CE3_4133_A1CF_53200AB663AC

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x0D244DF9, 0x6CE3, 0x4133, {0xA1, 0xCF, 0x53, 0x20, 0x0A, 0xB6, 0x63, 0xAC}}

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
extern EFI_GUID gTopOfTemporaryRamPpiGuid;
extern EFI_GUID gFspSiliconInitDonePpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gEfiTemporaryRamDonePpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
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

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress  4097U
#define _PCD_TOKEN_PcdFspsBaseAddress  _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress
#define _PCD_GET_MODE_32_PcdFspsBaseAddress  LibPcdGetEx32(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdFspsBaseAddress LibPcdGetExSize(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress)
#define _PCD_SET_MODE_32_PcdFspsBaseAddress(Value)  LibPcdSetEx32(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspsBaseAddress(Value)  LibPcdSetEx32S(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress, (Value))

#define _PCD_TOKEN_PcdFspsUpdDataAddress  305U
#define _PCD_GET_MODE_32_PcdFspsUpdDataAddress  LibPcdGet32(_PCD_TOKEN_PcdFspsUpdDataAddress)
#define _PCD_GET_MODE_SIZE_PcdFspsUpdDataAddress  LibPcdGetSize(_PCD_TOKEN_PcdFspsUpdDataAddress)
#define _PCD_SET_MODE_32_PcdFspsUpdDataAddress(Value)  LibPcdSet32(_PCD_TOKEN_PcdFspsUpdDataAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspsUpdDataAddress(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFspsUpdDataAddress, (Value))

#define _PCD_TOKEN_PcdFspModeSelection  783U
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection  _PCD_SIZE_PcdFspModeSelection 
#define _PCD_VALUE_PcdFspModeSelection  0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspMeasurementConfig  782U
#define _PCD_SIZE_PcdFspMeasurementConfig 4
#define _PCD_GET_MODE_SIZE_PcdFspMeasurementConfig  _PCD_SIZE_PcdFspMeasurementConfig 
#define _PCD_VALUE_PcdFspMeasurementConfig  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFspMeasurementConfig;
#define _PCD_GET_MODE_32_PcdFspMeasurementConfig  _gPcd_FixedAtBuild_PcdFspMeasurementConfig
//#define _PCD_SET_MODE_32_PcdFspMeasurementConfig  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdFspsBaseAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gIntelFsp2WrapperTokenSpaceGuid) ? _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress:0 \
  )

#define __PCD_PcdFspsBaseAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gIntelFsp2WrapperTokenSpaceGuid) ? _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdFspsBaseAddress(GuidPtr)   __PCD_PcdFspsBaseAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdFspsBaseAddress_ADDR_CMP(GuidPtr) : __PCD_PcdFspsBaseAddress_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
FspsWrapperPeimEntryPoint (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
