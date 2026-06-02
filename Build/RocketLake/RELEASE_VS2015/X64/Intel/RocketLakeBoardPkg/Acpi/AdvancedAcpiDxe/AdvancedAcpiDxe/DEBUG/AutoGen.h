/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_C3E69EB2_0429_4BD6_AE4A_8CA02FBACC2E
#define _AUTOGENH_C3E69EB2_0429_4BD6_AE4A_8CA02FBACC2E

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xC3E69EB2, 0x0429, 0x4BD6, {0xAE, 0x4A, 0x8C, 0xA0, 0x2F, 0xBA, 0xCC, 0x2E}}

// Guids
extern EFI_GUID gEfiAcpiTableStorageGuid;
extern EFI_GUID gRcAcpiTableStorageGuid;
extern EFI_GUID gOcAcpiTableStorageGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gEfiFileInfoGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gS3MemoryVariableGuid;
extern EFI_GUID gTcssHobGuid;
extern EFI_GUID gAmiAslDsdtFileGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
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
extern EFI_GUID gEfiAcpi20TableGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gEfiDxeServicesTableGuid;
extern EFI_GUID gHdaExternalNhltTableGuid;

// Protocols
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiPciRootBridgeIoProtocolGuid;
extern EFI_GUID gEfiMpServiceProtocolGuid;
extern EFI_GUID gEfiPciIoProtocolGuid;
extern EFI_GUID gIgdOpRegionProtocolGuid;
extern EFI_GUID gPchSerialIoUartDebugInfoProtocolGuid;
extern EFI_GUID gEfiCpuIo2ProtocolGuid;
extern EFI_GUID gEfiSimpleFileSystemProtocolGuid;
extern EFI_GUID gPlatformNvsAreaProtocolGuid;
extern EFI_GUID gEdkiiVariableLockProtocolGuid;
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
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiLoadFileProtocolGuid;
extern EFI_GUID gEfiLoadFile2ProtocolGuid;
extern EFI_GUID gEfiAcpiSdtProtocolGuid;
extern EFI_GUID gEfiS3SaveStateProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdPciExpressBaseAddress  684U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiBaseAddress  798U
#define _PCD_SIZE_PcdAcpiBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdAcpiBaseAddress  _PCD_SIZE_PcdAcpiBaseAddress 
#define _PCD_VALUE_PcdAcpiBaseAddress  0x1800U
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiBaseAddress;
#define _PCD_GET_MODE_16_PcdAcpiBaseAddress  _gPcd_FixedAtBuild_PcdAcpiBaseAddress
//#define _PCD_SET_MODE_16_PcdAcpiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdS3AcpiReservedMemorySize  779U
#define _PCD_SIZE_PcdS3AcpiReservedMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdS3AcpiReservedMemorySize  _PCD_SIZE_PcdS3AcpiReservedMemorySize 
#define _PCD_VALUE_PcdS3AcpiReservedMemorySize  0x400000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdS3AcpiReservedMemorySize;
#define _PCD_GET_MODE_32_PcdS3AcpiReservedMemorySize  _gPcd_FixedAtBuild_PcdS3AcpiReservedMemorySize
//#define _PCD_SET_MODE_32_PcdS3AcpiReservedMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdITbtEnable  826U
#define _PCD_SIZE_PcdITbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdITbtEnable  _PCD_SIZE_PcdITbtEnable 
#define _PCD_VALUE_PcdITbtEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdITbtEnable;
#define _PCD_GET_MODE_BOOL_PcdITbtEnable  _gPcd_FixedAtBuild_PcdITbtEnable
//#define _PCD_SET_MODE_BOOL_PcdITbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength  2097153U
#define _PCD_TOKEN_PcdPciExpressRegionLength  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength
#define _PCD_GET_MODE_32_PcdPciExpressRegionLength  LibPcdGetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_GET_MODE_SIZE_PcdPciExpressRegionLength LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_SET_MODE_32_PcdPciExpressRegionLength(Value)  LibPcdSetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_SET_MODE_32_S_PcdPciExpressRegionLength(Value)  LibPcdSetEx32S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))

#define _PCD_TOKEN_PcdRealBattery1Control  218U
#define _PCD_GET_MODE_8_PcdRealBattery1Control  LibPcdGet8(_PCD_TOKEN_PcdRealBattery1Control)
#define _PCD_GET_MODE_SIZE_PcdRealBattery1Control  LibPcdGetSize(_PCD_TOKEN_PcdRealBattery1Control)
#define _PCD_SET_MODE_8_PcdRealBattery1Control(Value)  LibPcdSet8(_PCD_TOKEN_PcdRealBattery1Control, (Value))
#define _PCD_SET_MODE_8_S_PcdRealBattery1Control(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRealBattery1Control, (Value))

#define _PCD_TOKEN_PcdRealBattery2Control  219U
#define _PCD_GET_MODE_8_PcdRealBattery2Control  LibPcdGet8(_PCD_TOKEN_PcdRealBattery2Control)
#define _PCD_GET_MODE_SIZE_PcdRealBattery2Control  LibPcdGetSize(_PCD_TOKEN_PcdRealBattery2Control)
#define _PCD_SET_MODE_8_PcdRealBattery2Control(Value)  LibPcdSet8(_PCD_TOKEN_PcdRealBattery2Control, (Value))
#define _PCD_SET_MODE_8_S_PcdRealBattery2Control(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRealBattery2Control, (Value))

#define _PCD_TOKEN_PcdMipiCamSensor  92U
#define _PCD_GET_MODE_BOOL_PcdMipiCamSensor  LibPcdGetBool(_PCD_TOKEN_PcdMipiCamSensor)
#define _PCD_GET_MODE_SIZE_PcdMipiCamSensor  LibPcdGetSize(_PCD_TOKEN_PcdMipiCamSensor)
#define _PCD_SET_MODE_BOOL_PcdMipiCamSensor(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMipiCamSensor, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMipiCamSensor(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMipiCamSensor, (Value))

#define _PCD_TOKEN_PcdNCT6776FCOM  127U
#define _PCD_GET_MODE_BOOL_PcdNCT6776FCOM  LibPcdGetBool(_PCD_TOKEN_PcdNCT6776FCOM)
#define _PCD_GET_MODE_SIZE_PcdNCT6776FCOM  LibPcdGetSize(_PCD_TOKEN_PcdNCT6776FCOM)
#define _PCD_SET_MODE_BOOL_PcdNCT6776FCOM(Value)  LibPcdSetBool(_PCD_TOKEN_PcdNCT6776FCOM, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdNCT6776FCOM(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdNCT6776FCOM, (Value))

#define _PCD_TOKEN_PcdNCT6776FSIO  129U
#define _PCD_GET_MODE_BOOL_PcdNCT6776FSIO  LibPcdGetBool(_PCD_TOKEN_PcdNCT6776FSIO)
#define _PCD_GET_MODE_SIZE_PcdNCT6776FSIO  LibPcdGetSize(_PCD_TOKEN_PcdNCT6776FSIO)
#define _PCD_SET_MODE_BOOL_PcdNCT6776FSIO(Value)  LibPcdSetBool(_PCD_TOKEN_PcdNCT6776FSIO, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdNCT6776FSIO(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdNCT6776FSIO, (Value))

