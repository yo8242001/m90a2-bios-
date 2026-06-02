/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_231cdc65_129e_4870_a882_79244127bde3
#define _AUTOGENH_231cdc65_129e_4870_a882_79244127bde3

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x231cdc65, 0x129e, 0x4870, {0xa8, 0x82, 0x79, 0x24, 0x41, 0x27, 0xbd, 0xe3}}

// Guids
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gEfiSecurityPkgTokenSpaceGuid;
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

// Protocols
extern EFI_GUID gAmiKeepDeviceLockedProtocolGuid;
extern EFI_GUID gAmiTcgStorageSecurityProtocolGuid;
extern EFI_GUID gAmiHddSecurityProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gEfiSecurityPkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_gEfiSecurityPkgTokenSpaceGuid_PcdSkipHddPasswordPrompt  65569U
#define _PCD_TOKEN_PcdSkipHddPasswordPrompt  _PCD_TOKEN_gEfiSecurityPkgTokenSpaceGuid_PcdSkipHddPasswordPrompt
#define _PCD_GET_MODE_BOOL_PcdSkipHddPasswordPrompt  LibPcdGetExBool(&gEfiSecurityPkgTokenSpaceGuid, _PCD_TOKEN_PcdSkipHddPasswordPrompt)
#define _PCD_GET_MODE_SIZE_PcdSkipHddPasswordPrompt LibPcdGetExSize(&gEfiSecurityPkgTokenSpaceGuid, _PCD_TOKEN_PcdSkipHddPasswordPrompt)
#define _PCD_SET_MODE_BOOL_PcdSkipHddPasswordPrompt(Value)  LibPcdSetExBool(&gEfiSecurityPkgTokenSpaceGuid, _PCD_TOKEN_PcdSkipHddPasswordPrompt, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSkipHddPasswordPrompt(Value)  LibPcdSetExBoolS(&gEfiSecurityPkgTokenSpaceGuid, _PCD_TOKEN_PcdSkipHddPasswordPrompt, (Value))

#define _PCD_TOKEN_PcdSkipOpalPasswordPrompt  432U
#define _PCD_GET_MODE_BOOL_PcdSkipOpalPasswordPrompt  LibPcdGetBool(_PCD_TOKEN_PcdSkipOpalPasswordPrompt)
#define _PCD_GET_MODE_SIZE_PcdSkipOpalPasswordPrompt  LibPcdGetSize(_PCD_TOKEN_PcdSkipOpalPasswordPrompt)
#define _PCD_SET_MODE_BOOL_PcdSkipOpalPasswordPrompt(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSkipOpalPasswordPrompt, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSkipOpalPasswordPrompt(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSkipOpalPasswordPrompt, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdSkipHddPasswordPrompt_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gEfiSecurityPkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiSecurityPkgTokenSpaceGuid_PcdSkipHddPasswordPrompt:0 \
  )

#define __PCD_PcdSkipHddPasswordPrompt_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gEfiSecurityPkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiSecurityPkgTokenSpaceGuid_PcdSkipHddPasswordPrompt:0 \
  )
#define _PCD_TOKEN_EX_PcdSkipHddPasswordPrompt(GuidPtr)   __PCD_PcdSkipHddPasswordPrompt_ADDR_CMP(GuidPtr) ? __PCD_PcdSkipHddPasswordPrompt_ADDR_CMP(GuidPtr) : __PCD_PcdSkipHddPasswordPrompt_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
SkipStoragePwdPromptEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
