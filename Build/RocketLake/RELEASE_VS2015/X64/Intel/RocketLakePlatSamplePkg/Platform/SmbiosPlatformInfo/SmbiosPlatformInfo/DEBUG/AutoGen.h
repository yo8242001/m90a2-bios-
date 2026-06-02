/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_D22C15F5_818B_4940_90EB_ABB377255644
#define _AUTOGENH_D22C15F5_818B_4940_90EB_ABB377255644

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xD22C15F5, 0x818B, 0x4940, {0x90, 0xEB, 0xAB, 0xB3, 0x77, 0x25, 0x56, 0x44}}

// Guids
extern EFI_GUID gEfiSmbiosVariableGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gPchDmiConfigGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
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
extern EFI_GUID gEdkiiIfrBitVarstoreGuid;
extern EFI_GUID gBiosIdGuid;

// Protocols
extern EFI_GUID gEfiSmbiosProtocolGuid;
extern EFI_GUID gEfiPciRootBridgeIoProtocolGuid;
extern EFI_GUID gPchSpiProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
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
extern EFI_GUID gEfiHiiStringProtocolGuid;
extern EFI_GUID gEfiHiiImageProtocolGuid;
extern EFI_GUID gEfiHiiDatabaseProtocolGuid;
extern EFI_GUID gEfiHiiConfigRoutingProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiLoadFileProtocolGuid;
extern EFI_GUID gEfiLoadFile2ProtocolGuid;
extern EFI_GUID gEfiFormBrowser2ProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdWakeupType  281U
#define _PCD_GET_MODE_8_PcdWakeupType  LibPcdGet8(_PCD_TOKEN_PcdWakeupType)
#define _PCD_GET_MODE_SIZE_PcdWakeupType  LibPcdGetSize(_PCD_TOKEN_PcdWakeupType)
#define _PCD_SET_MODE_8_PcdWakeupType(Value)  LibPcdSet8(_PCD_TOKEN_PcdWakeupType, (Value))
#define _PCD_SET_MODE_8_S_PcdWakeupType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWakeupType, (Value))

#define _PCD_TOKEN_PcdBiosBuildType  762U
#define _PCD_SIZE_PcdBiosBuildType 1
#define _PCD_GET_MODE_SIZE_PcdBiosBuildType  _PCD_SIZE_PcdBiosBuildType 
#define _PCD_VALUE_PcdBiosBuildType  0x0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdBiosBuildType;
#define _PCD_GET_MODE_8_PcdBiosBuildType  _gPcd_FixedAtBuild_PcdBiosBuildType
//#define _PCD_SET_MODE_8_PcdBiosBuildType  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSmbiosPlatformInfo  415U
#define _PCD_GET_MODE_64_PcdSmbiosPlatformInfo  LibPcdGet64(_PCD_TOKEN_PcdSmbiosPlatformInfo)
#define _PCD_GET_MODE_SIZE_PcdSmbiosPlatformInfo  LibPcdGetSize(_PCD_TOKEN_PcdSmbiosPlatformInfo)
#define _PCD_SET_MODE_64_PcdSmbiosPlatformInfo(Value)  LibPcdSet64(_PCD_TOKEN_PcdSmbiosPlatformInfo, (Value))
#define _PCD_SET_MODE_64_S_PcdSmbiosPlatformInfo(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSmbiosPlatformInfo, (Value))

#define _PCD_TOKEN_PcdSmbiosBoardInfoEnable  412U
#define _PCD_GET_MODE_BOOL_PcdSmbiosBoardInfoEnable  LibPcdGetBool(_PCD_TOKEN_PcdSmbiosBoardInfoEnable)
#define _PCD_GET_MODE_SIZE_PcdSmbiosBoardInfoEnable  LibPcdGetSize(_PCD_TOKEN_PcdSmbiosBoardInfoEnable)
#define _PCD_SET_MODE_BOOL_PcdSmbiosBoardInfoEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSmbiosBoardInfoEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSmbiosBoardInfoEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSmbiosBoardInfoEnable, (Value))

#define _PCD_TOKEN_PcdSmbiosBoardInfo  411U
#define _PCD_GET_MODE_64_PcdSmbiosBoardInfo  LibPcdGet64(_PCD_TOKEN_PcdSmbiosBoardInfo)
#define _PCD_GET_MODE_SIZE_PcdSmbiosBoardInfo  LibPcdGetSize(_PCD_TOKEN_PcdSmbiosBoardInfo)
#define _PCD_SET_MODE_64_PcdSmbiosBoardInfo(Value)  LibPcdSet64(_PCD_TOKEN_PcdSmbiosBoardInfo, (Value))
#define _PCD_SET_MODE_64_S_PcdSmbiosBoardInfo(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSmbiosBoardInfo, (Value))