#define _PCD_TOKEN_PcdNCT6776FHWMON  128U
#define _PCD_GET_MODE_BOOL_PcdNCT6776FHWMON  LibPcdGetBool(_PCD_TOKEN_PcdNCT6776FHWMON)
#define _PCD_GET_MODE_SIZE_PcdNCT6776FHWMON  LibPcdGetSize(_PCD_TOKEN_PcdNCT6776FHWMON)
#define _PCD_SET_MODE_BOOL_PcdNCT6776FHWMON(Value)  LibPcdSetBool(_PCD_TOKEN_PcdNCT6776FHWMON, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdNCT6776FHWMON(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdNCT6776FHWMON, (Value))

#define _PCD_TOKEN_PcdH8S2113SIO  82U
#define _PCD_GET_MODE_BOOL_PcdH8S2113SIO  LibPcdGetBool(_PCD_TOKEN_PcdH8S2113SIO)
#define _PCD_GET_MODE_SIZE_PcdH8S2113SIO  LibPcdGetSize(_PCD_TOKEN_PcdH8S2113SIO)
#define _PCD_SET_MODE_BOOL_PcdH8S2113SIO(Value)  LibPcdSetBool(_PCD_TOKEN_PcdH8S2113SIO, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdH8S2113SIO(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdH8S2113SIO, (Value))

#define _PCD_TOKEN_PcdRGBCameraAdr  410U
#define _PCD_GET_MODE_8_PcdRGBCameraAdr  LibPcdGet8(_PCD_TOKEN_PcdRGBCameraAdr)
#define _PCD_GET_MODE_SIZE_PcdRGBCameraAdr  LibPcdGetSize(_PCD_TOKEN_PcdRGBCameraAdr)
#define _PCD_SET_MODE_8_PcdRGBCameraAdr(Value)  LibPcdSet8(_PCD_TOKEN_PcdRGBCameraAdr, (Value))
#define _PCD_SET_MODE_8_S_PcdRGBCameraAdr(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRGBCameraAdr, (Value))

#define _PCD_TOKEN_PcdDepthCameraAdr  396U
#define _PCD_GET_MODE_8_PcdDepthCameraAdr  LibPcdGet8(_PCD_TOKEN_PcdDepthCameraAdr)
#define _PCD_GET_MODE_SIZE_PcdDepthCameraAdr  LibPcdGetSize(_PCD_TOKEN_PcdDepthCameraAdr)
#define _PCD_SET_MODE_8_PcdDepthCameraAdr(Value)  LibPcdSet8(_PCD_TOKEN_PcdDepthCameraAdr, (Value))
#define _PCD_SET_MODE_8_S_PcdDepthCameraAdr(Value)  LibPcdSet8S(_PCD_TOKEN_PcdDepthCameraAdr, (Value))

#define _PCD_TOKEN_PcdSmcRuntimeSciPin  235U
#define _PCD_GET_MODE_32_PcdSmcRuntimeSciPin  LibPcdGet32(_PCD_TOKEN_PcdSmcRuntimeSciPin)
#define _PCD_GET_MODE_SIZE_PcdSmcRuntimeSciPin  LibPcdGetSize(_PCD_TOKEN_PcdSmcRuntimeSciPin)
#define _PCD_SET_MODE_32_PcdSmcRuntimeSciPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdSmcRuntimeSciPin, (Value))
#define _PCD_SET_MODE_32_S_PcdSmcRuntimeSciPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdSmcRuntimeSciPin, (Value))

#define _PCD_TOKEN_PcdConvertableDockSupport  47U
#define _PCD_GET_MODE_BOOL_PcdConvertableDockSupport  LibPcdGetBool(_PCD_TOKEN_PcdConvertableDockSupport)
#define _PCD_GET_MODE_SIZE_PcdConvertableDockSupport  LibPcdGetSize(_PCD_TOKEN_PcdConvertableDockSupport)
#define _PCD_SET_MODE_BOOL_PcdConvertableDockSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdConvertableDockSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdConvertableDockSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdConvertableDockSupport, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF3Support  63U
#define _PCD_GET_MODE_8_PcdEcHotKeyF3Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF3Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF3Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF3Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF3Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF3Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF3Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF3Support, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF4Support  64U
#define _PCD_GET_MODE_8_PcdEcHotKeyF4Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF4Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF4Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF4Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF4Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF4Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF4Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF4Support, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF5Support  65U
#define _PCD_GET_MODE_8_PcdEcHotKeyF5Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF5Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF5Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF5Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF5Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF5Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF5Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF5Support, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF6Support  66U
#define _PCD_GET_MODE_8_PcdEcHotKeyF6Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF6Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF6Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF6Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF6Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF6Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF6Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF6Support, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF7Support  67U
#define _PCD_GET_MODE_8_PcdEcHotKeyF7Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF7Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF7Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF7Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF7Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF7Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF7Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF7Support, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF8Support  68U
#define _PCD_GET_MODE_8_PcdEcHotKeyF8Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF8Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF8Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF8Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF8Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF8Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF8Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF8Support, (Value))

#define _PCD_TOKEN_PcdVirtualButtonVolumeUpSupport  278U
#define _PCD_GET_MODE_BOOL_PcdVirtualButtonVolumeUpSupport  LibPcdGetBool(_PCD_TOKEN_PcdVirtualButtonVolumeUpSupport)
#define _PCD_GET_MODE_SIZE_PcdVirtualButtonVolumeUpSupport  LibPcdGetSize(_PCD_TOKEN_PcdVirtualButtonVolumeUpSupport)
#define _PCD_SET_MODE_BOOL_PcdVirtualButtonVolumeUpSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdVirtualButtonVolumeUpSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdVirtualButtonVolumeUpSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdVirtualButtonVolumeUpSupport, (Value))

#define _PCD_TOKEN_PcdVirtualButtonVolumeDownSupport  277U
#define _PCD_GET_MODE_BOOL_PcdVirtualButtonVolumeDownSupport  LibPcdGetBool(_PCD_TOKEN_PcdVirtualButtonVolumeDownSupport)
#define _PCD_GET_MODE_SIZE_PcdVirtualButtonVolumeDownSupport  LibPcdGetSize(_PCD_TOKEN_PcdVirtualButtonVolumeDownSupport)
#define _PCD_SET_MODE_BOOL_PcdVirtualButtonVolumeDownSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdVirtualButtonVolumeDownSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdVirtualButtonVolumeDownSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdVirtualButtonVolumeDownSupport, (Value))

#define _PCD_TOKEN_PcdVirtualButtonHomeButtonSupport  275U
#define _PCD_GET_MODE_BOOL_PcdVirtualButtonHomeButtonSupport  LibPcdGetBool(_PCD_TOKEN_PcdVirtualButtonHomeButtonSupport)
#define _PCD_GET_MODE_SIZE_PcdVirtualButtonHomeButtonSupport  LibPcdGetSize(_PCD_TOKEN_PcdVirtualButtonHomeButtonSupport)
#define _PCD_SET_MODE_BOOL_PcdVirtualButtonHomeButtonSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdVirtualButtonHomeButtonSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdVirtualButtonHomeButtonSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdVirtualButtonHomeButtonSupport, (Value))

