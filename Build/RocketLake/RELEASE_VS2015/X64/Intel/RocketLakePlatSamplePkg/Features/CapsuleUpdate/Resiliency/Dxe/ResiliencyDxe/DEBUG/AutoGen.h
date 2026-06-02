/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_FA8ADDEF_38F2_43A9_BF1A_2936EFC5C0CC
#define _AUTOGENH_FA8ADDEF_38F2_43A9_BF1A_2936EFC5C0CC

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xFA8ADDEF, 0x38F2, 0x43A9, {0xBF, 0x1A, 0x29, 0x36, 0xEF, 0xC5, 0xC0, 0xCC}}

// Guids
extern EFI_GUID gIbbBgslFileGuid;
extern EFI_GUID gObbRBgslFileGuid;
extern EFI_GUID gObbSha256HashFileGuid;
extern EFI_GUID gPlatformBeforeEndOfDxeEventGroupGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gEfiCapsuleReportGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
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
extern EFI_GUID gEfiFileInfoGuid;

// Protocols
extern EFI_GUID gEfiVariableWriteArchProtocolGuid;
extern EFI_GUID gEdkiiVariableLockProtocolGuid;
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
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiPciIoProtocolGuid;
extern EFI_GUID gEfiLoadFileProtocolGuid;
extern EFI_GUID gEfiLoadFile2ProtocolGuid;

