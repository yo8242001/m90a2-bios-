/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_F24CC210_DAD9_44E1_9F7E_B1CE05D22A36
#define _AUTOGENH_F24CC210_DAD9_44E1_9F7E_B1CE05D22A36

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdPciExpressBaseAddress  684U
extern const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciExpressBaseAddress 0xE0000000
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress _PCD_SIZE_PcdPciExpressBaseAddress
#define _PCD_TOKEN_PcdPciReservedIobase  738U
extern const UINT16 _gPcd_FixedAtBuild_PcdPciReservedIobase;
#define _PCD_GET_MODE_16_PcdPciReservedIobase  _gPcd_FixedAtBuild_PcdPciReservedIobase
//#define _PCD_SET_MODE_16_PcdPciReservedIobase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciReservedIobase 0x2000
#define _PCD_SIZE_PcdPciReservedIobase 2
#define _PCD_GET_MODE_SIZE_PcdPciReservedIobase _PCD_SIZE_PcdPciReservedIobase
#define _PCD_TOKEN_PcdPciReservedIoLimit  737U
extern const UINT16 _gPcd_FixedAtBuild_PcdPciReservedIoLimit;
#define _PCD_GET_MODE_16_PcdPciReservedIoLimit  _gPcd_FixedAtBuild_PcdPciReservedIoLimit
//#define _PCD_SET_MODE_16_PcdPciReservedIoLimit  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciReservedIoLimit 0xFFFF
#define _PCD_SIZE_PcdPciReservedIoLimit 2
#define _PCD_GET_MODE_SIZE_PcdPciReservedIoLimit _PCD_SIZE_PcdPciReservedIoLimit
#define _PCD_TOKEN_PcdPciReservedMemBase  311U
#define _PCD_GET_MODE_32_PcdPciReservedMemBase  LibPcdGet32(_PCD_TOKEN_PcdPciReservedMemBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemBase)
#define _PCD_SET_MODE_32_PcdPciReservedMemBase(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedMemBase, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedMemBase(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedMemBase, (Value))
#define _PCD_TOKEN_PcdPciReservedMemLimit  312U
#define _PCD_GET_MODE_32_PcdPciReservedMemLimit  LibPcdGet32(_PCD_TOKEN_PcdPciReservedMemLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemLimit)
#define _PCD_SET_MODE_32_PcdPciReservedMemLimit(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedMemLimit, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedMemLimit(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedMemLimit, (Value))
#define _PCD_TOKEN_PcdPciReservedMemAbove4GBBase  309U
#define _PCD_GET_MODE_64_PcdPciReservedMemAbove4GBBase  LibPcdGet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemAbove4GBBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase)
#define _PCD_SET_MODE_64_PcdPciReservedMemAbove4GBBase(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedMemAbove4GBBase(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedMemAbove4GBBase, (Value))
#define _PCD_TOKEN_PcdPciReservedMemAbove4GBLimit  310U
#define _PCD_GET_MODE_64_PcdPciReservedMemAbove4GBLimit  LibPcdGet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedMemAbove4GBLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit)
#define _PCD_SET_MODE_64_PcdPciReservedMemAbove4GBLimit(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedMemAbove4GBLimit(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedMemAbove4GBLimit, (Value))
#define _PCD_TOKEN_PcdPciReservedPMemBase  315U
#define _PCD_GET_MODE_32_PcdPciReservedPMemBase  LibPcdGet32(_PCD_TOKEN_PcdPciReservedPMemBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemBase)
#define _PCD_SET_MODE_32_PcdPciReservedPMemBase(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedPMemBase, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedPMemBase(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedPMemBase, (Value))
#define _PCD_TOKEN_PcdPciReservedPMemLimit  316U
#define _PCD_GET_MODE_32_PcdPciReservedPMemLimit  LibPcdGet32(_PCD_TOKEN_PcdPciReservedPMemLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemLimit)
#define _PCD_SET_MODE_32_PcdPciReservedPMemLimit(Value)  LibPcdSet32(_PCD_TOKEN_PcdPciReservedPMemLimit, (Value))
#define _PCD_SET_MODE_32_S_PcdPciReservedPMemLimit(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPciReservedPMemLimit, (Value))
#define _PCD_TOKEN_PcdPciReservedPMemAbove4GBBase  313U
#define _PCD_GET_MODE_64_PcdPciReservedPMemAbove4GBBase  LibPcdGet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemAbove4GBBase  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase)
#define _PCD_SET_MODE_64_PcdPciReservedPMemAbove4GBBase(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedPMemAbove4GBBase(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedPMemAbove4GBBase, (Value))
#define _PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit  314U
#define _PCD_GET_MODE_64_PcdPciReservedPMemAbove4GBLimit  LibPcdGet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit)
#define _PCD_GET_MODE_SIZE_PcdPciReservedPMemAbove4GBLimit  LibPcdGetSize(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit)
#define _PCD_SET_MODE_64_PcdPciReservedPMemAbove4GBLimit(Value)  LibPcdSet64(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit, (Value))
#define _PCD_SET_MODE_64_S_PcdPciReservedPMemAbove4GBLimit(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPciReservedPMemAbove4GBLimit, (Value))
#define _PCD_TOKEN_PcdPciDmaAbove4G  735U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdPciDmaAbove4G;
#define _PCD_GET_MODE_BOOL_PcdPciDmaAbove4G  _gPcd_FixedAtBuild_PcdPciDmaAbove4G
//#define _PCD_SET_MODE_BOOL_PcdPciDmaAbove4G  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciDmaAbove4G 0
#define _PCD_SIZE_PcdPciDmaAbove4G 1
#define _PCD_GET_MODE_SIZE_PcdPciDmaAbove4G _PCD_SIZE_PcdPciDmaAbove4G
#define _PCD_TOKEN_PcdPciNoExtendedConfigSpace  736U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdPciNoExtendedConfigSpace;
#define _PCD_GET_MODE_BOOL_PcdPciNoExtendedConfigSpace  _gPcd_FixedAtBuild_PcdPciNoExtendedConfigSpace
//#define _PCD_SET_MODE_BOOL_PcdPciNoExtendedConfigSpace  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciNoExtendedConfigSpace 0
#define _PCD_SIZE_PcdPciNoExtendedConfigSpace 1
#define _PCD_GET_MODE_SIZE_PcdPciNoExtendedConfigSpace _PCD_SIZE_PcdPciNoExtendedConfigSpace
#define _PCD_TOKEN_PcdPciResourceAssigned  739U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdPciResourceAssigned;
#define _PCD_GET_MODE_BOOL_PcdPciResourceAssigned  _gPcd_FixedAtBuild_PcdPciResourceAssigned
//#define _PCD_SET_MODE_BOOL_PcdPciResourceAssigned  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdPciResourceAssigned 0
#define _PCD_SIZE_PcdPciResourceAssigned 1
#define _PCD_GET_MODE_SIZE_PcdPciResourceAssigned _PCD_SIZE_PcdPciResourceAssigned
#define _PCD_TOKEN_PcdPciSegmentCount  317U
#define _PCD_GET_MODE_8_PcdPciSegmentCount  LibPcdGet8(_PCD_TOKEN_PcdPciSegmentCount)
#define _PCD_GET_MODE_SIZE_PcdPciSegmentCount  LibPcdGetSize(_PCD_TOKEN_PcdPciSegmentCount)
#define _PCD_SET_MODE_8_PcdPciSegmentCount(Value)  LibPcdSet8(_PCD_TOKEN_PcdPciSegmentCount, (Value))
#define _PCD_SET_MODE_8_S_PcdPciSegmentCount(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPciSegmentCount, (Value))


#ifdef __cplusplus
}
#endif

#endif
