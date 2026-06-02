/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_86D70125_BAA3_4296_A62F_602BEBBB9081
#define _AUTOGENH_86D70125_BAA3_4296_A62F_602BEBBB9081

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x86D70125, 0xBAA3, 0x4296, {0xA6, 0x2F, 0x60, 0x2B, 0xEB, 0xBB, 0x90, 0x81}}

// Guids
extern EFI_GUID gEfiMemoryTypeInformationGuid;
extern EFI_GUID gAmiRecoveryImageHobGuid;
extern EFI_GUID gAmiGlobalVariableGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gAmiModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiHobMemoryAllocStackGuid;
extern EFI_GUID gEfiHobMemoryAllocBspStoreGuid;
extern EFI_GUID gEfiHobMemoryAllocModuleGuid;
extern EFI_GUID gEfiFirmwareFileSystem2Guid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gPcAtChipsetPkgTokenSpaceGuid;
extern EFI_GUID gEfiStatusCodeSpecificDataGuid;
extern EFI_GUID gEfiStatusCodeDataTypeDebugGuid;
extern EFI_GUID gEdkiiFpdtExtendedFirmwarePerformanceGuid;
extern EFI_GUID gLzmaCustomDecompressGuid;

// PPIs
extern EFI_GUID gEfiDxeIplPpiGuid;
extern EFI_GUID gEfiPeiDecompressPpiGuid;
extern EFI_GUID gEfiEndOfPeiSignalPpiGuid;
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gEfiPeiLoadFilePpiGuid;
extern EFI_GUID gEfiPeiS3Resume2PpiGuid;
extern EFI_GUID gEfiPeiRecoveryModulePpiGuid;
extern EFI_GUID gEfiVectorHandoffInfoPpiGuid;
extern EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid;
extern EFI_GUID gEdkiiPeiBootInCapsuleOnDiskModePpiGuid;
extern EFI_GUID gEdkiiPeiCapsuleOnDiskPpiGuid;
extern EFI_GUID gAmiReadyToLoadDxeCorePpiGuid;
extern EFI_GUID gFlashUpdBootModePpiGuid;
extern EFI_GUID gAmiDebugServicePpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid;
extern EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid;
extern EFI_GUID gPcdPpiGuid;
extern EFI_GUID gEfiPeiPcdPpiGuid;
extern EFI_GUID gGetPcdInfoPpiGuid;
extern EFI_GUID gEfiGetPcdInfoPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdDxeIplSwitchToLongMode  639U
#define _PCD_SIZE_PcdDxeIplSwitchToLongMode 1
#define _PCD_GET_MODE_SIZE_PcdDxeIplSwitchToLongMode  _PCD_SIZE_PcdDxeIplSwitchToLongMode 
#define _PCD_VALUE_PcdDxeIplSwitchToLongMode  ((BOOLEAN)1U)
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdDxeIplSwitchToLongMode;
#define _PCD_GET_MODE_BOOL_PcdDxeIplSwitchToLongMode  _gPcd_FixedAtBuild_PcdDxeIplSwitchToLongMode
//#define _PCD_SET_MODE_BOOL_PcdDxeIplSwitchToLongMode  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDxeIplSupportUefiDecompress  638U
#define _PCD_SIZE_PcdDxeIplSupportUefiDecompress 1
#define _PCD_GET_MODE_SIZE_PcdDxeIplSupportUefiDecompress  _PCD_SIZE_PcdDxeIplSupportUefiDecompress 
#define _PCD_VALUE_PcdDxeIplSupportUefiDecompress  ((BOOLEAN)1U)
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdDxeIplSupportUefiDecompress;
#define _PCD_GET_MODE_BOOL_PcdDxeIplSupportUefiDecompress  _gPcd_FixedAtBuild_PcdDxeIplSupportUefiDecompress
//#define _PCD_SET_MODE_BOOL_PcdDxeIplSupportUefiDecompress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdUse1GPageTable  707U
#define _PCD_SIZE_PcdUse1GPageTable 1
#define _PCD_GET_MODE_SIZE_PcdUse1GPageTable  _PCD_SIZE_PcdUse1GPageTable 
#define _PCD_VALUE_PcdUse1GPageTable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdUse1GPageTable;
#define _PCD_GET_MODE_BOOL_PcdUse1GPageTable  _gPcd_FixedAtBuild_PcdUse1GPageTable
//#define _PCD_SET_MODE_BOOL_PcdUse1GPageTable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPteMemoryEncryptionAddressOrMask  683U
#define _PCD_SIZE_PcdPteMemoryEncryptionAddressOrMask 8
#define _PCD_GET_MODE_SIZE_PcdPteMemoryEncryptionAddressOrMask  _PCD_SIZE_PcdPteMemoryEncryptionAddressOrMask 
#define _PCD_VALUE_PcdPteMemoryEncryptionAddressOrMask  0x0ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdPteMemoryEncryptionAddressOrMask;
#define _PCD_GET_MODE_64_PcdPteMemoryEncryptionAddressOrMask  _gPcd_FixedAtBuild_PcdPteMemoryEncryptionAddressOrMask
//#define _PCD_SET_MODE_64_PcdPteMemoryEncryptionAddressOrMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdNullPointerDetectionPropertyMask  674U
#define _PCD_SIZE_PcdNullPointerDetectionPropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdNullPointerDetectionPropertyMask  _PCD_SIZE_PcdNullPointerDetectionPropertyMask 
#define _PCD_VALUE_PcdNullPointerDetectionPropertyMask  0x0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdNullPointerDetectionPropertyMask;
#define _PCD_GET_MODE_8_PcdNullPointerDetectionPropertyMask  _gPcd_FixedAtBuild_PcdNullPointerDetectionPropertyMask
//#define _PCD_SET_MODE_8_PcdNullPointerDetectionPropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdHeapGuardPropertyMask  650U
#define _PCD_SIZE_PcdHeapGuardPropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdHeapGuardPropertyMask  _PCD_SIZE_PcdHeapGuardPropertyMask 
#define _PCD_VALUE_PcdHeapGuardPropertyMask  0x0U
extern const  UINT8  _gPcd_FixedAtBuild_PcdHeapGuardPropertyMask;
#define _PCD_GET_MODE_8_PcdHeapGuardPropertyMask  _gPcd_FixedAtBuild_PcdHeapGuardPropertyMask
//#define _PCD_SET_MODE_8_PcdHeapGuardPropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuStackGuard  633U
#define _PCD_SIZE_PcdCpuStackGuard 1
#define _PCD_GET_MODE_SIZE_PcdCpuStackGuard  _PCD_SIZE_PcdCpuStackGuard 
#define _PCD_VALUE_PcdCpuStackGuard  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdCpuStackGuard;
#define _PCD_GET_MODE_BOOL_PcdCpuStackGuard  _gPcd_FixedAtBuild_PcdCpuStackGuard
//#define _PCD_SET_MODE_BOOL_PcdCpuStackGuard  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdUse5LevelPageTable  708U
#define _PCD_SIZE_PcdUse5LevelPageTable 1
#define _PCD_GET_MODE_SIZE_PcdUse5LevelPageTable  _PCD_SIZE_PcdUse5LevelPageTable 
#define _PCD_VALUE_PcdUse5LevelPageTable  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdUse5LevelPageTable;
#define _PCD_GET_MODE_BOOL_PcdUse5LevelPageTable  _gPcd_FixedAtBuild_PcdUse5LevelPageTable
//#define _PCD_SET_MODE_BOOL_PcdUse5LevelPageTable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSetNxForStack  692U
#define _PCD_SIZE_PcdSetNxForStack 1
#define _PCD_GET_MODE_SIZE_PcdSetNxForStack  _PCD_SIZE_PcdSetNxForStack 
#define _PCD_VALUE_PcdSetNxForStack  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSetNxForStack;
#define _PCD_GET_MODE_BOOL_PcdSetNxForStack  _gPcd_FixedAtBuild_PcdSetNxForStack
//#define _PCD_SET_MODE_BOOL_PcdSetNxForStack  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDxeNxMemoryProtectionPolicy  640U
#define _PCD_SIZE_PcdDxeNxMemoryProtectionPolicy 8
#define _PCD_GET_MODE_SIZE_PcdDxeNxMemoryProtectionPolicy  _PCD_SIZE_PcdDxeNxMemoryProtectionPolicy 
#define _PCD_VALUE_PcdDxeNxMemoryProtectionPolicy  0x0000000ULL
extern const  UINT64  _gPcd_FixedAtBuild_PcdDxeNxMemoryProtectionPolicy;
#define _PCD_GET_MODE_64_PcdDxeNxMemoryProtectionPolicy  _gPcd_FixedAtBuild_PcdDxeNxMemoryProtectionPolicy
//#define _PCD_SET_MODE_64_PcdDxeNxMemoryProtectionPolicy  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdImageProtectionPolicy  652U
#define _PCD_SIZE_PcdImageProtectionPolicy 4
#define _PCD_GET_MODE_SIZE_PcdImageProtectionPolicy  _PCD_SIZE_PcdImageProtectionPolicy 
#define _PCD_VALUE_PcdImageProtectionPolicy  0x00000002U
extern const  UINT32  _gPcd_FixedAtBuild_PcdImageProtectionPolicy;
#define _PCD_GET_MODE_32_PcdImageProtectionPolicy  _gPcd_FixedAtBuild_PcdImageProtectionPolicy
//#define _PCD_SET_MODE_32_PcdImageProtectionPolicy  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdUseNewImageOnFlashUpdate  594U
#define _PCD_SIZE_PcdUseNewImageOnFlashUpdate 1
#define _PCD_GET_MODE_SIZE_PcdUseNewImageOnFlashUpdate  _PCD_SIZE_PcdUseNewImageOnFlashUpdate 
#define _PCD_VALUE_PcdUseNewImageOnFlashUpdate  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdUseNewImageOnFlashUpdate;
#define _PCD_GET_MODE_BOOL_PcdUseNewImageOnFlashUpdate  _gPcd_FixedAtBuild_PcdUseNewImageOnFlashUpdate
//#define _PCD_SET_MODE_BOOL_PcdUseNewImageOnFlashUpdate  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdForceSetupOnFailedRecovery  590U
#define _PCD_SIZE_PcdForceSetupOnFailedRecovery 1
#define _PCD_GET_MODE_SIZE_PcdForceSetupOnFailedRecovery  _PCD_SIZE_PcdForceSetupOnFailedRecovery 
#define _PCD_VALUE_PcdForceSetupOnFailedRecovery  1U
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdForceSetupOnFailedRecovery;
#define _PCD_GET_MODE_BOOL_PcdForceSetupOnFailedRecovery  _gPcd_FixedAtBuild_PcdForceSetupOnFailedRecovery
//#define _PCD_SET_MODE_BOOL_PcdForceSetupOnFailedRecovery  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdForceShutdownOnFailedRecovery  572U
#define _PCD_SIZE_AmiPcdForceShutdownOnFailedRecovery 1
#define _PCD_GET_MODE_SIZE_AmiPcdForceShutdownOnFailedRecovery  _PCD_SIZE_AmiPcdForceShutdownOnFailedRecovery 
#define _PCD_VALUE_AmiPcdForceShutdownOnFailedRecovery  0U
extern const  BOOLEAN  _gPcd_FixedAtBuild_AmiPcdForceShutdownOnFailedRecovery;
#define _PCD_GET_MODE_BOOL_AmiPcdForceShutdownOnFailedRecovery  _gPcd_FixedAtBuild_AmiPcdForceShutdownOnFailedRecovery
//#define _PCD_SET_MODE_BOOL_AmiPcdForceShutdownOnFailedRecovery  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdRuntimeServicesCodePages  581U
#define _PCD_SIZE_AmiPcdRuntimeServicesCodePages 4
#define _PCD_GET_MODE_SIZE_AmiPcdRuntimeServicesCodePages  _PCD_SIZE_AmiPcdRuntimeServicesCodePages 
#define _PCD_VALUE_AmiPcdRuntimeServicesCodePages  256U
extern const  UINT32  _gPcd_FixedAtBuild_AmiPcdRuntimeServicesCodePages;
#define _PCD_GET_MODE_32_AmiPcdRuntimeServicesCodePages  _gPcd_FixedAtBuild_AmiPcdRuntimeServicesCodePages
//#define _PCD_SET_MODE_32_AmiPcdRuntimeServicesCodePages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdRuntimeServicesDataPages  582U
#define _PCD_SIZE_AmiPcdRuntimeServicesDataPages 4
#define _PCD_GET_MODE_SIZE_AmiPcdRuntimeServicesDataPages  _PCD_SIZE_AmiPcdRuntimeServicesDataPages 
#define _PCD_VALUE_AmiPcdRuntimeServicesDataPages  120U
extern const  UINT32  _gPcd_FixedAtBuild_AmiPcdRuntimeServicesDataPages;
#define _PCD_GET_MODE_32_AmiPcdRuntimeServicesDataPages  _gPcd_FixedAtBuild_AmiPcdRuntimeServicesDataPages
//#define _PCD_SET_MODE_32_AmiPcdRuntimeServicesDataPages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdBootServicesCodePages  569U
#define _PCD_SIZE_AmiPcdBootServicesCodePages 4
#define _PCD_GET_MODE_SIZE_AmiPcdBootServicesCodePages  _PCD_SIZE_AmiPcdBootServicesCodePages 
#define _PCD_VALUE_AmiPcdBootServicesCodePages  0x60U
extern const  UINT32  _gPcd_FixedAtBuild_AmiPcdBootServicesCodePages;
#define _PCD_GET_MODE_32_AmiPcdBootServicesCodePages  _gPcd_FixedAtBuild_AmiPcdBootServicesCodePages
//#define _PCD_SET_MODE_32_AmiPcdBootServicesCodePages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdBootServicesDataPages  570U
#define _PCD_SIZE_AmiPcdBootServicesDataPages 4
#define _PCD_GET_MODE_SIZE_AmiPcdBootServicesDataPages  _PCD_SIZE_AmiPcdBootServicesDataPages 
#define _PCD_VALUE_AmiPcdBootServicesDataPages  0x100U
extern const  UINT32  _gPcd_FixedAtBuild_AmiPcdBootServicesDataPages;
#define _PCD_GET_MODE_32_AmiPcdBootServicesDataPages  _gPcd_FixedAtBuild_AmiPcdBootServicesDataPages
//#define _PCD_SET_MODE_32_AmiPcdBootServicesDataPages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdAcpiMemoryNvsPages  565U
#define _PCD_SIZE_AmiPcdAcpiMemoryNvsPages 4
#define _PCD_GET_MODE_SIZE_AmiPcdAcpiMemoryNvsPages  _PCD_SIZE_AmiPcdAcpiMemoryNvsPages 
#define _PCD_VALUE_AmiPcdAcpiMemoryNvsPages  256U
extern const  UINT32  _gPcd_FixedAtBuild_AmiPcdAcpiMemoryNvsPages;
#define _PCD_GET_MODE_32_AmiPcdAcpiMemoryNvsPages  _gPcd_FixedAtBuild_AmiPcdAcpiMemoryNvsPages
//#define _PCD_SET_MODE_32_AmiPcdAcpiMemoryNvsPages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdAcpiReclaimMemoryPages  566U
#define _PCD_SIZE_AmiPcdAcpiReclaimMemoryPages 4
#define _PCD_GET_MODE_SIZE_AmiPcdAcpiReclaimMemoryPages  _PCD_SIZE_AmiPcdAcpiReclaimMemoryPages 
#define _PCD_VALUE_AmiPcdAcpiReclaimMemoryPages  640U
extern const  UINT32  _gPcd_FixedAtBuild_AmiPcdAcpiReclaimMemoryPages;
#define _PCD_GET_MODE_32_AmiPcdAcpiReclaimMemoryPages  _gPcd_FixedAtBuild_AmiPcdAcpiReclaimMemoryPages
//#define _PCD_SET_MODE_32_AmiPcdAcpiReclaimMemoryPages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdReservedMemoryTypePages  580U
#define _PCD_SIZE_AmiPcdReservedMemoryTypePages 4
#define _PCD_GET_MODE_SIZE_AmiPcdReservedMemoryTypePages  _PCD_SIZE_AmiPcdReservedMemoryTypePages 
#define _PCD_VALUE_AmiPcdReservedMemoryTypePages  9472U
extern const  UINT32  _gPcd_FixedAtBuild_AmiPcdReservedMemoryTypePages;
#define _PCD_GET_MODE_32_AmiPcdReservedMemoryTypePages  _gPcd_FixedAtBuild_AmiPcdReservedMemoryTypePages
//#define _PCD_SET_MODE_32_AmiPcdReservedMemoryTypePages  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

// Definition of PCDs used in libraries is in AutoGen.c


EFI_STATUS
EFIAPI
PeimInitializeDxeIpl (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  );





#ifdef __cplusplus
}
#endif

#endif
