/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_A9178EA8_8166_475b_93E1_61DFB97257F3
#define _AUTOGENH_A9178EA8_8166_475b_93E1_61DFB97257F3

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gSaSetupVariableGuid;
extern EFI_GUID gCpuSetupVariableGuid;
extern EFI_GUID gPchSetupVariableGuid;
extern EFI_GUID gMeSetupVariableGuid;
extern EFI_GUID gSiSetupVariableGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSetupConfigPatchTable  450U
#define _PCD_GET_MODE_64_PcdSetupConfigPatchTable  LibPcdGet64(_PCD_TOKEN_PcdSetupConfigPatchTable)
#define _PCD_GET_MODE_SIZE_PcdSetupConfigPatchTable  LibPcdGetSize(_PCD_TOKEN_PcdSetupConfigPatchTable)
#define _PCD_SET_MODE_64_PcdSetupConfigPatchTable(Value)  LibPcdSet64(_PCD_TOKEN_PcdSetupConfigPatchTable, (Value))
#define _PCD_SET_MODE_64_S_PcdSetupConfigPatchTable(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSetupConfigPatchTable, (Value))
#define _PCD_TOKEN_PcdSetupConfigPatchTableSize  451U
#define _PCD_GET_MODE_64_PcdSetupConfigPatchTableSize  LibPcdGet64(_PCD_TOKEN_PcdSetupConfigPatchTableSize)
#define _PCD_GET_MODE_SIZE_PcdSetupConfigPatchTableSize  LibPcdGetSize(_PCD_TOKEN_PcdSetupConfigPatchTableSize)
#define _PCD_SET_MODE_64_PcdSetupConfigPatchTableSize(Value)  LibPcdSet64(_PCD_TOKEN_PcdSetupConfigPatchTableSize, (Value))
#define _PCD_SET_MODE_64_S_PcdSetupConfigPatchTableSize(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSetupConfigPatchTableSize, (Value))
#define _PCD_TOKEN_PcdSaSetupConfigPatchTable  448U
#define _PCD_GET_MODE_64_PcdSaSetupConfigPatchTable  LibPcdGet64(_PCD_TOKEN_PcdSaSetupConfigPatchTable)
#define _PCD_GET_MODE_SIZE_PcdSaSetupConfigPatchTable  LibPcdGetSize(_PCD_TOKEN_PcdSaSetupConfigPatchTable)
#define _PCD_SET_MODE_64_PcdSaSetupConfigPatchTable(Value)  LibPcdSet64(_PCD_TOKEN_PcdSaSetupConfigPatchTable, (Value))
#define _PCD_SET_MODE_64_S_PcdSaSetupConfigPatchTable(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSaSetupConfigPatchTable, (Value))
#define _PCD_TOKEN_PcdSaSetupConfigPatchTableSize  449U
#define _PCD_GET_MODE_64_PcdSaSetupConfigPatchTableSize  LibPcdGet64(_PCD_TOKEN_PcdSaSetupConfigPatchTableSize)
#define _PCD_GET_MODE_SIZE_PcdSaSetupConfigPatchTableSize  LibPcdGetSize(_PCD_TOKEN_PcdSaSetupConfigPatchTableSize)
#define _PCD_SET_MODE_64_PcdSaSetupConfigPatchTableSize(Value)  LibPcdSet64(_PCD_TOKEN_PcdSaSetupConfigPatchTableSize, (Value))
#define _PCD_SET_MODE_64_S_PcdSaSetupConfigPatchTableSize(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSaSetupConfigPatchTableSize, (Value))
#define _PCD_TOKEN_PcdCpuSetupConfigPatchTable  439U
#define _PCD_GET_MODE_64_PcdCpuSetupConfigPatchTable  LibPcdGet64(_PCD_TOKEN_PcdCpuSetupConfigPatchTable)
#define _PCD_GET_MODE_SIZE_PcdCpuSetupConfigPatchTable  LibPcdGetSize(_PCD_TOKEN_PcdCpuSetupConfigPatchTable)
#define _PCD_SET_MODE_64_PcdCpuSetupConfigPatchTable(Value)  LibPcdSet64(_PCD_TOKEN_PcdCpuSetupConfigPatchTable, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuSetupConfigPatchTable(Value)  LibPcdSet64S(_PCD_TOKEN_PcdCpuSetupConfigPatchTable, (Value))
#define _PCD_TOKEN_PcdCpuSetupConfigPatchTableSize  440U
#define _PCD_GET_MODE_64_PcdCpuSetupConfigPatchTableSize  LibPcdGet64(_PCD_TOKEN_PcdCpuSetupConfigPatchTableSize)
#define _PCD_GET_MODE_SIZE_PcdCpuSetupConfigPatchTableSize  LibPcdGetSize(_PCD_TOKEN_PcdCpuSetupConfigPatchTableSize)
#define _PCD_SET_MODE_64_PcdCpuSetupConfigPatchTableSize(Value)  LibPcdSet64(_PCD_TOKEN_PcdCpuSetupConfigPatchTableSize, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuSetupConfigPatchTableSize(Value)  LibPcdSet64S(_PCD_TOKEN_PcdCpuSetupConfigPatchTableSize, (Value))
#define _PCD_TOKEN_PcdPchSetupConfigPatchTable  444U
#define _PCD_GET_MODE_64_PcdPchSetupConfigPatchTable  LibPcdGet64(_PCD_TOKEN_PcdPchSetupConfigPatchTable)
#define _PCD_GET_MODE_SIZE_PcdPchSetupConfigPatchTable  LibPcdGetSize(_PCD_TOKEN_PcdPchSetupConfigPatchTable)
#define _PCD_SET_MODE_64_PcdPchSetupConfigPatchTable(Value)  LibPcdSet64(_PCD_TOKEN_PcdPchSetupConfigPatchTable, (Value))
#define _PCD_SET_MODE_64_S_PcdPchSetupConfigPatchTable(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPchSetupConfigPatchTable, (Value))
#define _PCD_TOKEN_PcdPchSetupConfigPatchTableSize  445U
#define _PCD_GET_MODE_64_PcdPchSetupConfigPatchTableSize  LibPcdGet64(_PCD_TOKEN_PcdPchSetupConfigPatchTableSize)
#define _PCD_GET_MODE_SIZE_PcdPchSetupConfigPatchTableSize  LibPcdGetSize(_PCD_TOKEN_PcdPchSetupConfigPatchTableSize)
#define _PCD_SET_MODE_64_PcdPchSetupConfigPatchTableSize(Value)  LibPcdSet64(_PCD_TOKEN_PcdPchSetupConfigPatchTableSize, (Value))
#define _PCD_SET_MODE_64_S_PcdPchSetupConfigPatchTableSize(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPchSetupConfigPatchTableSize, (Value))
#define _PCD_TOKEN_PcdMeSetupConfigPatchTable  442U
#define _PCD_GET_MODE_64_PcdMeSetupConfigPatchTable  LibPcdGet64(_PCD_TOKEN_PcdMeSetupConfigPatchTable)
#define _PCD_GET_MODE_SIZE_PcdMeSetupConfigPatchTable  LibPcdGetSize(_PCD_TOKEN_PcdMeSetupConfigPatchTable)
#define _PCD_SET_MODE_64_PcdMeSetupConfigPatchTable(Value)  LibPcdSet64(_PCD_TOKEN_PcdMeSetupConfigPatchTable, (Value))
#define _PCD_SET_MODE_64_S_PcdMeSetupConfigPatchTable(Value)  LibPcdSet64S(_PCD_TOKEN_PcdMeSetupConfigPatchTable, (Value))
#define _PCD_TOKEN_PcdMeSetupConfigPatchTableSize  443U
#define _PCD_GET_MODE_64_PcdMeSetupConfigPatchTableSize  LibPcdGet64(_PCD_TOKEN_PcdMeSetupConfigPatchTableSize)
#define _PCD_GET_MODE_SIZE_PcdMeSetupConfigPatchTableSize  LibPcdGetSize(_PCD_TOKEN_PcdMeSetupConfigPatchTableSize)
#define _PCD_SET_MODE_64_PcdMeSetupConfigPatchTableSize(Value)  LibPcdSet64(_PCD_TOKEN_PcdMeSetupConfigPatchTableSize, (Value))
#define _PCD_SET_MODE_64_S_PcdMeSetupConfigPatchTableSize(Value)  LibPcdSet64S(_PCD_TOKEN_PcdMeSetupConfigPatchTableSize, (Value))


#ifdef __cplusplus
}
#endif

#endif
