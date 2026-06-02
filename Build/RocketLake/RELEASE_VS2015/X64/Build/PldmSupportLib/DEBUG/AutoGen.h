/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_00000000_0000_0000_0000_000000000000
#define _AUTOGENH_00000000_0000_0000_0000_000000000000

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gEfiPldmTokenGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdSignalSetupEnterGuidBeforeImport  431U
#define _PCD_GET_MODE_BOOL_PcdSignalSetupEnterGuidBeforeImport  LibPcdGetBool(_PCD_TOKEN_PcdSignalSetupEnterGuidBeforeImport)
#define _PCD_GET_MODE_SIZE_PcdSignalSetupEnterGuidBeforeImport  LibPcdGetSize(_PCD_TOKEN_PcdSignalSetupEnterGuidBeforeImport)
#define _PCD_SET_MODE_BOOL_PcdSignalSetupEnterGuidBeforeImport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSignalSetupEnterGuidBeforeImport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSignalSetupEnterGuidBeforeImport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSignalSetupEnterGuidBeforeImport, (Value))


#ifdef __cplusplus
}
#endif

#endif
