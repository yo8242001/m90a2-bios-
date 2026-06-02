/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_91D211BF_37C2_495A_8DF7_9546BD2555C0
#define _AUTOGENH_91D211BF_37C2_495A_8DF7_9546BD2555C0

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x91D211BF, 0x37C2, 0x495A, {0x8D, 0xF7, 0x95, 0x46, 0xBD, 0x25, 0x55, 0xC0}}

// Guids
extern EFI_GUID gPpamManifestGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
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
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gEfiFileInfoGuid;

// Protocols
extern EFI_GUID gEfiSmmCpuProtocolGuid;
extern EFI_GUID gEfiSmmEndOfDxeProtocolGuid;
extern EFI_GUID gEfiSmMonitorInitProtocolGuid;
extern EFI_GUID gSmmResourceConfigProtocolGuid;
extern EFI_GUID gSpsRing3ExceptionHandlerProtocolGuid;
extern EFI_GUID gEfiSpaLogOutputProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;
extern EFI_GUID gEfiSmmAccess2ProtocolGuid;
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
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiLoadFileProtocolGuid;
extern EFI_GUID gEfiLoadFile2ProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdPpam11BinFile  777U
#define _PCD_VALUE_PcdPpam11BinFile  (VOID *)_gPcd_FixedAtBuild_PcdPpam11BinFile
extern const UINT8 _gPcd_FixedAtBuild_PcdPpam11BinFile[16];
#define _PCD_GET_MODE_PTR_PcdPpam11BinFile  (VOID *)_gPcd_FixedAtBuild_PcdPpam11BinFile
#define _PCD_SIZE_PcdPpam11BinFile 16
#define _PCD_GET_MODE_SIZE_PcdPpam11BinFile  _PCD_SIZE_PcdPpam11BinFile 
//#define _PCD_SET_MODE_PTR_PcdPpam11BinFile  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPpam11ManifestBinFile  778U
#define _PCD_VALUE_PcdPpam11ManifestBinFile  (VOID *)_gPcd_FixedAtBuild_PcdPpam11ManifestBinFile
extern const UINT8 _gPcd_FixedAtBuild_PcdPpam11ManifestBinFile[16];
#define _PCD_GET_MODE_PTR_PcdPpam11ManifestBinFile  (VOID *)_gPcd_FixedAtBuild_PcdPpam11ManifestBinFile
#define _PCD_SIZE_PcdPpam11ManifestBinFile 16
#define _PCD_GET_MODE_SIZE_PcdPpam11ManifestBinFile  _PCD_SIZE_PcdPpam11ManifestBinFile 
//#define _PCD_SET_MODE_PTR_PcdPpam11ManifestBinFile  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDgrPolicyOverride  766U
#define _PCD_SIZE_PcdDgrPolicyOverride 1
#define _PCD_GET_MODE_SIZE_PcdDgrPolicyOverride  _PCD_SIZE_PcdDgrPolicyOverride 
#define _PCD_VALUE_PcdDgrPolicyOverride  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdDgrPolicyOverride;
#define _PCD_GET_MODE_BOOL_PcdDgrPolicyOverride  _gPcd_FixedAtBuild_PcdDgrPolicyOverride
//#define _PCD_SET_MODE_BOOL_PcdDgrPolicyOverride  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSpsIoPolicyBitmap  785U
#define _PCD_VALUE_PcdSpsIoPolicyBitmap  (VOID *)_gPcd_FixedAtBuild_PcdSpsIoPolicyBitmap
extern const UINT8 _gPcd_FixedAtBuild_PcdSpsIoPolicyBitmap[16];
#define _PCD_GET_MODE_PTR_PcdSpsIoPolicyBitmap  (VOID *)_gPcd_FixedAtBuild_PcdSpsIoPolicyBitmap
#define _PCD_SIZE_PcdSpsIoPolicyBitmap 16
#define _PCD_GET_MODE_SIZE_PcdSpsIoPolicyBitmap  _PCD_SIZE_PcdSpsIoPolicyBitmap 
//#define _PCD_SET_MODE_PTR_PcdSpsIoPolicyBitmap  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSpsMsrPolicyBitmap  786U
#define _PCD_VALUE_PcdSpsMsrPolicyBitmap  (VOID *)_gPcd_FixedAtBuild_PcdSpsMsrPolicyBitmap
extern const UINT8 _gPcd_FixedAtBuild_PcdSpsMsrPolicyBitmap[16];
#define _PCD_GET_MODE_PTR_PcdSpsMsrPolicyBitmap  (VOID *)_gPcd_FixedAtBuild_PcdSpsMsrPolicyBitmap
#define _PCD_SIZE_PcdSpsMsrPolicyBitmap 16
#define _PCD_GET_MODE_SIZE_PcdSpsMsrPolicyBitmap  _PCD_SIZE_PcdSpsMsrPolicyBitmap 
//#define _PCD_SET_MODE_PTR_PcdSpsMsrPolicyBitmap  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSpaEnable  862U
#define _PCD_SIZE_PcdSpaEnable 1
#define _PCD_GET_MODE_SIZE_PcdSpaEnable  _PCD_SIZE_PcdSpaEnable 
#define _PCD_VALUE_PcdSpaEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSpaEnable;
#define _PCD_GET_MODE_BOOL_PcdSpaEnable  _gPcd_FixedAtBuild_PcdSpaEnable
//#define _PCD_SET_MODE_BOOL_PcdSpaEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
InstallPpamPlatformSmm (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
