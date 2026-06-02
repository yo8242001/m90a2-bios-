/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_EE89F590_A816_4ac5_B3A9_1BC759B12439
#define _AUTOGENH_EE89F590_A816_4ac5_B3A9_1BC759B12439

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xEE89F590, 0xA816, 0x4ac5, {0xB3, 0xA9, 0x1B, 0xC7, 0x59, 0xB1, 0x24, 0x39}}

// Guids
extern EFI_GUID gIntelFitPkgTokenSpaceGuid;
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
extern EFI_GUID gEdkiiSmmPerformanceMeasurementProtocolGuid;
extern EFI_GUID gAmiGlobalVariableGuid;

// Protocols
extern EFI_GUID gSecureSMIFlashProtocolGuid;
extern EFI_GUID gEfiSmmBase2ProtocolGuid;
extern EFI_GUID gAmiSmmDebugServiceProtocolGuid;
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;
extern EFI_GUID gEfiSmmAccess2ProtocolGuid;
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

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gIntelFitPkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdBtgCheckMeSvnFlag  536870950U
#define _PCD_TOKEN_PcdBtgCheckMeSvnFlag  _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdBtgCheckMeSvnFlag
#define _PCD_GET_MODE_8_PcdBtgCheckMeSvnFlag  LibPcdGetEx8(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdBtgCheckMeSvnFlag)
#define _PCD_GET_MODE_SIZE_PcdBtgCheckMeSvnFlag LibPcdGetExSize(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdBtgCheckMeSvnFlag)
#define _PCD_SET_MODE_8_PcdBtgCheckMeSvnFlag(Value)  LibPcdSetEx8(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdBtgCheckMeSvnFlag, (Value))
#define _PCD_SET_MODE_8_S_PcdBtgCheckMeSvnFlag(Value)  LibPcdSetEx8S(&gIntelFitPkgTokenSpaceGuid, _PCD_TOKEN_PcdBtgCheckMeSvnFlag, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdBtgCheckMeSvnFlag_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gIntelFitPkgTokenSpaceGuid) ? _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdBtgCheckMeSvnFlag:0 \
  )

#define __PCD_PcdBtgCheckMeSvnFlag_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gIntelFitPkgTokenSpaceGuid) ? _PCD_TOKEN_gIntelFitPkgTokenSpaceGuid_PcdBtgCheckMeSvnFlag:0 \
  )
#define _PCD_TOKEN_EX_PcdBtgCheckMeSvnFlag(GuidPtr)   __PCD_PcdBtgCheckMeSvnFlag_ADDR_CMP(GuidPtr) ? __PCD_PcdBtgCheckMeSvnFlag_ADDR_CMP(GuidPtr) : __PCD_PcdBtgCheckMeSvnFlag_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
VerifyFwBootGuardEntryPoint (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
