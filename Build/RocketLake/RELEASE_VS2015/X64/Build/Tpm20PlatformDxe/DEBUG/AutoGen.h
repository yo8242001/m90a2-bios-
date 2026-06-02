/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_0718AD81_F26A_4850_A6EC_F268E309D707
#define _AUTOGENH_0718AD81_F26A_4850_A6EC_F268E309D707

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x0718AD81, 0xF26A, 0x4850, {0xA6, 0xEC, 0xF2, 0x68, 0xE3, 0x09, 0xD7, 0x07}}

// Guids
extern EFI_GUID gEfiImageSecurityDatabaseGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gAmiTsePasswordPromptExitGuid;
extern EFI_GUID gAmiTseAdminPasswordValidGuid;
extern EFI_GUID gTcgEfiGlobalVariableGuid;
extern EFI_GUID AmitcgefiOsVariableGuid;
extern EFI_GUID AmiValidBootImageCertTblGuid;
extern EFI_GUID FastBootVariableGuid;
extern EFI_GUID gTcgInternalflagGuid;
extern EFI_GUID gEfiSmbiosTableGuid;
extern EFI_GUID FlagsStatusguid;
extern EFI_GUID gAmiOsPpiConfirmationOverrideGuid;
extern EFI_GUID TcgPasswordAuthenticationGuid;
extern EFI_GUID gEfiMemoryOverwriteControlDataGuid;
extern EFI_GUID gEfiPartTypeUnusedGuid;
extern EFI_GUID gAmiTpm20MeasureConfigurationInfoGuid;
extern EFI_GUID gMicrocodeGuid;
extern EFI_GUID gTcgNvramHobGuid;
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gAmiTcgPkgTokenSpaceGuid;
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
extern EFI_GUID gMeBiosPayloadHobGuid;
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
extern EFI_GUID gMeDataHobGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gEdkiiIfrBitVarstoreGuid;
extern EFI_GUID gEfiTcgWakeEventDataHobGuid;
extern EFI_GUID gEfiManufactureModeVarGuid;
extern EFI_GUID gLenovoGlobalVariableGuid;
extern EFI_GUID gEfiAcpiTableGuid;

// Protocols
extern EFI_GUID gAmiTcgPlatformProtocolguid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiBlockIoProtocolGuid;
extern EFI_GUID gEfiAcpiSupportGuid;
extern EFI_GUID gEfiDiskIoProtocolGuid;
extern EFI_GUID gEfiHiiImageProtocolGuid;
extern EFI_GUID gOpromStartEndProtocolGuid;
extern EFI_GUID gEfiHiiPackageListProtocolGuid;
extern EFI_GUID gEfiDevicePathToTextProtocolGuid;
extern EFI_GUID gEfiTrEEProtocolGuid;
extern EFI_GUID gTcgPlatformSetupPolicyGuid;
extern EFI_GUID AmiProtocolInternalHlxeGuid;
extern EFI_GUID gBdsAllDriversConnectedProtocolGuid;
extern EFI_GUID gAmiPostManagerProtocolGuid;
extern EFI_GUID gEdkiiVariableLockProtocolGuid;
extern EFI_GUID gEfiResetArchProtocolGuid;
extern EFI_GUID gAmiDxeHashInterfaceguid;
extern EFI_GUID gEfiSimpleTextInProtocolGuid;
extern EFI_GUID gEfiLEMPostFlagProtocolGuid;
extern EFI_GUID gEfiNvmExpressPassThruProtocolGuid;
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
extern EFI_GUID gDxeMePolicyGuid;
extern EFI_GUID gPlatformMeHookProtocolGuid;
extern EFI_GUID gWdtProtocolGuid;
extern EFI_GUID gMeEopDoneProtocolGuid;
extern EFI_GUID gEfiHiiStringProtocolGuid;
extern EFI_GUID gEfiHiiDatabaseProtocolGuid;
extern EFI_GUID gEfiHiiConfigRoutingProtocolGuid;
extern EFI_GUID gEfiStatusCodeRuntimeProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gEfiFormBrowser2ProtocolGuid;
extern EFI_GUID gEfiTcgProtocolGuid;
extern EFI_GUID gEfiFirmwareVolumeProtocolGuid;
extern EFI_GUID gRomHoleReplacementProtocolGuid;
extern EFI_GUID gEfiAcpiSdtProtocolGuid;

// PPIs
extern EFI_GUID gHeciAccessPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gHeciPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdPostStatusCheck  389U
#define _PCD_GET_MODE_BOOL_PcdPostStatusCheck  LibPcdGetBool(_PCD_TOKEN_PcdPostStatusCheck)
#define _PCD_GET_MODE_SIZE_PcdPostStatusCheck  LibPcdGetSize(_PCD_TOKEN_PcdPostStatusCheck)
#define _PCD_SET_MODE_BOOL_PcdPostStatusCheck(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPostStatusCheck, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPostStatusCheck(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPostStatusCheck, (Value))

#define _PCD_TOKEN_PcdAmiDbtPolicy  581U
#define _PCD_SIZE_PcdAmiDbtPolicy 1
#define _PCD_GET_MODE_SIZE_PcdAmiDbtPolicy  _PCD_SIZE_PcdAmiDbtPolicy 
#define _PCD_VALUE_PcdAmiDbtPolicy  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdAmiDbtPolicy;
#define _PCD_GET_MODE_BOOL_PcdAmiDbtPolicy  _gPcd_FixedAtBuild_PcdAmiDbtPolicy
//#define _PCD_SET_MODE_BOOL_PcdAmiDbtPolicy  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAmiGptPolicy  387U
#define _PCD_GET_MODE_BOOL_PcdAmiGptPolicy  LibPcdGetBool(_PCD_TOKEN_PcdAmiGptPolicy)
#define _PCD_GET_MODE_SIZE_PcdAmiGptPolicy  LibPcdGetSize(_PCD_TOKEN_PcdAmiGptPolicy)
#define _PCD_SET_MODE_BOOL_PcdAmiGptPolicy(Value)  LibPcdSetBool(_PCD_TOKEN_PcdAmiGptPolicy, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAmiGptPolicy(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdAmiGptPolicy, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
Tpm20PlatformEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );



#include "Tpm20PlatformDxeStrDefs.h"


#ifdef __cplusplus
}
#endif

#endif
