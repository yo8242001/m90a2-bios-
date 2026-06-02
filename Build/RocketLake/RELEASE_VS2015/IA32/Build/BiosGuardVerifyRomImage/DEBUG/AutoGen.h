/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_b8d62377_7970_4ce1_87f4_9dde56ae8982
#define _AUTOGENH_b8d62377_7970_4ce1_87f4_9dde56ae8982

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0xb8d62377, 0x7970, 0x4ce1, {0x87, 0xf4, 0x9d, 0xde, 0x56, 0xae, 0x89, 0x82}}

// Guids
extern EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gAmiCryptoPkgTokenSpaceGuid;
extern EFI_GUID gEfiHashAlgorithmSha256Guid;
extern EFI_GUID gEfiCertSha256Guid;
extern EFI_GUID gEfiCertRsa2048Guid;
extern EFI_GUID gEfiCertPkcs7Guid;
extern EFI_GUID gEfiCertX509Guid;
extern EFI_GUID gEfiHashAlgorithmSha384Guid;
extern EFI_GUID gEfiHashAlgorithmSha512Guid;
extern EFI_GUID gPRKeyGuid;
extern EFI_GUID gFWCapsuleGuid;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gEfiPeiStallPpiGuid;
extern EFI_GUID gAmiDigitalSignaturePPIGuid;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdAmiBiosGuard  2U
#define _PCD_GET_MODE_8_PcdAmiBiosGuard  LibPcdGet8(_PCD_TOKEN_PcdAmiBiosGuard)
#define _PCD_GET_MODE_SIZE_PcdAmiBiosGuard  LibPcdGetSize(_PCD_TOKEN_PcdAmiBiosGuard)
#define _PCD_SET_MODE_8_PcdAmiBiosGuard(Value)  LibPcdSet8(_PCD_TOKEN_PcdAmiBiosGuard, (Value))
#define _PCD_SET_MODE_8_S_PcdAmiBiosGuard(Value)  LibPcdSet8S(_PCD_TOKEN_PcdAmiBiosGuard, (Value))

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
BiosGuardVerifyRomImageEntry (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