#define _PCD_TOKEN_PcdVirtualButtonRotationLockSupport  276U
#define _PCD_GET_MODE_BOOL_PcdVirtualButtonRotationLockSupport  LibPcdGetBool(_PCD_TOKEN_PcdVirtualButtonRotationLockSupport)
#define _PCD_GET_MODE_SIZE_PcdVirtualButtonRotationLockSupport  LibPcdGetSize(_PCD_TOKEN_PcdVirtualButtonRotationLockSupport)
#define _PCD_SET_MODE_BOOL_PcdVirtualButtonRotationLockSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdVirtualButtonRotationLockSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdVirtualButtonRotationLockSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdVirtualButtonRotationLockSupport, (Value))

#define _PCD_TOKEN_PcdSlateModeSwitchSupport  233U
#define _PCD_GET_MODE_BOOL_PcdSlateModeSwitchSupport  LibPcdGetBool(_PCD_TOKEN_PcdSlateModeSwitchSupport)
#define _PCD_GET_MODE_SIZE_PcdSlateModeSwitchSupport  LibPcdGetSize(_PCD_TOKEN_PcdSlateModeSwitchSupport)
#define _PCD_SET_MODE_BOOL_PcdSlateModeSwitchSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSlateModeSwitchSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSlateModeSwitchSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSlateModeSwitchSupport, (Value))

#define _PCD_TOKEN_PcdAcDcAutoSwitchSupport  13U
#define _PCD_GET_MODE_BOOL_PcdAcDcAutoSwitchSupport  LibPcdGetBool(_PCD_TOKEN_PcdAcDcAutoSwitchSupport)
#define _PCD_GET_MODE_SIZE_PcdAcDcAutoSwitchSupport  LibPcdGetSize(_PCD_TOKEN_PcdAcDcAutoSwitchSupport)
#define _PCD_SET_MODE_BOOL_PcdAcDcAutoSwitchSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdAcDcAutoSwitchSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAcDcAutoSwitchSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdAcDcAutoSwitchSupport, (Value))

#define _PCD_TOKEN_PcdPmPowerButtonGpioPin  213U
#define _PCD_GET_MODE_32_PcdPmPowerButtonGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPmPowerButtonGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPmPowerButtonGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPmPowerButtonGpioPin)
#define _PCD_SET_MODE_32_PcdPmPowerButtonGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPmPowerButtonGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPmPowerButtonGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPmPowerButtonGpioPin, (Value))

#define _PCD_TOKEN_PcdAcpiEnableAllButtonSupport  14U
#define _PCD_GET_MODE_BOOL_PcdAcpiEnableAllButtonSupport  LibPcdGetBool(_PCD_TOKEN_PcdAcpiEnableAllButtonSupport)
#define _PCD_GET_MODE_SIZE_PcdAcpiEnableAllButtonSupport  LibPcdGetSize(_PCD_TOKEN_PcdAcpiEnableAllButtonSupport)
#define _PCD_SET_MODE_BOOL_PcdAcpiEnableAllButtonSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdAcpiEnableAllButtonSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAcpiEnableAllButtonSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdAcpiEnableAllButtonSupport, (Value))

#define _PCD_TOKEN_PcdAcpiHidDriverButtonSupport  15U
#define _PCD_GET_MODE_BOOL_PcdAcpiHidDriverButtonSupport  LibPcdGetBool(_PCD_TOKEN_PcdAcpiHidDriverButtonSupport)
#define _PCD_GET_MODE_SIZE_PcdAcpiHidDriverButtonSupport  LibPcdGetSize(_PCD_TOKEN_PcdAcpiHidDriverButtonSupport)
#define _PCD_SET_MODE_BOOL_PcdAcpiHidDriverButtonSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdAcpiHidDriverButtonSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAcpiHidDriverButtonSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdAcpiHidDriverButtonSupport, (Value))

#define _PCD_TOKEN_PcdTsOnDimmTemperature  417U
#define _PCD_GET_MODE_BOOL_PcdTsOnDimmTemperature  LibPcdGetBool(_PCD_TOKEN_PcdTsOnDimmTemperature)
#define _PCD_GET_MODE_SIZE_PcdTsOnDimmTemperature  LibPcdGetSize(_PCD_TOKEN_PcdTsOnDimmTemperature)
#define _PCD_SET_MODE_BOOL_PcdTsOnDimmTemperature(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTsOnDimmTemperature, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTsOnDimmTemperature(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTsOnDimmTemperature, (Value))

#define _PCD_TOKEN_PcdBatteryPresent  16U
#define _PCD_GET_MODE_8_PcdBatteryPresent  LibPcdGet8(_PCD_TOKEN_PcdBatteryPresent)
#define _PCD_GET_MODE_SIZE_PcdBatteryPresent  LibPcdGetSize(_PCD_TOKEN_PcdBatteryPresent)
#define _PCD_SET_MODE_8_PcdBatteryPresent(Value)  LibPcdSet8(_PCD_TOKEN_PcdBatteryPresent, (Value))
#define _PCD_SET_MODE_8_S_PcdBatteryPresent(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBatteryPresent, (Value))

#define _PCD_TOKEN_PcdCpuFanPwmPortSelect  48U
#define _PCD_GET_MODE_8_PcdCpuFanPwmPortSelect  LibPcdGet8(_PCD_TOKEN_PcdCpuFanPwmPortSelect)
#define _PCD_GET_MODE_SIZE_PcdCpuFanPwmPortSelect  LibPcdGetSize(_PCD_TOKEN_PcdCpuFanPwmPortSelect)
#define _PCD_SET_MODE_8_PcdCpuFanPwmPortSelect(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuFanPwmPortSelect, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuFanPwmPortSelect(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuFanPwmPortSelect, (Value))

#define _PCD_TOKEN_PcdAcpiDefaultOemTableId  295U
#define _PCD_GET_MODE_64_PcdAcpiDefaultOemTableId  LibPcdGet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemTableId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_SET_MODE_64_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))
#define _PCD_SET_MODE_64_S_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64S(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))

#define _PCD_TOKEN_PcdAcpiDefaultOemRevision  427U
#define _PCD_GET_MODE_32_PcdAcpiDefaultOemRevision  LibPcdGet32(_PCD_TOKEN_PcdAcpiDefaultOemRevision)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemRevision  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemRevision)
#define _PCD_SET_MODE_32_PcdAcpiDefaultOemRevision(Value)  LibPcdSet32(_PCD_TOKEN_PcdAcpiDefaultOemRevision, (Value))
#define _PCD_SET_MODE_32_S_PcdAcpiDefaultOemRevision(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAcpiDefaultOemRevision, (Value))

#define _PCD_TOKEN_PcdAcpiDefaultCreatorId  425U
#define _PCD_GET_MODE_32_PcdAcpiDefaultCreatorId  LibPcdGet32(_PCD_TOKEN_PcdAcpiDefaultCreatorId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultCreatorId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultCreatorId)
#define _PCD_SET_MODE_32_PcdAcpiDefaultCreatorId(Value)  LibPcdSet32(_PCD_TOKEN_PcdAcpiDefaultCreatorId, (Value))
#define _PCD_SET_MODE_32_S_PcdAcpiDefaultCreatorId(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAcpiDefaultCreatorId, (Value))

