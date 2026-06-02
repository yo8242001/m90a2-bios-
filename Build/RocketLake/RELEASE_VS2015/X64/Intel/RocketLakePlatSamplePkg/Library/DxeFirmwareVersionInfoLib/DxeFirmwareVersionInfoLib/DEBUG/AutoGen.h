/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_CEE33516_58E3_47DB_BB3F_2758B5A76C28
#define _AUTOGENH_CEE33516_58E3_47DB_BB3F_2758B5A76C28

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gPlatformFviSetupGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gUndiDriverImageGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiPxeBaseCodeProtocolGuid;
extern EFI_GUID gGopComponentName2ProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiI2cIoProtocolGuid;
extern EFI_GUID gBdsAllDriversConnectedProtocolGuid;
extern EFI_GUID gEfiSmbiosProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdPlatformVersionMajor  774U
extern const UINT8 _gPcd_FixedAtBuild_PcdPlatformVersionMajor;
#define _PCD_GET_MODE_8_PcdPlatformVersionMajor  _gPcd_FixedAtBuild_PcdPlatformVersionMajor
//#define _PCD_SET_MODE_8_PcdPlatformVersionMajor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPlatformVersionMajor 00
#define _PCD_SIZE_PcdPlatformVersionMajor 1
#define _PCD_GET_MODE_SIZE_PcdPlatformVersionMajor _PCD_SIZE_PcdPlatformVersionMajor
#define _PCD_TOKEN_PcdPlatformVersionMinor  775U
extern const UINT8 _gPcd_FixedAtBuild_PcdPlatformVersionMinor;
#define _PCD_GET_MODE_8_PcdPlatformVersionMinor  _gPcd_FixedAtBuild_PcdPlatformVersionMinor
//#define _PCD_SET_MODE_8_PcdPlatformVersionMinor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPlatformVersionMinor 07
#define _PCD_SIZE_PcdPlatformVersionMinor 1
#define _PCD_GET_MODE_SIZE_PcdPlatformVersionMinor _PCD_SIZE_PcdPlatformVersionMinor
#define _PCD_TOKEN_PcdPlatformVersionRevision  776U
extern const UINT8 _gPcd_FixedAtBuild_PcdPlatformVersionRevision;
#define _PCD_GET_MODE_8_PcdPlatformVersionRevision  _gPcd_FixedAtBuild_PcdPlatformVersionRevision
//#define _PCD_SET_MODE_8_PcdPlatformVersionRevision  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPlatformVersionRevision 00
#define _PCD_SIZE_PcdPlatformVersionRevision 1
#define _PCD_GET_MODE_SIZE_PcdPlatformVersionRevision _PCD_SIZE_PcdPlatformVersionRevision
#define _PCD_TOKEN_PcdPlatformVersionBuild  773U
extern const UINT8 _gPcd_FixedAtBuild_PcdPlatformVersionBuild;
#define _PCD_GET_MODE_8_PcdPlatformVersionBuild  _gPcd_FixedAtBuild_PcdPlatformVersionBuild
//#define _PCD_SET_MODE_8_PcdPlatformVersionBuild  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPlatformVersionBuild 00
#define _PCD_SIZE_PcdPlatformVersionBuild 1
#define _PCD_GET_MODE_SIZE_PcdPlatformVersionBuild _PCD_SIZE_PcdPlatformVersionBuild
#define _PCD_TOKEN_PcdSmbiosOemTypeFirmwareVersionInfo  782U
extern const UINT8 _gPcd_FixedAtBuild_PcdSmbiosOemTypeFirmwareVersionInfo;
#define _PCD_GET_MODE_8_PcdSmbiosOemTypeFirmwareVersionInfo  _gPcd_FixedAtBuild_PcdSmbiosOemTypeFirmwareVersionInfo
//#define _PCD_SET_MODE_8_PcdSmbiosOemTypeFirmwareVersionInfo  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSmbiosOemTypeFirmwareVersionInfo 0xDD
#define _PCD_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo 1
#define _PCD_GET_MODE_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo _PCD_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo
#define _PCD_TOKEN_PcdSourceDebugUseUsb  784U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSourceDebugUseUsb;
#define _PCD_GET_MODE_BOOL_PcdSourceDebugUseUsb  _gPcd_FixedAtBuild_PcdSourceDebugUseUsb
//#define _PCD_SET_MODE_BOOL_PcdSourceDebugUseUsb  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSourceDebugUseUsb 0
#define _PCD_SIZE_PcdSourceDebugUseUsb 1
#define _PCD_GET_MODE_SIZE_PcdSourceDebugUseUsb _PCD_SIZE_PcdSourceDebugUseUsb
#define _PCD_TOKEN_PcdPerformanceEnable  740U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdPerformanceEnable;
#define _PCD_GET_MODE_BOOL_PcdPerformanceEnable  _gPcd_FixedAtBuild_PcdPerformanceEnable
//#define _PCD_SET_MODE_BOOL_PcdPerformanceEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

EFI_STATUS
EFIAPI
DxeFirmwareVersionInfoLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


#ifdef __cplusplus
}
#endif

#endif
