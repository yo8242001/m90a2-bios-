/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_CB73C3D9_2F01_4342_AE67_04DDE5264092
#define _AUTOGENH_CB73C3D9_2F01_4342_AE67_04DDE5264092

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xCB73C3D9, 0x2F01, 0x4342, {0xAE, 0x67, 0x04, 0xDD, 0xE5, 0x26, 0x40, 0x92}}

// Guids
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gSkipBiosLockForSysFwUpdateGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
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
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;

// Protocols
extern EFI_GUID gEfiEcAccessProtocolGuid;
extern EFI_GUID gPlatformNvsAreaProtocolGuid;
extern EFI_GUID gEfiS3SmmSaveStateProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gEfiSmmSwDispatch2ProtocolGuid;
extern EFI_GUID gEfiSmmSxDispatch2ProtocolGuid;
extern EFI_GUID gEfiSmmPowerButtonDispatch2ProtocolGuid;
extern EFI_GUID gEfiSmmVariableProtocolGuid;
extern EFI_GUID gPchEspiSmiDispatchProtocolGuid;
extern EFI_GUID gPchTcoSmiDispatchProtocolGuid;
extern EFI_GUID gEfiSmmCpuProtocolGuid;
extern EFI_GUID gEfiSmmEndOfDxeProtocolGuid;
extern EFI_GUID gEfiAcpiEnDispatchProtocolGuid;
extern EFI_GUID gEfiAcpiDisDispatchProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gEfiSmmAccess2ProtocolGuid;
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
extern EFI_GUID gEfiSmmStatusCodeProtocolGuid;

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

#define _PCD_TOKEN_PcdAcpiEnableSwSmi  758U
#define _PCD_SIZE_PcdAcpiEnableSwSmi 1
#define _PCD_GET_MODE_SIZE_PcdAcpiEnableSwSmi  _PCD_SIZE_PcdAcpiEnableSwSmi 
#define _PCD_VALUE_PcdAcpiEnableSwSmi  0xF0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiEnableSwSmi;
#define _PCD_GET_MODE_8_PcdAcpiEnableSwSmi  _gPcd_FixedAtBuild_PcdAcpiEnableSwSmi
//#define _PCD_SET_MODE_8_PcdAcpiEnableSwSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiDisableSwSmi  757U
#define _PCD_SIZE_PcdAcpiDisableSwSmi 1
#define _PCD_GET_MODE_SIZE_PcdAcpiDisableSwSmi  _PCD_SIZE_PcdAcpiDisableSwSmi 
#define _PCD_VALUE_PcdAcpiDisableSwSmi  0xF1U
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiDisableSwSmi;
#define _PCD_GET_MODE_8_PcdAcpiDisableSwSmi  _gPcd_FixedAtBuild_PcdAcpiDisableSwSmi
//#define _PCD_SET_MODE_8_PcdAcpiDisableSwSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPcieDockBridgeResourcePatchSmi  771U
#define _PCD_SIZE_PcdPcieDockBridgeResourcePatchSmi 1
#define _PCD_GET_MODE_SIZE_PcdPcieDockBridgeResourcePatchSmi  _PCD_SIZE_PcdPcieDockBridgeResourcePatchSmi 
#define _PCD_VALUE_PcdPcieDockBridgeResourcePatchSmi  0x4DU
extern const  UINT8  _gPcd_FixedAtBuild_PcdPcieDockBridgeResourcePatchSmi;
#define _PCD_GET_MODE_8_PcdPcieDockBridgeResourcePatchSmi  _gPcd_FixedAtBuild_PcdPcieDockBridgeResourcePatchSmi
//#define _PCD_SET_MODE_8_PcdPcieDockBridgeResourcePatchSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSmcExtSmiBitPosition  783U
#define _PCD_SIZE_PcdSmcExtSmiBitPosition 1
#define _PCD_GET_MODE_SIZE_PcdSmcExtSmiBitPosition  _PCD_SIZE_PcdSmcExtSmiBitPosition 
#define _PCD_VALUE_PcdSmcExtSmiBitPosition  0x01U
extern const  UINT8  _gPcd_FixedAtBuild_PcdSmcExtSmiBitPosition;
#define _PCD_GET_MODE_8_PcdSmcExtSmiBitPosition  _gPcd_FixedAtBuild_PcdSmcExtSmiBitPosition
//#define _PCD_SET_MODE_8_PcdSmcExtSmiBitPosition  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformFlavor  210U
#define _PCD_GET_MODE_8_PcdPlatformFlavor  LibPcdGet8(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_GET_MODE_SIZE_PcdPlatformFlavor  LibPcdGetSize(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_SET_MODE_8_PcdPlatformFlavor(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformFlavor(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformFlavor, (Value))

