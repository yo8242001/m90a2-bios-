/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_9f83f5ed_f407_4bd3_9b16_dc27a7016bbd
#define _AUTOGENH_9f83f5ed_f407_4bd3_9b16_dc27a7016bbd

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x9f83f5ed, 0xf407, 0x4bd3, {0x9b, 0x16, 0xdc, 0x27, 0xa7, 0x01, 0x6b, 0xbd}}

// Guids
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gUndiDriverImageGuid;
extern EFI_GUID gEfiAdapterInfoTelemetryVersionRecordGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiTelemetryTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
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
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gEfiEventLegacyBootGuid;
extern EFI_GUID gEfiAcpi20TableGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;

// Protocols
extern EFI_GUID gEfiPxeBaseCodeProtocolGuid;
extern EFI_GUID gGopComponentName2ProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiI2cIoProtocolGuid;
extern EFI_GUID gBdsAllDriversConnectedProtocolGuid;
extern EFI_GUID gEfiSmbiosProtocolGuid;
extern EFI_GUID gEfiAdapterInformationProtocolGuid;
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
extern EFI_GUID gEfiStatusCodeRuntimeProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdPlatformVersionMajor  774U
#define _PCD_SIZE_PcdPlatformVersionMajor 1
#define _PCD_GET_MODE_SIZE_PcdPlatformVersionMajor  _PCD_SIZE_PcdPlatformVersionMajor 
#define _PCD_VALUE_PcdPlatformVersionMajor  00U
extern const  UINT8  _gPcd_FixedAtBuild_PcdPlatformVersionMajor;
#define _PCD_GET_MODE_8_PcdPlatformVersionMajor  _gPcd_FixedAtBuild_PcdPlatformVersionMajor
//#define _PCD_SET_MODE_8_PcdPlatformVersionMajor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformVersionMinor  775U
#define _PCD_SIZE_PcdPlatformVersionMinor 1
#define _PCD_GET_MODE_SIZE_PcdPlatformVersionMinor  _PCD_SIZE_PcdPlatformVersionMinor 
#define _PCD_VALUE_PcdPlatformVersionMinor  7U
extern const  UINT8  _gPcd_FixedAtBuild_PcdPlatformVersionMinor;
#define _PCD_GET_MODE_8_PcdPlatformVersionMinor  _gPcd_FixedAtBuild_PcdPlatformVersionMinor
//#define _PCD_SET_MODE_8_PcdPlatformVersionMinor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformVersionRevision  776U
#define _PCD_SIZE_PcdPlatformVersionRevision 1
#define _PCD_GET_MODE_SIZE_PcdPlatformVersionRevision  _PCD_SIZE_PcdPlatformVersionRevision 
#define _PCD_VALUE_PcdPlatformVersionRevision  00U
extern const  UINT8  _gPcd_FixedAtBuild_PcdPlatformVersionRevision;
#define _PCD_GET_MODE_8_PcdPlatformVersionRevision  _gPcd_FixedAtBuild_PcdPlatformVersionRevision
//#define _PCD_SET_MODE_8_PcdPlatformVersionRevision  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformVersionBuild  773U
#define _PCD_SIZE_PcdPlatformVersionBuild 1
#define _PCD_GET_MODE_SIZE_PcdPlatformVersionBuild  _PCD_SIZE_PcdPlatformVersionBuild 
#define _PCD_VALUE_PcdPlatformVersionBuild  00U
extern const  UINT8  _gPcd_FixedAtBuild_PcdPlatformVersionBuild;
#define _PCD_GET_MODE_8_PcdPlatformVersionBuild  _gPcd_FixedAtBuild_PcdPlatformVersionBuild
//#define _PCD_SET_MODE_8_PcdPlatformVersionBuild  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSmbiosOemTypeFirmwareVersionInfo  782U
#define _PCD_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo 1
#define _PCD_GET_MODE_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo  _PCD_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo 
#define _PCD_VALUE_PcdSmbiosOemTypeFirmwareVersionInfo  0xDDU
extern const  UINT8  _gPcd_FixedAtBuild_PcdSmbiosOemTypeFirmwareVersionInfo;
#define _PCD_GET_MODE_8_PcdSmbiosOemTypeFirmwareVersionInfo  _gPcd_FixedAtBuild_PcdSmbiosOemTypeFirmwareVersionInfo
//#define _PCD_SET_MODE_8_PcdSmbiosOemTypeFirmwareVersionInfo  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiliconInitVersionMajor  849U
#define _PCD_SIZE_PcdSiliconInitVersionMajor 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionMajor  _PCD_SIZE_PcdSiliconInitVersionMajor 
#define _PCD_VALUE_PcdSiliconInitVersionMajor  0x0BU
extern const  UINT8  _gPcd_FixedAtBuild_PcdSiliconInitVersionMajor;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionMajor  _gPcd_FixedAtBuild_PcdSiliconInitVersionMajor
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionMajor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiliconInitVersionMinor  850U
#define _PCD_SIZE_PcdSiliconInitVersionMinor 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionMinor  _PCD_SIZE_PcdSiliconInitVersionMinor 
#define _PCD_VALUE_PcdSiliconInitVersionMinor  0x01U
extern const  UINT8  _gPcd_FixedAtBuild_PcdSiliconInitVersionMinor;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionMinor  _gPcd_FixedAtBuild_PcdSiliconInitVersionMinor
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionMinor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiliconInitVersionRevision  851U
#define _PCD_SIZE_PcdSiliconInitVersionRevision 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionRevision  _PCD_SIZE_PcdSiliconInitVersionRevision 
#define _PCD_VALUE_PcdSiliconInitVersionRevision  0x30U
extern const  UINT8  _gPcd_FixedAtBuild_PcdSiliconInitVersionRevision;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionRevision  _gPcd_FixedAtBuild_PcdSiliconInitVersionRevision
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionRevision  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiliconInitVersionBuild  848U
#define _PCD_SIZE_PcdSiliconInitVersionBuild 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionBuild  _PCD_SIZE_PcdSiliconInitVersionBuild 
#define _PCD_VALUE_PcdSiliconInitVersionBuild  0x30U
extern const  UINT8  _gPcd_FixedAtBuild_PcdSiliconInitVersionBuild;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionBuild  _gPcd_FixedAtBuild_PcdSiliconInitVersionBuild
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionBuild  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSourceDebugUseUsb  784U
#define _PCD_SIZE_PcdSourceDebugUseUsb 1
#define _PCD_GET_MODE_SIZE_PcdSourceDebugUseUsb  _PCD_SIZE_PcdSourceDebugUseUsb 
#define _PCD_VALUE_PcdSourceDebugUseUsb  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSourceDebugUseUsb;
#define _PCD_GET_MODE_BOOL_PcdSourceDebugUseUsb  _gPcd_FixedAtBuild_PcdSourceDebugUseUsb
//#define _PCD_SET_MODE_BOOL_PcdSourceDebugUseUsb  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEDKIIVersionMajor  716U
#define _PCD_SIZE_PcdEDKIIVersionMajor 1
#define _PCD_GET_MODE_SIZE_PcdEDKIIVersionMajor  _PCD_SIZE_PcdEDKIIVersionMajor 
#define _PCD_VALUE_PcdEDKIIVersionMajor  0x01U
extern const  UINT8  _gPcd_FixedAtBuild_PcdEDKIIVersionMajor;
#define _PCD_GET_MODE_8_PcdEDKIIVersionMajor  _gPcd_FixedAtBuild_PcdEDKIIVersionMajor
//#define _PCD_SET_MODE_8_PcdEDKIIVersionMajor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEDKIIVersionMinor  717U
#define _PCD_SIZE_PcdEDKIIVersionMinor 1
#define _PCD_GET_MODE_SIZE_PcdEDKIIVersionMinor  _PCD_SIZE_PcdEDKIIVersionMinor 
#define _PCD_VALUE_PcdEDKIIVersionMinor  0x05U
extern const  UINT8  _gPcd_FixedAtBuild_PcdEDKIIVersionMinor;
#define _PCD_GET_MODE_8_PcdEDKIIVersionMinor  _gPcd_FixedAtBuild_PcdEDKIIVersionMinor
//#define _PCD_SET_MODE_8_PcdEDKIIVersionMinor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEDKIIVersionRevision  718U
#define _PCD_SIZE_PcdEDKIIVersionRevision 1
#define _PCD_GET_MODE_SIZE_PcdEDKIIVersionRevision  _PCD_SIZE_PcdEDKIIVersionRevision 
#define _PCD_VALUE_PcdEDKIIVersionRevision  0x02U
extern const  UINT8  _gPcd_FixedAtBuild_PcdEDKIIVersionRevision;
#define _PCD_GET_MODE_8_PcdEDKIIVersionRevision  _gPcd_FixedAtBuild_PcdEDKIIVersionRevision
//#define _PCD_SET_MODE_8_PcdEDKIIVersionRevision  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEDKIIVersionBuild  715U
#define _PCD_SIZE_PcdEDKIIVersionBuild 1
#define _PCD_GET_MODE_SIZE_PcdEDKIIVersionBuild  _PCD_SIZE_PcdEDKIIVersionBuild 
#define _PCD_VALUE_PcdEDKIIVersionBuild  0x00U
extern const  UINT8  _gPcd_FixedAtBuild_PcdEDKIIVersionBuild;
#define _PCD_GET_MODE_8_PcdEDKIIVersionBuild  _gPcd_FixedAtBuild_PcdEDKIIVersionBuild
//#define _PCD_SET_MODE_8_PcdEDKIIVersionBuild  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
PlatformFirmwareVersionDxe (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
