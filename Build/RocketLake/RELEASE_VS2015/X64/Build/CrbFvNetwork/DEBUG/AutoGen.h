/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_7C820E3D_C3F7_42c1_A022_7FE434A87DFB
#define _AUTOGENH_7C820E3D_C3F7_42c1_A022_7FE434A87DFB

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x7C820E3D, 0xC3F7, 0x42c1, {0xA0, 0x22, 0x7F, 0xE4, 0x34, 0xA8, 0x7D, 0xFB}}

// Guids
extern EFI_GUID gEfiNetworkStackSetupGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gCrbPkgTokenSpaceGuid;
extern EFI_GUID gSiScheduleResetHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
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
extern EFI_GUID gEdkiiPerformanceMeasurementProtocolGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gEfiDxeServicesTableGuid;

// Protocols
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
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gCrbPkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkBaseAddress  16777218U
#define _PCD_TOKEN_PcdFvNetworkBaseAddress  _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkBaseAddress
#define _PCD_GET_MODE_32_PcdFvNetworkBaseAddress  LibPcdGetEx32(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdFvNetworkBaseAddress LibPcdGetExSize(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkBaseAddress)
#define _PCD_SET_MODE_32_PcdFvNetworkBaseAddress(Value)  LibPcdSetEx32(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkBaseAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFvNetworkBaseAddress(Value)  LibPcdSetEx32S(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkBaseAddress, (Value))

#define _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkSize  16777219U
#define _PCD_TOKEN_PcdFvNetworkSize  _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkSize
#define _PCD_GET_MODE_32_PcdFvNetworkSize  LibPcdGetEx32(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkSize)
#define _PCD_GET_MODE_SIZE_PcdFvNetworkSize LibPcdGetExSize(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkSize)
#define _PCD_SET_MODE_32_PcdFvNetworkSize(Value)  LibPcdSetEx32(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkSize, (Value))
#define _PCD_SET_MODE_32_S_PcdFvNetworkSize(Value)  LibPcdSetEx32S(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkSize, (Value))

#define _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkPublishFlag  16777217U
#define _PCD_TOKEN_PcdFvNetworkPublishFlag  _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkPublishFlag
#define _PCD_GET_MODE_8_PcdFvNetworkPublishFlag  LibPcdGetEx8(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkPublishFlag)
#define _PCD_GET_MODE_SIZE_PcdFvNetworkPublishFlag LibPcdGetExSize(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkPublishFlag)
#define _PCD_SET_MODE_8_PcdFvNetworkPublishFlag(Value)  LibPcdSetEx8(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkPublishFlag, (Value))
#define _PCD_SET_MODE_8_S_PcdFvNetworkPublishFlag(Value)  LibPcdSetEx8S(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkPublishFlag, (Value))

#define _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkbePublishedFlag  16777220U
#define _PCD_TOKEN_PcdFvNetworkbePublishedFlag  _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkbePublishedFlag
#define _PCD_GET_MODE_8_PcdFvNetworkbePublishedFlag  LibPcdGetEx8(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkbePublishedFlag)
#define _PCD_GET_MODE_SIZE_PcdFvNetworkbePublishedFlag LibPcdGetExSize(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkbePublishedFlag)
#define _PCD_SET_MODE_8_PcdFvNetworkbePublishedFlag(Value)  LibPcdSetEx8(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkbePublishedFlag, (Value))
#define _PCD_SET_MODE_8_S_PcdFvNetworkbePublishedFlag(Value)  LibPcdSetEx8S(&gCrbPkgTokenSpaceGuid, _PCD_TOKEN_PcdFvNetworkbePublishedFlag, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdFvNetworkBaseAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkBaseAddress:0 \
  )

#define __PCD_PcdFvNetworkSize_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkSize:0 \
  )

#define __PCD_PcdFvNetworkPublishFlag_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkPublishFlag:0 \
  )

#define __PCD_PcdFvNetworkbePublishedFlag_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkbePublishedFlag:0 \
  )

#define __PCD_PcdFvNetworkBaseAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkBaseAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdFvNetworkBaseAddress(GuidPtr)   __PCD_PcdFvNetworkBaseAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdFvNetworkBaseAddress_ADDR_CMP(GuidPtr) : __PCD_PcdFvNetworkBaseAddress_VAL_CMP(GuidPtr)  

#define __PCD_PcdFvNetworkSize_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkSize:0 \
  )
#define _PCD_TOKEN_EX_PcdFvNetworkSize(GuidPtr)   __PCD_PcdFvNetworkSize_ADDR_CMP(GuidPtr) ? __PCD_PcdFvNetworkSize_ADDR_CMP(GuidPtr) : __PCD_PcdFvNetworkSize_VAL_CMP(GuidPtr)  

#define __PCD_PcdFvNetworkPublishFlag_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkPublishFlag:0 \
  )
#define _PCD_TOKEN_EX_PcdFvNetworkPublishFlag(GuidPtr)   __PCD_PcdFvNetworkPublishFlag_ADDR_CMP(GuidPtr) ? __PCD_PcdFvNetworkPublishFlag_ADDR_CMP(GuidPtr) : __PCD_PcdFvNetworkPublishFlag_VAL_CMP(GuidPtr)  

#define __PCD_PcdFvNetworkbePublishedFlag_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gCrbPkgTokenSpaceGuid) ? _PCD_TOKEN_gCrbPkgTokenSpaceGuid_PcdFvNetworkbePublishedFlag:0 \
  )
#define _PCD_TOKEN_EX_PcdFvNetworkbePublishedFlag(GuidPtr)   __PCD_PcdFvNetworkbePublishedFlag_ADDR_CMP(GuidPtr) ? __PCD_PcdFvNetworkbePublishedFlag_ADDR_CMP(GuidPtr) : __PCD_PcdFvNetworkbePublishedFlag_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
FvNetworkDxeEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
