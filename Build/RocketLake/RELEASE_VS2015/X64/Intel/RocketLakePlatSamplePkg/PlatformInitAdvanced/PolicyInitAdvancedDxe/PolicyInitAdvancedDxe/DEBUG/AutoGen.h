/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_490D0119_4448_440D_8F5C_F58FB53EE057
#define _AUTOGENH_490D0119_4448_440D_8F5C_F58FB53EE057

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x490D0119, 0x4448, 0x440D, {0x8F, 0x5C, 0xF5, 0x8F, 0xB5, 0x3E, 0xE0, 0x57}}

// Guids
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gCpuSmmGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gIntelSiliconPkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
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
extern EFI_GUID gEfiFileInfoGuid;
extern EFI_GUID gEfiDxeServicesTableGuid;
extern EFI_GUID gMeFwHobGuid;
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gMeFirmwareVersionHobGuid;
extern EFI_GUID gEdkiiPerformanceMeasurementProtocolGuid;
extern EFI_GUID gVtdDxeConfigGuid;
extern EFI_GUID gGraphicsDxeConfigGuid;
extern EFI_GUID gPchPcieRpDxeConfigGuid;
extern EFI_GUID gHdAudioDxeConfigGuid;
extern EFI_GUID gGpioDxeConfigGuid;
extern EFI_GUID gHdaExternalNhltTableGuid;
extern EFI_GUID gEfiStatusCodeDataTypeStringGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gMeDxeConfigGuid;
extern EFI_GUID gMeEopDoneHobGuid;
extern EFI_GUID gMePreMemPolicyHobGuid;
extern EFI_GUID gMePolicyHobGuid;
extern EFI_GUID gPcieDxeConfigGuid;
extern EFI_GUID gMemoryDxeConfigGuid;
extern EFI_GUID gAmtDxeConfigGuid;
extern EFI_GUID gAmtPolicyHobGuid;
extern EFI_GUID gEmmcDxeConfigGuid;
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gDxeITbtConfigGuid;
extern EFI_GUID gITbtInfoHobGuid;
extern EFI_GUID gBootStateGuid;
extern EFI_GUID gMeInfoSetupGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gScsEmmcSoftwareTuningVariableGuid;
extern EFI_GUID gDTbtInfoHobGuid;
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gDxeMePolicyGuid;
extern EFI_GUID gDxeAmtPolicyGuid;
extern EFI_GUID gSaPolicyProtocolGuid;
extern EFI_GUID gPchPolicyProtocolGuid;
extern EFI_GUID gDxeSiPolicyProtocolGuid;
extern EFI_GUID gGopPolicyProtocolGuid;
extern EFI_GUID gGen12PolicyProtocolGuid;
extern EFI_GUID gGen9PolicyProtocolGuid;
extern EFI_GUID gDxeCpuPolicyProtocolGuid;
extern EFI_GUID gITbtPolicyProtocolGuid;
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
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiLoadFileProtocolGuid;
extern EFI_GUID gEfiLoadFile2ProtocolGuid;
extern EFI_GUID gHeciAccessProtocolGuid;
extern EFI_GUID gHeciProtocolGuid;
extern EFI_GUID gHeciControlProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gHeciAccessSmmProtocolGuid;
extern EFI_GUID gHeciControlSmmProtocolGuid;
extern EFI_GUID gSmmHeciProtocolGuid;
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gPlatformMeHookProtocolGuid;
extern EFI_GUID gWdtProtocolGuid;
extern EFI_GUID gMeEopDoneProtocolGuid;
extern EFI_GUID gDxeDTbtPolicyProtocolGuid;
extern EFI_GUID gEmmcDriverStrengthProtocolGuid;

// PPIs
extern EFI_GUID gHeciAccessPpiGuid;
extern EFI_GUID gHeciControlPpiGuid;
extern EFI_GUID gHeciPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdPciExpressBaseAddress  684U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdResetOnMemoryTypeInformationChange  429U
#define _PCD_GET_MODE_BOOL_PcdResetOnMemoryTypeInformationChange  LibPcdGetBool(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange)
#define _PCD_GET_MODE_SIZE_PcdResetOnMemoryTypeInformationChange  LibPcdGetSize(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange)
#define _PCD_SET_MODE_BOOL_PcdResetOnMemoryTypeInformationChange(Value)  LibPcdSetBool(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdResetOnMemoryTypeInformationChange(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange, (Value))

