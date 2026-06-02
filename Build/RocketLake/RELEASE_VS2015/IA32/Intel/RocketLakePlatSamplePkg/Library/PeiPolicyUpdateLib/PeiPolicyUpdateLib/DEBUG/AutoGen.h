/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_D42F5BB8_E0CE_47BD_8C52_476C79055FC6
#define _AUTOGENH_D42F5BB8_E0CE_47BD_8C52_476C79055FC6

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gMeBiosExtensionSetupGuid;
extern EFI_GUID gAmtForcePushPetPolicyGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gMemoryConfigVariableGuid;
extern EFI_GUID gS3MemoryVariableGuid;
extern EFI_GUID gSiSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gEfiCapsuleVendorGuid;
extern EFI_GUID gBiosGuardModuleGuid;
extern EFI_GUID gBiosGuardModuleGuidRKLS;
extern EFI_GUID gBiosGuardHobGuid;
extern EFI_GUID gEfiMemoryTypeInformationGuid;
extern EFI_GUID gEfiMemoryOverwriteControlDataGuid;
extern EFI_GUID gDebugConfigVariableGuid;
extern EFI_GUID gTianoLogoGuid;
extern EFI_GUID gTxtApStartupPeiFileGuid;
extern EFI_GUID gTxtBiosAcmPeiFileGuid;
extern EFI_GUID gSiPreMemConfigGuid;
extern EFI_GUID gSiConfigGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gAmtPeiConfigGuid;
extern EFI_GUID gPeiITbtConfigGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gCpuTxtPreMemConfigGuid;
extern EFI_GUID gCpuConfigLibPreMemConfigGuid;
extern EFI_GUID gCpuConfigGuid;
extern EFI_GUID gBiosGuardConfigGuid;
extern EFI_GUID gOverclockingPreMemConfigGuid;
extern EFI_GUID gCpuPowerMgmtBasicConfigGuid;
extern EFI_GUID gCpuPowerMgmtVrConfigGuid;
extern EFI_GUID gCpuPowerMgmtCustomConfigGuid;
extern EFI_GUID gCpuPowerMgmtPsysConfigGuid;
extern EFI_GUID gCpuTestConfigGuid;
extern EFI_GUID gCpuPowerMgmtTestConfigGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gTcssPeiPreMemConfigGuid;
extern EFI_GUID gTcssPeiConfigGuid;
extern EFI_GUID gVmdPeiConfigGuid;
extern EFI_GUID gEfiFmpCapsuleGuid;
extern EFI_GUID gSkipBiosLockForSysFwUpdateGuid;
extern EFI_GUID gTcssHobGuid;
extern EFI_GUID gCpuPcieRpPrememConfigGuid;
extern EFI_GUID gRtcConfigGuid;
extern EFI_GUID gVmdInfoHobGuid;
extern EFI_GUID gScsEmmcSoftwareTuningVariableGuid;
extern EFI_GUID gRstConfigGuid;
extern EFI_GUID gIehConfigGuid;
extern EFI_GUID gPciePreMemConfigGuid;
extern EFI_GUID gSysFwUpdateProgressGuid;
extern EFI_GUID gFmpDevicePlatformMonolithicGuid;
extern EFI_GUID gFmpDevicePlatformBiosGuid;
extern EFI_GUID gFmpDevicePlatformMeGuid;
extern EFI_GUID gFmpDevicePlatformBtGAcmGuid;
extern EFI_GUID gFmpDevicePlatformuCodeGuid;
extern EFI_GUID gSaDataHobGuid;
extern EFI_GUID gCpuPcieHobGuid;
extern EFI_GUID gTelemetryPeiConfigGuid;
extern EFI_GUID gTsnConfigGuid;
extern EFI_GUID gFusaConfigGuid;
extern EFI_GUID gPlatformInitFvLocationGuid;
extern EFI_GUID gHostBridgePeiPreMemConfigGuid;
extern EFI_GUID gHostBridgePeiConfigGuid;
extern EFI_GUID gCpuDmiPreMemConfigGuid;
extern EFI_GUID gSaPciePeiPreMemConfigGuid;
extern EFI_GUID gSaPciePeiConfigGuid;
extern EFI_GUID gTraceHubConfigVariableGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiSecurityPkgTokenSpaceGuid;
extern EFI_GUID gIntelSiliconPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gWdtPpiGuid;
extern EFI_GUID gPchSpiPpiGuid;
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gPeiDTbtPolicyPpiGuid;
extern EFI_GUID gFspmArchConfigPpiGuid;
extern EFI_GUID gReadyForGopConfigPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_PcdTsegSize  1011U
extern const UINT32 _gPcd_FixedAtBuild_PcdTsegSize;
#define _PCD_GET_MODE_32_PcdTsegSize  _gPcd_FixedAtBuild_PcdTsegSize
//#define _PCD_SET_MODE_32_PcdTsegSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTsegSize 0x1000000
#define _PCD_SIZE_PcdTsegSize 4
#define _PCD_GET_MODE_SIZE_PcdTsegSize _PCD_SIZE_PcdTsegSize
#define _PCD_TOKEN_PcdFlashNvStorageSize  812U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashNvStorageSize;
#define _PCD_GET_MODE_32_PcdFlashNvStorageSize  _gPcd_FixedAtBuild_PcdFlashNvStorageSize
//#define _PCD_SET_MODE_32_PcdFlashNvStorageSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashNvStorageSize 0x00000000
#define _PCD_SIZE_PcdFlashNvStorageSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashNvStorageSize _PCD_SIZE_PcdFlashNvStorageSize
#define _PCD_TOKEN_PcdFlashFvFirmwareBinariesBase  599U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase;
#define _PCD_GET_MODE_32_PcdFlashFvFirmwareBinariesBase  _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase
//#define _PCD_SET_MODE_32_PcdFlashFvFirmwareBinariesBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvFirmwareBinariesBase 0xfff40000
#define _PCD_SIZE_PcdFlashFvFirmwareBinariesBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFirmwareBinariesBase _PCD_SIZE_PcdFlashFvFirmwareBinariesBase
#define _PCD_TOKEN_PcdFlashMicrocodeFvBase  933U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashMicrocodeFvBase;
#define _PCD_GET_MODE_32_PcdFlashMicrocodeFvBase  _gPcd_FixedAtBuild_PcdFlashMicrocodeFvBase
//#define _PCD_SET_MODE_32_PcdFlashMicrocodeFvBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashMicrocodeFvBase 0x0
#define _PCD_SIZE_PcdFlashMicrocodeFvBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashMicrocodeFvBase _PCD_SIZE_PcdFlashMicrocodeFvBase
#define _PCD_TOKEN_PcdFlashMicrocodeFvSize  934U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashMicrocodeFvSize;
#define _PCD_GET_MODE_32_PcdFlashMicrocodeFvSize  _gPcd_FixedAtBuild_PcdFlashMicrocodeFvSize
//#define _PCD_SET_MODE_32_PcdFlashMicrocodeFvSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashMicrocodeFvSize 0x000A0000
#define _PCD_SIZE_PcdFlashMicrocodeFvSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashMicrocodeFvSize _PCD_SIZE_PcdFlashMicrocodeFvSize
#define _PCD_TOKEN_PcdFlashMicrocodeOffset  935U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashMicrocodeOffset;
#define _PCD_GET_MODE_32_PcdFlashMicrocodeOffset  _gPcd_FixedAtBuild_PcdFlashMicrocodeOffset
//#define _PCD_SET_MODE_32_PcdFlashMicrocodeOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashMicrocodeOffset 0x00000060
#define _PCD_SIZE_PcdFlashMicrocodeOffset 4
#define _PCD_GET_MODE_SIZE_PcdFlashMicrocodeOffset _PCD_SIZE_PcdFlashMicrocodeOffset
#define _PCD_TOKEN_PcdITbtEnable  942U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdITbtEnable;
#define _PCD_GET_MODE_BOOL_PcdITbtEnable  _gPcd_FixedAtBuild_PcdITbtEnable
//#define _PCD_SET_MODE_BOOL_PcdITbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdITbtEnable 0
#define _PCD_SIZE_PcdITbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdITbtEnable _PCD_SIZE_PcdITbtEnable
#define _PCD_TOKEN_PcdBiosSize  915U
extern const UINT32 _gPcd_FixedAtBuild_PcdBiosSize;
#define _PCD_GET_MODE_32_PcdBiosSize  _gPcd_FixedAtBuild_PcdBiosSize
//#define _PCD_SET_MODE_32_PcdBiosSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdBiosSize 0x1000000
#define _PCD_SIZE_PcdBiosSize 4
#define _PCD_GET_MODE_SIZE_PcdBiosSize _PCD_SIZE_PcdBiosSize
#define _PCD_TOKEN_PcdVmdEnable  1013U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdVmdEnable;
#define _PCD_GET_MODE_BOOL_PcdVmdEnable  _gPcd_FixedAtBuild_PcdVmdEnable
//#define _PCD_SET_MODE_BOOL_PcdVmdEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdVmdEnable 0
#define _PCD_SIZE_PcdVmdEnable 1
#define _PCD_GET_MODE_SIZE_PcdVmdEnable _PCD_SIZE_PcdVmdEnable
#define _PCD_TOKEN_PcdPlatformEfiAcpiReclaimMemorySize  823U
extern const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiAcpiReclaimMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiAcpiReclaimMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiAcpiReclaimMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiAcpiReclaimMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPlatformEfiAcpiReclaimMemorySize 0x280
#define _PCD_SIZE_PcdPlatformEfiAcpiReclaimMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiAcpiReclaimMemorySize _PCD_SIZE_PcdPlatformEfiAcpiReclaimMemorySize
#define _PCD_TOKEN_PcdPlatformEfiAcpiNvsMemorySize  822U
extern const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiAcpiNvsMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiAcpiNvsMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiAcpiNvsMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiAcpiNvsMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPlatformEfiAcpiNvsMemorySize 0x100
#define _PCD_SIZE_PcdPlatformEfiAcpiNvsMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiAcpiNvsMemorySize _PCD_SIZE_PcdPlatformEfiAcpiNvsMemorySize
#define _PCD_TOKEN_PcdPlatformEfiReservedMemorySize  824U
extern const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiReservedMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiReservedMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiReservedMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiReservedMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPlatformEfiReservedMemorySize 0x2500
#define _PCD_SIZE_PcdPlatformEfiReservedMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiReservedMemorySize _PCD_SIZE_PcdPlatformEfiReservedMemorySize
#define _PCD_TOKEN_PcdPlatformEfiRtDataMemorySize  826U
extern const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiRtDataMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiRtDataMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiRtDataMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiRtDataMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPlatformEfiRtDataMemorySize 0x78
#define _PCD_SIZE_PcdPlatformEfiRtDataMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiRtDataMemorySize _PCD_SIZE_PcdPlatformEfiRtDataMemorySize
#define _PCD_TOKEN_PcdPlatformEfiRtCodeMemorySize  825U
extern const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiRtCodeMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiRtCodeMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiRtCodeMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiRtCodeMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPlatformEfiRtCodeMemorySize 0x100
#define _PCD_SIZE_PcdPlatformEfiRtCodeMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiRtCodeMemorySize _PCD_SIZE_PcdPlatformEfiRtCodeMemorySize
#define _PCD_TOKEN_PcdFspModeSelection  783U
extern const UINT8 _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspModeSelection 0
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection _PCD_SIZE_PcdFspModeSelection
#define _PCD_TOKEN_PcdCapsuleEnable  852U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCapsuleEnable;
#define _PCD_GET_MODE_BOOL_PcdCapsuleEnable  _gPcd_FixedAtBuild_PcdCapsuleEnable
//#define _PCD_SET_MODE_BOOL_PcdCapsuleEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCapsuleEnable 0
#define _PCD_SIZE_PcdCapsuleEnable 1
#define _PCD_GET_MODE_SIZE_PcdCapsuleEnable _PCD_SIZE_PcdCapsuleEnable
#define _PCD_TOKEN_PcdMrcIceLake  615U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdMrcIceLake;
#define _PCD_GET_MODE_BOOL_PcdMrcIceLake  _gPcd_FixedAtBuild_PcdMrcIceLake
//#define _PCD_SET_MODE_BOOL_PcdMrcIceLake  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdMrcIceLake 0
#define _PCD_SIZE_PcdMrcIceLake 1
#define _PCD_GET_MODE_SIZE_PcdMrcIceLake _PCD_SIZE_PcdMrcIceLake
#define _PCD_TOKEN_PcdMrcTigerLake  617U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdMrcTigerLake;
#define _PCD_GET_MODE_BOOL_PcdMrcTigerLake  _gPcd_FixedAtBuild_PcdMrcTigerLake
//#define _PCD_SET_MODE_BOOL_PcdMrcTigerLake  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdMrcTigerLake 0
#define _PCD_SIZE_PcdMrcTigerLake 1
#define _PCD_GET_MODE_SIZE_PcdMrcTigerLake _PCD_SIZE_PcdMrcTigerLake
#define _PCD_TOKEN_PcdMrcCometLake1  614U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdMrcCometLake1;
#define _PCD_GET_MODE_BOOL_PcdMrcCometLake1  _gPcd_FixedAtBuild_PcdMrcCometLake1
//#define _PCD_SET_MODE_BOOL_PcdMrcCometLake1  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdMrcCometLake1 0
#define _PCD_SIZE_PcdMrcCometLake1 1
#define _PCD_GET_MODE_SIZE_PcdMrcCometLake1 _PCD_SIZE_PcdMrcCometLake1
#define _PCD_TOKEN_PcdMrcRocketLake  616U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdMrcRocketLake;
#define _PCD_GET_MODE_BOOL_PcdMrcRocketLake  _gPcd_FixedAtBuild_PcdMrcRocketLake
//#define _PCD_SET_MODE_BOOL_PcdMrcRocketLake  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdMrcRocketLake 1
#define _PCD_SIZE_PcdMrcRocketLake 1
#define _PCD_GET_MODE_SIZE_PcdMrcRocketLake _PCD_SIZE_PcdMrcRocketLake
#define _PCD_TOKEN_PcdCpuPcieEnable  916U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCpuPcieEnable;
#define _PCD_GET_MODE_BOOL_PcdCpuPcieEnable  _gPcd_FixedAtBuild_PcdCpuPcieEnable
//#define _PCD_SET_MODE_BOOL_PcdCpuPcieEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCpuPcieEnable 1
#define _PCD_SIZE_PcdCpuPcieEnable 1
#define _PCD_GET_MODE_SIZE_PcdCpuPcieEnable _PCD_SIZE_PcdCpuPcieEnable
#define _PCD_TOKEN_PcdPlatformMeFmpCapsuleImageTypeIdGuid  875U
extern const UINT8 _gPcd_FixedAtBuild_PcdPlatformMeFmpCapsuleImageTypeIdGuid[];
#define _PCD_GET_MODE_PTR_PcdPlatformMeFmpCapsuleImageTypeIdGuid  (VOID *)_gPcd_FixedAtBuild_PcdPlatformMeFmpCapsuleImageTypeIdGuid
//#define _PCD_SET_MODE_PTR_PcdPlatformMeFmpCapsuleImageTypeIdGuid  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPlatformMeFmpCapsuleImageTypeIdGuid (VOID *)_gPcd_FixedAtBuild_PcdPlatformMeFmpCapsuleImageTypeIdGuid
#define _PCD_SIZE_PcdPlatformMeFmpCapsuleImageTypeIdGuid 1
#define _PCD_GET_MODE_SIZE_PcdPlatformMeFmpCapsuleImageTypeIdGuid _PCD_SIZE_PcdPlatformMeFmpCapsuleImageTypeIdGuid
#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
extern const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciExpressBaseAddress 0xE0000000
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress _PCD_SIZE_PcdPciExpressBaseAddress

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength  2097153U
#define _PCD_TOKEN_PcdPciExpressRegionLength  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength
#define _PCD_GET_MODE_32_PcdPciExpressRegionLength  LibPcdGetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_GET_MODE_SIZE_PcdPciExpressRegionLength LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_SET_MODE_32_PcdPciExpressRegionLength(Value)  LibPcdSetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_SET_MODE_32_S_PcdPciExpressRegionLength(Value)  LibPcdSetEx32S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_TOKEN_PcdMchBaseAddress  948U
extern const UINT64 _gPcd_FixedAtBuild_PcdMchBaseAddress;
#define _PCD_GET_MODE_64_PcdMchBaseAddress  _gPcd_FixedAtBuild_PcdMchBaseAddress
//#define _PCD_SET_MODE_64_PcdMchBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdMchBaseAddress 0xFED10000
#define _PCD_SIZE_PcdMchBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdMchBaseAddress _PCD_SIZE_PcdMchBaseAddress
#define _PCD_TOKEN_PcdSmbusBaseAddress  993U
extern const UINT16 _gPcd_FixedAtBuild_PcdSmbusBaseAddress;
#define _PCD_GET_MODE_16_PcdSmbusBaseAddress  _gPcd_FixedAtBuild_PcdSmbusBaseAddress
//#define _PCD_SET_MODE_16_PcdSmbusBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSmbusBaseAddress 0xEFA0
#define _PCD_SIZE_PcdSmbusBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdSmbusBaseAddress _PCD_SIZE_PcdSmbusBaseAddress
#define _PCD_TOKEN_PcdTpmInstanceGuid  757U
extern const UINT8 _gPcd_FixedAtBuild_PcdTpmInstanceGuid[];
#define _PCD_GET_MODE_PTR_PcdTpmInstanceGuid  (VOID *)_gPcd_FixedAtBuild_PcdTpmInstanceGuid
//#define _PCD_SET_MODE_PTR_PcdTpmInstanceGuid  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTpmInstanceGuid (VOID *)_gPcd_FixedAtBuild_PcdTpmInstanceGuid
#define _PCD_SIZE_PcdTpmInstanceGuid 16
#define _PCD_GET_MODE_SIZE_PcdTpmInstanceGuid _PCD_SIZE_PcdTpmInstanceGuid
#define _PCD_TOKEN_PcdDmiBaseAddress  858U
extern const UINT64 _gPcd_FixedAtBuild_PcdDmiBaseAddress;
#define _PCD_GET_MODE_64_PcdDmiBaseAddress  _gPcd_FixedAtBuild_PcdDmiBaseAddress
//#define _PCD_SET_MODE_64_PcdDmiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdDmiBaseAddress 0xFEDA0000
#define _PCD_SIZE_PcdDmiBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdDmiBaseAddress _PCD_SIZE_PcdDmiBaseAddress
#define _PCD_TOKEN_PcdEpBaseAddress  862U
extern const UINT64 _gPcd_FixedAtBuild_PcdEpBaseAddress;
#define _PCD_GET_MODE_64_PcdEpBaseAddress  _gPcd_FixedAtBuild_PcdEpBaseAddress
//#define _PCD_SET_MODE_64_PcdEpBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEpBaseAddress 0xFEDA1000
#define _PCD_SIZE_PcdEpBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdEpBaseAddress _PCD_SIZE_PcdEpBaseAddress
#define _PCD_TOKEN_PcdGttMmAddress  868U
extern const UINT64 _gPcd_FixedAtBuild_PcdGttMmAddress;
#define _PCD_GET_MODE_64_PcdGttMmAddress  _gPcd_FixedAtBuild_PcdGttMmAddress
//#define _PCD_SET_MODE_64_PcdGttMmAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdGttMmAddress 3472883712
#define _PCD_SIZE_PcdGttMmAddress 8
#define _PCD_GET_MODE_SIZE_PcdGttMmAddress _PCD_SIZE_PcdGttMmAddress
#define _PCD_TOKEN_PcdGmAdrAddress  867U
extern const UINT64 _gPcd_FixedAtBuild_PcdGmAdrAddress;
#define _PCD_GET_MODE_64_PcdGmAdrAddress  _gPcd_FixedAtBuild_PcdGmAdrAddress
//#define _PCD_SET_MODE_64_PcdGmAdrAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdGmAdrAddress 3489660928
#define _PCD_SIZE_PcdGmAdrAddress 8
#define _PCD_GET_MODE_SIZE_PcdGmAdrAddress _PCD_SIZE_PcdGmAdrAddress
#define _PCD_TOKEN_PcdEdramBaseAddress  861U
extern const UINT64 _gPcd_FixedAtBuild_PcdEdramBaseAddress;
#define _PCD_GET_MODE_64_PcdEdramBaseAddress  _gPcd_FixedAtBuild_PcdEdramBaseAddress
//#define _PCD_SET_MODE_64_PcdEdramBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEdramBaseAddress 0xFED80000
#define _PCD_SIZE_PcdEdramBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdEdramBaseAddress _PCD_SIZE_PcdEdramBaseAddress
#define _PCD_TOKEN_PcdFspWrapperEnable  937U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspWrapperEnable 1
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable _PCD_SIZE_PcdFspWrapperEnable
#define _PCD_TOKEN_PcdEmbeddedEnable  932U
extern const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEmbeddedEnable 0x0
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable _PCD_SIZE_PcdEmbeddedEnable
#define _PCD_TOKEN_PcdHgEnable  940U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdHgEnable;
#define _PCD_GET_MODE_BOOL_PcdHgEnable  _gPcd_FixedAtBuild_PcdHgEnable
//#define _PCD_SET_MODE_BOOL_PcdHgEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdHgEnable 1
#define _PCD_SIZE_PcdHgEnable 1
#define _PCD_GET_MODE_SIZE_PcdHgEnable _PCD_SIZE_PcdHgEnable
#define _PCD_TOKEN_PcdBoardId  29U
#define _PCD_GET_MODE_16_PcdBoardId  LibPcdGet16(_PCD_TOKEN_PcdBoardId)
#define _PCD_GET_MODE_SIZE_PcdBoardId  LibPcdGetSize(_PCD_TOKEN_PcdBoardId)
#define _PCD_SET_MODE_16_PcdBoardId(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardId, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardId(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardId, (Value))
#define _PCD_TOKEN_PcdIoExpanderPresent  88U
#define _PCD_GET_MODE_BOOL_PcdIoExpanderPresent  LibPcdGetBool(_PCD_TOKEN_PcdIoExpanderPresent)
#define _PCD_GET_MODE_SIZE_PcdIoExpanderPresent  LibPcdGetSize(_PCD_TOKEN_PcdIoExpanderPresent)
#define _PCD_SET_MODE_BOOL_PcdIoExpanderPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdIoExpanderPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdIoExpanderPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdIoExpanderPresent, (Value))
#define _PCD_TOKEN_PcdSaDdrFreqLimit  226U
#define _PCD_GET_MODE_16_PcdSaDdrFreqLimit  LibPcdGet16(_PCD_TOKEN_PcdSaDdrFreqLimit)
#define _PCD_GET_MODE_SIZE_PcdSaDdrFreqLimit  LibPcdGetSize(_PCD_TOKEN_PcdSaDdrFreqLimit)
#define _PCD_SET_MODE_16_PcdSaDdrFreqLimit(Value)  LibPcdSet16(_PCD_TOKEN_PcdSaDdrFreqLimit, (Value))
#define _PCD_SET_MODE_16_S_PcdSaDdrFreqLimit(Value)  LibPcdSet16S(_PCD_TOKEN_PcdSaDdrFreqLimit, (Value))
#define _PCD_TOKEN_PcdBoardPmcPdEnable  31U
#define _PCD_GET_MODE_BOOL_PcdBoardPmcPdEnable  LibPcdGetBool(_PCD_TOKEN_PcdBoardPmcPdEnable)
#define _PCD_GET_MODE_SIZE_PcdBoardPmcPdEnable  LibPcdGetSize(_PCD_TOKEN_PcdBoardPmcPdEnable)
#define _PCD_SET_MODE_BOOL_PcdBoardPmcPdEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdBoardPmcPdEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdBoardPmcPdEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdBoardPmcPdEnable, (Value))
#define _PCD_TOKEN_PcdUpServerEnable  898U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdUpServerEnable;
#define _PCD_GET_MODE_BOOL_PcdUpServerEnable  _gPcd_FixedAtBuild_PcdUpServerEnable
//#define _PCD_SET_MODE_BOOL_PcdUpServerEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdUpServerEnable 0
#define _PCD_SIZE_PcdUpServerEnable 1
#define _PCD_GET_MODE_SIZE_PcdUpServerEnable _PCD_SIZE_PcdUpServerEnable
#define _PCD_TOKEN_PcdHdaVerbTable  85U
#define _PCD_GET_MODE_32_PcdHdaVerbTable  LibPcdGet32(_PCD_TOKEN_PcdHdaVerbTable)
#define _PCD_GET_MODE_SIZE_PcdHdaVerbTable  LibPcdGetSize(_PCD_TOKEN_PcdHdaVerbTable)
#define _PCD_SET_MODE_32_PcdHdaVerbTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdHdaVerbTable, (Value))
#define _PCD_SET_MODE_32_S_PcdHdaVerbTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdHdaVerbTable, (Value))
#define _PCD_TOKEN_PcdHdaVerbTable2  86U
#define _PCD_GET_MODE_32_PcdHdaVerbTable2  LibPcdGet32(_PCD_TOKEN_PcdHdaVerbTable2)
#define _PCD_GET_MODE_SIZE_PcdHdaVerbTable2  LibPcdGetSize(_PCD_TOKEN_PcdHdaVerbTable2)
#define _PCD_SET_MODE_32_PcdHdaVerbTable2(Value)  LibPcdSet32(_PCD_TOKEN_PcdHdaVerbTable2, (Value))
#define _PCD_SET_MODE_32_S_PcdHdaVerbTable2(Value)  LibPcdSet32S(_PCD_TOKEN_PcdHdaVerbTable2, (Value))
#define _PCD_TOKEN_PcdCommonHdaVerbTable1  44U
#define _PCD_GET_MODE_32_PcdCommonHdaVerbTable1  LibPcdGet32(_PCD_TOKEN_PcdCommonHdaVerbTable1)
#define _PCD_GET_MODE_SIZE_PcdCommonHdaVerbTable1  LibPcdGetSize(_PCD_TOKEN_PcdCommonHdaVerbTable1)
#define _PCD_SET_MODE_32_PcdCommonHdaVerbTable1(Value)  LibPcdSet32(_PCD_TOKEN_PcdCommonHdaVerbTable1, (Value))
#define _PCD_SET_MODE_32_S_PcdCommonHdaVerbTable1(Value)  LibPcdSet32S(_PCD_TOKEN_PcdCommonHdaVerbTable1, (Value))
#define _PCD_TOKEN_PcdCommonHdaVerbTable2  45U
#define _PCD_GET_MODE_32_PcdCommonHdaVerbTable2  LibPcdGet32(_PCD_TOKEN_PcdCommonHdaVerbTable2)
#define _PCD_GET_MODE_SIZE_PcdCommonHdaVerbTable2  LibPcdGetSize(_PCD_TOKEN_PcdCommonHdaVerbTable2)
#define _PCD_SET_MODE_32_PcdCommonHdaVerbTable2(Value)  LibPcdSet32(_PCD_TOKEN_PcdCommonHdaVerbTable2, (Value))
#define _PCD_SET_MODE_32_S_PcdCommonHdaVerbTable2(Value)  LibPcdSet32S(_PCD_TOKEN_PcdCommonHdaVerbTable2, (Value))
#define _PCD_TOKEN_PcdCommonHdaVerbTable3  46U
#define _PCD_GET_MODE_32_PcdCommonHdaVerbTable3  LibPcdGet32(_PCD_TOKEN_PcdCommonHdaVerbTable3)
#define _PCD_GET_MODE_SIZE_PcdCommonHdaVerbTable3  LibPcdGetSize(_PCD_TOKEN_PcdCommonHdaVerbTable3)
#define _PCD_SET_MODE_32_PcdCommonHdaVerbTable3(Value)  LibPcdSet32(_PCD_TOKEN_PcdCommonHdaVerbTable3, (Value))
#define _PCD_SET_MODE_32_S_PcdCommonHdaVerbTable3(Value)  LibPcdSet32S(_PCD_TOKEN_PcdCommonHdaVerbTable3, (Value))
#define _PCD_TOKEN_PcdDisplayAudioHdaVerbTable  60U
#define _PCD_GET_MODE_32_PcdDisplayAudioHdaVerbTable  LibPcdGet32(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable)
#define _PCD_GET_MODE_SIZE_PcdDisplayAudioHdaVerbTable  LibPcdGetSize(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable)
#define _PCD_SET_MODE_32_PcdDisplayAudioHdaVerbTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable, (Value))
#define _PCD_SET_MODE_32_S_PcdDisplayAudioHdaVerbTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable, (Value))
#define _PCD_TOKEN_PcdSaMiscUserBd  230U
#define _PCD_GET_MODE_8_PcdSaMiscUserBd  LibPcdGet8(_PCD_TOKEN_PcdSaMiscUserBd)
#define _PCD_GET_MODE_SIZE_PcdSaMiscUserBd  LibPcdGetSize(_PCD_TOKEN_PcdSaMiscUserBd)
#define _PCD_SET_MODE_8_PcdSaMiscUserBd(Value)  LibPcdSet8(_PCD_TOKEN_PcdSaMiscUserBd, (Value))
#define _PCD_SET_MODE_8_S_PcdSaMiscUserBd(Value)  LibPcdSet8S(_PCD_TOKEN_PcdSaMiscUserBd, (Value))
#define _PCD_TOKEN_PcdSaMiscMmioSizeAdjustment  229U
#define _PCD_GET_MODE_16_PcdSaMiscMmioSizeAdjustment  LibPcdGet16(_PCD_TOKEN_PcdSaMiscMmioSizeAdjustment)
#define _PCD_GET_MODE_SIZE_PcdSaMiscMmioSizeAdjustment  LibPcdGetSize(_PCD_TOKEN_PcdSaMiscMmioSizeAdjustment)
#define _PCD_SET_MODE_16_PcdSaMiscMmioSizeAdjustment(Value)  LibPcdSet16(_PCD_TOKEN_PcdSaMiscMmioSizeAdjustment, (Value))
#define _PCD_SET_MODE_16_S_PcdSaMiscMmioSizeAdjustment(Value)  LibPcdSet16S(_PCD_TOKEN_PcdSaMiscMmioSizeAdjustment, (Value))
#define _PCD_TOKEN_PcdMrcRcompResistor  103U
#define _PCD_GET_MODE_32_PcdMrcRcompResistor  LibPcdGet32(_PCD_TOKEN_PcdMrcRcompResistor)
#define _PCD_GET_MODE_SIZE_PcdMrcRcompResistor  LibPcdGetSize(_PCD_TOKEN_PcdMrcRcompResistor)
#define _PCD_SET_MODE_32_PcdMrcRcompResistor(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcRcompResistor, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcRcompResistor(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcRcompResistor, (Value))
#define _PCD_TOKEN_PcdMrcRcompTarget  104U
#define _PCD_GET_MODE_32_PcdMrcRcompTarget  LibPcdGet32(_PCD_TOKEN_PcdMrcRcompTarget)
#define _PCD_GET_MODE_SIZE_PcdMrcRcompTarget  LibPcdGetSize(_PCD_TOKEN_PcdMrcRcompTarget)
#define _PCD_SET_MODE_32_PcdMrcRcompTarget(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcRcompTarget, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcRcompTarget(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcRcompTarget, (Value))
#define _PCD_TOKEN_PcdMrcDqByteMap  95U
#define _PCD_GET_MODE_32_PcdMrcDqByteMap  LibPcdGet32(_PCD_TOKEN_PcdMrcDqByteMap)
#define _PCD_GET_MODE_SIZE_PcdMrcDqByteMap  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqByteMap)
#define _PCD_SET_MODE_32_PcdMrcDqByteMap(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqByteMap, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqByteMap(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqByteMap, (Value))
#define _PCD_TOKEN_PcdMrcDqByteMapSize  96U
#define _PCD_GET_MODE_16_PcdMrcDqByteMapSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqByteMapSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqByteMapSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqByteMapSize)
#define _PCD_SET_MODE_16_PcdMrcDqByteMapSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqByteMapSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqByteMapSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqByteMapSize, (Value))
#define _PCD_TOKEN_PcdMrcDqsMapCpu2Dram  101U
#define _PCD_GET_MODE_32_PcdMrcDqsMapCpu2Dram  LibPcdGet32(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram)
#define _PCD_GET_MODE_SIZE_PcdMrcDqsMapCpu2Dram  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram)
#define _PCD_SET_MODE_32_PcdMrcDqsMapCpu2Dram(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqsMapCpu2Dram(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram, (Value))
#define _PCD_TOKEN_PcdMrcDqsMapCpu2DramSize  102U
#define _PCD_GET_MODE_16_PcdMrcDqsMapCpu2DramSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqsMapCpu2DramSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize)
#define _PCD_SET_MODE_16_PcdMrcDqsMapCpu2DramSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqsMapCpu2DramSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize, (Value))
#define _PCD_TOKEN_PcdMrcDqMapCpu2Dram  97U
#define _PCD_GET_MODE_32_PcdMrcDqMapCpu2Dram  LibPcdGet32(_PCD_TOKEN_PcdMrcDqMapCpu2Dram)
#define _PCD_GET_MODE_SIZE_PcdMrcDqMapCpu2Dram  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqMapCpu2Dram)
#define _PCD_SET_MODE_32_PcdMrcDqMapCpu2Dram(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqMapCpu2Dram, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqMapCpu2Dram(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqMapCpu2Dram, (Value))
#define _PCD_TOKEN_PcdMrcDqMapCpu2DramSize  98U
#define _PCD_GET_MODE_16_PcdMrcDqMapCpu2DramSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqMapCpu2DramSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize)
#define _PCD_SET_MODE_16_PcdMrcDqMapCpu2DramSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqMapCpu2DramSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize, (Value))
#define _PCD_TOKEN_PcdMrcDqPinsInterleavedControl  100U
#define _PCD_GET_MODE_BOOL_PcdMrcDqPinsInterleavedControl  LibPcdGetBool(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl)
#define _PCD_GET_MODE_SIZE_PcdMrcDqPinsInterleavedControl  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl)
#define _PCD_SET_MODE_BOOL_PcdMrcDqPinsInterleavedControl(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMrcDqPinsInterleavedControl(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl, (Value))
#define _PCD_TOKEN_PcdMrcDqPinsInterleaved  99U
#define _PCD_GET_MODE_BOOL_PcdMrcDqPinsInterleaved  LibPcdGetBool(_PCD_TOKEN_PcdMrcDqPinsInterleaved)
#define _PCD_GET_MODE_SIZE_PcdMrcDqPinsInterleaved  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqPinsInterleaved)
#define _PCD_SET_MODE_BOOL_PcdMrcDqPinsInterleaved(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMrcDqPinsInterleaved, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMrcDqPinsInterleaved(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMrcDqPinsInterleaved, (Value))
#define _PCD_TOKEN_PcdMrcSpdData  121U
#define _PCD_GET_MODE_32_PcdMrcSpdData  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData)
#define _PCD_SET_MODE_32_PcdMrcSpdData(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData, (Value))
#define _PCD_TOKEN_PcdMrcSpdDataSize  126U
#define _PCD_GET_MODE_16_PcdMrcSpdDataSize  LibPcdGet16(_PCD_TOKEN_PcdMrcSpdDataSize)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdDataSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdDataSize)
#define _PCD_SET_MODE_16_PcdMrcSpdDataSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcSpdDataSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcSpdDataSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcSpdDataSize, (Value))
#define _PCD_TOKEN_PcdSaDisplayConfigTable  227U
#define _PCD_GET_MODE_32_PcdSaDisplayConfigTable  LibPcdGet32(_PCD_TOKEN_PcdSaDisplayConfigTable)
#define _PCD_GET_MODE_SIZE_PcdSaDisplayConfigTable  LibPcdGetSize(_PCD_TOKEN_PcdSaDisplayConfigTable)
#define _PCD_SET_MODE_32_PcdSaDisplayConfigTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdSaDisplayConfigTable, (Value))
#define _PCD_SET_MODE_32_S_PcdSaDisplayConfigTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdSaDisplayConfigTable, (Value))
#define _PCD_TOKEN_PcdSaDisplayConfigTableSize  228U
#define _PCD_GET_MODE_16_PcdSaDisplayConfigTableSize  LibPcdGet16(_PCD_TOKEN_PcdSaDisplayConfigTableSize)
#define _PCD_GET_MODE_SIZE_PcdSaDisplayConfigTableSize  LibPcdGetSize(_PCD_TOKEN_PcdSaDisplayConfigTableSize)
#define _PCD_SET_MODE_16_PcdSaDisplayConfigTableSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdSaDisplayConfigTableSize, (Value))
#define _PCD_SET_MODE_16_S_PcdSaDisplayConfigTableSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdSaDisplayConfigTableSize, (Value))
#define _PCD_TOKEN_PcdIntelGraphicsVbtFileGuid  306U
#define _PCD_GET_MODE_PTR_PcdIntelGraphicsVbtFileGuid  LibPcdGetPtr(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid)
#define _PCD_GET_MODE_SIZE_PcdIntelGraphicsVbtFileGuid  LibPcdGetSize(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid)
#define _PCD_SET_MODE_PTR_PcdIntelGraphicsVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdIntelGraphicsVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_TOKEN_PcdRootPortDev  223U
#define _PCD_GET_MODE_8_PcdRootPortDev  LibPcdGet8(_PCD_TOKEN_PcdRootPortDev)
#define _PCD_GET_MODE_SIZE_PcdRootPortDev  LibPcdGetSize(_PCD_TOKEN_PcdRootPortDev)
#define _PCD_SET_MODE_8_PcdRootPortDev(Value)  LibPcdSet8(_PCD_TOKEN_PcdRootPortDev, (Value))
#define _PCD_SET_MODE_8_S_PcdRootPortDev(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRootPortDev, (Value))
#define _PCD_TOKEN_PcdRootPortFunc  224U
#define _PCD_GET_MODE_8_PcdRootPortFunc  LibPcdGet8(_PCD_TOKEN_PcdRootPortFunc)
#define _PCD_GET_MODE_SIZE_PcdRootPortFunc  LibPcdGetSize(_PCD_TOKEN_PcdRootPortFunc)
#define _PCD_SET_MODE_8_PcdRootPortFunc(Value)  LibPcdSet8(_PCD_TOKEN_PcdRootPortFunc, (Value))
#define _PCD_SET_MODE_8_S_PcdRootPortFunc(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRootPortFunc, (Value))
#define _PCD_TOKEN_PcdRootPortIndex  225U
#define _PCD_GET_MODE_8_PcdRootPortIndex  LibPcdGet8(_PCD_TOKEN_PcdRootPortIndex)
#define _PCD_GET_MODE_SIZE_PcdRootPortIndex  LibPcdGetSize(_PCD_TOKEN_PcdRootPortIndex)
#define _PCD_SET_MODE_8_PcdRootPortIndex(Value)  LibPcdSet8(_PCD_TOKEN_PcdRootPortIndex, (Value))
#define _PCD_SET_MODE_8_S_PcdRootPortIndex(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRootPortIndex, (Value))
#define _PCD_TOKEN_PcdPcieSlot1GpioSupport  176U
#define _PCD_GET_MODE_8_PcdPcieSlot1GpioSupport  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot1GpioSupport)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1GpioSupport  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1GpioSupport)
#define _PCD_SET_MODE_8_PcdPcieSlot1GpioSupport(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot1GpioSupport, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot1GpioSupport(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot1GpioSupport, (Value))
#define _PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo  177U
#define _PCD_GET_MODE_8_PcdPcieSlot1HoldRstExpanderNo  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1HoldRstExpanderNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo)
#define _PCD_SET_MODE_8_PcdPcieSlot1HoldRstExpanderNo(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot1HoldRstExpanderNo(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo, (Value))
#define _PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo  178U
#define _PCD_GET_MODE_32_PcdPcieSlot1HoldRstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1HoldRstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSlot1HoldRstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot1HoldRstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo, (Value))
#define _PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity  179U
#define _PCD_GET_MODE_BOOL_PcdPcieSlot1HoldRstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1HoldRstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSlot1HoldRstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSlot1HoldRstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity, (Value))
#define _PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo  180U
#define _PCD_GET_MODE_8_PcdPcieSlot1PwrEnableExpanderNo  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1PwrEnableExpanderNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo)
#define _PCD_SET_MODE_8_PcdPcieSlot1PwrEnableExpanderNo(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot1PwrEnableExpanderNo(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo, (Value))
#define _PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo  181U
#define _PCD_GET_MODE_32_PcdPcieSlot1PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSlot1PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot1PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo, (Value))
#define _PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity  182U
#define _PCD_GET_MODE_BOOL_PcdPcieSlot1PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_TOKEN_PcdSpdPresent  237U
#define _PCD_GET_MODE_BOOL_PcdSpdPresent  LibPcdGetBool(_PCD_TOKEN_PcdSpdPresent)
#define _PCD_GET_MODE_SIZE_PcdSpdPresent  LibPcdGetSize(_PCD_TOKEN_PcdSpdPresent)
#define _PCD_SET_MODE_BOOL_PcdSpdPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSpdPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSpdPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSpdPresent, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable0  105U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable0  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable0)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable0  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable0)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable0(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable0, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable0(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable0, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable1  106U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable1  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable1)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable1  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable1)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable1(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable1, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable1(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable1, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable2  113U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable2  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable2)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable2  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable2)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable2(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable2, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable2(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable2, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable3  114U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable3  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable3)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable3  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable3)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable3(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable3, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable3(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable3, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable4  115U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable4  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable4)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable4  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable4)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable4(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable4, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable4(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable4, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable5  116U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable5  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable5)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable5  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable5)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable5(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable5, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable5(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable5, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable6  117U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable6  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable6)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable6  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable6)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable6(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable6, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable6(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable6, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable7  118U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable7  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable7)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable7  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable7)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable7(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable7, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable7(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable7, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable8  119U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable8  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable8)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable8  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable8)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable8(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable8, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable8(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable8, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable9  120U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable9  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable9)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable9  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable9)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable9(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable9, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable9(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable9, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable10  107U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable10  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable10)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable10  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable10)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable10(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable10, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable10(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable10, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable11  108U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable11  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable11)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable11  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable11)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable11(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable11, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable11(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable11, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable12  109U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable12  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable12)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable12  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable12)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable12(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable12, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable12(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable12, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable13  110U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable13  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable13)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable13  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable13)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable13(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable13, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable13(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable13, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable14  111U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable14  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable14)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable14  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable14)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable14(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable14, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable14(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable14, (Value))
#define _PCD_TOKEN_PcdMrcSpdAddressTable15  112U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable15  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable15)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable15  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable15)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable15(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable15, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable15(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable15, (Value))
#define _PCD_TOKEN_PcdMrcCaVrefConfig  94U
#define _PCD_GET_MODE_8_PcdMrcCaVrefConfig  LibPcdGet8(_PCD_TOKEN_PcdMrcCaVrefConfig)
#define _PCD_GET_MODE_SIZE_PcdMrcCaVrefConfig  LibPcdGetSize(_PCD_TOKEN_PcdMrcCaVrefConfig)
#define _PCD_SET_MODE_8_PcdMrcCaVrefConfig(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcCaVrefConfig, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcCaVrefConfig(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcCaVrefConfig, (Value))
#define _PCD_TOKEN_PcdMobileDramPresent  93U
#define _PCD_GET_MODE_BOOL_PcdMobileDramPresent  LibPcdGetBool(_PCD_TOKEN_PcdMobileDramPresent)
#define _PCD_GET_MODE_SIZE_PcdMobileDramPresent  LibPcdGetSize(_PCD_TOKEN_PcdMobileDramPresent)
#define _PCD_SET_MODE_BOOL_PcdMobileDramPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMobileDramPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMobileDramPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMobileDramPresent, (Value))
#define _PCD_TOKEN_PcdPcieClock0  160U
#define _PCD_GET_MODE_64_PcdPcieClock0  LibPcdGet64(_PCD_TOKEN_PcdPcieClock0)
#define _PCD_GET_MODE_SIZE_PcdPcieClock0  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock0)
#define _PCD_SET_MODE_64_PcdPcieClock0(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock0, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock0(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock0, (Value))
#define _PCD_TOKEN_PcdPcieClock1  161U
#define _PCD_GET_MODE_64_PcdPcieClock1  LibPcdGet64(_PCD_TOKEN_PcdPcieClock1)
#define _PCD_GET_MODE_SIZE_PcdPcieClock1  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock1)
#define _PCD_SET_MODE_64_PcdPcieClock1(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock1, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock1(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock1, (Value))
#define _PCD_TOKEN_PcdPcieClock2  168U
#define _PCD_GET_MODE_64_PcdPcieClock2  LibPcdGet64(_PCD_TOKEN_PcdPcieClock2)
#define _PCD_GET_MODE_SIZE_PcdPcieClock2  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock2)
#define _PCD_SET_MODE_64_PcdPcieClock2(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock2, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock2(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock2, (Value))
#define _PCD_TOKEN_PcdPcieClock3  169U
#define _PCD_GET_MODE_64_PcdPcieClock3  LibPcdGet64(_PCD_TOKEN_PcdPcieClock3)
#define _PCD_GET_MODE_SIZE_PcdPcieClock3  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock3)
#define _PCD_SET_MODE_64_PcdPcieClock3(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock3, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock3(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock3, (Value))
#define _PCD_TOKEN_PcdPcieClock4  170U
#define _PCD_GET_MODE_64_PcdPcieClock4  LibPcdGet64(_PCD_TOKEN_PcdPcieClock4)
#define _PCD_GET_MODE_SIZE_PcdPcieClock4  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock4)
#define _PCD_SET_MODE_64_PcdPcieClock4(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock4, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock4(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock4, (Value))
#define _PCD_TOKEN_PcdPcieClock5  171U
#define _PCD_GET_MODE_64_PcdPcieClock5  LibPcdGet64(_PCD_TOKEN_PcdPcieClock5)
#define _PCD_GET_MODE_SIZE_PcdPcieClock5  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock5)
#define _PCD_SET_MODE_64_PcdPcieClock5(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock5, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock5(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock5, (Value))
#define _PCD_TOKEN_PcdPcieClock6  172U
#define _PCD_GET_MODE_64_PcdPcieClock6  LibPcdGet64(_PCD_TOKEN_PcdPcieClock6)
#define _PCD_GET_MODE_SIZE_PcdPcieClock6  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock6)
#define _PCD_SET_MODE_64_PcdPcieClock6(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock6, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock6(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock6, (Value))
#define _PCD_TOKEN_PcdPcieClock7  173U
#define _PCD_GET_MODE_64_PcdPcieClock7  LibPcdGet64(_PCD_TOKEN_PcdPcieClock7)
#define _PCD_GET_MODE_SIZE_PcdPcieClock7  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock7)
#define _PCD_SET_MODE_64_PcdPcieClock7(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock7, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock7(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock7, (Value))
#define _PCD_TOKEN_PcdPcieClock8  174U
#define _PCD_GET_MODE_64_PcdPcieClock8  LibPcdGet64(_PCD_TOKEN_PcdPcieClock8)
#define _PCD_GET_MODE_SIZE_PcdPcieClock8  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock8)
#define _PCD_SET_MODE_64_PcdPcieClock8(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock8, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock8(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock8, (Value))
#define _PCD_TOKEN_PcdPcieClock9  175U
#define _PCD_GET_MODE_64_PcdPcieClock9  LibPcdGet64(_PCD_TOKEN_PcdPcieClock9)
#define _PCD_GET_MODE_SIZE_PcdPcieClock9  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock9)
#define _PCD_SET_MODE_64_PcdPcieClock9(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock9, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock9(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock9, (Value))
#define _PCD_TOKEN_PcdPcieClock10  162U
#define _PCD_GET_MODE_64_PcdPcieClock10  LibPcdGet64(_PCD_TOKEN_PcdPcieClock10)
#define _PCD_GET_MODE_SIZE_PcdPcieClock10  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock10)
#define _PCD_SET_MODE_64_PcdPcieClock10(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock10, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock10(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock10, (Value))
#define _PCD_TOKEN_PcdPcieClock11  163U
#define _PCD_GET_MODE_64_PcdPcieClock11  LibPcdGet64(_PCD_TOKEN_PcdPcieClock11)
#define _PCD_GET_MODE_SIZE_PcdPcieClock11  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock11)
#define _PCD_SET_MODE_64_PcdPcieClock11(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock11, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock11(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock11, (Value))
#define _PCD_TOKEN_PcdPcieClock12  164U
#define _PCD_GET_MODE_64_PcdPcieClock12  LibPcdGet64(_PCD_TOKEN_PcdPcieClock12)
#define _PCD_GET_MODE_SIZE_PcdPcieClock12  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock12)
#define _PCD_SET_MODE_64_PcdPcieClock12(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock12, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock12(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock12, (Value))
#define _PCD_TOKEN_PcdPcieClock13  165U
#define _PCD_GET_MODE_64_PcdPcieClock13  LibPcdGet64(_PCD_TOKEN_PcdPcieClock13)
#define _PCD_GET_MODE_SIZE_PcdPcieClock13  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock13)
#define _PCD_SET_MODE_64_PcdPcieClock13(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock13, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock13(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock13, (Value))
#define _PCD_TOKEN_PcdPcieClock14  166U
#define _PCD_GET_MODE_64_PcdPcieClock14  LibPcdGet64(_PCD_TOKEN_PcdPcieClock14)
#define _PCD_GET_MODE_SIZE_PcdPcieClock14  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock14)
#define _PCD_SET_MODE_64_PcdPcieClock14(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock14, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock14(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock14, (Value))
#define _PCD_TOKEN_PcdPcieClock15  167U
#define _PCD_GET_MODE_64_PcdPcieClock15  LibPcdGet64(_PCD_TOKEN_PcdPcieClock15)
#define _PCD_GET_MODE_SIZE_PcdPcieClock15  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock15)
#define _PCD_SET_MODE_64_PcdPcieClock15(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock15, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock15(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock15, (Value))
#define _PCD_TOKEN_PcdUsb2PhyTuningTable  256U
#define _PCD_GET_MODE_32_PcdUsb2PhyTuningTable  LibPcdGet32(_PCD_TOKEN_PcdUsb2PhyTuningTable)
#define _PCD_GET_MODE_SIZE_PcdUsb2PhyTuningTable  LibPcdGetSize(_PCD_TOKEN_PcdUsb2PhyTuningTable)
#define _PCD_SET_MODE_32_PcdUsb2PhyTuningTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsb2PhyTuningTable, (Value))
#define _PCD_SET_MODE_32_S_PcdUsb2PhyTuningTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsb2PhyTuningTable, (Value))
#define _PCD_TOKEN_PcdUsb2OverCurrentPinTable  255U
#define _PCD_GET_MODE_32_PcdUsb2OverCurrentPinTable  LibPcdGet32(_PCD_TOKEN_PcdUsb2OverCurrentPinTable)
#define _PCD_GET_MODE_SIZE_PcdUsb2OverCurrentPinTable  LibPcdGetSize(_PCD_TOKEN_PcdUsb2OverCurrentPinTable)
#define _PCD_SET_MODE_32_PcdUsb2OverCurrentPinTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsb2OverCurrentPinTable, (Value))
#define _PCD_SET_MODE_32_S_PcdUsb2OverCurrentPinTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsb2OverCurrentPinTable, (Value))
#define _PCD_TOKEN_PcdUsb3OverCurrentPinTable  257U
#define _PCD_GET_MODE_32_PcdUsb3OverCurrentPinTable  LibPcdGet32(_PCD_TOKEN_PcdUsb3OverCurrentPinTable)
#define _PCD_GET_MODE_SIZE_PcdUsb3OverCurrentPinTable  LibPcdGetSize(_PCD_TOKEN_PcdUsb3OverCurrentPinTable)
#define _PCD_SET_MODE_32_PcdUsb3OverCurrentPinTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsb3OverCurrentPinTable, (Value))
#define _PCD_SET_MODE_32_S_PcdUsb3OverCurrentPinTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsb3OverCurrentPinTable, (Value))
#define _PCD_TOKEN_PcdPchSerialIoI2c0PadInternalTerm  143U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c0PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c0PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c0PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c0PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c0PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c0PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c0PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c0PadInternalTerm, (Value))
#define _PCD_TOKEN_PcdPchSerialIoI2c1PadInternalTerm  144U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c1PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c1PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c1PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c1PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c1PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c1PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c1PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c1PadInternalTerm, (Value))
#define _PCD_TOKEN_PcdPchSerialIoI2c2PadInternalTerm  145U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c2PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c2PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c2PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c2PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c2PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c2PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c2PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c2PadInternalTerm, (Value))
#define _PCD_TOKEN_PcdPchSerialIoI2c3PadInternalTerm  146U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c3PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c3PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c3PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c3PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c3PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c3PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c3PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c3PadInternalTerm, (Value))
#define _PCD_TOKEN_PcdPchSerialIoI2c4PadInternalTerm  147U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c4PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c4PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c4PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c4PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c4PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c4PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c4PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c4PadInternalTerm, (Value))
#define _PCD_TOKEN_PcdPchSerialIoI2c5PadInternalTerm  148U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c5PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c5PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c5PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c5PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c5PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c5PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c5PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c5PadInternalTerm, (Value))
#define _PCD_TOKEN_PcdPchSerialIoI2c6PadInternalTerm  149U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c6PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c6PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c6PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c6PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c6PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c6PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c6PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c6PadInternalTerm, (Value))
#define _PCD_TOKEN_PcdPchSerialIoI2c7PadInternalTerm  150U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c7PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c7PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c7PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c7PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c7PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c7PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c7PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c7PadInternalTerm, (Value))
#define _PCD_TOKEN_PcdPlatformType  212U
#define _PCD_GET_MODE_8_PcdPlatformType  LibPcdGet8(_PCD_TOKEN_PcdPlatformType)
#define _PCD_GET_MODE_SIZE_PcdPlatformType  LibPcdGetSize(_PCD_TOKEN_PcdPlatformType)
#define _PCD_SET_MODE_8_PcdPlatformType(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformType, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformType, (Value))
#define _PCD_TOKEN_PcdPlatformFlavor  210U
#define _PCD_GET_MODE_8_PcdPlatformFlavor  LibPcdGet8(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_GET_MODE_SIZE_PcdPlatformFlavor  LibPcdGetSize(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_SET_MODE_8_PcdPlatformFlavor(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformFlavor(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_TOKEN_PcdBoardType  34U
#define _PCD_GET_MODE_8_PcdBoardType  LibPcdGet8(_PCD_TOKEN_PcdBoardType)
#define _PCD_GET_MODE_SIZE_PcdBoardType  LibPcdGetSize(_PCD_TOKEN_PcdBoardType)
#define _PCD_SET_MODE_8_PcdBoardType(Value)  LibPcdSet8(_PCD_TOKEN_PcdBoardType, (Value))
#define _PCD_SET_MODE_8_S_PcdBoardType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBoardType, (Value))
#define _PCD_TOKEN_PcdBoardBomId  20U
#define _PCD_GET_MODE_16_PcdBoardBomId  LibPcdGet16(_PCD_TOKEN_PcdBoardBomId)
#define _PCD_GET_MODE_SIZE_PcdBoardBomId  LibPcdGetSize(_PCD_TOKEN_PcdBoardBomId)
#define _PCD_SET_MODE_16_PcdBoardBomId(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardBomId, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardBomId(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardBomId, (Value))
#define _PCD_TOKEN_PcdEcPresent  72U
#define _PCD_GET_MODE_BOOL_PcdEcPresent  LibPcdGetBool(_PCD_TOKEN_PcdEcPresent)
#define _PCD_GET_MODE_SIZE_PcdEcPresent  LibPcdGetSize(_PCD_TOKEN_PcdEcPresent)
#define _PCD_SET_MODE_BOOL_PcdEcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdEcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_TOKEN_PcdSmbusAlertEnable  234U
#define _PCD_GET_MODE_BOOL_PcdSmbusAlertEnable  LibPcdGetBool(_PCD_TOKEN_PcdSmbusAlertEnable)
#define _PCD_GET_MODE_SIZE_PcdSmbusAlertEnable  LibPcdGetSize(_PCD_TOKEN_PcdSmbusAlertEnable)
#define _PCD_SET_MODE_BOOL_PcdSmbusAlertEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSmbusAlertEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSmbusAlertEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSmbusAlertEnable, (Value))
#define _PCD_TOKEN_PcdSataLedEnable  231U
#define _PCD_GET_MODE_BOOL_PcdSataLedEnable  LibPcdGetBool(_PCD_TOKEN_PcdSataLedEnable)
#define _PCD_GET_MODE_SIZE_PcdSataLedEnable  LibPcdGetSize(_PCD_TOKEN_PcdSataLedEnable)
#define _PCD_SET_MODE_BOOL_PcdSataLedEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSataLedEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSataLedEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSataLedEnable, (Value))
#define _PCD_TOKEN_PcdVrAlertEnable  280U
#define _PCD_GET_MODE_BOOL_PcdVrAlertEnable  LibPcdGetBool(_PCD_TOKEN_PcdVrAlertEnable)
#define _PCD_GET_MODE_SIZE_PcdVrAlertEnable  LibPcdGetSize(_PCD_TOKEN_PcdVrAlertEnable)
#define _PCD_SET_MODE_BOOL_PcdVrAlertEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdVrAlertEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdVrAlertEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdVrAlertEnable, (Value))
#define _PCD_TOKEN_PcdPchThermalHotEnable  159U
#define _PCD_GET_MODE_BOOL_PcdPchThermalHotEnable  LibPcdGetBool(_PCD_TOKEN_PcdPchThermalHotEnable)
#define _PCD_GET_MODE_SIZE_PcdPchThermalHotEnable  LibPcdGetSize(_PCD_TOKEN_PcdPchThermalHotEnable)
#define _PCD_SET_MODE_BOOL_PcdPchThermalHotEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchThermalHotEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchThermalHotEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchThermalHotEnable, (Value))
#define _PCD_TOKEN_PcdMemoryThermalSensorGpioCPmsyncEnable  89U
#define _PCD_GET_MODE_BOOL_PcdMemoryThermalSensorGpioCPmsyncEnable  LibPcdGetBool(_PCD_TOKEN_PcdMemoryThermalSensorGpioCPmsyncEnable)
#define _PCD_GET_MODE_SIZE_PcdMemoryThermalSensorGpioCPmsyncEnable  LibPcdGetSize(_PCD_TOKEN_PcdMemoryThermalSensorGpioCPmsyncEnable)
#define _PCD_SET_MODE_BOOL_PcdMemoryThermalSensorGpioCPmsyncEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMemoryThermalSensorGpioCPmsyncEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMemoryThermalSensorGpioCPmsyncEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMemoryThermalSensorGpioCPmsyncEnable, (Value))
#define _PCD_TOKEN_PcdMemoryThermalSensorGpioDPmsyncEnable  90U
#define _PCD_GET_MODE_BOOL_PcdMemoryThermalSensorGpioDPmsyncEnable  LibPcdGetBool(_PCD_TOKEN_PcdMemoryThermalSensorGpioDPmsyncEnable)
#define _PCD_GET_MODE_SIZE_PcdMemoryThermalSensorGpioDPmsyncEnable  LibPcdGetSize(_PCD_TOKEN_PcdMemoryThermalSensorGpioDPmsyncEnable)
#define _PCD_SET_MODE_BOOL_PcdMemoryThermalSensorGpioDPmsyncEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMemoryThermalSensorGpioDPmsyncEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMemoryThermalSensorGpioDPmsyncEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMemoryThermalSensorGpioDPmsyncEnable, (Value))
#define _PCD_TOKEN_PcdSystemFmpCapsuleImageTypeIdGuid  703U
extern const UINT8 _gPcd_FixedAtBuild_PcdSystemFmpCapsuleImageTypeIdGuid[];
#define _PCD_GET_MODE_PTR_PcdSystemFmpCapsuleImageTypeIdGuid  (VOID *)_gPcd_FixedAtBuild_PcdSystemFmpCapsuleImageTypeIdGuid
//#define _PCD_SET_MODE_PTR_PcdSystemFmpCapsuleImageTypeIdGuid  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSystemFmpCapsuleImageTypeIdGuid (VOID *)_gPcd_FixedAtBuild_PcdSystemFmpCapsuleImageTypeIdGuid
#define _PCD_SIZE_PcdSystemFmpCapsuleImageTypeIdGuid 1
#define _PCD_GET_MODE_SIZE_PcdSystemFmpCapsuleImageTypeIdGuid _PCD_SIZE_PcdSystemFmpCapsuleImageTypeIdGuid
#define _PCD_TOKEN_PcdIpuEnable  944U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdIpuEnable;
#define _PCD_GET_MODE_BOOL_PcdIpuEnable  _gPcd_FixedAtBuild_PcdIpuEnable
//#define _PCD_SET_MODE_BOOL_PcdIpuEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdIpuEnable 0
#define _PCD_SIZE_PcdIpuEnable 1
#define _PCD_GET_MODE_SIZE_PcdIpuEnable _PCD_SIZE_PcdIpuEnable

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber  2U
#define _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber
#define _PCD_GET_MODE_32_PcdCpuMaxLogicalProcessorNumber  LibPcdGetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_GET_MODE_SIZE_PcdCpuMaxLogicalProcessorNumber LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_SET_MODE_32_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))
#define _PCD_SET_MODE_32_S_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress  5U
#define _PCD_TOKEN_PcdCpuMicrocodePatchAddress  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchAddress  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress)
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchAddress LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress)
#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchAddress(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuMicrocodePatchAddress(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize  6U
#define _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchRegionSize  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize)
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchRegionSize LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize)
#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchRegionSize(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuMicrocodePatchRegionSize(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize, (Value))
#define _PCD_TOKEN_PcdBiosGuardEnable  914U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdBiosGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdBiosGuardEnable  _gPcd_FixedAtBuild_PcdBiosGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdBiosGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdBiosGuardEnable 1
#define _PCD_SIZE_PcdBiosGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdBiosGuardEnable _PCD_SIZE_PcdBiosGuardEnable
#define _PCD_TOKEN_PcdCmlVbtFileGuid  318U
#define _PCD_GET_MODE_PTR_PcdCmlVbtFileGuid  LibPcdGetPtr(_PCD_TOKEN_PcdCmlVbtFileGuid)
#define _PCD_GET_MODE_SIZE_PcdCmlVbtFileGuid  LibPcdGetSize(_PCD_TOKEN_PcdCmlVbtFileGuid)
#define _PCD_SET_MODE_PTR_PcdCmlVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdCmlVbtFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdCmlVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdCmlVbtFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_TOKEN_PcdVTdPolicyPropertyMask  307U
#define _PCD_GET_MODE_8_PcdVTdPolicyPropertyMask  LibPcdGet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_GET_MODE_SIZE_PcdVTdPolicyPropertyMask  LibPcdGetSize(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_SET_MODE_8_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))
#define _PCD_SET_MODE_8_S_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8S(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))
#define _PCD_TOKEN_PcdVTdPeiDmaBufferSize  789U
extern const UINT32 _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSize;
#define _PCD_GET_MODE_32_PcdVTdPeiDmaBufferSize  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSize
//#define _PCD_SET_MODE_32_PcdVTdPeiDmaBufferSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdVTdPeiDmaBufferSize 0x04100000
#define _PCD_SIZE_PcdVTdPeiDmaBufferSize 4
#define _PCD_GET_MODE_SIZE_PcdVTdPeiDmaBufferSize _PCD_SIZE_PcdVTdPeiDmaBufferSize
#define _PCD_TOKEN_PcdVTdPeiDmaBufferSizeS3  790U
extern const UINT32 _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSizeS3;
#define _PCD_GET_MODE_32_PcdVTdPeiDmaBufferSizeS3  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSizeS3
//#define _PCD_SET_MODE_32_PcdVTdPeiDmaBufferSizeS3  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdVTdPeiDmaBufferSizeS3 0x00200000
#define _PCD_SIZE_PcdVTdPeiDmaBufferSizeS3 4
#define _PCD_GET_MODE_SIZE_PcdVTdPeiDmaBufferSizeS3 _PCD_SIZE_PcdVTdPeiDmaBufferSizeS3
#define _PCD_TOKEN_PcdResiliencyEnable  957U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdResiliencyEnable;
#define _PCD_GET_MODE_BOOL_PcdResiliencyEnable  _gPcd_FixedAtBuild_PcdResiliencyEnable
//#define _PCD_SET_MODE_BOOL_PcdResiliencyEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdResiliencyEnable 0
#define _PCD_SIZE_PcdResiliencyEnable 1
#define _PCD_GET_MODE_SIZE_PcdResiliencyEnable _PCD_SIZE_PcdResiliencyEnable
#define _PCD_TOKEN_PcdPcieResizableBarSupport  296U
#define _PCD_GET_MODE_BOOL_PcdPcieResizableBarSupport  LibPcdGetBool(_PCD_TOKEN_PcdPcieResizableBarSupport)
#define _PCD_GET_MODE_SIZE_PcdPcieResizableBarSupport  LibPcdGetSize(_PCD_TOKEN_PcdPcieResizableBarSupport)
#define _PCD_SET_MODE_BOOL_PcdPcieResizableBarSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieResizableBarSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieResizableBarSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieResizableBarSupport, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
  )

