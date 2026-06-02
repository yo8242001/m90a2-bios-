/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_B7016578_FA9A_4758_8F67_8746D839E083
#define _AUTOGENH_B7016578_FA9A_4758_8F67_8746D839E083

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gEfiPartTypeSystemPartGuid;
extern EFI_GUID gEfiFileSystemInfoGuid;
extern EFI_GUID gEfiFmpCapsuleGuid;
extern EFI_GUID gWindowsUxCapsuleGuid;
extern EFI_GUID gSysFwUpdateProgressGuid;
extern EFI_GUID gFmpDevicePlatformMonolithicGuid;
extern EFI_GUID gFmpDevicePlatformMeGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiSimpleFileSystemProtocolGuid;
extern EFI_GUID gEfiPciIoProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gPchSpiProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdFlashObbOffset  590U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashObbOffset;
#define _PCD_GET_MODE_32_PcdFlashObbOffset  _gPcd_FixedAtBuild_PcdFlashObbOffset
//#define _PCD_SET_MODE_32_PcdFlashObbOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashObbOffset 0x00000000
#define _PCD_SIZE_PcdFlashObbOffset 4
#define _PCD_GET_MODE_SIZE_PcdFlashObbOffset _PCD_SIZE_PcdFlashObbOffset
#define _PCD_TOKEN_PcdFlashObbBase  589U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashObbBase;
#define _PCD_GET_MODE_32_PcdFlashObbBase  _gPcd_FixedAtBuild_PcdFlashObbBase
//#define _PCD_SET_MODE_32_PcdFlashObbBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashObbBase 0x00000000
#define _PCD_SIZE_PcdFlashObbBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashObbBase _PCD_SIZE_PcdFlashObbBase
#define _PCD_TOKEN_PcdFlashObbSize  591U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashObbSize;
#define _PCD_GET_MODE_32_PcdFlashObbSize  _gPcd_FixedAtBuild_PcdFlashObbSize
//#define _PCD_SET_MODE_32_PcdFlashObbSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashObbSize 0x00000000
#define _PCD_SIZE_PcdFlashObbSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashObbSize _PCD_SIZE_PcdFlashObbSize
#define _PCD_TOKEN_PcdFlashIbbBase  584U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashIbbBase;
#define _PCD_GET_MODE_32_PcdFlashIbbBase  _gPcd_FixedAtBuild_PcdFlashIbbBase
//#define _PCD_SET_MODE_32_PcdFlashIbbBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashIbbBase 0x00000000
#define _PCD_SIZE_PcdFlashIbbBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashIbbBase _PCD_SIZE_PcdFlashIbbBase
#define _PCD_TOKEN_PcdFlashIbbRBase  586U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashIbbRBase;
#define _PCD_GET_MODE_32_PcdFlashIbbRBase  _gPcd_FixedAtBuild_PcdFlashIbbRBase
//#define _PCD_SET_MODE_32_PcdFlashIbbRBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashIbbRBase 0x00000000
#define _PCD_SIZE_PcdFlashIbbRBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashIbbRBase _PCD_SIZE_PcdFlashIbbRBase
#define _PCD_TOKEN_PcdFlashIbbSize  588U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashIbbSize;
#define _PCD_GET_MODE_32_PcdFlashIbbSize  _gPcd_FixedAtBuild_PcdFlashIbbSize
//#define _PCD_SET_MODE_32_PcdFlashIbbSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashIbbSize 0x00000000
#define _PCD_SIZE_PcdFlashIbbSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashIbbSize _PCD_SIZE_PcdFlashIbbSize
#define _PCD_TOKEN_PcdResiliencyEnable  836U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdResiliencyEnable;
#define _PCD_GET_MODE_BOOL_PcdResiliencyEnable  _gPcd_FixedAtBuild_PcdResiliencyEnable
//#define _PCD_SET_MODE_BOOL_PcdResiliencyEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdResiliencyEnable 0
#define _PCD_SIZE_PcdResiliencyEnable 1
#define _PCD_GET_MODE_SIZE_PcdResiliencyEnable _PCD_SIZE_PcdResiliencyEnable

EFI_STATUS
EFIAPI
SeamlessRecoverySupportLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


#ifdef __cplusplus
}
#endif

#endif