#define _PCD_TOKEN_PcdFlashMicrocodeFvBase  820U
#define _PCD_SIZE_PcdFlashMicrocodeFvBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashMicrocodeFvBase  _PCD_SIZE_PcdFlashMicrocodeFvBase 
#define _PCD_VALUE_PcdFlashMicrocodeFvBase  0x0U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashMicrocodeFvBase;
#define _PCD_GET_MODE_32_PcdFlashMicrocodeFvBase  _gPcd_FixedAtBuild_PcdFlashMicrocodeFvBase
//#define _PCD_SET_MODE_32_PcdFlashMicrocodeFvBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashMicrocodeFvSize  821U
#define _PCD_SIZE_PcdFlashMicrocodeFvSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashMicrocodeFvSize  _PCD_SIZE_PcdFlashMicrocodeFvSize 
#define _PCD_VALUE_PcdFlashMicrocodeFvSize  0x000A0000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashMicrocodeFvSize;
#define _PCD_GET_MODE_32_PcdFlashMicrocodeFvSize  _gPcd_FixedAtBuild_PcdFlashMicrocodeFvSize
//#define _PCD_SET_MODE_32_PcdFlashMicrocodeFvSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAmtEnable  804U
#define _PCD_SIZE_PcdAmtEnable 1
#define _PCD_GET_MODE_SIZE_PcdAmtEnable  _PCD_SIZE_PcdAmtEnable 
#define _PCD_VALUE_PcdAmtEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdAmtEnable;
#define _PCD_GET_MODE_BOOL_PcdAmtEnable  _gPcd_FixedAtBuild_PcdAmtEnable
//#define _PCD_SET_MODE_BOOL_PcdAmtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdIntelGopEnable  592U
#define _PCD_SIZE_PcdIntelGopEnable 1
#define _PCD_GET_MODE_SIZE_PcdIntelGopEnable  _PCD_SIZE_PcdIntelGopEnable 
#define _PCD_VALUE_PcdIntelGopEnable  ((BOOLEAN)1U)
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdIntelGopEnable;
#define _PCD_GET_MODE_BOOL_PcdIntelGopEnable  _gPcd_FixedAtBuild_PcdIntelGopEnable
//#define _PCD_SET_MODE_BOOL_PcdIntelGopEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformFlavor  210U
#define _PCD_GET_MODE_8_PcdPlatformFlavor  LibPcdGet8(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_GET_MODE_SIZE_PcdPlatformFlavor  LibPcdGetSize(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_SET_MODE_8_PcdPlatformFlavor(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformFlavor(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformFlavor, (Value))

#define _PCD_TOKEN_PcdPlatformType  212U
#define _PCD_GET_MODE_8_PcdPlatformType  LibPcdGet8(_PCD_TOKEN_PcdPlatformType)
#define _PCD_GET_MODE_SIZE_PcdPlatformType  LibPcdGetSize(_PCD_TOKEN_PcdPlatformType)
#define _PCD_SET_MODE_8_PcdPlatformType(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformType, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformType, (Value))

#define _PCD_TOKEN_PcdEcPresent  72U
#define _PCD_GET_MODE_BOOL_PcdEcPresent  LibPcdGetBool(_PCD_TOKEN_PcdEcPresent)
#define _PCD_GET_MODE_SIZE_PcdEcPresent  LibPcdGetSize(_PCD_TOKEN_PcdEcPresent)
#define _PCD_SET_MODE_BOOL_PcdEcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdEcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdEcPresent, (Value))

#define _PCD_TOKEN_PcdIntelGraphicsVbtFileGuid  306U
#define _PCD_GET_MODE_PTR_PcdIntelGraphicsVbtFileGuid  LibPcdGetPtr(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid)
#define _PCD_GET_MODE_SIZE_PcdIntelGraphicsVbtFileGuid  LibPcdGetSize(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid)
#define _PCD_SET_MODE_PTR_PcdIntelGraphicsVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdIntelGraphicsVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdDTbtEnable  764U
#define _PCD_SIZE_PcdDTbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdDTbtEnable  _PCD_SIZE_PcdDTbtEnable 
#define _PCD_VALUE_PcdDTbtEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdDTbtEnable;
#define _PCD_GET_MODE_BOOL_PcdDTbtEnable  _gPcd_FixedAtBuild_PcdDTbtEnable
//#define _PCD_SET_MODE_BOOL_PcdDTbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCmlVbtFileGuid  318U
#define _PCD_GET_MODE_PTR_PcdCmlVbtFileGuid  LibPcdGetPtr(_PCD_TOKEN_PcdCmlVbtFileGuid)
#define _PCD_GET_MODE_SIZE_PcdCmlVbtFileGuid  LibPcdGetSize(_PCD_TOKEN_PcdCmlVbtFileGuid)
#define _PCD_SET_MODE_PTR_PcdCmlVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdCmlVbtFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdCmlVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdCmlVbtFileGuid, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdSmbiosOemTypeFirmwareVersionInfo  782U
#define _PCD_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo 1
#define _PCD_GET_MODE_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo  _PCD_SIZE_PcdSmbiosOemTypeFirmwareVersionInfo 
#define _PCD_VALUE_PcdSmbiosOemTypeFirmwareVersionInfo  0xDDU
extern const  UINT8  _gPcd_FixedAtBuild_PcdSmbiosOemTypeFirmwareVersionInfo;
#define _PCD_GET_MODE_8_PcdSmbiosOemTypeFirmwareVersionInfo  _gPcd_FixedAtBuild_PcdSmbiosOemTypeFirmwareVersionInfo
//#define _PCD_SET_MODE_8_PcdSmbiosOemTypeFirmwareVersionInfo  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
PolicyInitAdvancedDxeEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
