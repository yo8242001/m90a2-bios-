/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_CBEE7195_5EBD_460D_A714_A21CAD2AEF4D
#define _AUTOGENH_CBEE7195_5EBD_460D_A714_A21CAD2AEF4D

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gSetupVariableGuid;
extern GUID gBoardModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdHidI2cIntPad  404U
#define _PCD_GET_MODE_32_PcdHidI2cIntPad  LibPcdGet32(_PCD_TOKEN_PcdHidI2cIntPad)
#define _PCD_GET_MODE_SIZE_PcdHidI2cIntPad  LibPcdGetSize(_PCD_TOKEN_PcdHidI2cIntPad)
#define _PCD_SET_MODE_32_PcdHidI2cIntPad(Value)  LibPcdSet32(_PCD_TOKEN_PcdHidI2cIntPad, (Value))
#define _PCD_SET_MODE_32_S_PcdHidI2cIntPad(Value)  LibPcdSet32S(_PCD_TOKEN_PcdHidI2cIntPad, (Value))


#ifdef __cplusplus
}
#endif

#endif