#define _PCD_TOKEN_PcdAcpiDefaultCreatorRevision  598U
#define _PCD_SIZE_PcdAcpiDefaultCreatorRevision 4
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultCreatorRevision  _PCD_SIZE_PcdAcpiDefaultCreatorRevision 
#define _PCD_VALUE_PcdAcpiDefaultCreatorRevision  0x01000013U
extern const  UINT32  _gPcd_FixedAtBuild_PcdAcpiDefaultCreatorRevision;
#define _PCD_GET_MODE_32_PcdAcpiDefaultCreatorRevision  _gPcd_FixedAtBuild_PcdAcpiDefaultCreatorRevision
//#define _PCD_SET_MODE_32_PcdAcpiDefaultCreatorRevision  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiDefaultOemId  426U
#define _PCD_GET_MODE_PTR_PcdAcpiDefaultOemId  LibPcdGetPtr(_PCD_TOKEN_PcdAcpiDefaultOemId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemId)
#define _PCD_SET_MODE_PTR_PcdAcpiDefaultOemId(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdAcpiDefaultOemId, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdAcpiDefaultOemId(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdAcpiDefaultOemId, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdXhciAcpiTableSignature  293U
#define _PCD_GET_MODE_64_PcdXhciAcpiTableSignature  LibPcdGet64(_PCD_TOKEN_PcdXhciAcpiTableSignature)
#define _PCD_GET_MODE_SIZE_PcdXhciAcpiTableSignature  LibPcdGetSize(_PCD_TOKEN_PcdXhciAcpiTableSignature)
#define _PCD_SET_MODE_64_PcdXhciAcpiTableSignature(Value)  LibPcdSet64(_PCD_TOKEN_PcdXhciAcpiTableSignature, (Value))
#define _PCD_SET_MODE_64_S_PcdXhciAcpiTableSignature(Value)  LibPcdSet64S(_PCD_TOKEN_PcdXhciAcpiTableSignature, (Value))

#define _PCD_TOKEN_PcdPreferredPmProfile  214U
#define _PCD_GET_MODE_8_PcdPreferredPmProfile  LibPcdGet8(_PCD_TOKEN_PcdPreferredPmProfile)
#define _PCD_GET_MODE_SIZE_PcdPreferredPmProfile  LibPcdGetSize(_PCD_TOKEN_PcdPreferredPmProfile)
#define _PCD_SET_MODE_8_PcdPreferredPmProfile(Value)  LibPcdSet8(_PCD_TOKEN_PcdPreferredPmProfile, (Value))
#define _PCD_SET_MODE_8_S_PcdPreferredPmProfile(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPreferredPmProfile, (Value))

#define _PCD_TOKEN_PcdSpecificIoExpanderBus  416U
#define _PCD_GET_MODE_8_PcdSpecificIoExpanderBus  LibPcdGet8(_PCD_TOKEN_PcdSpecificIoExpanderBus)
#define _PCD_GET_MODE_SIZE_PcdSpecificIoExpanderBus  LibPcdGetSize(_PCD_TOKEN_PcdSpecificIoExpanderBus)
#define _PCD_SET_MODE_8_PcdSpecificIoExpanderBus(Value)  LibPcdSet8(_PCD_TOKEN_PcdSpecificIoExpanderBus, (Value))
#define _PCD_SET_MODE_8_S_PcdSpecificIoExpanderBus(Value)  LibPcdSet8S(_PCD_TOKEN_PcdSpecificIoExpanderBus, (Value))

#define _PCD_TOKEN_PcdFingerPrintSleepGpio  75U
#define _PCD_GET_MODE_32_PcdFingerPrintSleepGpio  LibPcdGet32(_PCD_TOKEN_PcdFingerPrintSleepGpio)
#define _PCD_GET_MODE_SIZE_PcdFingerPrintSleepGpio  LibPcdGetSize(_PCD_TOKEN_PcdFingerPrintSleepGpio)
#define _PCD_SET_MODE_32_PcdFingerPrintSleepGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdFingerPrintSleepGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdFingerPrintSleepGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFingerPrintSleepGpio, (Value))

#define _PCD_TOKEN_PcdFingerPrintIrqGpio  74U
#define _PCD_GET_MODE_32_PcdFingerPrintIrqGpio  LibPcdGet32(_PCD_TOKEN_PcdFingerPrintIrqGpio)
#define _PCD_GET_MODE_SIZE_PcdFingerPrintIrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdFingerPrintIrqGpio)
#define _PCD_SET_MODE_32_PcdFingerPrintIrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdFingerPrintIrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdFingerPrintIrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFingerPrintIrqGpio, (Value))

#define _PCD_TOKEN_PcdWwanModemBaseBandResetGpio  288U
#define _PCD_GET_MODE_32_PcdWwanModemBaseBandResetGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanModemBaseBandResetGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanModemBaseBandResetGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanModemBaseBandResetGpio)
#define _PCD_SET_MODE_32_PcdWwanModemBaseBandResetGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanModemBaseBandResetGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanModemBaseBandResetGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanModemBaseBandResetGpio, (Value))

#define _PCD_TOKEN_PcdBtRfKillGpio  40U
#define _PCD_GET_MODE_32_PcdBtRfKillGpio  LibPcdGet32(_PCD_TOKEN_PcdBtRfKillGpio)
#define _PCD_GET_MODE_SIZE_PcdBtRfKillGpio  LibPcdGetSize(_PCD_TOKEN_PcdBtRfKillGpio)
#define _PCD_SET_MODE_32_PcdBtRfKillGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdBtRfKillGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdBtRfKillGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBtRfKillGpio, (Value))

#define _PCD_TOKEN_PcdBtIrqGpio  39U
#define _PCD_GET_MODE_32_PcdBtIrqGpio  LibPcdGet32(_PCD_TOKEN_PcdBtIrqGpio)
#define _PCD_GET_MODE_SIZE_PcdBtIrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdBtIrqGpio)
#define _PCD_SET_MODE_32_PcdBtIrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdBtIrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdBtIrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBtIrqGpio, (Value))

#define _PCD_TOKEN_PcdTouchpadIrqGpio  240U
#define _PCD_GET_MODE_32_PcdTouchpadIrqGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpadIrqGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpadIrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpadIrqGpio)
#define _PCD_SET_MODE_32_PcdTouchpadIrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpadIrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpadIrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpadIrqGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanelIrqGpio  248U
#define _PCD_GET_MODE_32_PcdTouchpanelIrqGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanelIrqGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelIrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelIrqGpio)
#define _PCD_SET_MODE_32_PcdTouchpanelIrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanelIrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanelIrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanelIrqGpio, (Value))

#define _PCD_TOKEN_PcdEcLowPowerExitGpio  69U
#define _PCD_GET_MODE_32_PcdEcLowPowerExitGpio  LibPcdGet32(_PCD_TOKEN_PcdEcLowPowerExitGpio)
#define _PCD_GET_MODE_SIZE_PcdEcLowPowerExitGpio  LibPcdGetSize(_PCD_TOKEN_PcdEcLowPowerExitGpio)
#define _PCD_SET_MODE_32_PcdEcLowPowerExitGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdEcLowPowerExitGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdEcLowPowerExitGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdEcLowPowerExitGpio, (Value))

