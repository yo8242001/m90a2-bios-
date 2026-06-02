/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_42AD7C5F_7CA2_435A_94E1_193D8FBBF712
#define _AUTOGENH_42AD7C5F_7CA2_435A_94E1_193D8FBBF712

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gBoardModuleTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdMrcRcompTarget  104U
#define _PCD_GET_MODE_32_PcdMrcRcompTarget  LibPcdGet32(_PCD_TOKEN_PcdMrcRcompTarget)
#define _PCD_GET_MODE_SIZE_PcdMrcRcompTarget  LibPcdGetSize(_PCD_TOKEN_PcdMrcRcompTarget)
#define _PCD_SET_MODE_32_PcdMrcRcompTarget(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcRcompTarget, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcRcompTarget(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcRcompTarget, (Value))
#define _PCD_TOKEN_PcdMrcDqByteMap  95U
#define _PCD_GET_MODE_32_PcdMrcDqByteMap  LibPcdGet32(_PCD_TOKEN_PcdMrcDqByteMap)
#define _PCD_GET_MODE_SIZE_PcdMrcDqByteMap  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqByteMap)
#define _PCD_SET_MODE_32_PcdMrcDqByteMap(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqByteMap, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqByteMap(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqByteMap, (Value))
#define _PCD_TOKEN_PcdMrcDqByteMapSize  96U
#define _PCD_GET_MODE_16_PcdMrcDqByteMapSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqByteMapSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqByteMapSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqByteMapSize)
#define _PCD_SET_MODE_16_PcdMrcDqByteMapSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqByteMapSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqByteMapSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqByteMapSize, (Value))
#define _PCD_TOKEN_PcdMrcDqsMapCpu2Dram  101U
#define _PCD_GET_MODE_32_PcdMrcDqsMapCpu2Dram  LibPcdGet32(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram)
#define _PCD_GET_MODE_SIZE_PcdMrcDqsMapCpu2Dram  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram)
#define _PCD_SET_MODE_32_PcdMrcDqsMapCpu2Dram(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqsMapCpu2Dram(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram, (Value))
#define _PCD_TOKEN_PcdMrcDqsMapCpu2DramSize  102U
#define _PCD_GET_MODE_16_PcdMrcDqsMapCpu2DramSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqsMapCpu2DramSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize)
#define _PCD_SET_MODE_16_PcdMrcDqsMapCpu2DramSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqsMapCpu2DramSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize, (Value))
#define _PCD_TOKEN_PcdMrcSpdData  121U
#define _PCD_GET_MODE_32_PcdMrcSpdData  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData)
#define _PCD_SET_MODE_32_PcdMrcSpdData(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData, (Value))
#define _PCD_TOKEN_PcdMrcSpdDataSize  126U
#define _PCD_GET_MODE_16_PcdMrcSpdDataSize  LibPcdGet16(_PCD_TOKEN_PcdMrcSpdDataSize)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdDataSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdDataSize)
#define _PCD_SET_MODE_16_PcdMrcSpdDataSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcSpdDataSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcSpdDataSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcSpdDataSize, (Value))


#ifdef __cplusplus
}
#endif

#endif
