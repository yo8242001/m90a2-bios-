/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_E7D21F79_1126_4B45_987C_41FF30AC0EC2
#define _AUTOGENH_E7D21F79_1126_4B45_987C_41FF30AC0EC2

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gSiMemoryInfoDataGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSmbiosFabBoardName  413U
#define _PCD_GET_MODE_64_PcdSmbiosFabBoardName  LibPcdGet64(_PCD_TOKEN_PcdSmbiosFabBoardName)
#define _PCD_GET_MODE_SIZE_PcdSmbiosFabBoardName  LibPcdGetSize(_PCD_TOKEN_PcdSmbiosFabBoardName)
#define _PCD_SET_MODE_64_PcdSmbiosFabBoardName(Value)  LibPcdSet64(_PCD_TOKEN_PcdSmbiosFabBoardName, (Value))
#define _PCD_SET_MODE_64_S_PcdSmbiosFabBoardName(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSmbiosFabBoardName, (Value))
#define _PCD_TOKEN_PcdBoardName  30U
#define _PCD_GET_MODE_PTR_PcdBoardName  LibPcdGetPtr(_PCD_TOKEN_PcdBoardName)
#define _PCD_GET_MODE_SIZE_PcdBoardName  LibPcdGetSize(_PCD_TOKEN_PcdBoardName)
#define _PCD_SET_MODE_PTR_PcdBoardName(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdBoardName, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdBoardName(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdBoardName, (SizeOfBuffer), (Buffer))
#define _PCD_TOKEN_PcdPlatformFlavor  210U
#define _PCD_GET_MODE_8_PcdPlatformFlavor  LibPcdGet8(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_GET_MODE_SIZE_PcdPlatformFlavor  LibPcdGetSize(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_SET_MODE_8_PcdPlatformFlavor(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformFlavor(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_TOKEN_PcdBoardId  29U
#define _PCD_GET_MODE_16_PcdBoardId  LibPcdGet16(_PCD_TOKEN_PcdBoardId)
#define _PCD_GET_MODE_SIZE_PcdBoardId  LibPcdGetSize(_PCD_TOKEN_PcdBoardId)
#define _PCD_SET_MODE_16_PcdBoardId(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardId, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardId(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardId, (Value))
#define _PCD_TOKEN_PcdFuncBoardHookPlatformSetupOverride  399U
#define _PCD_GET_MODE_64_PcdFuncBoardHookPlatformSetupOverride  LibPcdGet64(_PCD_TOKEN_PcdFuncBoardHookPlatformSetupOverride)
#define _PCD_GET_MODE_SIZE_PcdFuncBoardHookPlatformSetupOverride  LibPcdGetSize(_PCD_TOKEN_PcdFuncBoardHookPlatformSetupOverride)
#define _PCD_SET_MODE_64_PcdFuncBoardHookPlatformSetupOverride(Value)  LibPcdSet64(_PCD_TOKEN_PcdFuncBoardHookPlatformSetupOverride, (Value))
#define _PCD_SET_MODE_64_S_PcdFuncBoardHookPlatformSetupOverride(Value)  LibPcdSet64S(_PCD_TOKEN_PcdFuncBoardHookPlatformSetupOverride, (Value))
#define _PCD_TOKEN_PcdGpioTier2WakeEnable  402U
#define _PCD_GET_MODE_BOOL_PcdGpioTier2WakeEnable  LibPcdGetBool(_PCD_TOKEN_PcdGpioTier2WakeEnable)
#define _PCD_GET_MODE_SIZE_PcdGpioTier2WakeEnable  LibPcdGetSize(_PCD_TOKEN_PcdGpioTier2WakeEnable)
#define _PCD_SET_MODE_BOOL_PcdGpioTier2WakeEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdGpioTier2WakeEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdGpioTier2WakeEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdGpioTier2WakeEnable, (Value))
#define _PCD_TOKEN_PcdM2SsdRootPort1Number  405U
#define _PCD_GET_MODE_8_PcdM2SsdRootPort1Number  LibPcdGet8(_PCD_TOKEN_PcdM2SsdRootPort1Number)
#define _PCD_GET_MODE_SIZE_PcdM2SsdRootPort1Number  LibPcdGetSize(_PCD_TOKEN_PcdM2SsdRootPort1Number)
#define _PCD_SET_MODE_8_PcdM2SsdRootPort1Number(Value)  LibPcdSet8(_PCD_TOKEN_PcdM2SsdRootPort1Number, (Value))
#define _PCD_SET_MODE_8_S_PcdM2SsdRootPort1Number(Value)  LibPcdSet8S(_PCD_TOKEN_PcdM2SsdRootPort1Number, (Value))
#define _PCD_TOKEN_PcdM2SsdRootPort2Number  406U
#define _PCD_GET_MODE_8_PcdM2SsdRootPort2Number  LibPcdGet8(_PCD_TOKEN_PcdM2SsdRootPort2Number)
#define _PCD_GET_MODE_SIZE_PcdM2SsdRootPort2Number  LibPcdGetSize(_PCD_TOKEN_PcdM2SsdRootPort2Number)
#define _PCD_SET_MODE_8_PcdM2SsdRootPort2Number(Value)  LibPcdSet8(_PCD_TOKEN_PcdM2SsdRootPort2Number, (Value))
#define _PCD_SET_MODE_8_S_PcdM2SsdRootPort2Number(Value)  LibPcdSet8S(_PCD_TOKEN_PcdM2SsdRootPort2Number, (Value))
#define _PCD_TOKEN_PcdM2SsdRootPort3Number  407U
#define _PCD_GET_MODE_8_PcdM2SsdRootPort3Number  LibPcdGet8(_PCD_TOKEN_PcdM2SsdRootPort3Number)
#define _PCD_GET_MODE_SIZE_PcdM2SsdRootPort3Number  LibPcdGetSize(_PCD_TOKEN_PcdM2SsdRootPort3Number)
#define _PCD_SET_MODE_8_PcdM2SsdRootPort3Number(Value)  LibPcdSet8(_PCD_TOKEN_PcdM2SsdRootPort3Number, (Value))
#define _PCD_SET_MODE_8_S_PcdM2SsdRootPort3Number(Value)  LibPcdSet8S(_PCD_TOKEN_PcdM2SsdRootPort3Number, (Value))
#define _PCD_TOKEN_PcdDimmPopulationError  397U
#define _PCD_GET_MODE_BOOL_PcdDimmPopulationError  LibPcdGetBool(_PCD_TOKEN_PcdDimmPopulationError)
#define _PCD_GET_MODE_SIZE_PcdDimmPopulationError  LibPcdGetSize(_PCD_TOKEN_PcdDimmPopulationError)
#define _PCD_SET_MODE_BOOL_PcdDimmPopulationError(Value)  LibPcdSetBool(_PCD_TOKEN_PcdDimmPopulationError, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdDimmPopulationError(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdDimmPopulationError, (Value))
#define _PCD_TOKEN_PcdEmbeddedEnable  819U
extern const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEmbeddedEnable 0x0
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable _PCD_SIZE_PcdEmbeddedEnable

EFI_STATUS
EFIAPI
DxeRklSMultiBoardInitLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


#ifdef __cplusplus
}
#endif

#endif