#define _PCD_TOKEN_PcdEcSmiGpio  73U
#define _PCD_GET_MODE_32_PcdEcSmiGpio  LibPcdGet32(_PCD_TOKEN_PcdEcSmiGpio)
#define _PCD_GET_MODE_SIZE_PcdEcSmiGpio  LibPcdGetSize(_PCD_TOKEN_PcdEcSmiGpio)
#define _PCD_SET_MODE_32_PcdEcSmiGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdEcSmiGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdEcSmiGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdEcSmiGpio, (Value))

#define _PCD_TOKEN_PcdUsbTypeCSupport  274U
#define _PCD_GET_MODE_BOOL_PcdUsbTypeCSupport  LibPcdGetBool(_PCD_TOKEN_PcdUsbTypeCSupport)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCSupport  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCSupport)
#define _PCD_SET_MODE_BOOL_PcdUsbTypeCSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdUsbTypeCSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdUsbTypeCSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdUsbTypeCSupport, (Value))

#define _PCD_TOKEN_PcdUsbTypeCEcLess  265U
#define _PCD_GET_MODE_8_PcdUsbTypeCEcLess  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCEcLess)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCEcLess  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCEcLess)
#define _PCD_SET_MODE_8_PcdUsbTypeCEcLess(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCEcLess, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCEcLess(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCEcLess, (Value))

#define _PCD_TOKEN_PcdUsbCPsonOverrideN  262U
#define _PCD_GET_MODE_32_PcdUsbCPsonOverrideN  LibPcdGet32(_PCD_TOKEN_PcdUsbCPsonOverrideN)
#define _PCD_GET_MODE_SIZE_PcdUsbCPsonOverrideN  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPsonOverrideN)
#define _PCD_SET_MODE_32_PcdUsbCPsonOverrideN(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsbCPsonOverrideN, (Value))
#define _PCD_SET_MODE_32_S_PcdUsbCPsonOverrideN(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsbCPsonOverrideN, (Value))

#define _PCD_TOKEN_PcdUsbCPsonS0ixEntryReq  264U
#define _PCD_GET_MODE_32_PcdUsbCPsonS0ixEntryReq  LibPcdGet32(_PCD_TOKEN_PcdUsbCPsonS0ixEntryReq)
#define _PCD_GET_MODE_SIZE_PcdUsbCPsonS0ixEntryReq  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPsonS0ixEntryReq)
#define _PCD_SET_MODE_32_PcdUsbCPsonS0ixEntryReq(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsbCPsonS0ixEntryReq, (Value))
#define _PCD_SET_MODE_32_S_PcdUsbCPsonS0ixEntryReq(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsbCPsonS0ixEntryReq, (Value))

#define _PCD_TOKEN_PcdUsbCPsonS0ixEntryAck  263U
#define _PCD_GET_MODE_32_PcdUsbCPsonS0ixEntryAck  LibPcdGet32(_PCD_TOKEN_PcdUsbCPsonS0ixEntryAck)
#define _PCD_GET_MODE_SIZE_PcdUsbCPsonS0ixEntryAck  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPsonS0ixEntryAck)
#define _PCD_SET_MODE_32_PcdUsbCPsonS0ixEntryAck(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsbCPsonS0ixEntryAck, (Value))
#define _PCD_SET_MODE_32_S_PcdUsbCPsonS0ixEntryAck(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsbCPsonS0ixEntryAck, (Value))

#define _PCD_TOKEN_PcdBoardRtd3TableSignature  33U
#define _PCD_GET_MODE_64_PcdBoardRtd3TableSignature  LibPcdGet64(_PCD_TOKEN_PcdBoardRtd3TableSignature)
#define _PCD_GET_MODE_SIZE_PcdBoardRtd3TableSignature  LibPcdGetSize(_PCD_TOKEN_PcdBoardRtd3TableSignature)
#define _PCD_SET_MODE_64_PcdBoardRtd3TableSignature(Value)  LibPcdSet64(_PCD_TOKEN_PcdBoardRtd3TableSignature, (Value))
#define _PCD_SET_MODE_64_S_PcdBoardRtd3TableSignature(Value)  LibPcdSet64S(_PCD_TOKEN_PcdBoardRtd3TableSignature, (Value))

#define _PCD_TOKEN_PcdEnableVoltageMargining  398U
#define _PCD_GET_MODE_BOOL_PcdEnableVoltageMargining  LibPcdGetBool(_PCD_TOKEN_PcdEnableVoltageMargining)
#define _PCD_GET_MODE_SIZE_PcdEnableVoltageMargining  LibPcdGetSize(_PCD_TOKEN_PcdEnableVoltageMargining)
#define _PCD_SET_MODE_BOOL_PcdEnableVoltageMargining(Value)  LibPcdSetBool(_PCD_TOKEN_PcdEnableVoltageMargining, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdEnableVoltageMargining(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdEnableVoltageMargining, (Value))

#define _PCD_TOKEN_PcdPlatformGeneration  211U
#define _PCD_GET_MODE_8_PcdPlatformGeneration  LibPcdGet8(_PCD_TOKEN_PcdPlatformGeneration)
#define _PCD_GET_MODE_SIZE_PcdPlatformGeneration  LibPcdGetSize(_PCD_TOKEN_PcdPlatformGeneration)
#define _PCD_SET_MODE_8_PcdPlatformGeneration(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformGeneration, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformGeneration(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformGeneration, (Value))

#define _PCD_TOKEN_PcdBoardRev  32U
#define _PCD_GET_MODE_16_PcdBoardRev  LibPcdGet16(_PCD_TOKEN_PcdBoardRev)
#define _PCD_GET_MODE_SIZE_PcdBoardRev  LibPcdGetSize(_PCD_TOKEN_PcdBoardRev)
#define _PCD_SET_MODE_16_PcdBoardRev(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardRev, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardRev(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardRev, (Value))

#define _PCD_TOKEN_PcdBoardType  34U
#define _PCD_GET_MODE_8_PcdBoardType  LibPcdGet8(_PCD_TOKEN_PcdBoardType)
#define _PCD_GET_MODE_SIZE_PcdBoardType  LibPcdGetSize(_PCD_TOKEN_PcdBoardType)
#define _PCD_SET_MODE_8_PcdBoardType(Value)  LibPcdSet8(_PCD_TOKEN_PcdBoardType, (Value))
#define _PCD_SET_MODE_8_S_PcdBoardType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBoardType, (Value))

#define _PCD_TOKEN_PcdPlatformType  212U
#define _PCD_GET_MODE_8_PcdPlatformType  LibPcdGet8(_PCD_TOKEN_PcdPlatformType)
#define _PCD_GET_MODE_SIZE_PcdPlatformType  LibPcdGetSize(_PCD_TOKEN_PcdPlatformType)
#define _PCD_SET_MODE_8_PcdPlatformType(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformType, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformType, (Value))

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

#define _PCD_TOKEN_PcdBoardUcmcGpio1  35U
#define _PCD_GET_MODE_32_PcdBoardUcmcGpio1  LibPcdGet32(_PCD_TOKEN_PcdBoardUcmcGpio1)
#define _PCD_GET_MODE_SIZE_PcdBoardUcmcGpio1  LibPcdGetSize(_PCD_TOKEN_PcdBoardUcmcGpio1)
#define _PCD_SET_MODE_32_PcdBoardUcmcGpio1(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardUcmcGpio1, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardUcmcGpio1(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardUcmcGpio1, (Value))

