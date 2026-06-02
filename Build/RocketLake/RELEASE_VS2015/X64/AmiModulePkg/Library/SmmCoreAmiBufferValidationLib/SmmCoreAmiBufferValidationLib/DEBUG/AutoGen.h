/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_9499D2C1_B417_4B22_A2DD_0B56CC67D9E1
#define _AUTOGENH_9499D2C1_B417_4B22_A2DD_0B56CC67D9E1

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gEfiMemoryAttributesTableGuid;
extern EFI_GUID gEdkiiPiSmmCommunicationRegionTableGuid;
extern EFI_GUID gAmiAcpiSmmCommunucationTableGuid;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;

// Protocols
extern EFI_GUID gEfiSmmAccess2ProtocolGuid;
extern EFI_GUID gEfiSmmReadyToLockProtocolGuid;
extern EFI_GUID gEfiLegacyBiosPlatformProtocolGuid;
extern EFI_GUID gAmiSmmBufferValidationProtocolGuid;
extern EFI_GUID gEfiSmmSwDispatch2ProtocolGuid;
extern EFI_GUID gEfiSmmCpuProtocolGuid;
extern EFI_GUID gEfiAcpiTableProtocolGuid;
extern EFI_GUID gAmiSmmCommunicationProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_AmiPcdSmmMemLibProperties  576U
extern const UINT32 _gPcd_FixedAtBuild_AmiPcdSmmMemLibProperties;
#define _PCD_GET_MODE_32_AmiPcdSmmMemLibProperties  _gPcd_FixedAtBuild_AmiPcdSmmMemLibProperties
//#define _PCD_SET_MODE_32_AmiPcdSmmMemLibProperties  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdSmmMemLibProperties 0
#define _PCD_SIZE_AmiPcdSmmMemLibProperties 4
#define _PCD_GET_MODE_SIZE_AmiPcdSmmMemLibProperties _PCD_SIZE_AmiPcdSmmMemLibProperties
#define _PCD_TOKEN_AmiPcdSmmCommunicationBufferSize  574U
extern const UINT32 _gPcd_FixedAtBuild_AmiPcdSmmCommunicationBufferSize;
#define _PCD_GET_MODE_32_AmiPcdSmmCommunicationBufferSize  _gPcd_FixedAtBuild_AmiPcdSmmCommunicationBufferSize
//#define _PCD_SET_MODE_32_AmiPcdSmmCommunicationBufferSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdSmmCommunicationBufferSize 0x20000
#define _PCD_SIZE_AmiPcdSmmCommunicationBufferSize 4
#define _PCD_GET_MODE_SIZE_AmiPcdSmmCommunicationBufferSize _PCD_SIZE_AmiPcdSmmCommunicationBufferSize
#define _PCD_TOKEN_AmiPcdSmmCommunicationBufferSwSmi  575U
extern const UINT8 _gPcd_FixedAtBuild_AmiPcdSmmCommunicationBufferSwSmi;
#define _PCD_GET_MODE_8_AmiPcdSmmCommunicationBufferSwSmi  _gPcd_FixedAtBuild_AmiPcdSmmCommunicationBufferSwSmi
//#define _PCD_SET_MODE_8_AmiPcdSmmCommunicationBufferSwSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdSmmCommunicationBufferSwSmi 0xD9
#define _PCD_SIZE_AmiPcdSmmCommunicationBufferSwSmi 1
#define _PCD_GET_MODE_SIZE_AmiPcdSmmCommunicationBufferSwSmi _PCD_SIZE_AmiPcdSmmCommunicationBufferSwSmi
#define _PCD_TOKEN_AmiPcdSmmCommInterfaceProperties  573U
extern const UINT32 _gPcd_FixedAtBuild_AmiPcdSmmCommInterfaceProperties;
#define _PCD_GET_MODE_32_AmiPcdSmmCommInterfaceProperties  _gPcd_FixedAtBuild_AmiPcdSmmCommInterfaceProperties
//#define _PCD_SET_MODE_32_AmiPcdSmmCommInterfaceProperties  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_AmiPcdSmmCommInterfaceProperties 3
#define _PCD_SIZE_AmiPcdSmmCommInterfaceProperties 4
#define _PCD_GET_MODE_SIZE_AmiPcdSmmCommInterfaceProperties _PCD_SIZE_AmiPcdSmmCommInterfaceProperties
#define _PCD_TOKEN_PcdAcpiDefaultOemRevision  427U
#define _PCD_GET_MODE_32_PcdAcpiDefaultOemRevision  LibPcdGet32(_PCD_TOKEN_PcdAcpiDefaultOemRevision)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemRevision  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemRevision)
#define _PCD_SET_MODE_32_PcdAcpiDefaultOemRevision(Value)  LibPcdSet32(_PCD_TOKEN_PcdAcpiDefaultOemRevision, (Value))
#define _PCD_SET_MODE_32_S_PcdAcpiDefaultOemRevision(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAcpiDefaultOemRevision, (Value))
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
#define _PCD_TOKEN_PcdAcpiDefaultOemTableId  295U
#define _PCD_GET_MODE_64_PcdAcpiDefaultOemTableId  LibPcdGet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemTableId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_SET_MODE_64_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))
#define _PCD_SET_MODE_64_S_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64S(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))
#define _PCD_TOKEN_PcdAcpiDefaultOemId  426U
#define _PCD_GET_MODE_PTR_PcdAcpiDefaultOemId  LibPcdGetPtr(_PCD_TOKEN_PcdAcpiDefaultOemId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemId)
#define _PCD_SET_MODE_PTR_PcdAcpiDefaultOemId(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdAcpiDefaultOemId, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdAcpiDefaultOemId(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdAcpiDefaultOemId, (SizeOfBuffer), (Buffer))

EFI_STATUS
EFIAPI
SmmCoreAmiBufferValidationLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );

EFI_STATUS
EFIAPI
SmmCoreAmiBufferValidationLibDestructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


#ifdef __cplusplus
}
#endif

#endif
