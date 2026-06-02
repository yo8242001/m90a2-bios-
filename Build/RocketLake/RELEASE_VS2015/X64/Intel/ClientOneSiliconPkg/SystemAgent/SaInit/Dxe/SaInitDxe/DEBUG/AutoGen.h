/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_DE23ACEE_CF55_4fb6_AA77_984AB53DE811
#define _AUTOGENH_DE23ACEE_CF55_4fb6_AA77_984AB53DE811

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xDE23ACEE, 0xCF55, 0x4fb6, {0xAA, 0x77, 0x98, 0x4A, 0xB5, 0x3D, 0xE8, 0x11}}

// Guids
extern EFI_GUID gSaConfigHobGuid;
extern EFI_GUID gHgAcpiTablePchStorageGuid;
extern EFI_GUID gSaAcpiTableStorageGuid;
extern EFI_GUID gHgAcpiTableStorageGuid;
extern EFI_GUID gSaSsdtAcpiTableStorageGuid;
extern EFI_GUID gSegSsdtAcpiTableStorageGuid;
extern EFI_GUID gTcssSsdtAcpiTableStorageGuid;
extern EFI_GUID gGraphicsAcpiTableStorageGuid;
extern EFI_GUID gIpuAcpiTableStorageGuid;
extern EFI_GUID gEfiEndOfDxeEventGroupGuid;
extern EFI_GUID gSiConfigHobGuid;
extern EFI_GUID gGraphicsDxeConfigGuid;
extern EFI_GUID gMemoryDxeConfigGuid;
extern EFI_GUID gPcieDxeConfigGuid;
extern EFI_GUID gPchInfoHobGuid;
extern EFI_GUID gTcssHobGuid;
extern EFI_GUID gSaDataHobGuid;
extern EFI_GUID gCpuPcieHobGuid;
extern EFI_GUID gSaPegHobGuid;
extern EFI_GUID gHostBridgeDataHobGuid;
extern EFI_GUID gVmdInfoHobGuid;
extern EFI_GUID gNvdimmCacheInfoHobGuid;
extern EFI_GUID gTwoLmInfoHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gGpioCheckConflictHobGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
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
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gEfiDxeServicesTableGuid;
extern EFI_GUID gVtdDataHobGuid;
extern EFI_GUID gVtdDxeConfigGuid;
extern EFI_GUID gHybridGraphicsInfoHobGuid;
extern EFI_GUID gTraceHubDataHobGuid;

// Protocols
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gSaNvsAreaProtocolGuid;
extern EFI_GUID gSaPolicyProtocolGuid;
extern EFI_GUID gEfiCpuArchProtocolGuid;
extern EFI_GUID gEfiPciEnumerationCompleteProtocolGuid;
extern EFI_GUID gEfiPciRootBridgeIoProtocolGuid;
extern EFI_GUID gIgdOpRegionProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gGopComponentName2ProtocolGuid;
extern EFI_GUID gSaIotrapSmiProtocolGuid;
extern EFI_GUID gCpuPcieIoTrapProtocolGuid;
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
extern EFI_GUID gEfiS3SaveStateProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiPciIoProtocolGuid;
extern EFI_GUID gEfiAcpiSdtProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gSiPkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdITbtEnable  826U
#define _PCD_SIZE_PcdITbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdITbtEnable  _PCD_SIZE_PcdITbtEnable 
#define _PCD_VALUE_PcdITbtEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdITbtEnable;
#define _PCD_GET_MODE_BOOL_PcdITbtEnable  _gPcd_FixedAtBuild_PcdITbtEnable
//#define _PCD_SET_MODE_BOOL_PcdITbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdVmdEnable  871U
#define _PCD_SIZE_PcdVmdEnable 1
#define _PCD_GET_MODE_SIZE_PcdVmdEnable  _PCD_SIZE_PcdVmdEnable 
#define _PCD_VALUE_PcdVmdEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdVmdEnable;
#define _PCD_GET_MODE_BOOL_PcdVmdEnable  _gPcd_FixedAtBuild_PcdVmdEnable
//#define _PCD_SET_MODE_BOOL_PcdVmdEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_Pcd2lmEnable  795U
#define _PCD_SIZE_Pcd2lmEnable 1
#define _PCD_GET_MODE_SIZE_Pcd2lmEnable  _PCD_SIZE_Pcd2lmEnable 
#define _PCD_VALUE_Pcd2lmEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_Pcd2lmEnable;
#define _PCD_GET_MODE_BOOL_Pcd2lmEnable  _gPcd_FixedAtBuild_Pcd2lmEnable
//#define _PCD_SET_MODE_BOOL_Pcd2lmEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdIpuEnable  828U
#define _PCD_SIZE_PcdIpuEnable 1
#define _PCD_GET_MODE_SIZE_PcdIpuEnable  _PCD_SIZE_PcdIpuEnable 
#define _PCD_VALUE_PcdIpuEnable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdIpuEnable;
#define _PCD_GET_MODE_BOOL_PcdIpuEnable  _gPcd_FixedAtBuild_PcdIpuEnable
//#define _PCD_SET_MODE_BOOL_PcdIpuEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress  2097154U
#define _PCD_TOKEN_PcdSiPciExpressBaseAddress  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress
#define _PCD_GET_MODE_64_PcdSiPciExpressBaseAddress  LibPcdGetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdSiPciExpressBaseAddress LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_SET_MODE_64_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))

#define _PCD_TOKEN_PcdMchBaseAddress  830U
#define _PCD_SIZE_PcdMchBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdMchBaseAddress  _PCD_SIZE_PcdMchBaseAddress 
#define _PCD_VALUE_PcdMchBaseAddress  0xFED10000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdMchBaseAddress;
#define _PCD_GET_MODE_64_PcdMchBaseAddress  _gPcd_FixedAtBuild_PcdMchBaseAddress
//#define _PCD_SET_MODE_64_PcdMchBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiIoApicBaseAddress  843U
#define _PCD_SIZE_PcdSiIoApicBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdSiIoApicBaseAddress  _PCD_SIZE_PcdSiIoApicBaseAddress 
#define _PCD_VALUE_PcdSiIoApicBaseAddress  0xFEC00000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdSiIoApicBaseAddress;
#define _PCD_GET_MODE_32_PcdSiIoApicBaseAddress  _gPcd_FixedAtBuild_PcdSiIoApicBaseAddress
//#define _PCD_SET_MODE_32_PcdSiIoApicBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdHgEnable  825U
#define _PCD_SIZE_PcdHgEnable 1
#define _PCD_GET_MODE_SIZE_PcdHgEnable  _PCD_SIZE_PcdHgEnable 
#define _PCD_VALUE_PcdHgEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdHgEnable;
#define _PCD_GET_MODE_BOOL_PcdHgEnable  _gPcd_FixedAtBuild_PcdHgEnable
//#define _PCD_SET_MODE_BOOL_PcdHgEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspWrapperEnable  822U
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable  _PCD_SIZE_PcdFspWrapperEnable 
#define _PCD_VALUE_PcdFspWrapperEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuPcieEnable  808U
#define _PCD_SIZE_PcdCpuPcieEnable 1
#define _PCD_GET_MODE_SIZE_PcdCpuPcieEnable  _PCD_SIZE_PcdCpuPcieEnable 
#define _PCD_VALUE_PcdCpuPcieEnable  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdCpuPcieEnable;
#define _PCD_GET_MODE_BOOL_PcdCpuPcieEnable  _gPcd_FixedAtBuild_PcdCpuPcieEnable
//#define _PCD_SET_MODE_BOOL_PcdCpuPcieEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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
SaInitEntryPointDxe (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