#define _PCD_TOKEN_PcdBoardUcmcGpio2  36U
#define _PCD_GET_MODE_32_PcdBoardUcmcGpio2  LibPcdGet32(_PCD_TOKEN_PcdBoardUcmcGpio2)
#define _PCD_GET_MODE_SIZE_PcdBoardUcmcGpio2  LibPcdGetSize(_PCD_TOKEN_PcdBoardUcmcGpio2)
#define _PCD_SET_MODE_32_PcdBoardUcmcGpio2(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardUcmcGpio2, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardUcmcGpio2(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardUcmcGpio2, (Value))

#define _PCD_TOKEN_PcdBoardUcmcGpio3  37U
#define _PCD_GET_MODE_32_PcdBoardUcmcGpio3  LibPcdGet32(_PCD_TOKEN_PcdBoardUcmcGpio3)
#define _PCD_GET_MODE_SIZE_PcdBoardUcmcGpio3  LibPcdGetSize(_PCD_TOKEN_PcdBoardUcmcGpio3)
#define _PCD_SET_MODE_32_PcdBoardUcmcGpio3(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardUcmcGpio3, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardUcmcGpio3(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardUcmcGpio3, (Value))

#define _PCD_TOKEN_PcdBoardUcmcGpio4  38U
#define _PCD_GET_MODE_32_PcdBoardUcmcGpio4  LibPcdGet32(_PCD_TOKEN_PcdBoardUcmcGpio4)
#define _PCD_GET_MODE_SIZE_PcdBoardUcmcGpio4  LibPcdGetSize(_PCD_TOKEN_PcdBoardUcmcGpio4)
#define _PCD_SET_MODE_32_PcdBoardUcmcGpio4(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardUcmcGpio4, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardUcmcGpio4(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardUcmcGpio4, (Value))

#define _PCD_TOKEN_PcdHdaI2sCodecIrqGpio  84U
#define _PCD_GET_MODE_32_PcdHdaI2sCodecIrqGpio  LibPcdGet32(_PCD_TOKEN_PcdHdaI2sCodecIrqGpio)
#define _PCD_GET_MODE_SIZE_PcdHdaI2sCodecIrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdHdaI2sCodecIrqGpio)
#define _PCD_SET_MODE_32_PcdHdaI2sCodecIrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdHdaI2sCodecIrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdHdaI2sCodecIrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdHdaI2sCodecIrqGpio, (Value))

#define _PCD_TOKEN_PcdHdaI2sCodecI2cBusNumber  83U
#define _PCD_GET_MODE_8_PcdHdaI2sCodecI2cBusNumber  LibPcdGet8(_PCD_TOKEN_PcdHdaI2sCodecI2cBusNumber)
#define _PCD_GET_MODE_SIZE_PcdHdaI2sCodecI2cBusNumber  LibPcdGetSize(_PCD_TOKEN_PcdHdaI2sCodecI2cBusNumber)
#define _PCD_SET_MODE_8_PcdHdaI2sCodecI2cBusNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdHdaI2sCodecI2cBusNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdHdaI2sCodecI2cBusNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdHdaI2sCodecI2cBusNumber, (Value))

#define _PCD_TOKEN_PcdFrameworkCompatibilitySupport  618U
#define _PCD_SIZE_PcdFrameworkCompatibilitySupport 1
#define _PCD_GET_MODE_SIZE_PcdFrameworkCompatibilitySupport  _PCD_SIZE_PcdFrameworkCompatibilitySupport 
#define _PCD_VALUE_PcdFrameworkCompatibilitySupport  ((BOOLEAN)0U)
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFrameworkCompatibilitySupport;
#define _PCD_GET_MODE_BOOL_PcdFrameworkCompatibilitySupport  _gPcd_FixedAtBuild_PcdFrameworkCompatibilitySupport
//#define _PCD_SET_MODE_BOOL_PcdFrameworkCompatibilitySupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdWwanFullCardPowerOffGpio  286U
#define _PCD_GET_MODE_32_PcdWwanFullCardPowerOffGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanFullCardPowerOffGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio)
#define _PCD_SET_MODE_32_PcdWwanFullCardPowerOffGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanFullCardPowerOffGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio, (Value))

#define _PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity  287U
#define _PCD_GET_MODE_BOOL_PcdWwanFullCardPowerOffGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdWwanFullCardPowerOffGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdWwanFullCardPowerOffGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdWwanFullCardPowerOffGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity, (Value))

#define _PCD_TOKEN_PcdWwanBbrstGpio  284U
#define _PCD_GET_MODE_32_PcdWwanBbrstGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanBbrstGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanBbrstGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanBbrstGpio)
#define _PCD_SET_MODE_32_PcdWwanBbrstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanBbrstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanBbrstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanBbrstGpio, (Value))

#define _PCD_TOKEN_PcdWwanBbrstGpioPolarity  285U
#define _PCD_GET_MODE_BOOL_PcdWwanBbrstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdWwanBbrstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdWwanBbrstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdWwanBbrstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdWwanBbrstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdWwanBbrstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdWwanBbrstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdWwanBbrstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdWwanPerstGpio  289U
#define _PCD_GET_MODE_32_PcdWwanPerstGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanPerstGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanPerstGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanPerstGpio)
#define _PCD_SET_MODE_32_PcdWwanPerstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanPerstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanPerstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanPerstGpio, (Value))

#define _PCD_TOKEN_PcdWwanPerstGpioPolarity  290U
#define _PCD_GET_MODE_8_PcdWwanPerstGpioPolarity  LibPcdGet8(_PCD_TOKEN_PcdWwanPerstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdWwanPerstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdWwanPerstGpioPolarity)
#define _PCD_SET_MODE_8_PcdWwanPerstGpioPolarity(Value)  LibPcdSet8(_PCD_TOKEN_PcdWwanPerstGpioPolarity, (Value))
#define _PCD_SET_MODE_8_S_PcdWwanPerstGpioPolarity(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWwanPerstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdWwanWakeGpio  292U
#define _PCD_GET_MODE_32_PcdWwanWakeGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanWakeGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanWakeGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanWakeGpio)
#define _PCD_SET_MODE_32_PcdWwanWakeGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanWakeGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanWakeGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanWakeGpio, (Value))

#define _PCD_TOKEN_PcdPcieSlot1WakeGpioPin  184U
#define _PCD_GET_MODE_32_PcdPcieSlot1WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot1WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPcieSlot1WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot1WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot1WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot1WakeGpioPin, (Value))

#define _PCD_TOKEN_PcdPcieSlot1RootPort  183U
#define _PCD_GET_MODE_8_PcdPcieSlot1RootPort  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot1RootPort)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1RootPort)
#define _PCD_SET_MODE_8_PcdPcieSlot1RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot1RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot1RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot1RootPort, (Value))

#define _PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo  178U
#define _PCD_GET_MODE_32_PcdPcieSlot1HoldRstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1HoldRstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSlot1HoldRstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot1HoldRstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo, (Value))

