/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_F906769F_4AED_4A0D_8C7C_FF21B9D1051A
#define _AUTOGENH_F906769F_4AED_4A0D_8C7C_FF21B9D1051A

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xF906769F, 0x4AED, 0x4A0D, {0x8C, 0x7C, 0xFF, 0x21, 0xB9, 0xD1, 0x05, 0x1A}}

// Guids
extern EFI_GUID gVtdPmrInfoDataHobGuid;
extern EFI_GUID gS3PmrBaseAndLengthGuid;
extern EFI_GUID gS3EndIntelVtdCommunicationGuid;
extern EFI_GUID gS3ResumeStartIntelVtdCommunicationGuid;
extern EFI_GUID gEdkiiS3SmmInitDoneGuid;
extern EFI_GUID gIntelSiliconPkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gEfiSmmLockBoxCommunicationGuid;
extern EFI_GUID gEfiAcpiVariableGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gEdkiiIoMmuPpiGuid;
extern EFI_GUID gEdkiiVTdInfoPpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gEdkiiVTdNullRootEntryTableGuid;
extern EFI_GUID gEfiPeiSmmCommunicationPpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gPeiSmmAccessPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdVTdPolicyPropertyMask  307U
#define _PCD_GET_MODE_8_PcdVTdPolicyPropertyMask  LibPcdGet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_GET_MODE_SIZE_PcdVTdPolicyPropertyMask  LibPcdGetSize(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_SET_MODE_8_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))
#define _PCD_SET_MODE_8_S_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8S(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))

#define _PCD_TOKEN_PcdVTdPeiDmaBufferSize  789U
#define _PCD_SIZE_PcdVTdPeiDmaBufferSize 4
#define _PCD_GET_MODE_SIZE_PcdVTdPeiDmaBufferSize  _PCD_SIZE_PcdVTdPeiDmaBufferSize 
#define _PCD_VALUE_PcdVTdPeiDmaBufferSize  0x04100000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSize;
#define _PCD_GET_MODE_32_PcdVTdPeiDmaBufferSize  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSize
//#define _PCD_SET_MODE_32_PcdVTdPeiDmaBufferSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdVTdPeiDmaBufferSizeS3  790U
#define _PCD_SIZE_PcdVTdPeiDmaBufferSizeS3 4
#define _PCD_GET_MODE_SIZE_PcdVTdPeiDmaBufferSizeS3  _PCD_SIZE_PcdVTdPeiDmaBufferSizeS3 
#define _PCD_VALUE_PcdVTdPeiDmaBufferSizeS3  0x00200000U
extern const  UINT32  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSizeS3;
#define _PCD_GET_MODE_32_PcdVTdPeiDmaBufferSizeS3  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSizeS3
//#define _PCD_SET_MODE_32_PcdVTdPeiDmaBufferSizeS3  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
IntelVTdPmrInitialize (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
