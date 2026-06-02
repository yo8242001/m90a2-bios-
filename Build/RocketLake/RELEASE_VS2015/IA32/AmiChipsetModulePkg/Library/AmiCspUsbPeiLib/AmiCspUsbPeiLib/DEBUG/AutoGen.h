/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_61212F19_F01E_41c3_816F_0BB3812510C9
#define _AUTOGENH_61212F19_F01E_41c3_816F_0BB3812510C9

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gIntelSiliconPkgTokenSpaceGuid;
extern EFI_GUID gAmiUsbPkgTokenSpaceGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gAmiUsbPkgTokenSpaceGuid;

// PCD definitions
#define _PCD_TOKEN_PcdVTdPolicyPropertyMask  307U
#define _PCD_GET_MODE_8_PcdVTdPolicyPropertyMask  LibPcdGet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_GET_MODE_SIZE_PcdVTdPolicyPropertyMask  LibPcdGetSize(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_SET_MODE_8_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))
#define _PCD_SET_MODE_8_S_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8S(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))

#define _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEdkiiIommuPpiSupport  74U
#define _PCD_TOKEN_AmiPcdUsbPeiEdkiiIommuPpiSupport  _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEdkiiIommuPpiSupport
#define _PCD_GET_MODE_BOOL_AmiPcdUsbPeiEdkiiIommuPpiSupport  LibPcdGetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEdkiiIommuPpiSupport)
#define _PCD_GET_MODE_SIZE_AmiPcdUsbPeiEdkiiIommuPpiSupport LibPcdGetExSize(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEdkiiIommuPpiSupport)
#define _PCD_SET_MODE_BOOL_AmiPcdUsbPeiEdkiiIommuPpiSupport(Value)  LibPcdSetExBool(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEdkiiIommuPpiSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_AmiPcdUsbPeiEdkiiIommuPpiSupport(Value)  LibPcdSetExBoolS(&gAmiUsbPkgTokenSpaceGuid, _PCD_TOKEN_AmiPcdUsbPeiEdkiiIommuPpiSupport, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_AmiPcdUsbPeiEdkiiIommuPpiSupport_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEdkiiIommuPpiSupport:0 \
  )

#define __PCD_AmiPcdUsbPeiEdkiiIommuPpiSupport_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gAmiUsbPkgTokenSpaceGuid) ? _PCD_TOKEN_gAmiUsbPkgTokenSpaceGuid_AmiPcdUsbPeiEdkiiIommuPpiSupport:0 \
  )
#define _PCD_TOKEN_EX_AmiPcdUsbPeiEdkiiIommuPpiSupport(GuidPtr)   __PCD_AmiPcdUsbPeiEdkiiIommuPpiSupport_ADDR_CMP(GuidPtr) ? __PCD_AmiPcdUsbPeiEdkiiIommuPpiSupport_ADDR_CMP(GuidPtr) : __PCD_AmiPcdUsbPeiEdkiiIommuPpiSupport_VAL_CMP(GuidPtr)  

EFI_STATUS
EFIAPI
AmiCspUsbPeiLibConstructor (
  IN       EFI_PEI_FILE_HANDLE       FileHandle,
  IN CONST EFI_PEI_SERVICES          **PeiServices
  );


#ifdef __cplusplus
}
#endif

#endif
