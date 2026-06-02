/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_7BB04CDC_4A95_3816_37F9_F2BEA7E29970
#define _AUTOGENH_7BB04CDC_4A95_3816_37F9_F2BEA7E29970

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gMeBiosPayloadHobGuid;
extern EFI_GUID gMeFwHobGuid;
extern EFI_GUID gMePreMemPolicyHobGuid;
extern EFI_GUID gMePolicyHobGuid;
extern EFI_GUID gAmtPolicyHobGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gAmtPeiConfigGuid;
extern EFI_GUID gMeFirmwareVersionHobGuid;
extern EFI_GUID gMeSavedPmconHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gSiPolicyPpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;
extern EFI_GUID gHeciPpiGuid;
extern EFI_GUID gMbpSensitivePpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gSiPkgTokenSpaceGuid;

// PCD definitions

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress  2097154U
#define _PCD_TOKEN_PcdSiPciExpressBaseAddress  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress
#define _PCD_GET_MODE_64_PcdSiPciExpressBaseAddress  LibPcdGetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdSiPciExpressBaseAddress LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_SET_MODE_64_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_TOKEN_PcdFwStsSmbiosType  939U
extern volatile  UINT8  _gPcd_BinaryPatch_PcdFwStsSmbiosType;
#define _PCD_GET_MODE_8_PcdFwStsSmbiosType  _gPcd_BinaryPatch_PcdFwStsSmbiosType
#define _PCD_SET_MODE_8_PcdFwStsSmbiosType(Value)  (_gPcd_BinaryPatch_PcdFwStsSmbiosType = (Value))
#define _PCD_SET_MODE_8_S_PcdFwStsSmbiosType(Value)  ((_gPcd_BinaryPatch_PcdFwStsSmbiosType = (Value)), RETURN_SUCCESS)
#define _PCD_PATCHABLE_PcdFwStsSmbiosType_SIZE 1
#define _PCD_GET_MODE_SIZE_PcdFwStsSmbiosType _gPcd_BinaryPatch_Size_PcdFwStsSmbiosType
extern UINTN _gPcd_BinaryPatch_Size_PcdFwStsSmbiosType; 
#define _PCD_TOKEN_PcdSiliconInitTempMemBaseAddr  980U
extern const UINT32 _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr;
#define _PCD_GET_MODE_32_PcdSiliconInitTempMemBaseAddr  _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr
//#define _PCD_SET_MODE_32_PcdSiliconInitTempMemBaseAddr  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitTempMemBaseAddr 0xFE600000
#define _PCD_SIZE_PcdSiliconInitTempMemBaseAddr 4
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempMemBaseAddr _PCD_SIZE_PcdSiliconInitTempMemBaseAddr
#define _PCD_TOKEN_PcdAmtEnable  911U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdAmtEnable;
#define _PCD_GET_MODE_BOOL_PcdAmtEnable  _gPcd_FixedAtBuild_PcdAmtEnable
//#define _PCD_SET_MODE_BOOL_PcdAmtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdAmtEnable 1
#define _PCD_SIZE_PcdAmtEnable 1
#define _PCD_GET_MODE_SIZE_PcdAmtEnable _PCD_SIZE_PcdAmtEnable
#define _PCD_TOKEN_PcdFspBinaryEnable  936U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdFspBinaryEnable;
#define _PCD_GET_MODE_BOOL_PcdFspBinaryEnable  _gPcd_FixedAtBuild_PcdFspBinaryEnable
//#define _PCD_SET_MODE_BOOL_PcdFspBinaryEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspBinaryEnable 0
#define _PCD_SIZE_PcdFspBinaryEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspBinaryEnable _PCD_SIZE_PcdFspBinaryEnable

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )

#define __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gSiPkgTokenSpaceGuid) ? _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress:0 \
  )
#define _PCD_TOKEN_EX_PcdSiPciExpressBaseAddress(GuidPtr)   __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) ? __PCD_PcdSiPciExpressBaseAddress_ADDR_CMP(GuidPtr) : __PCD_PcdSiPciExpressBaseAddress_VAL_CMP(GuidPtr)  


#ifdef __cplusplus
}
#endif

#endif
