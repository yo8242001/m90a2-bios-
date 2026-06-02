/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_C523609D_E354_416B_B24F_33468D4BD21D
#define _AUTOGENH_C523609D_E354_416B_B24F_33468D4BD21D

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gGopPolicyProtocolGuid;
extern EFI_GUID gGen12PolicyProtocolGuid;
extern EFI_GUID gGen9PolicyProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdIntelGopEnable  592U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdIntelGopEnable;
#define _PCD_GET_MODE_BOOL_PcdIntelGopEnable  _gPcd_FixedAtBuild_PcdIntelGopEnable
//#define _PCD_SET_MODE_BOOL_PcdIntelGopEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_TOKEN_PcdGraphicsVbtGuid  403U
#define _PCD_GET_MODE_PTR_PcdGraphicsVbtGuid  LibPcdGetPtr(_PCD_TOKEN_PcdGraphicsVbtGuid)
#define _PCD_GET_MODE_SIZE_PcdGraphicsVbtGuid  LibPcdGetSize(_PCD_TOKEN_PcdGraphicsVbtGuid)
#define _PCD_SET_MODE_PTR_PcdGraphicsVbtGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdGraphicsVbtGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdGraphicsVbtGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdGraphicsVbtGuid, (SizeOfBuffer), (Buffer))
#define _PCD_TOKEN_PcdResetOnMemoryTypeInformationChange  429U
#define _PCD_GET_MODE_BOOL_PcdResetOnMemoryTypeInformationChange  LibPcdGetBool(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange)
#define _PCD_GET_MODE_SIZE_PcdResetOnMemoryTypeInformationChange  LibPcdGetSize(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange)
#define _PCD_SET_MODE_BOOL_PcdResetOnMemoryTypeInformationChange(Value)  LibPcdSetBool(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdResetOnMemoryTypeInformationChange(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange, (Value))


#ifdef __cplusplus
}
#endif

#endif
