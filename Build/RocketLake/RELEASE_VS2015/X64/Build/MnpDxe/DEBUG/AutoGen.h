/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_025BBFC7_E6A9_4b8b_82AD_6815A1AEAF4A
#define _AUTOGENH_025BBFC7_E6A9_4b8b_82AD_6815A1AEAF4A

#ifdef __cplusplus
extern "C" {
#endif

#include <Uefi.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x025BBFC7, 0xE6A9, 0x4b8b, {0x82, 0xAD, 0x68, 0x15, 0xA1, 0xAE, 0xAF, 0x4A}}

// Guids
extern EFI_GUID gEfiNetworkPkgTokenSpaceGuid;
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
extern EFI_GUID gEfiSmbiosTableGuid;
extern EFI_GUID gEfiSmbios3TableGuid;
extern EFI_GUID gEfiAdapterInfoMediaStateGuid;
extern EFI_GUID gEfiNetworkStackSetupGuid;

// Protocols
extern EFI_GUID gEfiManagedNetworkServiceBindingProtocolGuid;
extern EFI_GUID gEfiSimpleNetworkProtocolGuid;
extern EFI_GUID gEfiManagedNetworkProtocolGuid;
extern EFI_GUID gEfiVlanConfigProtocolGuid;
extern EFI_GUID gEfiRedfishVlanConfigProtocolGuid;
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
extern EFI_GUID gEfiIp4Config2ProtocolGuid;
extern EFI_GUID gEfiAdapterInformationProtocolGuid;
extern EFI_GUID gEfiDpcProtocolGuid;
extern EFI_GUID gEfiUsbIoProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gEfiNetworkPkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_gEfiNetworkPkgTokenSpaceGuid_PcdSkipMediaDetection  65540U
#define _PCD_TOKEN_PcdSkipMediaDetection  _PCD_TOKEN_gEfiNetworkPkgTokenSpaceGuid_PcdSkipMediaDetection
#define _PCD_GET_MODE_8_PcdSkipMediaDetection  LibPcdGetEx8(&gEfiNetworkPkgTokenSpaceGuid, _PCD_TOKEN_PcdSkipMediaDetection)
#define _PCD_GET_MODE_SIZE_PcdSkipMediaDetection LibPcdGetExSize(&gEfiNetworkPkgTokenSpaceGuid, _PCD_TOKEN_PcdSkipMediaDetection)
#define _PCD_SET_MODE_8_PcdSkipMediaDetection(Value)  LibPcdSetEx8(&gEfiNetworkPkgTokenSpaceGuid, _PCD_TOKEN_PcdSkipMediaDetection, (Value))
#define _PCD_SET_MODE_8_S_PcdSkipMediaDetection(Value)  LibPcdSetEx8S(&gEfiNetworkPkgTokenSpaceGuid, _PCD_TOKEN_PcdSkipMediaDetection, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdSkipMediaDetection_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gEfiNetworkPkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiNetworkPkgTokenSpaceGuid_PcdSkipMediaDetection:0 \
  )

#define __PCD_PcdSkipMediaDetection_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gEfiNetworkPkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiNetworkPkgTokenSpaceGuid_PcdSkipMediaDetection:0 \
  )
#define _PCD_TOKEN_EX_PcdSkipMediaDetection(GuidPtr)   __PCD_PcdSkipMediaDetection_ADDR_CMP(GuidPtr) ? __PCD_PcdSkipMediaDetection_ADDR_CMP(GuidPtr) : __PCD_PcdSkipMediaDetection_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
MnpDriverEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );



EFI_STATUS
EFIAPI
MnpDriverUnload (
  IN EFI_HANDLE        ImageHandle
  );



#ifdef __cplusplus
}
#endif

#endif
