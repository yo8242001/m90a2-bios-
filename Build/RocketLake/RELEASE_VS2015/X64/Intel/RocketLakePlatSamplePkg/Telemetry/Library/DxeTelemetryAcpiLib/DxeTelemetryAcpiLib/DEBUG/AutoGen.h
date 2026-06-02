/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_E7EE119C_5492_44E2_9E4B_56C6F496C837
#define _AUTOGENH_E7EE119C_5492_44E2_9E4B_56C6F496C837

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gEfiAdapterInfoTelemetryVersionRecordGuid;
extern EFI_GUID gEfiTelemetryVersionHobGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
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

// Protocols
extern EFI_GUID gEfiAdapterInformationProtocolGuid;
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gEfiRscHandlerProtocolGuid;
extern EFI_GUID gEfiFirmwareManagementProtocolGuid;
extern EFI_GUID gEfiSmbiosProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdProgressCodeOsLoaderLoad  640U
extern const UINT32 _gPcd_FixedAtBuild_PcdProgressCodeOsLoaderLoad;
#define _PCD_GET_MODE_32_PcdProgressCodeOsLoaderLoad  _gPcd_FixedAtBuild_PcdProgressCodeOsLoaderLoad
//#define _PCD_SET_MODE_32_PcdProgressCodeOsLoaderLoad  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdProgressCodeOsLoaderLoad 0x03090001
#define _PCD_SIZE_PcdProgressCodeOsLoaderLoad 4
#define _PCD_GET_MODE_SIZE_PcdProgressCodeOsLoaderLoad _PCD_SIZE_PcdProgressCodeOsLoaderLoad
#define _PCD_TOKEN_PcdProgressCodeOsLoaderStart  641U
extern const UINT32 _gPcd_FixedAtBuild_PcdProgressCodeOsLoaderStart;
#define _PCD_GET_MODE_32_PcdProgressCodeOsLoaderStart  _gPcd_FixedAtBuild_PcdProgressCodeOsLoaderStart
//#define _PCD_SET_MODE_32_PcdProgressCodeOsLoaderStart  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdProgressCodeOsLoaderStart 0x03090002
#define _PCD_SIZE_PcdProgressCodeOsLoaderStart 4
#define _PCD_GET_MODE_SIZE_PcdProgressCodeOsLoaderStart _PCD_SIZE_PcdProgressCodeOsLoaderStart
#define _PCD_TOKEN_PcdBootTimeOverPercentage  714U
extern const UINT8 _gPcd_FixedAtBuild_PcdBootTimeOverPercentage;
#define _PCD_GET_MODE_8_PcdBootTimeOverPercentage  _gPcd_FixedAtBuild_PcdBootTimeOverPercentage
//#define _PCD_SET_MODE_8_PcdBootTimeOverPercentage  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdBootTimeOverPercentage 50
#define _PCD_SIZE_PcdBootTimeOverPercentage 1
#define _PCD_GET_MODE_SIZE_PcdBootTimeOverPercentage _PCD_SIZE_PcdBootTimeOverPercentage

EFI_STATUS
EFIAPI
DxeTelemetryAcpiLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


#ifdef __cplusplus
}
#endif

#endif
