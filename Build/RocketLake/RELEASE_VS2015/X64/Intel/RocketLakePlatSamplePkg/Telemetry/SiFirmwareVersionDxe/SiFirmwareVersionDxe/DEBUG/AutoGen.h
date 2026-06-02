/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_0CEFD645_588E_4ED7_9943_054808CD7572
#define _AUTOGENH_0CEFD645_588E_4ED7_9943_054808CD7572

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x0CEFD645, 0x588E, 0x4ED7, {0x99, 0x43, 0x05, 0x48, 0x08, 0xCD, 0x75, 0x72}}

// Guids
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gSiConfigHobGuid;
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gTxtInfoHobGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gPchInfoHobGuid;
extern EFI_GUID gPchComponentId;
extern EFI_GUID gPchCridStatusComponentId;
extern EFI_GUID gPchCridOriginalComponentId;
extern EFI_GUID gPchCridNewComponentId;
extern EFI_GUID gPchRaidVerComponentId;
extern EFI_GUID gHsioLpAxComponentId;
extern EFI_GUID gHsioLpBxComponentId;
extern EFI_GUID gHsioLpCxComponentId;
extern EFI_GUID gHsioLpDxComponentId;
extern EFI_GUID gHsioNAxComponentId;
extern EFI_GUID gHsioNBxComponentId;
extern EFI_GUID gSaRcVersionComponentId;
extern EFI_GUID gSaMemRcVersionComponentId;
extern EFI_GUID gPcieVersionComponentId;
extern EFI_GUID gSaCridStatusComponentId;
extern EFI_GUID gSaCridOriginalComponentId;
extern EFI_GUID gSaCridNewComponentId;
extern EFI_GUID gSaVbiosVersionComponentId;
extern EFI_GUID gCpuRcVersionComponentId;
extern EFI_GUID gCpuuCodeVersionComponentId;
extern EFI_GUID gCpuTxtAcmVersionComponentId;
extern EFI_GUID gMeRcVersionComponentId;
extern EFI_GUID gMeBxVersionComponentId;
extern EFI_GUID gMeFirmwareVersionComponentId;
extern EFI_GUID gEfiAdapterInfoTelemetryVersionRecordGuid;
extern EFI_GUID gEfiTelemetryVersionTempHobGuid;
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

// Protocols
extern EFI_GUID gMebxProtocolGuid;
extern EFI_GUID gEfiPciIoProtocolGuid;
extern EFI_GUID gEfiComponentName2ProtocolGuid;
extern EFI_GUID gEfiDriverSupportedEfiVersionProtocolGuid;
extern EFI_GUID gEfiAdapterInformationProtocolGuid;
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
extern EFI_GUID gEfiDriverConfigurationProtocolGuid;
extern EFI_GUID gEfiDriverConfiguration2ProtocolGuid;
extern EFI_GUID gEfiDriverDiagnosticsProtocolGuid;
extern EFI_GUID gEfiDriverDiagnostics2ProtocolGuid;
extern EFI_GUID gEfiS3SaveStateProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gSiPkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress  2097154U
#define _PCD_TOKEN_PcdSiPciExpressBaseAddress  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress
#define _PCD_GET_MODE_64_PcdSiPciExpressBaseAddress  LibPcdGetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdSiPciExpressBaseAddress LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_SET_MODE_64_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))

#define _PCD_TOKEN_PcdSiliconInitVersionMajor  849U
#define _PCD_SIZE_PcdSiliconInitVersionMajor 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionMajor  _PCD_SIZE_PcdSiliconInitVersionMajor 
#define _PCD_VALUE_PcdSiliconInitVersionMajor  0x0BU
extern const  UINT8  _gPcd_FixedAtBuild_PcdSiliconInitVersionMajor;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionMajor  _gPcd_FixedAtBuild_PcdSiliconInitVersionMajor
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionMajor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiliconInitVersionMinor  850U
#define _PCD_SIZE_PcdSiliconInitVersionMinor 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionMinor  _PCD_SIZE_PcdSiliconInitVersionMinor 
#define _PCD_VALUE_PcdSiliconInitVersionMinor  0x01U
extern const  UINT8  _gPcd_FixedAtBuild_PcdSiliconInitVersionMinor;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionMinor  _gPcd_FixedAtBuild_PcdSiliconInitVersionMinor
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionMinor  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiliconInitVersionRevision  851U
#define _PCD_SIZE_PcdSiliconInitVersionRevision 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionRevision  _PCD_SIZE_PcdSiliconInitVersionRevision 
#define _PCD_VALUE_PcdSiliconInitVersionRevision  0x30U
extern const  UINT8  _gPcd_FixedAtBuild_PcdSiliconInitVersionRevision;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionRevision  _gPcd_FixedAtBuild_PcdSiliconInitVersionRevision
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionRevision  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiliconInitVersionBuild  848U
#define _PCD_SIZE_PcdSiliconInitVersionBuild 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionBuild  _PCD_SIZE_PcdSiliconInitVersionBuild 
#define _PCD_VALUE_PcdSiliconInitVersionBuild  0x30U
extern const  UINT8  _gPcd_FixedAtBuild_PcdSiliconInitVersionBuild;
#define _PCD_GET_MODE_8_PcdSiliconInitVersionBuild  _gPcd_FixedAtBuild_PcdSiliconInitVersionBuild
//#define _PCD_SET_MODE_8_PcdSiliconInitVersionBuild  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiliconInitVersionValue  852U
#define _PCD_SIZE_PcdSiliconInitVersionValue 8
#define _PCD_GET_MODE_SIZE_PcdSiliconInitVersionValue  _PCD_SIZE_PcdSiliconInitVersionValue 
#define _PCD_VALUE_PcdSiliconInitVersionValue  0x0000000800260020ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdSiliconInitVersionValue;
#define _PCD_GET_MODE_64_PcdSiliconInitVersionValue  _gPcd_FixedAtBuild_PcdSiliconInitVersionValue
//#define _PCD_SET_MODE_64_PcdSiliconInitVersionValue  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )

#define __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdSiPciExpressBaseAddress(GuidPtr)   __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) : __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
SiFirmwareVersionDxe (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
