/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_C5046EFD_7BC3_4206_987C_32DA45026E6D
#define _AUTOGENH_C5046EFD_7BC3_4206_987C_32DA45026E6D

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xC5046EFD, 0x7BC3, 0x4206, {0x98, 0x7C, 0x32, 0xDA, 0x45, 0x02, 0x6E, 0x6D}}

// Guids
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gGraphicsDxeConfigGuid;
extern EFI_GUID gVtdDxeConfigGuid;
extern EFI_GUID gTxtInfoHobGuid;
extern EFI_GUID gSinitModuleGuid;
extern EFI_GUID gITbtInfoHobGuid;
extern EFI_GUID gSaDataHobGuid;
extern EFI_GUID gDTbtInfoHobGuid;
extern EFI_GUID gEfiEventExitBootServicesGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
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
extern EFI_GUID gHostBridgeDataHobGuid;
extern EFI_GUID gUefiCpuPkgTokenSpaceGuid;
extern EFI_GUID gSmbiosProcessorInfoHobGuid;
extern EFI_GUID gSmbiosCacheInfoHobGuid;
extern EFI_GUID gPlatformFviSetupGuid;
extern EFI_GUID gUndiDriverImageGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;
extern EFI_GUID gIntelSmbiosDataHobGuid;
extern EFI_GUID gEfiAdapterInfoTelemetryVersionRecordGuid;
extern EFI_GUID gEfiTelemetryVersionHobGuid;
extern EFI_GUID gEfiAcpiTableGuid;
extern EFI_GUID gMotherBoardHealthVariableGuid;
extern EFI_GUID gEfiAdapterInfoMotherBoardHealthGuid;
extern EFI_GUID gMotherBoardHealthDevicePathGuid;
extern EFI_GUID gEfiSystemResourceTableGuid;
extern EFI_GUID gEfiAdapterInfoCsmeGuid;
extern EFI_GUID gEfiAdapterInfoMrcGuid;
extern EFI_GUID gEfiHardwareErrorVariableGuid;
extern EFI_GUID gEfiAdapterInfoNvmeHealthGuid;
extern EFI_GUID gEfiEventVirtualAddressChangeGuid;
extern EFI_GUID gEfiEventNotificationTypeBootGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiTelemetryTokenSpaceGuid;
extern EFI_GUID gEfiDxeServicesTableGuid;

// Protocols
extern EFI_GUID gCpuInfoProtocolGuid;
extern EFI_GUID gEdkiiVariableLockProtocolGuid;
extern EFI_GUID gSaPolicyProtocolGuid;
extern EFI_GUID gGopPolicyProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiPciEnumerationCompleteProtocolGuid;
extern EFI_GUID gEfiCpuArchProtocolGuid;
extern EFI_GUID gEfiResetNotificationProtocolGuid;
extern EFI_GUID gEfiMpServiceProtocolGuid;
extern EFI_GUID gEfiCpuIo2ProtocolGuid;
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
extern EFI_GUID gEfiSmbiosProtocolGuid;
extern EFI_GUID gEfiStatusCodeRuntimeProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiS3SaveStateProtocolGuid;
extern EFI_GUID gEfiPxeBaseCodeProtocolGuid;
extern EFI_GUID gGopComponentName2ProtocolGuid;
extern EFI_GUID gEfiI2cIoProtocolGuid;
extern EFI_GUID gBdsAllDriversConnectedProtocolGuid;
extern EFI_GUID gEfiTcgProtocolGuid;
extern EFI_GUID gEfiTcg2ProtocolGuid;
extern EFI_GUID gEfiTrEEProtocolGuid;
extern EFI_GUID gEfiAdapterInformationProtocolGuid;
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gEfiRscHandlerProtocolGuid;
extern EFI_GUID gEfiFirmwareManagementProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gSiPkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdDDISelection  395U
#define _PCD_GET_MODE_8_PcdDDISelection  LibPcdGet8(_PCD_TOKEN_PcdDDISelection)
#define _PCD_GET_MODE_SIZE_PcdDDISelection  LibPcdGetSize(_PCD_TOKEN_PcdDDISelection)
#define _PCD_SET_MODE_8_PcdDDISelection(Value)  LibPcdSet8(_PCD_TOKEN_PcdDDISelection, (Value))
#define _PCD_SET_MODE_8_S_PcdDDISelection(Value)  LibPcdSet8S(_PCD_TOKEN_PcdDDISelection, (Value))

#define _PCD_TOKEN_PcdSinitAcmBinEnable  781U
#define _PCD_SIZE_PcdSinitAcmBinEnable 1
#define _PCD_GET_MODE_SIZE_PcdSinitAcmBinEnable  _PCD_SIZE_PcdSinitAcmBinEnable 
#define _PCD_VALUE_PcdSinitAcmBinEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSinitAcmBinEnable;
#define _PCD_GET_MODE_BOOL_PcdSinitAcmBinEnable  _gPcd_FixedAtBuild_PcdSinitAcmBinEnable
//#define _PCD_SET_MODE_BOOL_PcdSinitAcmBinEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDimmPopulationError  397U
#define _PCD_GET_MODE_BOOL_PcdDimmPopulationError  LibPcdGetBool(_PCD_TOKEN_PcdDimmPopulationError)
#define _PCD_GET_MODE_SIZE_PcdDimmPopulationError  LibPcdGetSize(_PCD_TOKEN_PcdDimmPopulationError)
#define _PCD_SET_MODE_BOOL_PcdDimmPopulationError(Value)  LibPcdSetBool(_PCD_TOKEN_PcdDimmPopulationError, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdDimmPopulationError(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdDimmPopulationError, (Value))

#define _PCD_TOKEN_PcdFspWrapperEnable  822U
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable  _PCD_SIZE_PcdFspWrapperEnable 
#define _PCD_VALUE_PcdFspWrapperEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDisablePbtnSmi  817U
#define _PCD_SIZE_PcdDisablePbtnSmi 1
#define _PCD_GET_MODE_SIZE_PcdDisablePbtnSmi  _PCD_SIZE_PcdDisablePbtnSmi 
#define _PCD_VALUE_PcdDisablePbtnSmi  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdDisablePbtnSmi;
#define _PCD_GET_MODE_BOOL_PcdDisablePbtnSmi  _gPcd_FixedAtBuild_PcdDisablePbtnSmi
//#define _PCD_SET_MODE_BOOL_PcdDisablePbtnSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPciExpressBaseAddress  684U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength  2097153U
#define _PCD_TOKEN_PcdPciExpressRegionLength  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength
#define _PCD_GET_MODE_32_PcdPciExpressRegionLength  LibPcdGetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_GET_MODE_SIZE_PcdPciExpressRegionLength LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_SET_MODE_32_PcdPciExpressRegionLength(Value)  LibPcdSetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_SET_MODE_32_S_PcdPciExpressRegionLength(Value)  LibPcdSetEx32S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
  )

#define __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength:0 \
  )
#define _PCD_TOKEN_EX_PcdPciExpressRegionLength(GuidPtr)   __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) ? __PCD_PcdPciExpressRegionLength_ADDR_CMP(GuidPtr) : __PCD_PcdPciExpressRegionLength_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
PlatformInitAdvancedDxeEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
