/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_95C894B4_DAEC_46e1_8600_3C4C7FC985D6
#define _AUTOGENH_95C894B4_DAEC_46e1_8600_3C4C7FC985D6

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x95C894B4, 0xDAEC, 0x46e1, {0x86, 0x00, 0x3C, 0x4C, 0x7F, 0xC9, 0x85, 0xD6}}

// Guids
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gAmiCryptoPkgTokenSpaceGuid;
extern EFI_GUID gEfiHashAlgorithmSha256Guid;

// PPIs
extern EFI_GUID gEfiPeiDeviceRecoveryModulePpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gAmiDigitalSignaturePPIGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdRecoveryImageSize  11U
#define _PCD_GET_MODE_32_PcdRecoveryImageSize  LibPcdGet32(_PCD_TOKEN_PcdRecoveryImageSize)
#define _PCD_GET_MODE_SIZE_PcdRecoveryImageSize  LibPcdGetSize(_PCD_TOKEN_PcdRecoveryImageSize)
#define _PCD_SET_MODE_32_PcdRecoveryImageSize(Value)  LibPcdSet32(_PCD_TOKEN_PcdRecoveryImageSize, (Value))
#define _PCD_SET_MODE_32_S_PcdRecoveryImageSize(Value)  LibPcdSet32S(_PCD_TOKEN_PcdRecoveryImageSize, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
BiosGuardRecoveryEntry (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