// PPIs
extern EFI_GUID gHeciAccessPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gHeciPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdFlashObbOffset  590U
#define _PCD_SIZE_PcdFlashObbOffset 4
#define _PCD_GET_MODE_SIZE_PcdFlashObbOffset  _PCD_SIZE_PcdFlashObbOffset 
#define _PCD_VALUE_PcdFlashObbOffset  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashObbOffset;
#define _PCD_GET_MODE_32_PcdFlashObbOffset  _gPcd_FixedAtBuild_PcdFlashObbOffset
//#define _PCD_SET_MODE_32_PcdFlashObbOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashObbBase  589U
#define _PCD_SIZE_PcdFlashObbBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashObbBase  _PCD_SIZE_PcdFlashObbBase 
#define _PCD_VALUE_PcdFlashObbBase  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashObbBase;
#define _PCD_GET_MODE_32_PcdFlashObbBase  _gPcd_FixedAtBuild_PcdFlashObbBase
//#define _PCD_SET_MODE_32_PcdFlashObbBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashObbSize  591U
#define _PCD_SIZE_PcdFlashObbSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashObbSize  _PCD_SIZE_PcdFlashObbSize 
#define _PCD_VALUE_PcdFlashObbSize  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashObbSize;
#define _PCD_GET_MODE_32_PcdFlashObbSize  _gPcd_FixedAtBuild_PcdFlashObbSize
//#define _PCD_SET_MODE_32_PcdFlashObbSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashIbbBase  584U
#define _PCD_SIZE_PcdFlashIbbBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashIbbBase  _PCD_SIZE_PcdFlashIbbBase 
#define _PCD_VALUE_PcdFlashIbbBase  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashIbbBase;
#define _PCD_GET_MODE_32_PcdFlashIbbBase  _gPcd_FixedAtBuild_PcdFlashIbbBase
//#define _PCD_SET_MODE_32_PcdFlashIbbBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashIbbOffset  585U
#define _PCD_SIZE_PcdFlashIbbOffset 4
#define _PCD_GET_MODE_SIZE_PcdFlashIbbOffset  _PCD_SIZE_PcdFlashIbbOffset 
#define _PCD_VALUE_PcdFlashIbbOffset  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashIbbOffset;
#define _PCD_GET_MODE_32_PcdFlashIbbOffset  _gPcd_FixedAtBuild_PcdFlashIbbOffset
//#define _PCD_SET_MODE_32_PcdFlashIbbOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashIbbRBase  586U
#define _PCD_SIZE_PcdFlashIbbRBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashIbbRBase  _PCD_SIZE_PcdFlashIbbRBase 
#define _PCD_VALUE_PcdFlashIbbRBase  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashIbbRBase;
#define _PCD_GET_MODE_32_PcdFlashIbbRBase  _gPcd_FixedAtBuild_PcdFlashIbbRBase
//#define _PCD_SET_MODE_32_PcdFlashIbbRBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashIbbROffset  587U
#define _PCD_SIZE_PcdFlashIbbROffset 4
#define _PCD_GET_MODE_SIZE_PcdFlashIbbROffset  _PCD_SIZE_PcdFlashIbbROffset 
#define _PCD_VALUE_PcdFlashIbbROffset  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashIbbROffset;
#define _PCD_GET_MODE_32_PcdFlashIbbROffset  _gPcd_FixedAtBuild_PcdFlashIbbROffset
//#define _PCD_SET_MODE_32_PcdFlashIbbROffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashIbbSize  588U
#define _PCD_SIZE_PcdFlashIbbSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashIbbSize  _PCD_SIZE_PcdFlashIbbSize 
#define _PCD_VALUE_PcdFlashIbbSize  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashIbbSize;
#define _PCD_GET_MODE_32_PcdFlashIbbSize  _gPcd_FixedAtBuild_PcdFlashIbbSize
//#define _PCD_SET_MODE_32_PcdFlashIbbSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvPreMemoryBase  733U
#define _PCD_SIZE_PcdFlashFvPreMemoryBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvPreMemoryBase  _PCD_SIZE_PcdFlashFvPreMemoryBase 
#define _PCD_VALUE_PcdFlashFvPreMemoryBase  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvPreMemoryBase;
#define _PCD_GET_MODE_32_PcdFlashFvPreMemoryBase  _gPcd_FixedAtBuild_PcdFlashFvPreMemoryBase
//#define _PCD_SET_MODE_32_PcdFlashFvPreMemoryBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvPreMemorySize  734U
#define _PCD_SIZE_PcdFlashFvPreMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvPreMemorySize  _PCD_SIZE_PcdFlashFvPreMemorySize 
#define _PCD_VALUE_PcdFlashFvPreMemorySize  0x00000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvPreMemorySize;
#define _PCD_GET_MODE_32_PcdFlashFvPreMemorySize  _gPcd_FixedAtBuild_PcdFlashFvPreMemorySize
//#define _PCD_SET_MODE_32_PcdFlashFvPreMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTopSwapEnableSwSmi  791U
#define _PCD_SIZE_PcdTopSwapEnableSwSmi 1
#define _PCD_GET_MODE_SIZE_PcdTopSwapEnableSwSmi  _PCD_SIZE_PcdTopSwapEnableSwSmi 
#define _PCD_VALUE_PcdTopSwapEnableSwSmi  0xFFU
extern const  UINT8  _gPcd_FixedAtBuild_PcdTopSwapEnableSwSmi;
#define _PCD_GET_MODE_8_PcdTopSwapEnableSwSmi  _gPcd_FixedAtBuild_PcdTopSwapEnableSwSmi
//#define _PCD_SET_MODE_8_PcdTopSwapEnableSwSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTopSwapDisableSwSmi  790U
#define _PCD_SIZE_PcdTopSwapDisableSwSmi 1
#define _PCD_GET_MODE_SIZE_PcdTopSwapDisableSwSmi  _PCD_SIZE_PcdTopSwapDisableSwSmi 
#define _PCD_VALUE_PcdTopSwapDisableSwSmi  0xFFU
extern const  UINT8  _gPcd_FixedAtBuild_PcdTopSwapDisableSwSmi;
#define _PCD_GET_MODE_8_PcdTopSwapDisableSwSmi  _gPcd_FixedAtBuild_PcdTopSwapDisableSwSmi
//#define _PCD_SET_MODE_8_PcdTopSwapDisableSwSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdResiliencyEnable  836U
#define _PCD_SIZE_PcdResiliencyEnable 1
#define _PCD_GET_MODE_SIZE_PcdResiliencyEnable  _PCD_SIZE_PcdResiliencyEnable 
#define _PCD_VALUE_PcdResiliencyEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdResiliencyEnable;
#define _PCD_GET_MODE_BOOL_PcdResiliencyEnable  _gPcd_FixedAtBuild_PcdResiliencyEnable
//#define _PCD_SET_MODE_BOOL_PcdResiliencyEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
ResiliencyDxeEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
