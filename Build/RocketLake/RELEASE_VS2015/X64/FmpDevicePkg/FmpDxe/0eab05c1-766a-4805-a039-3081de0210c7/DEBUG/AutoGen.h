/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_0eab05c1_766a_4805_a039_3081de0210c7
#define _AUTOGENH_0eab05c1_766a_4805_a039_3081de0210c7

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x0eab05c1, 0x766a, 0x4805, {0xa0, 0x39, 0x30, 0x81, 0xde, 0x02, 0x10, 0xc7}}

// Guids
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gFmpDevicePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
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
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gEfiEventLegacyBootGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gEfiAcpi20TableGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gEdkiiPerformanceMeasurementProtocolGuid;
extern EFI_GUID gMeFwHobGuid;
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gMeFirmwareVersionHobGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gEfiStatusCodeDataTypeStringGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gMeDxeConfigGuid;
extern EFI_GUID gMeEopDoneHobGuid;
extern EFI_GUID gMePreMemPolicyHobGuid;
extern EFI_GUID gMePolicyHobGuid;
extern EFI_GUID gBiosGuardHobGuid;
extern EFI_GUID gEfiPartTypeSystemPartGuid;
extern EFI_GUID gEfiFileSystemInfoGuid;
extern EFI_GUID gEfiFmpCapsuleGuid;
extern EFI_GUID gWindowsUxCapsuleGuid;
extern EFI_GUID gSysFwUpdateProgressGuid;
extern EFI_GUID gFmpDevicePlatformMonolithicGuid;
extern EFI_GUID gFmpDevicePlatformMeGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gEfiCertPkcs7Guid;
extern EFI_GUID gSysFwMeLsvSvnGuid;
extern EFI_GUID gFmpDeviceMeFwTglLpConsGuid;
extern EFI_GUID gFmpDeviceMeFwTglHConsGuid;
extern EFI_GUID gFmpDeviceMeFwTglLpCorpGuid;
extern EFI_GUID gFmpDeviceMeFwTglHCorpGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gSetupVariableGuid;

// Protocols
extern EFI_GUID gEdkiiVariableLockProtocolGuid;
extern EFI_GUID gEfiFirmwareManagementProtocolGuid;
extern EFI_GUID gEdkiiFirmwareManagementProgressProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;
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
extern EFI_GUID gHeciAccessProtocolGuid;
extern EFI_GUID gHeciProtocolGuid;
extern EFI_GUID gHeciControlProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gHeciAccessSmmProtocolGuid;
extern EFI_GUID gHeciControlSmmProtocolGuid;
extern EFI_GUID gSmmHeciProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gDxeMePolicyGuid;
extern EFI_GUID gPlatformMeHookProtocolGuid;
extern EFI_GUID gWdtProtocolGuid;
extern EFI_GUID gMeEopDoneProtocolGuid;
extern EFI_GUID gEfiPciRootBridgeIoProtocolGuid;
extern EFI_GUID gPchSpiProtocolGuid;
extern EFI_GUID gBiosGuardNvsAreaProtocolGuid;
extern EFI_GUID gEfiPciIoProtocolGuid;
extern EFI_GUID gEfiBlockIoProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;

