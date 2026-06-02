/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_C83FFB89_B694_4319_Bf5D_C5DDF39C86A8
#define _AUTOGENH_C83FFB89_B694_4319_Bf5D_C5DDF39C86A8

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gIntelFitPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdBtgHeap  302U
#define _PCD_GET_MODE_32_PcdBtgHeap  LibPcdGet32(_PCD_TOKEN_PcdBtgHeap)
#define _PCD_GET_MODE_SIZE_PcdBtgHeap  LibPcdGetSize(_PCD_TOKEN_PcdBtgHeap)
#define _PCD_SET_MODE_32_PcdBtgHeap(Value)  LibPcdSet32(_PCD_TOKEN_PcdBtgHeap, (Value))
#define _PCD_SET_MODE_32_S_PcdBtgHeap(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBtgHeap, (Value))
#define _PCD_TOKEN_PcdBtgHeapSize  303U
#define _PCD_GET_MODE_32_PcdBtgHeapSize  LibPcdGet32(_PCD_TOKEN_PcdBtgHeapSize)
#define _PCD_GET_MODE_SIZE_PcdBtgHeapSize  LibPcdGetSize(_PCD_TOKEN_PcdBtgHeapSize)
#define _PCD_SET_MODE_32_PcdBtgHeapSize(Value)  LibPcdSet32(_PCD_TOKEN_PcdBtgHeapSize, (Value))
#define _PCD_SET_MODE_32_S_PcdBtgHeapSize(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBtgHeapSize, (Value))
#define _PCD_TOKEN_PcdBtgFirstDesc  301U
#define _PCD_GET_MODE_32_PcdBtgFirstDesc  LibPcdGet32(_PCD_TOKEN_PcdBtgFirstDesc)
#define _PCD_GET_MODE_SIZE_PcdBtgFirstDesc  LibPcdGetSize(_PCD_TOKEN_PcdBtgFirstDesc)
#define _PCD_SET_MODE_32_PcdBtgFirstDesc(Value)  LibPcdSet32(_PCD_TOKEN_PcdBtgFirstDesc, (Value))
#define _PCD_SET_MODE_32_S_PcdBtgFirstDesc(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBtgFirstDesc, (Value))
#define _PCD_TOKEN_PcdBtgCurDesc  300U
#define _PCD_GET_MODE_32_PcdBtgCurDesc  LibPcdGet32(_PCD_TOKEN_PcdBtgCurDesc)
#define _PCD_GET_MODE_SIZE_PcdBtgCurDesc  LibPcdGetSize(_PCD_TOKEN_PcdBtgCurDesc)
#define _PCD_SET_MODE_32_PcdBtgCurDesc(Value)  LibPcdSet32(_PCD_TOKEN_PcdBtgCurDesc, (Value))
#define _PCD_SET_MODE_32_S_PcdBtgCurDesc(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBtgCurDesc, (Value))


#ifdef __cplusplus
}
#endif

#endif