#define _PCD_TOKEN_PcdEcPresent  72U
#define _PCD_GET_MODE_BOOL_PcdEcPresent  LibPcdGetBool(_PCD_TOKEN_PcdEcPresent)
#define _PCD_GET_MODE_SIZE_PcdEcPresent  LibPcdGetSize(_PCD_TOKEN_PcdEcPresent)
#define _PCD_SET_MODE_BOOL_PcdEcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdEcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdEcPresent, (Value))

#define _PCD_TOKEN_PcdUsbcEcPdNegotiation  424U
#define _PCD_GET_MODE_BOOL_PcdUsbcEcPdNegotiation  LibPcdGetBool(_PCD_TOKEN_PcdUsbcEcPdNegotiation)
#define _PCD_GET_MODE_SIZE_PcdUsbcEcPdNegotiation  LibPcdGetSize(_PCD_TOKEN_PcdUsbcEcPdNegotiation)
#define _PCD_SET_MODE_BOOL_PcdUsbcEcPdNegotiation(Value)  LibPcdSetBool(_PCD_TOKEN_PcdUsbcEcPdNegotiation, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdUsbcEcPdNegotiation(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdUsbcEcPdNegotiation, (Value))

#define _PCD_TOKEN_PcdFingerPrintIrqGpio  74U
#define _PCD_GET_MODE_32_PcdFingerPrintIrqGpio  LibPcdGet32(_PCD_TOKEN_PcdFingerPrintIrqGpio)
#define _PCD_GET_MODE_SIZE_PcdFingerPrintIrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdFingerPrintIrqGpio)
#define _PCD_SET_MODE_32_PcdFingerPrintIrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdFingerPrintIrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdFingerPrintIrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFingerPrintIrqGpio, (Value))

#define _PCD_TOKEN_PcdBoardPmcPdEnable  31U
#define _PCD_GET_MODE_BOOL_PcdBoardPmcPdEnable  LibPcdGetBool(_PCD_TOKEN_PcdBoardPmcPdEnable)
#define _PCD_GET_MODE_SIZE_PcdBoardPmcPdEnable  LibPcdGetSize(_PCD_TOKEN_PcdBoardPmcPdEnable)
#define _PCD_SET_MODE_BOOL_PcdBoardPmcPdEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdBoardPmcPdEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdBoardPmcPdEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdBoardPmcPdEnable, (Value))

#define _PCD_TOKEN_PcdS3Enable  837U
#define _PCD_SIZE_PcdS3Enable 1
#define _PCD_GET_MODE_SIZE_PcdS3Enable  _PCD_SIZE_PcdS3Enable 
#define _PCD_VALUE_PcdS3Enable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdS3Enable;
#define _PCD_GET_MODE_BOOL_PcdS3Enable  _gPcd_FixedAtBuild_PcdS3Enable
//#define _PCD_SET_MODE_BOOL_PcdS3Enable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEmbeddedEnable  819U
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable  _PCD_SIZE_PcdEmbeddedEnable 
#define _PCD_VALUE_PcdEmbeddedEnable  0x0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdGpioTier2WakeEnable  402U
#define _PCD_GET_MODE_BOOL_PcdGpioTier2WakeEnable  LibPcdGetBool(_PCD_TOKEN_PcdGpioTier2WakeEnable)
#define _PCD_GET_MODE_SIZE_PcdGpioTier2WakeEnable  LibPcdGetSize(_PCD_TOKEN_PcdGpioTier2WakeEnable)
#define _PCD_SET_MODE_BOOL_PcdGpioTier2WakeEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdGpioTier2WakeEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdGpioTier2WakeEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdGpioTier2WakeEnable, (Value))

#define _PCD_TOKEN_PcdCapsuleEnable  763U
#define _PCD_SIZE_PcdCapsuleEnable 1
#define _PCD_GET_MODE_SIZE_PcdCapsuleEnable  _PCD_SIZE_PcdCapsuleEnable 
#define _PCD_VALUE_PcdCapsuleEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdCapsuleEnable;
#define _PCD_GET_MODE_BOOL_PcdCapsuleEnable  _gPcd_FixedAtBuild_PcdCapsuleEnable
//#define _PCD_SET_MODE_BOOL_PcdCapsuleEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdDisablePbtnSmi  817U
#define _PCD_SIZE_PcdDisablePbtnSmi 1
#define _PCD_GET_MODE_SIZE_PcdDisablePbtnSmi  _PCD_SIZE_PcdDisablePbtnSmi 
#define _PCD_VALUE_PcdDisablePbtnSmi  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdDisablePbtnSmi;
#define _PCD_GET_MODE_BOOL_PcdDisablePbtnSmi  _gPcd_FixedAtBuild_PcdDisablePbtnSmi
//#define _PCD_SET_MODE_BOOL_PcdDisablePbtnSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
InitializePlatformSmm (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