#define _PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity  179U
#define _PCD_GET_MODE_BOOL_PcdPcieSlot1HoldRstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1HoldRstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSlot1HoldRstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSlot1HoldRstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo  181U
#define _PCD_GET_MODE_32_PcdPcieSlot1PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSlot1PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot1PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity  182U
#define _PCD_GET_MODE_BOOL_PcdPcieSlot1PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo  187U
#define _PCD_GET_MODE_32_PcdPcieSsd2PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSsd2PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSsd2PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPcieSsd2RstGpioNo  189U
#define _PCD_GET_MODE_32_PcdPcieSsd2RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSsd2RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2RstGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSsd2RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSsd2RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSsd2RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSsd2RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity  188U
#define _PCD_GET_MODE_BOOL_PcdPcieSsd2PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSsd2PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSsd2PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPcieSsd2RstGpioPolarity  190U
#define _PCD_GET_MODE_BOOL_PcdPcieSsd2RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSsd2RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSsd2RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioNo  133U
#define _PCD_GET_MODE_32_PcdPchPCIeSlot1PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot1PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPchPCIeSlot1PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchPCIeSlot1PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioPolarity  134U
#define _PCD_GET_MODE_BOOL_PcdPchPCIeSlot1PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot1PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchPCIeSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchPCIeSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot1RstGpioNo  135U
#define _PCD_GET_MODE_32_PcdPchPCIeSlot1RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot1RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioNo)
#define _PCD_SET_MODE_32_PcdPchPCIeSlot1RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchPCIeSlot1RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot1RstGpioPolarity  136U
#define _PCD_GET_MODE_BOOL_PcdPchPCIeSlot1RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot1RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchPCIeSlot1RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchPCIeSlot1RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioNo  137U
#define _PCD_GET_MODE_32_PcdPchPCIeSlot2PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot2PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPchPCIeSlot2PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchPCIeSlot2PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioPolarity  138U
#define _PCD_GET_MODE_BOOL_PcdPchPCIeSlot2PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot2PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchPCIeSlot2PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchPCIeSlot2PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot2RstGpioNo  139U
#define _PCD_GET_MODE_32_PcdPchPCIeSlot2RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot2RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioNo)
#define _PCD_SET_MODE_32_PcdPchPCIeSlot2RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchPCIeSlot2RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot2RstGpioPolarity  140U
#define _PCD_GET_MODE_BOOL_PcdPchPCIeSlot2RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot2RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchPCIeSlot2RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchPCIeSlot2RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPcieSlot2WakeGpioPin  186U
#define _PCD_GET_MODE_32_PcdPcieSlot2WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot2WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot2WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot2WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPcieSlot2WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot2WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot2WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot2WakeGpioPin, (Value))

#define _PCD_TOKEN_PcdPcieSlot2RootPort  185U
#define _PCD_GET_MODE_8_PcdPcieSlot2RootPort  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot2RootPort)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot2RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot2RootPort)
#define _PCD_SET_MODE_8_PcdPcieSlot2RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot2RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot2RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot2RootPort, (Value))

#define _PCD_TOKEN_PcdPchSsdPwrEnableGpioNo  155U
#define _PCD_GET_MODE_32_PcdPchSsdPwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchSsdPwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchSsdPwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchSsdPwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPchSsdPwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchSsdPwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchSsdPwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchSsdPwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPchSsdPwrEnableGpioPolarity  156U
#define _PCD_GET_MODE_BOOL_PcdPchSsdPwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchSsdPwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchSsdPwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchSsdPwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchSsdPwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchSsdPwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchSsdPwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchSsdPwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchSsdRstGpioNo  157U
#define _PCD_GET_MODE_32_PcdPchSsdRstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchSsdRstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchSsdRstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchSsdRstGpioNo)
#define _PCD_SET_MODE_32_PcdPchSsdRstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchSsdRstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchSsdRstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchSsdRstGpioNo, (Value))

#define _PCD_TOKEN_PcdPchSsdRstGpioPolarity  158U
#define _PCD_GET_MODE_BOOL_PcdPchSsdRstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchSsdRstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchSsdRstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchSsdRstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchSsdRstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchSsdRstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchSsdRstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchSsdRstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchSsd2PwrEnableGpioNo  151U
#define _PCD_GET_MODE_32_PcdPchSsd2PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchSsd2PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPchSsd2PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchSsd2PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPchSsd2PwrEnableGpioPolarity  152U
#define _PCD_GET_MODE_BOOL_PcdPchSsd2PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchSsd2PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchSsd2PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchSsd2PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchSsd2RstGpioNo  153U
#define _PCD_GET_MODE_32_PcdPchSsd2RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchSsd2RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchSsd2RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchSsd2RstGpioNo)
#define _PCD_SET_MODE_32_PcdPchSsd2RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchSsd2RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchSsd2RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchSsd2RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPchSsd2RstGpioPolarity  154U
#define _PCD_GET_MODE_BOOL_PcdPchSsd2RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchSsd2RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchSsd2RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchSsd2RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchSsd2RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchSsd2RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchSsd2RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchSsd2RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchSataPortPwrEnableGpioNo  141U
#define _PCD_GET_MODE_32_PcdPchSataPortPwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchSataPortPwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPchSataPortPwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchSataPortPwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPchSataPortPwrEnableGpioPolarity  142U
#define _PCD_GET_MODE_BOOL_PcdPchSataPortPwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchSataPortPwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchSataPortPwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchSataPortPwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo  192U
#define _PCD_GET_MODE_32_PcdPegSlot1PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot1PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot1PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity  193U
#define _PCD_GET_MODE_BOOL_PcdPegSlot1PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot1RstGpioNo  195U
#define _PCD_GET_MODE_32_PcdPegSlot1RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot1RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1RstGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot1RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot1RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot1RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot1RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot1RstGpioPolarity  196U
#define _PCD_GET_MODE_BOOL_PcdPegSlot1RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot1RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot1RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot1WakeGpioPin  197U
#define _PCD_GET_MODE_32_PcdPegSlot1WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPegSlot1WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPegSlot1WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot1WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot1WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot1WakeGpioPin, (Value))

#define _PCD_TOKEN_PcdPegSlot1RootPort  194U
#define _PCD_GET_MODE_8_PcdPegSlot1RootPort  LibPcdGet8(_PCD_TOKEN_PcdPegSlot1RootPort)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1RootPort)
#define _PCD_SET_MODE_8_PcdPegSlot1RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPegSlot1RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPegSlot1RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPegSlot1RootPort, (Value))

#define _PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo  198U
#define _PCD_GET_MODE_32_PcdPegSlot2PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot2PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot2PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity  199U
#define _PCD_GET_MODE_BOOL_PcdPegSlot2PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot2PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot2PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot2RstGpioNo  201U
#define _PCD_GET_MODE_32_PcdPegSlot2RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot2RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2RstGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot2RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot2RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot2RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot2RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot2RstGpioPolarity  202U
#define _PCD_GET_MODE_BOOL_PcdPegSlot2RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot2RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot2RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot2WakeGpioPin  203U
#define _PCD_GET_MODE_32_PcdPegSlot2WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPegSlot2WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPegSlot2WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot2WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot2WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot2WakeGpioPin, (Value))

