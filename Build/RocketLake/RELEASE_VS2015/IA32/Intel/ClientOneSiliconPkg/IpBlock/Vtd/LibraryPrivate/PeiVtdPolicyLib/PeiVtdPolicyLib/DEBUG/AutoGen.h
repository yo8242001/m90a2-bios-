/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_78BA9696_EA3C_4B33_ACB9_8B8CF07C4F8C
#define _AUTOGENH_78BA9696_EA3C_4B33_ACB9_8B8CF07C4F8C

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gVtdConfigGuid;
extern EFI_GUID gIntelSiliconPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gSiPreMemPolicyPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdVTdPolicyPropertyMask  307U
#define _PCD_GET_MODE_8_PcdVTdPolicyPropertyMask  LibPcdGet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_GET_MODE_SIZE_PcdVTdPolicyPropertyMask  LibPcdGetSize(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_SET_MODE_8_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))
#define _PCD_SET_MODE_8_S_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8S(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))
#define _PCD_TOKEN_PcdVTdPeiDmaBufferSize  789U
extern const UINT32 _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSize;
#define _PCD_GET_MODE_32_PcdVTdPeiDmaBufferSize  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSize
//#define _PCD_SET_MODE_32_PcdVTdPeiDmaBufferSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdVTdPeiDmaBufferSize 0x04100000
#define _PCD_SIZE_PcdVTdPeiDmaBufferSize 4
#define _PCD_GET_MODE_SIZE_PcdVTdPeiDmaBufferSize _PCD_SIZE_PcdVTdPeiDmaBufferSize
#define _PCD_TOKEN_PcdVTdPeiDmaBufferSizeS3  790U
extern const UINT32 _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSizeS3;
#define _PCD_GET_MODE_32_PcdVTdPeiDmaBufferSizeS3  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSizeS3
//#define _PCD_SET_MODE_32_PcdVTdPeiDmaBufferSizeS3  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdVTdPeiDmaBufferSizeS3 0x00200000
#define _PCD_SIZE_PcdVTdPeiDmaBufferSizeS3 4
#define _PCD_GET_MODE_SIZE_PcdVTdPeiDmaBufferSizeS3 _PCD_SIZE_PcdVTdPeiDmaBufferSizeS3


#ifdef __cplusplus
}
#endif

#endif
