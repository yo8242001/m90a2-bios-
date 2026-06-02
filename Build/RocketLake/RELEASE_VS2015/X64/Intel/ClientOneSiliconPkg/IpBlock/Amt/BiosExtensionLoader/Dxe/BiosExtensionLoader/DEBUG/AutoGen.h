/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_32C1C9F8_D53F_41c8_94D0_F6739F231011
#define _AUTOGENH_32C1C9F8_D53F_41c8_94D0_F6739F231011

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x32C1C9F8, 0xD53F, 0x41c8, {0x94, 0xD0, 0xF6, 0x73, 0x9F, 0x23, 0x10, 0x11}}

// Guids
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gAmtDxeConfigGuid;
extern EFI_GUID gAmtMebxDataGuid;
extern EFI_GUID gAmtPolicyHobGuid;
extern EFI_GUID gLenovoPkgTokenSpaceGuid;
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
extern EFI_GUID gMeFwHobGuid;
extern EFI_GUID gMeFirmwareVersionHobGuid;
extern EFI_GUID gEdkiiPerformanceMeasurementProtocolGuid;
extern EFI_GUID gEfiStatusCodeDataTypeStringGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gMeDxeConfigGuid;
extern EFI_GUID gMeEopDoneHobGuid;
extern EFI_GUID gMePreMemPolicyHobGuid;
extern EFI_GUID gMePolicyHobGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gEfiFileInfoGuid;

// Protocols
extern EFI_GUID gHeciProtocolGuid;
extern EFI_GUID gDxeAmtPolicyGuid;
extern EFI_GUID gMebxProtocolGuid;
extern EFI_GUID gAmtReadyToBootProtocolGuid;
extern EFI_GUID gEfiSimpleFileSystemProtocolGuid;
extern EFI_GUID gAmtSaveMebxProtocolGuid;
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
extern EFI_GUID gEfiUgaDrawProtocolGuid;
extern EFI_GUID gEfiComponentNameProtocolGuid;
extern EFI_GUID gEfiComponentName2ProtocolGuid;
extern EFI_GUID gEfiDriverConfigurationProtocolGuid;
extern EFI_GUID gEfiDriverConfiguration2ProtocolGuid;
extern EFI_GUID gEfiDriverDiagnosticsProtocolGuid;
extern EFI_GUID gEfiDriverDiagnostics2ProtocolGuid;
extern EFI_GUID gHeciAccessProtocolGuid;
extern EFI_GUID gHeciControlProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gHeciAccessSmmProtocolGuid;
extern EFI_GUID gHeciControlSmmProtocolGuid;
extern EFI_GUID gSmmHeciProtocolGuid;
extern EFI_GUID gDxeMePolicyGuid;
extern EFI_GUID gPlatformMeHookProtocolGuid;
extern EFI_GUID gWdtProtocolGuid;
extern EFI_GUID gMeEopDoneProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiStatusCodeRuntimeProtocolGuid;
extern EFI_GUID gAlertStandardFormatProtocolGuid;

// PPIs
extern EFI_GUID gHeciAccessPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gHeciPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx  436U
#define _PCD_GET_MODE_16_LnvRequirePswAtReadyToBootEnterMebx  LibPcdGet16(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx)
#define _PCD_GET_MODE_SIZE_LnvRequirePswAtReadyToBootEnterMebx  LibPcdGetSize(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx)
#define _PCD_SET_MODE_16_LnvRequirePswAtReadyToBootEnterMebx(Value)  LibPcdSet16(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx, (Value))
#define _PCD_SET_MODE_16_S_LnvRequirePswAtReadyToBootEnterMebx(Value)  LibPcdSet16S(_PCD_TOKEN_LnvRequirePswAtReadyToBootEnterMebx, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
MebxDriverEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
