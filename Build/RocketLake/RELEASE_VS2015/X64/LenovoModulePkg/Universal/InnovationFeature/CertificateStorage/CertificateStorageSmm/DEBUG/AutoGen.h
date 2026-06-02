/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_25BB7F51_752C_491E_BCB1_55EA608B3197
#define _AUTOGENH_25BB7F51_752C_491E_BCB1_55EA608B3197

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x25BB7F51, 0x752C, 0x491E, {0xBC, 0xB1, 0x55, 0xEA, 0x60, 0x8B, 0x31, 0x97}}

// Guids
extern EFI_GUID gLenovoPkgTokenSpaceGuid;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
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
extern EFI_GUID gEdkiiSmmPerformanceMeasurementProtocolGuid;
extern EFI_GUID gAmiGlobalVariableGuid;

// Protocols
extern EFI_GUID gEfiSmmVariableProtocolGuid;
extern EFI_GUID gEfiSmmCommunicationProtocolGuid;
extern EFI_GUID gEfiSmmSwDispatch2ProtocolGuid;
extern EFI_GUID gEdkiiSmmExitBootServicesProtocolGuid;
extern EFI_GUID gLemPasswordSmmStoreProtocolGuid;
extern EFI_GUID gEfiLenovoPasswordEncodeSmmProtocolGuid;
extern EFI_GUID gEfiLEMPostFlagSmmProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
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
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gAmiSmmBufferValidationProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdMaxCertSlotForNormalOperation  731U
#define _PCD_SIZE_PcdMaxCertSlotForNormalOperation 1
#define _PCD_GET_MODE_SIZE_PcdMaxCertSlotForNormalOperation  _PCD_SIZE_PcdMaxCertSlotForNormalOperation 
#define _PCD_VALUE_PcdMaxCertSlotForNormalOperation  0x4U
extern const  UINT8  _gPcd_FixedAtBuild_PcdMaxCertSlotForNormalOperation;
#define _PCD_GET_MODE_8_PcdMaxCertSlotForNormalOperation  _gPcd_FixedAtBuild_PcdMaxCertSlotForNormalOperation
//#define _PCD_SET_MODE_8_PcdMaxCertSlotForNormalOperation  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMaxCertSlotForOverwriteOperation  732U
#define _PCD_SIZE_PcdMaxCertSlotForOverwriteOperation 1
#define _PCD_GET_MODE_SIZE_PcdMaxCertSlotForOverwriteOperation  _PCD_SIZE_PcdMaxCertSlotForOverwriteOperation 
#define _PCD_VALUE_PcdMaxCertSlotForOverwriteOperation  0x4U
extern const  UINT8  _gPcd_FixedAtBuild_PcdMaxCertSlotForOverwriteOperation;
#define _PCD_GET_MODE_8_PcdMaxCertSlotForOverwriteOperation  _gPcd_FixedAtBuild_PcdMaxCertSlotForOverwriteOperation
//#define _PCD_SET_MODE_8_PcdMaxCertSlotForOverwriteOperation  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdFlashPropertyMask  565U
#define _PCD_SIZE_AmiPcdFlashPropertyMask 4
#define _PCD_GET_MODE_SIZE_AmiPcdFlashPropertyMask  _PCD_SIZE_AmiPcdFlashPropertyMask 
#define _PCD_VALUE_AmiPcdFlashPropertyMask  0U
extern const  UINT32  _gPcd_FixedAtBuild_AmiPcdFlashPropertyMask;
#define _PCD_GET_MODE_32_AmiPcdFlashPropertyMask  _gPcd_FixedAtBuild_AmiPcdFlashPropertyMask
//#define _PCD_SET_MODE_32_AmiPcdFlashPropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
CertificateStorageSmmEntry (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
