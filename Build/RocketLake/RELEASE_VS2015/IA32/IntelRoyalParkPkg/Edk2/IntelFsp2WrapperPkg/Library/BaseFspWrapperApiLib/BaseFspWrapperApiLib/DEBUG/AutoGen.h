/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_F42C789F_4D66_49AF_8C73_1AADC00437AC
#define _AUTOGENH_F42C789F_4D66_49AF_8C73_1AADC00437AC

#ifdef __cplusplus
extern "C" {
#endif

#include <Base.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern GUID gFspHeaderFileGuid;
extern GUID gIntelFsp2WrapperTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern GUID gIntelFsp2WrapperTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_PcdFspmBaseAddress  784U
extern const UINT32 _gPcd_FixedAtBuild_PcdFspmBaseAddress;
#define _PCD_GET_MODE_32_PcdFspmBaseAddress  _gPcd_FixedAtBuild_PcdFspmBaseAddress
//#define _PCD_SET_MODE_32_PcdFspmBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspmBaseAddress 0xffe69000
#define _PCD_SIZE_PcdFspmBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdFspmBaseAddress _PCD_SIZE_PcdFspmBaseAddress

#define _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress  4097U
#define _PCD_TOKEN_PcdFspsBaseAddress  _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress
#define _PCD_GET_MODE_32_PcdFspsBaseAddress  LibPcdGetEx32(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdFspsBaseAddress LibPcdGetExSize(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress)
#define _PCD_SET_MODE_32_PcdFspsBaseAddress(Value)  LibPcdSetEx32(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspsBaseAddress(Value)  LibPcdSetEx32S(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdFspsBaseAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gIntelFsp2WrapperTokenSpaceGuid) ? _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress:0 \
  )

#define __PCD_PcdFspsBaseAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gIntelFsp2WrapperTokenSpaceGuid) ? _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdFspsBaseAddress(GuidPtr)   __PCD_PcdFspsBaseAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdFspsBaseAddress_ADDR_CMP(GuidPtr) : __PCD_PcdFspsBaseAddress_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
