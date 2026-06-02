/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_F2005E7E_59E2_4E62_BFBB_6325AFF6AE5A
#define _AUTOGENH_F2005E7E_59E2_4E62_BFBB_6325AFF6AE5A

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gHdaExternalNhltTableGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiAcpiTableProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdAcpiDefaultOemTableId  295U
#define _PCD_GET_MODE_64_PcdAcpiDefaultOemTableId  LibPcdGet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemTableId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_SET_MODE_64_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))
#define _PCD_SET_MODE_64_S_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64S(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))
#define _PCD_TOKEN_PcdAcpiDefaultCreatorId  425U
#define _PCD_GET_MODE_32_PcdAcpiDefaultCreatorId  LibPcdGet32(_PCD_TOKEN_PcdAcpiDefaultCreatorId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultCreatorId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultCreatorId)
#define _PCD_SET_MODE_32_PcdAcpiDefaultCreatorId(Value)  LibPcdSet32(_PCD_TOKEN_PcdAcpiDefaultCreatorId, (Value))
#define _PCD_SET_MODE_32_S_PcdAcpiDefaultCreatorId(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAcpiDefaultCreatorId, (Value))
#define _PCD_TOKEN_PcdAcpiDefaultCreatorRevision  598U
extern const UINT32 _gPcd_FixedAtBuild_PcdAcpiDefaultCreatorRevision;
#define _PCD_GET_MODE_32_PcdAcpiDefaultCreatorRevision  _gPcd_FixedAtBuild_PcdAcpiDefaultCreatorRevision
//#define _PCD_SET_MODE_32_PcdAcpiDefaultCreatorRevision  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdAcpiDefaultCreatorRevision 0x01000013
#define _PCD_SIZE_PcdAcpiDefaultCreatorRevision 4
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultCreatorRevision _PCD_SIZE_PcdAcpiDefaultCreatorRevision
#define _PCD_TOKEN_PcdAcpiDefaultOemRevision  427U
#define _PCD_GET_MODE_32_PcdAcpiDefaultOemRevision  LibPcdGet32(_PCD_TOKEN_PcdAcpiDefaultOemRevision)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemRevision  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemRevision)
#define _PCD_SET_MODE_32_PcdAcpiDefaultOemRevision(Value)  LibPcdSet32(_PCD_TOKEN_PcdAcpiDefaultOemRevision, (Value))
#define _PCD_SET_MODE_32_S_PcdAcpiDefaultOemRevision(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAcpiDefaultOemRevision, (Value))
#define _PCD_TOKEN_PcdAcpiDefaultOemId  426U
#define _PCD_GET_MODE_PTR_PcdAcpiDefaultOemId  LibPcdGetPtr(_PCD_TOKEN_PcdAcpiDefaultOemId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemId)
#define _PCD_SET_MODE_PTR_PcdAcpiDefaultOemId(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdAcpiDefaultOemId, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdAcpiDefaultOemId(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdAcpiDefaultOemId, (SizeOfBuffer), (Buffer))


#ifdef __cplusplus
}
#endif

#endif
