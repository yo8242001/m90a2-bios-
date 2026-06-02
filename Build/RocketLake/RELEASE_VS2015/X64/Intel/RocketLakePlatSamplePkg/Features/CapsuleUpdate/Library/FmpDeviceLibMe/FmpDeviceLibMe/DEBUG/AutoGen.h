/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_049EFD4D_BEF5_494D_89DE_C2FA0648B622
#define _AUTOGENH_049EFD4D_BEF5_494D_89DE_C2FA0648B622

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gSysFwMeLsvSvnGuid;
extern EFI_GUID gFmpDeviceMeFwTglLpConsGuid;
extern EFI_GUID gFmpDeviceMeFwTglHConsGuid;
extern EFI_GUID gFmpDeviceMeFwTglLpCorpGuid;
extern EFI_GUID gFmpDeviceMeFwTglHCorpGuid;
extern EFI_GUID gFmpDevicePkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdFmpDeviceBuildTimeLowestSupportedVersion  719U
extern const UINT32 _gPcd_FixedAtBuild_PcdFmpDeviceBuildTimeLowestSupportedVersion;
#define _PCD_GET_MODE_32_PcdFmpDeviceBuildTimeLowestSupportedVersion  _gPcd_FixedAtBuild_PcdFmpDeviceBuildTimeLowestSupportedVersion
//#define _PCD_SET_MODE_32_PcdFmpDeviceBuildTimeLowestSupportedVersion  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFmpDeviceBuildTimeLowestSupportedVersion 0x0
#define _PCD_SIZE_PcdFmpDeviceBuildTimeLowestSupportedVersion 4
#define _PCD_GET_MODE_SIZE_PcdFmpDeviceBuildTimeLowestSupportedVersion _PCD_SIZE_PcdFmpDeviceBuildTimeLowestSupportedVersion
#define _PCD_TOKEN_PcdSystemFirmwareFmpSupportedMode  789U
extern volatile  UINT8  _gPcd_BinaryPatch_PcdSystemFirmwareFmpSupportedMode;
#define _PCD_GET_MODE_8_PcdSystemFirmwareFmpSupportedMode  _gPcd_BinaryPatch_PcdSystemFirmwareFmpSupportedMode
#define _PCD_SET_MODE_8_PcdSystemFirmwareFmpSupportedMode(Value)  (_gPcd_BinaryPatch_PcdSystemFirmwareFmpSupportedMode = (Value))
#define _PCD_SET_MODE_8_S_PcdSystemFirmwareFmpSupportedMode(Value)  ((_gPcd_BinaryPatch_PcdSystemFirmwareFmpSupportedMode = (Value)), RETURN_SUCCESS)
#define _PCD_PATCHABLE_PcdSystemFirmwareFmpSupportedMode_SIZE 1
#define _PCD_GET_MODE_SIZE_PcdSystemFirmwareFmpSupportedMode _gPcd_BinaryPatch_Size_PcdSystemFirmwareFmpSupportedMode
extern UINTN _gPcd_BinaryPatch_Size_PcdSystemFirmwareFmpSupportedMode; 
#define _PCD_TOKEN_PcdMeResiliencyEnable  770U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdMeResiliencyEnable;
#define _PCD_GET_MODE_BOOL_PcdMeResiliencyEnable  _gPcd_FixedAtBuild_PcdMeResiliencyEnable
//#define _PCD_SET_MODE_BOOL_PcdMeResiliencyEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdMeResiliencyEnable 1
#define _PCD_SIZE_PcdMeResiliencyEnable 1
#define _PCD_GET_MODE_SIZE_PcdMeResiliencyEnable _PCD_SIZE_PcdMeResiliencyEnable

EFI_STATUS
EFIAPI
FmpDeviceLibMeConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


#ifdef __cplusplus
}
#endif

#endif
