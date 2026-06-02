/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_A4F2909C_5E2A_438A_91BA_272B0923049A
#define _AUTOGENH_A4F2909C_5E2A_438A_91BA_272B0923049A

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xA4F2909C, 0x5E2A, 0x438A, {0x91, 0xBA, 0x27, 0x2B, 0x09, 0x23, 0x04, 0x9A}}

// Guids
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gSystemConfigGuid;
extern EFI_GUID gCpuInitDataHobGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gAcpiDebugFeaturePkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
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
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gEfiDxeServicesTableGuid;

// Protocols
extern EFI_GUID gEfiPciRootBridgeIoProtocolGuid;
extern EFI_GUID gEfiMpServiceProtocolGuid;
extern EFI_GUID gEfiPs2PolicyProtocolGuid;
extern EFI_GUID gMemInfoProtocolGuid;
extern EFI_GUID gDxePolicyProtocolGuid;
extern EFI_GUID gEfiVariableWriteArchProtocolGuid;
extern EFI_GUID gCpuInfoProtocolGuid;
extern EFI_GUID gSaPolicyProtocolGuid;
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
extern EFI_GUID gEfiS3SaveStateProtocolGuid;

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

#define _PCD_TOKEN_PcdFuncBoardHookPlatformSetupOverride  399U
#define _PCD_GET_MODE_64_PcdFuncBoardHookPlatformSetupOverride  LibPcdGet64(_PCD_TOKEN_PcdFuncBoardHookPlatformSetupOverride)
#define _PCD_GET_MODE_SIZE_PcdFuncBoardHookPlatformSetupOverride  LibPcdGetSize(_PCD_TOKEN_PcdFuncBoardHookPlatformSetupOverride)
#define _PCD_SET_MODE_64_PcdFuncBoardHookPlatformSetupOverride(Value)  LibPcdSet64(_PCD_TOKEN_PcdFuncBoardHookPlatformSetupOverride, (Value))
#define _PCD_SET_MODE_64_S_PcdFuncBoardHookPlatformSetupOverride(Value)  LibPcdSet64S(_PCD_TOKEN_PcdFuncBoardHookPlatformSetupOverride, (Value))

#define _PCD_TOKEN_PcdGfxCrbDetectGpio  401U
#define _PCD_GET_MODE_64_PcdGfxCrbDetectGpio  LibPcdGet64(_PCD_TOKEN_PcdGfxCrbDetectGpio)
#define _PCD_GET_MODE_SIZE_PcdGfxCrbDetectGpio  LibPcdGetSize(_PCD_TOKEN_PcdGfxCrbDetectGpio)
#define _PCD_SET_MODE_64_PcdGfxCrbDetectGpio(Value)  LibPcdSet64(_PCD_TOKEN_PcdGfxCrbDetectGpio, (Value))
#define _PCD_SET_MODE_64_S_PcdGfxCrbDetectGpio(Value)  LibPcdSet64S(_PCD_TOKEN_PcdGfxCrbDetectGpio, (Value))

#define _PCD_TOKEN_PcdGfxCrbDetect  400U
#define _PCD_GET_MODE_BOOL_PcdGfxCrbDetect  LibPcdGetBool(_PCD_TOKEN_PcdGfxCrbDetect)
#define _PCD_GET_MODE_SIZE_PcdGfxCrbDetect  LibPcdGetSize(_PCD_TOKEN_PcdGfxCrbDetect)
#define _PCD_SET_MODE_BOOL_PcdGfxCrbDetect(Value)  LibPcdSetBool(_PCD_TOKEN_PcdGfxCrbDetect, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdGfxCrbDetect(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdGfxCrbDetect, (Value))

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

#define _PCD_TOKEN_PcdAtaSmartEnable  600U
#define _PCD_SIZE_PcdAtaSmartEnable 1
#define _PCD_GET_MODE_SIZE_PcdAtaSmartEnable  _PCD_SIZE_PcdAtaSmartEnable 
#define _PCD_VALUE_PcdAtaSmartEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdAtaSmartEnable;
#define _PCD_GET_MODE_BOOL_PcdAtaSmartEnable  _gPcd_FixedAtBuild_PcdAtaSmartEnable
//#define _PCD_SET_MODE_BOOL_PcdAtaSmartEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFastPS2Detection  616U
#define _PCD_SIZE_PcdFastPS2Detection 1
#define _PCD_GET_MODE_SIZE_PcdFastPS2Detection  _PCD_SIZE_PcdFastPS2Detection 
#define _PCD_VALUE_PcdFastPS2Detection  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFastPS2Detection;
#define _PCD_GET_MODE_BOOL_PcdFastPS2Detection  _gPcd_FixedAtBuild_PcdFastPS2Detection
//#define _PCD_SET_MODE_BOOL_PcdFastPS2Detection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiDebugFeatureActive  382U
#define _PCD_GET_MODE_BOOL_PcdAcpiDebugFeatureActive  LibPcdGetBool(_PCD_TOKEN_PcdAcpiDebugFeatureActive)
#define _PCD_GET_MODE_SIZE_PcdAcpiDebugFeatureActive  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDebugFeatureActive)
#define _PCD_SET_MODE_BOOL_PcdAcpiDebugFeatureActive(Value)  LibPcdSetBool(_PCD_TOKEN_PcdAcpiDebugFeatureActive, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAcpiDebugFeatureActive(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdAcpiDebugFeatureActive, (Value))

#define _PCD_TOKEN_PcdRuntimeOverclockEnable  447U
#define _PCD_GET_MODE_BOOL_PcdRuntimeOverclockEnable  LibPcdGetBool(_PCD_TOKEN_PcdRuntimeOverclockEnable)
#define _PCD_GET_MODE_SIZE_PcdRuntimeOverclockEnable  LibPcdGetSize(_PCD_TOKEN_PcdRuntimeOverclockEnable)
#define _PCD_SET_MODE_BOOL_PcdRuntimeOverclockEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdRuntimeOverclockEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdRuntimeOverclockEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdRuntimeOverclockEnable, (Value))

#define _PCD_TOKEN_PcdAhciMaxPorts  437U
#define _PCD_GET_MODE_8_PcdAhciMaxPorts  LibPcdGet8(_PCD_TOKEN_PcdAhciMaxPorts)
#define _PCD_GET_MODE_SIZE_PcdAhciMaxPorts  LibPcdGetSize(_PCD_TOKEN_PcdAhciMaxPorts)
#define _PCD_SET_MODE_8_PcdAhciMaxPorts(Value)  LibPcdSet8(_PCD_TOKEN_PcdAhciMaxPorts, (Value))
#define _PCD_SET_MODE_8_S_PcdAhciMaxPorts(Value)  LibPcdSet8S(_PCD_TOKEN_PcdAhciMaxPorts, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
PlatformSetupEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