#define _PCD_TOKEN_PcdSmbiosFabBoardName  413U
#define _PCD_GET_MODE_64_PcdSmbiosFabBoardName  LibPcdGet64(_PCD_TOKEN_PcdSmbiosFabBoardName)
#define _PCD_GET_MODE_SIZE_PcdSmbiosFabBoardName  LibPcdGetSize(_PCD_TOKEN_PcdSmbiosFabBoardName)
#define _PCD_SET_MODE_64_PcdSmbiosFabBoardName(Value)  LibPcdSet64(_PCD_TOKEN_PcdSmbiosFabBoardName, (Value))
#define _PCD_SET_MODE_64_S_PcdSmbiosFabBoardName(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSmbiosFabBoardName, (Value))

#define _PCD_TOKEN_PcdBoardRev  32U
#define _PCD_GET_MODE_16_PcdBoardRev  LibPcdGet16(_PCD_TOKEN_PcdBoardRev)
#define _PCD_GET_MODE_SIZE_PcdBoardRev  LibPcdGetSize(_PCD_TOKEN_PcdBoardRev)
#define _PCD_SET_MODE_16_PcdBoardRev(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardRev, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardRev(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardRev, (Value))

#define _PCD_TOKEN_PcdEcPresent  72U
#define _PCD_GET_MODE_BOOL_PcdEcPresent  LibPcdGetBool(_PCD_TOKEN_PcdEcPresent)
#define _PCD_GET_MODE_SIZE_PcdEcPresent  LibPcdGetSize(_PCD_TOKEN_PcdEcPresent)
#define _PCD_SET_MODE_BOOL_PcdEcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdEcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdEcPresent, (Value))

#define _PCD_TOKEN_PcdEcMajorRevision  70U
#define _PCD_GET_MODE_8_PcdEcMajorRevision  LibPcdGet8(_PCD_TOKEN_PcdEcMajorRevision)
#define _PCD_GET_MODE_SIZE_PcdEcMajorRevision  LibPcdGetSize(_PCD_TOKEN_PcdEcMajorRevision)
#define _PCD_SET_MODE_8_PcdEcMajorRevision(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcMajorRevision, (Value))
#define _PCD_SET_MODE_8_S_PcdEcMajorRevision(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcMajorRevision, (Value))

#define _PCD_TOKEN_PcdEcMinorRevision  71U
#define _PCD_GET_MODE_8_PcdEcMinorRevision  LibPcdGet8(_PCD_TOKEN_PcdEcMinorRevision)
#define _PCD_GET_MODE_SIZE_PcdEcMinorRevision  LibPcdGetSize(_PCD_TOKEN_PcdEcMinorRevision)
#define _PCD_SET_MODE_8_PcdEcMinorRevision(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcMinorRevision, (Value))
#define _PCD_SET_MODE_8_S_PcdEcMinorRevision(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcMinorRevision, (Value))

#define _PCD_TOKEN_PcdPlatformFlavor  210U
#define _PCD_GET_MODE_8_PcdPlatformFlavor  LibPcdGet8(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_GET_MODE_SIZE_PcdPlatformFlavor  LibPcdGetSize(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_SET_MODE_8_PcdPlatformFlavor(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformFlavor(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformFlavor, (Value))

#define _PCD_TOKEN_PcdBiosSize  807U
#define _PCD_SIZE_PcdBiosSize 4
#define _PCD_GET_MODE_SIZE_PcdBiosSize  _PCD_SIZE_PcdBiosSize 
#define _PCD_VALUE_PcdBiosSize  0x1000000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdBiosSize;
#define _PCD_GET_MODE_32_PcdBiosSize  _gPcd_FixedAtBuild_PcdBiosSize
//#define _PCD_SET_MODE_32_PcdBiosSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSmbiosMainSlotEntry  414U
#define _PCD_GET_MODE_64_PcdSmbiosMainSlotEntry  LibPcdGet64(_PCD_TOKEN_PcdSmbiosMainSlotEntry)
#define _PCD_GET_MODE_SIZE_PcdSmbiosMainSlotEntry  LibPcdGetSize(_PCD_TOKEN_PcdSmbiosMainSlotEntry)
#define _PCD_SET_MODE_64_PcdSmbiosMainSlotEntry(Value)  LibPcdSet64(_PCD_TOKEN_PcdSmbiosMainSlotEntry, (Value))
#define _PCD_SET_MODE_64_S_PcdSmbiosMainSlotEntry(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSmbiosMainSlotEntry, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
SmbiosPlatformInfoEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
