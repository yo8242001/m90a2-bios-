/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_9BD11E68_923C_424C_A278_716084B4C931
#define _AUTOGENH_9BD11E68_923C_424C_A278_716084B4C931

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gPchInfoHobGuid;
extern EFI_GUID gSaAcpiTableStorageGuid;
extern EFI_GUID gVtdDataHobGuid;
extern EFI_GUID gVtdDxeConfigGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gSaPolicyProtocolGuid;
extern EFI_GUID gSaNvsAreaProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiAcpiTableProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdITbtEnable  826U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdITbtEnable;
#define _PCD_GET_MODE_BOOL_PcdITbtEnable  _gPcd_FixedAtBuild_PcdITbtEnable
//#define _PCD_SET_MODE_BOOL_PcdITbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdITbtEnable 0
#define _PCD_SIZE_PcdITbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdITbtEnable _PCD_SIZE_PcdITbtEnable
#define _PCD_TOKEN_PcdIpuEnable  828U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdIpuEnable;
#define _PCD_GET_MODE_BOOL_PcdIpuEnable  _gPcd_FixedAtBuild_PcdIpuEnable
//#define _PCD_SET_MODE_BOOL_PcdIpuEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdIpuEnable 0
#define _PCD_SIZE_PcdIpuEnable 1
#define _PCD_GET_MODE_SIZE_PcdIpuEnable _PCD_SIZE_PcdIpuEnable
#define _PCD_TOKEN_PcdSiIoApicBaseAddress  843U
extern const UINT32 _gPcd_FixedAtBuild_PcdSiIoApicBaseAddress;
#define _PCD_GET_MODE_32_PcdSiIoApicBaseAddress  _gPcd_FixedAtBuild_PcdSiIoApicBaseAddress
//#define _PCD_SET_MODE_32_PcdSiIoApicBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiIoApicBaseAddress 0xFEC00000
#define _PCD_SIZE_PcdSiIoApicBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdSiIoApicBaseAddress _PCD_SIZE_PcdSiIoApicBaseAddress
#define _PCD_TOKEN_PcdAcpiDefaultOemId  801U
extern UINT8 _gPcd_BinaryPatch_PcdAcpiDefaultOemId[];
#define _PCD_GET_MODE_PTR_PcdAcpiDefaultOemId  _gPcd_BinaryPatch_PcdAcpiDefaultOemId
#define _PCD_SET_MODE_PTR_PcdAcpiDefaultOemId(SizeOfBuffer, Buffer)  LibPatchPcdSetPtrAndSize((VOID *)_gPcd_BinaryPatch_PcdAcpiDefaultOemId, &_gPcd_BinaryPatch_Size_PcdAcpiDefaultOemId, _gPcd_BinaryPatch_MaxSize_PcdAcpiDefaultOemId, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdAcpiDefaultOemId(SizeOfBuffer, Buffer)  LibPatchPcdSetPtrAndSizeS((VOID *)_gPcd_BinaryPatch_PcdAcpiDefaultOemId, &_gPcd_BinaryPatch_Size_PcdAcpiDefaultOemId, _gPcd_BinaryPatch_MaxSize_PcdAcpiDefaultOemId, (SizeOfBuffer), (Buffer))
#define _PCD_PATCHABLE_PcdAcpiDefaultOemId_SIZE _gPcd_BinaryPatch_MaxSize_PcdAcpiDefaultOemId
extern const UINTN _gPcd_BinaryPatch_MaxSize_PcdAcpiDefaultOemId; 
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemId _gPcd_BinaryPatch_Size_PcdAcpiDefaultOemId
extern UINTN _gPcd_BinaryPatch_Size_PcdAcpiDefaultOemId; 
#define _PCD_TOKEN_PcdAcpiDefaultOemTableId  803U
extern volatile  UINT64  _gPcd_BinaryPatch_PcdAcpiDefaultOemTableId;
#define _PCD_GET_MODE_64_PcdAcpiDefaultOemTableId  _gPcd_BinaryPatch_PcdAcpiDefaultOemTableId
#define _PCD_SET_MODE_64_PcdAcpiDefaultOemTableId(Value)  (_gPcd_BinaryPatch_PcdAcpiDefaultOemTableId = (Value))
#define _PCD_SET_MODE_64_S_PcdAcpiDefaultOemTableId(Value)  ((_gPcd_BinaryPatch_PcdAcpiDefaultOemTableId = (Value)), RETURN_SUCCESS)
#define _PCD_PATCHABLE_PcdAcpiDefaultOemTableId_SIZE 8
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemTableId _gPcd_BinaryPatch_Size_PcdAcpiDefaultOemTableId
extern UINTN _gPcd_BinaryPatch_Size_PcdAcpiDefaultOemTableId; 
#define _PCD_TOKEN_PcdAcpiDefaultOemRevision  802U
extern volatile  UINT32  _gPcd_BinaryPatch_PcdAcpiDefaultOemRevision;
#define _PCD_GET_MODE_32_PcdAcpiDefaultOemRevision  _gPcd_BinaryPatch_PcdAcpiDefaultOemRevision
#define _PCD_SET_MODE_32_PcdAcpiDefaultOemRevision(Value)  (_gPcd_BinaryPatch_PcdAcpiDefaultOemRevision = (Value))
#define _PCD_SET_MODE_32_S_PcdAcpiDefaultOemRevision(Value)  ((_gPcd_BinaryPatch_PcdAcpiDefaultOemRevision = (Value)), RETURN_SUCCESS)
#define _PCD_PATCHABLE_PcdAcpiDefaultOemRevision_SIZE 4
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemRevision _gPcd_BinaryPatch_Size_PcdAcpiDefaultOemRevision
extern UINTN _gPcd_BinaryPatch_Size_PcdAcpiDefaultOemRevision; 
#define _PCD_TOKEN_PcdAcpiDefaultCreatorId  799U
extern volatile  UINT32  _gPcd_BinaryPatch_PcdAcpiDefaultCreatorId;
#define _PCD_GET_MODE_32_PcdAcpiDefaultCreatorId  _gPcd_BinaryPatch_PcdAcpiDefaultCreatorId
#define _PCD_SET_MODE_32_PcdAcpiDefaultCreatorId(Value)  (_gPcd_BinaryPatch_PcdAcpiDefaultCreatorId = (Value))
#define _PCD_SET_MODE_32_S_PcdAcpiDefaultCreatorId(Value)  ((_gPcd_BinaryPatch_PcdAcpiDefaultCreatorId = (Value)), RETURN_SUCCESS)
#define _PCD_PATCHABLE_PcdAcpiDefaultCreatorId_SIZE 4
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultCreatorId _gPcd_BinaryPatch_Size_PcdAcpiDefaultCreatorId
extern UINTN _gPcd_BinaryPatch_Size_PcdAcpiDefaultCreatorId; 
#define _PCD_TOKEN_PcdAcpiDefaultCreatorRevision  800U
extern volatile  UINT32  _gPcd_BinaryPatch_PcdAcpiDefaultCreatorRevision;
#define _PCD_GET_MODE_32_PcdAcpiDefaultCreatorRevision  _gPcd_BinaryPatch_PcdAcpiDefaultCreatorRevision
#define _PCD_SET_MODE_32_PcdAcpiDefaultCreatorRevision(Value)  (_gPcd_BinaryPatch_PcdAcpiDefaultCreatorRevision = (Value))
#define _PCD_SET_MODE_32_S_PcdAcpiDefaultCreatorRevision(Value)  ((_gPcd_BinaryPatch_PcdAcpiDefaultCreatorRevision = (Value)), RETURN_SUCCESS)
#define _PCD_PATCHABLE_PcdAcpiDefaultCreatorRevision_SIZE 4
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultCreatorRevision _gPcd_BinaryPatch_Size_PcdAcpiDefaultCreatorRevision
extern UINTN _gPcd_BinaryPatch_Size_PcdAcpiDefaultCreatorRevision; 


#ifdef __cplusplus
}
#endif

#endif
