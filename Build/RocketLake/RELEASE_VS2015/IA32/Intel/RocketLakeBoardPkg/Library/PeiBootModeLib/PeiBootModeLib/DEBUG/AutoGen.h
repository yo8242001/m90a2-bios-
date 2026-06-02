/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_31978A04_C7C2_4803_B304_499D562A5F49
#define _AUTOGENH_31978A04_C7C2_4803_B304_499D562A5F49

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gFastBootExceptionInfoHobGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gBootStateGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gChassisIntrudeDetHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;

// PPIs
extern EFI_GUID gPeiCapsulePpiGuid;
extern EFI_GUID gEfiPeiMasterBootModePpiGuid;
extern EFI_GUID gEfiPeiBootInNonS3ModePpiGuid;
extern EFI_GUID gEfiPeiBootInRecoveryModePpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdTcoBaseAddress  1004U
extern const UINT16 _gPcd_FixedAtBuild_PcdTcoBaseAddress;
#define _PCD_GET_MODE_16_PcdTcoBaseAddress  _gPcd_FixedAtBuild_PcdTcoBaseAddress
//#define _PCD_SET_MODE_16_PcdTcoBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTcoBaseAddress 0x400
#define _PCD_SIZE_PcdTcoBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdTcoBaseAddress _PCD_SIZE_PcdTcoBaseAddress
#define _PCD_TOKEN_PcdEcPresent  72U
#define _PCD_GET_MODE_BOOL_PcdEcPresent  LibPcdGetBool(_PCD_TOKEN_PcdEcPresent)
#define _PCD_GET_MODE_SIZE_PcdEcPresent  LibPcdGetSize(_PCD_TOKEN_PcdEcPresent)
#define _PCD_SET_MODE_BOOL_PcdEcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdEcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_TOKEN_PcdCapsuleEnable  852U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCapsuleEnable;
#define _PCD_GET_MODE_BOOL_PcdCapsuleEnable  _gPcd_FixedAtBuild_PcdCapsuleEnable
//#define _PCD_SET_MODE_BOOL_PcdCapsuleEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCapsuleEnable 0
#define _PCD_SIZE_PcdCapsuleEnable 1
#define _PCD_GET_MODE_SIZE_PcdCapsuleEnable _PCD_SIZE_PcdCapsuleEnable
#define _PCD_TOKEN_PcdPlatformFlavor  210U
#define _PCD_GET_MODE_8_PcdPlatformFlavor  LibPcdGet8(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_GET_MODE_SIZE_PcdPlatformFlavor  LibPcdGetSize(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_SET_MODE_8_PcdPlatformFlavor(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformFlavor(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_TOKEN_PcdSetupEnable  618U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdSetupEnable;
#define _PCD_GET_MODE_BOOL_PcdSetupEnable  _gPcd_FixedAtBuild_PcdSetupEnable
//#define _PCD_SET_MODE_BOOL_PcdSetupEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSetupEnable 1
#define _PCD_SIZE_PcdSetupEnable 1
#define _PCD_GET_MODE_SIZE_PcdSetupEnable _PCD_SIZE_PcdSetupEnable
#define _PCD_TOKEN_PcdRecoveryModeGpio  220U
#define _PCD_GET_MODE_64_PcdRecoveryModeGpio  LibPcdGet64(_PCD_TOKEN_PcdRecoveryModeGpio)
#define _PCD_GET_MODE_SIZE_PcdRecoveryModeGpio  LibPcdGetSize(_PCD_TOKEN_PcdRecoveryModeGpio)
#define _PCD_SET_MODE_64_PcdRecoveryModeGpio(Value)  LibPcdSet64(_PCD_TOKEN_PcdRecoveryModeGpio, (Value))
#define _PCD_SET_MODE_64_S_PcdRecoveryModeGpio(Value)  LibPcdSet64S(_PCD_TOKEN_PcdRecoveryModeGpio, (Value))
#define _PCD_TOKEN_PcdBoardType  34U
#define _PCD_GET_MODE_8_PcdBoardType  LibPcdGet8(_PCD_TOKEN_PcdBoardType)
#define _PCD_GET_MODE_SIZE_PcdBoardType  LibPcdGetSize(_PCD_TOKEN_PcdBoardType)
#define _PCD_SET_MODE_8_PcdBoardType(Value)  LibPcdSet8(_PCD_TOKEN_PcdBoardType, (Value))
#define _PCD_SET_MODE_8_S_PcdBoardType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBoardType, (Value))


#ifdef __cplusplus
}
#endif

#endif