// PPIs
extern EFI_GUID gHeciAccessPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gHeciPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdFmpDeviceStorageAccessEnable  726U
#define _PCD_SIZE_PcdFmpDeviceStorageAccessEnable 1
#define _PCD_GET_MODE_SIZE_PcdFmpDeviceStorageAccessEnable  _PCD_SIZE_PcdFmpDeviceStorageAccessEnable 
#define _PCD_VALUE_PcdFmpDeviceStorageAccessEnable  ((BOOLEAN)1U)
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFmpDeviceStorageAccessEnable;
#define _PCD_GET_MODE_BOOL_PcdFmpDeviceStorageAccessEnable  _gPcd_FixedAtBuild_PcdFmpDeviceStorageAccessEnable
//#define _PCD_SET_MODE_BOOL_PcdFmpDeviceStorageAccessEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFmpDeviceImageIdName  720U
#define _PCD_VALUE_PcdFmpDeviceImageIdName  (VOID *)_gPcd_FixedAtBuild_PcdFmpDeviceImageIdName
extern const UINT8 _gPcd_FixedAtBuild_PcdFmpDeviceImageIdName[76];
#define _PCD_GET_MODE_PTR_PcdFmpDeviceImageIdName  (VOID *)_gPcd_FixedAtBuild_PcdFmpDeviceImageIdName
#define _PCD_SIZE_PcdFmpDeviceImageIdName 76
#define _PCD_GET_MODE_SIZE_PcdFmpDeviceImageIdName  _PCD_SIZE_PcdFmpDeviceImageIdName 
//#define _PCD_SET_MODE_PTR_PcdFmpDeviceImageIdName  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFmpDeviceBuildTimeLowestSupportedVersion  719U
#define _PCD_SIZE_PcdFmpDeviceBuildTimeLowestSupportedVersion 4
#define _PCD_GET_MODE_SIZE_PcdFmpDeviceBuildTimeLowestSupportedVersion  _PCD_SIZE_PcdFmpDeviceBuildTimeLowestSupportedVersion 
#define _PCD_VALUE_PcdFmpDeviceBuildTimeLowestSupportedVersion  0U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFmpDeviceBuildTimeLowestSupportedVersion;
#define _PCD_GET_MODE_32_PcdFmpDeviceBuildTimeLowestSupportedVersion  _gPcd_FixedAtBuild_PcdFmpDeviceBuildTimeLowestSupportedVersion
//#define _PCD_SET_MODE_32_PcdFmpDeviceBuildTimeLowestSupportedVersion  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFmpDeviceLockEventGuid  722U
#define _PCD_VALUE_PcdFmpDeviceLockEventGuid  (VOID *)_gPcd_FixedAtBuild_PcdFmpDeviceLockEventGuid
extern const UINT8 _gPcd_FixedAtBuild_PcdFmpDeviceLockEventGuid[16];
#define _PCD_GET_MODE_PTR_PcdFmpDeviceLockEventGuid  (VOID *)_gPcd_FixedAtBuild_PcdFmpDeviceLockEventGuid
#define _PCD_SIZE_PcdFmpDeviceLockEventGuid 16
#define _PCD_GET_MODE_SIZE_PcdFmpDeviceLockEventGuid  _PCD_SIZE_PcdFmpDeviceLockEventGuid 
//#define _PCD_SET_MODE_PTR_PcdFmpDeviceLockEventGuid  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFmpDeviceProgressWatchdogTimeInSeconds  725U
#define _PCD_SIZE_PcdFmpDeviceProgressWatchdogTimeInSeconds 1
#define _PCD_GET_MODE_SIZE_PcdFmpDeviceProgressWatchdogTimeInSeconds  _PCD_SIZE_PcdFmpDeviceProgressWatchdogTimeInSeconds 
#define _PCD_VALUE_PcdFmpDeviceProgressWatchdogTimeInSeconds  0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdFmpDeviceProgressWatchdogTimeInSeconds;
#define _PCD_GET_MODE_8_PcdFmpDeviceProgressWatchdogTimeInSeconds  _gPcd_FixedAtBuild_PcdFmpDeviceProgressWatchdogTimeInSeconds
//#define _PCD_SET_MODE_8_PcdFmpDeviceProgressWatchdogTimeInSeconds  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFmpDeviceProgressColor  724U
#define _PCD_SIZE_PcdFmpDeviceProgressColor 4
#define _PCD_GET_MODE_SIZE_PcdFmpDeviceProgressColor  _PCD_SIZE_PcdFmpDeviceProgressColor 
#define _PCD_VALUE_PcdFmpDeviceProgressColor  0x007F007FU
extern const  UINT32  _gPcd_FixedAtBuild_PcdFmpDeviceProgressColor;
#define _PCD_GET_MODE_32_PcdFmpDeviceProgressColor  _gPcd_FixedAtBuild_PcdFmpDeviceProgressColor
//#define _PCD_SET_MODE_32_PcdFmpDeviceProgressColor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFmpDevicePkcs7CertBufferXdr  723U
#define _PCD_VALUE_PcdFmpDevicePkcs7CertBufferXdr  (VOID *)_gPcd_FixedAtBuild_PcdFmpDevicePkcs7CertBufferXdr
extern const UINT8 _gPcd_FixedAtBuild_PcdFmpDevicePkcs7CertBufferXdr[996];
#define _PCD_GET_MODE_PTR_PcdFmpDevicePkcs7CertBufferXdr  (VOID *)_gPcd_FixedAtBuild_PcdFmpDevicePkcs7CertBufferXdr
#define _PCD_SIZE_PcdFmpDevicePkcs7CertBufferXdr 996
#define _PCD_GET_MODE_SIZE_PcdFmpDevicePkcs7CertBufferXdr  _PCD_SIZE_PcdFmpDevicePkcs7CertBufferXdr 
//#define _PCD_SET_MODE_PTR_PcdFmpDevicePkcs7CertBufferXdr  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFmpDeviceTestKeySha256Digest  727U
#define _PCD_VALUE_PcdFmpDeviceTestKeySha256Digest  (VOID *)_gPcd_FixedAtBuild_PcdFmpDeviceTestKeySha256Digest
extern const UINT8 _gPcd_FixedAtBuild_PcdFmpDeviceTestKeySha256Digest[32];
#define _PCD_GET_MODE_PTR_PcdFmpDeviceTestKeySha256Digest  (VOID *)_gPcd_FixedAtBuild_PcdFmpDeviceTestKeySha256Digest
#define _PCD_SIZE_PcdFmpDeviceTestKeySha256Digest 32
#define _PCD_GET_MODE_SIZE_PcdFmpDeviceTestKeySha256Digest  _PCD_SIZE_PcdFmpDeviceTestKeySha256Digest 
//#define _PCD_SET_MODE_PTR_PcdFmpDeviceTestKeySha256Digest  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFmpDeviceImageTypeIdGuid  721U
#define _PCD_VALUE_PcdFmpDeviceImageTypeIdGuid  (VOID *)_gPcd_FixedAtBuild_PcdFmpDeviceImageTypeIdGuid
extern const UINT8 _gPcd_FixedAtBuild_PcdFmpDeviceImageTypeIdGuid[1];
#define _PCD_GET_MODE_PTR_PcdFmpDeviceImageTypeIdGuid  (VOID *)_gPcd_FixedAtBuild_PcdFmpDeviceImageTypeIdGuid
#define _PCD_SIZE_PcdFmpDeviceImageTypeIdGuid 1
#define _PCD_GET_MODE_SIZE_PcdFmpDeviceImageTypeIdGuid  _PCD_SIZE_PcdFmpDeviceImageTypeIdGuid 
//#define _PCD_SET_MODE_PTR_PcdFmpDeviceImageTypeIdGuid  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTestKeyUsed  430U
#define _PCD_GET_MODE_BOOL_PcdTestKeyUsed  LibPcdGetBool(_PCD_TOKEN_PcdTestKeyUsed)
#define _PCD_GET_MODE_SIZE_PcdTestKeyUsed  LibPcdGetSize(_PCD_TOKEN_PcdTestKeyUsed)
#define _PCD_SET_MODE_BOOL_PcdTestKeyUsed(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTestKeyUsed, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTestKeyUsed(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTestKeyUsed, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
FmpDxeEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );



EFI_STATUS
EFIAPI
UninstallFmpInstance (
  IN EFI_HANDLE        ImageHandle
  );



#ifdef __cplusplus
}
#endif

#endif