#define _PCD_TOKEN_PcdPegSlot2RootPort  200U
#define _PCD_GET_MODE_8_PcdPegSlot2RootPort  LibPcdGet8(_PCD_TOKEN_PcdPegSlot2RootPort)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2RootPort)
#define _PCD_SET_MODE_8_PcdPegSlot2RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPegSlot2RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPegSlot2RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPegSlot2RootPort, (Value))

#define _PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo  204U
#define _PCD_GET_MODE_32_PcdPegSlot3PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot3PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot3PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity  205U
#define _PCD_GET_MODE_BOOL_PcdPegSlot3PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot3PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot3PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot3RstGpioNo  207U
#define _PCD_GET_MODE_32_PcdPegSlot3RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot3RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3RstGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot3RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot3RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot3RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot3RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot3RstGpioPolarity  208U
#define _PCD_GET_MODE_BOOL_PcdPegSlot3RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot3RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot3RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot3WakeGpioPin  209U
#define _PCD_GET_MODE_32_PcdPegSlot3WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPegSlot3WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPegSlot3WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot3WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot3WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot3WakeGpioPin, (Value))

#define _PCD_TOKEN_PcdPegSlot3RootPort  206U
#define _PCD_GET_MODE_8_PcdPegSlot3RootPort  LibPcdGet8(_PCD_TOKEN_PcdPegSlot3RootPort)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3RootPort)
#define _PCD_SET_MODE_8_PcdPegSlot3RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPegSlot3RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPegSlot3RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPegSlot3RootPort, (Value))

#define _PCD_TOKEN_PcdTouchpanelPwrEnableGpio  250U
#define _PCD_GET_MODE_32_PcdTouchpanelPwrEnableGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanelPwrEnableGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelPwrEnableGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelPwrEnableGpio)
#define _PCD_SET_MODE_32_PcdTouchpanelPwrEnableGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanelPwrEnableGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanelPwrEnableGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanelPwrEnableGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanelRstGpio  252U
#define _PCD_GET_MODE_32_PcdTouchpanelRstGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanelRstGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelRstGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelRstGpio)
#define _PCD_SET_MODE_32_PcdTouchpanelRstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanelRstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanelRstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanelRstGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanelPwrEnableGpioPolarity  251U
#define _PCD_GET_MODE_BOOL_PcdTouchpanelPwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanelPwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelPwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelPwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanelPwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanelPwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanelPwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanelPwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpanelRstGpioPolarity  253U
#define _PCD_GET_MODE_BOOL_PcdTouchpanelRstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanelRstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelRstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelRstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanelRstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanelRstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanelRstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanelRstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpadIrqGpioPolarity  241U
#define _PCD_GET_MODE_BOOL_PcdTouchpadIrqGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpadIrqGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpadIrqGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpadIrqGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpadIrqGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpadIrqGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpadIrqGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpadIrqGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpanelIrqGpioPolarity  249U
#define _PCD_GET_MODE_BOOL_PcdTouchpanelIrqGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanelIrqGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelIrqGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelIrqGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanelIrqGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanelIrqGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanelIrqGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanelIrqGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpanel1PwrEnableGpio  244U
#define _PCD_GET_MODE_32_PcdTouchpanel1PwrEnableGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1PwrEnableGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpio)
#define _PCD_SET_MODE_32_PcdTouchpanel1PwrEnableGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanel1PwrEnableGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanel1RstGpio  246U
#define _PCD_GET_MODE_32_PcdTouchpanel1RstGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanel1RstGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1RstGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1RstGpio)
#define _PCD_SET_MODE_32_PcdTouchpanel1RstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanel1RstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanel1RstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanel1RstGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanel1IrqGpio  242U
#define _PCD_GET_MODE_32_PcdTouchpanel1IrqGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanel1IrqGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1IrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1IrqGpio)
#define _PCD_SET_MODE_32_PcdTouchpanel1IrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanel1IrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanel1IrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanel1IrqGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanel1PwrEnableGpioPolarity  245U
#define _PCD_GET_MODE_BOOL_PcdTouchpanel1PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanel1PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanel1PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpanel1RstGpioPolarity  247U
#define _PCD_GET_MODE_BOOL_PcdTouchpanel1RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanel1RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanel1RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanel1RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanel1RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanel1RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpanel1IrqGpioPolarity  243U
#define _PCD_GET_MODE_BOOL_PcdTouchpanel1IrqGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanel1IrqGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1IrqGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1IrqGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanel1IrqGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanel1IrqGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanel1IrqGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanel1IrqGpioPolarity, (Value))

#define _PCD_TOKEN_PcdWlanWakeGpio  283U
#define _PCD_GET_MODE_32_PcdWlanWakeGpio  LibPcdGet32(_PCD_TOKEN_PcdWlanWakeGpio)
#define _PCD_GET_MODE_SIZE_PcdWlanWakeGpio  LibPcdGetSize(_PCD_TOKEN_PcdWlanWakeGpio)
#define _PCD_SET_MODE_32_PcdWlanWakeGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWlanWakeGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWlanWakeGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWlanWakeGpio, (Value))

#define _PCD_TOKEN_PcdWlanRootPortNumber  282U
#define _PCD_GET_MODE_8_PcdWlanRootPortNumber  LibPcdGet8(_PCD_TOKEN_PcdWlanRootPortNumber)
#define _PCD_GET_MODE_SIZE_PcdWlanRootPortNumber  LibPcdGetSize(_PCD_TOKEN_PcdWlanRootPortNumber)
#define _PCD_SET_MODE_8_PcdWlanRootPortNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdWlanRootPortNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdWlanRootPortNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWlanRootPortNumber, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardAcpiData  1342177306U
#define _PCD_TOKEN_PcdBoardAcpiData  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardAcpiData
#define _PCD_GET_MODE_PTR_PcdBoardAcpiData  LibPcdGetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardAcpiData)
#define _PCD_GET_MODE_SIZE_PcdBoardAcpiData LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardAcpiData)
#define _PCD_SET_MODE_PTR_PcdBoardAcpiData(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardAcpiData, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdBoardAcpiData(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardAcpiData, (SizeOfBuffer), (Buffer))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
  )

#define __PCD_PcdBoardAcpiData_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardAcpiData:0 \
  )

#define __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
  )
#define _PCD_TOKEN_EX_PcdPciExpressRegionLength(GuidPtr)   __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) ? __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) : __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  

#define __PCD_PcdBoardAcpiData_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gBoardModuleTokenSpaceGuid) ? _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardAcpiData:0 \
  )
#define _PCD_TOKEN_EX_PcdBoardAcpiData(GuidPtr)   __PCD_PcdBoardAcpiData_ADDR_CMP(GuidPtr) ? __PCD_PcdBoardAcpiData_ADDR_CMP(GuidPtr) : __PCD_PcdBoardAcpiData_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
InstallAcpiPlatform (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