#define __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber:0 \
  )

#define __PCD_PcdCpuMicrocodePatchAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress:0 \
  )

#define __PCD_PcdCpuMicrocodePatchRegionSize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize:0 \
  )

#define __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
  )
#define _PCD_TOKEN_EX_PcdPciExpressRegionLength(GuidPtr)   __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) ? __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) : __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuMaxLogicalProcessorNumber_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuMaxLogicalProcessorNumber(GuidPtr)   __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuMaxLogicalProcessorNumber_ADDR_CMP(GuidPtr) : __PCD_PcdCpuMaxLogicalProcessorNumber_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuMicrocodePatchAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuMicrocodePatchAddress(GuidPtr)   __PCD_PcdCpuMicrocodePatchAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuMicrocodePatchAddress_ADDR_CMP(GuidPtr) : __PCD_PcdCpuMicrocodePatchAddress_VAL_CMP(GuidPtr)  

#define __PCD_PcdCpuMicrocodePatchRegionSize_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gUefiCpuPkgTokenSpaceGuid) ? _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize:0 \
  )
#define _PCD_TOKEN_EX_PcdCpuMicrocodePatchRegionSize(GuidPtr)   __PCD_PcdCpuMicrocodePatchRegionSize_ADDR_CMP(GuidPtr) ? __PCD_PcdCpuMicrocodePatchRegionSize_ADDR_CMP(GuidPtr) : __PCD_PcdCpuMicrocodePatchRegionSize_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
