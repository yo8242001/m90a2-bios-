/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.c
  Abstract:       Auto-generated AutoGen.c for building module or library.
**/
#include <PiPei.h>
#include <Library/DebugLib.h>
#ifndef ASSERT_RETURN_ERROR
#define ASSERT_RETURN_ERROR ASSERT_EFI_ERROR
#endif


GLOBAL_REMOVE_IF_UNREFERENCED GUID gEfiCallerIdGuid = {0x1BA0062E, 0xC779, 0x4582, {0x85, 0x66, 0x33, 0x6A, 0xE8, 0xF7, 0x8F, 0x09}};

GLOBAL_REMOVE_IF_UNREFERENCED CHAR8 *gEfiCallerBaseName = "SecCore";

// Guids
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFirmwarePerformanceGuid = { 0xc095791a, 0x3001, 0x47b2, { 0x80, 0xc9, 0xea, 0xc7, 0x31, 0x9f, 0x2f, 0xa4 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gUefiCpuPkgTokenSpaceGuid = { 0xac05bf33, 0x995a, 0x4ed4, { 0xaa, 0xb8, 0xef, 0x7a, 0xe8, 0xf, 0x5c, 0xb0 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdePkgTokenSpaceGuid = { 0x914AEBE7, 0x4635, 0x459b, { 0xAA, 0x1C, 0x11, 0xE2, 0x19, 0xB0, 0x3A, 0x10 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiGlobalVariableGuid = { 0x1368881, 0xc4ad, 0x4b1d, { 0xb6, 0x31, 0xd5, 0x7a, 0x8e, 0xc8, 0xdb, 0x6b } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPkgTokenSpaceGuid = {0x977c97c1, 0x47e1, 0x4b6b, {0x96, 0x69, 0x43, 0x66, 0x99, 0xcb, 0xe4, 0x5b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiScheduleResetHobGuid = { 0xEA0597FF, 0x8858, 0x41CA, { 0xBB, 0xC1, 0xFE, 0x18, 0xFC, 0xD2, 0x8E, 0x22 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTwoLmInfoHobGuid = { 0x7b348c7a, 0x6eae, 0x454e, { 0x9f, 0x06, 0xee, 0x71, 0x9b, 0x33, 0xaf, 0xf2}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchDmiConfigGuid = {0xB3A61210, 0x1CD3, 0x4797, {0x8E, 0xE6, 0xD3, 0x42, 0x9C, 0x4F, 0x17, 0xBD}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdeModulePkgTokenSpaceGuid = { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPlatformModuleTokenSpaceGuid = {0x69d13bf0, 0xaf91, 0x4d96, {0xaa, 0x9f, 0x21, 0x84, 0xc5, 0xce, 0x3b, 0xc0}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocStackGuid = { 0x4ED4BF27, 0x4092, 0x42E9, { 0x80, 0x7D, 0x52, 0x7B, 0x1D, 0x00, 0xC9, 0xBD }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocBspStoreGuid = { 0x564B33CD, 0xC92A, 0x4593, { 0x90, 0xBF, 0x24, 0x73, 0xE4, 0x3C, 0x63, 0x22 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocModuleGuid = { 0xF8E21975, 0x0899, 0x4F58, { 0xA4, 0xBE, 0x55, 0x25, 0xA9, 0xC6, 0xD7, 0x7A }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFirmwareFileSystem2Guid = { 0x8c8ce578, 0x8a3d, 0x4f1c, { 0x99, 0x35, 0x89, 0x61, 0x85, 0xc3, 0x2d, 0xd3 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcAtChipsetPkgTokenSpaceGuid = { 0x326ae723, 0xae32, 0x4589, { 0x98, 0xb8, 0xca, 0xc2, 0x3c, 0xdc, 0xc1, 0xb1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFspHeaderFileGuid = { 0x912740BE, 0x2284, 0x4734, { 0xB9, 0x71, 0x84, 0xB0, 0x27, 0x35, 0x3F, 0x0C } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIntelFsp2WrapperTokenSpaceGuid = { 0xa34cf082, 0xf50, 0x4f0d,  { 0x89, 0x8a, 0x3d, 0x39, 0x30, 0x2b, 0xc5, 0x1e } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchGlobalResetGuid = { 0x9db31b4c, 0xf5ef, 0x48bb, { 0x94, 0x2b, 0x18, 0x1f, 0x7e, 0x3a, 0x3e, 0x40 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMemoryConfigVariableGuid = {0xc94f8c4d, 0x9b9a, 0x45fe, {0x8a, 0x55, 0x23, 0x8b, 0x67, 0x30, 0x26, 0x43}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gS3MemoryVariableGuid = {0x973218b9, 0x1697, 0x432a, {0x8b, 0x34, 0x48, 0x84, 0xb5, 0xdf, 0xb3, 0x59}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiAcpiVariableCompatiblityGuid = { 0xc020489e, 0x6db2, 0x4ef2, { 0x9a, 0xa5, 0xca, 0x6,  0xfc, 0x11, 0xd3, 0x6a }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIntelFsp2PkgTokenSpaceGuid = { 0xed6e0531, 0xf715, 0x4a3d, { 0x9b, 0x12, 0xc1, 0xca, 0x5e, 0xf6, 0x98, 0xa2 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBoardModuleTokenSpaceGuid = {0x72d1fff7, 0xa42a, 0x4219, {0xb9, 0x95, 0x5a, 0x67, 0x53, 0x6e, 0xa4, 0x2a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMinPlatformPkgTokenSpaceGuid = {0x69d13bf0, 0xaf91, 0x4d96, {0xaa, 0x9f, 0x21, 0x84, 0xc5, 0xce, 0x3b, 0xc0}};

// PPIs
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSecPlatformInformationPpiGuid = { 0x6f8c2b35, 0xfef4, 0x448d, {0x82, 0x56, 0xe1, 0x1b, 0x19, 0xd6, 0x10, 0x77 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSecPlatformInformation2PpiGuid = { 0x9e9f374b, 0x8f16, 0x4230, {0x98, 0x24, 0x58, 0x46, 0xee, 0x76, 0x6a, 0x97 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiTemporaryRamDonePpiGuid = { 0xceab683c, 0xec56, 0x4a2d, { 0xa9, 0x6, 0x40, 0x53, 0xfa, 0x4e, 0x9c, 0x16 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiSecPerformancePpiGuid = { 0x0ecc666b, 0x4662, 0x47f9, { 0x9d, 0xd5, 0xd0, 0x96, 0xff, 0x7d, 0xa4, 0x9e }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiCoreFvLocationPpiGuid = { 0x52888eae, 0x5b10, 0x47d0, { 0xa8, 0x7f, 0xb8, 0x22, 0xab, 0xa0, 0xca, 0xf4 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gRepublishSecPpiPpiGuid = { 0x27a71b1e, 0x73ee, 0x43d6, { 0xac, 0xe3, 0x52, 0x1a, 0x2d, 0xc5, 0xd0, 0x92 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDebugServicePpiGuid = {0x36232936, 0xe76, 0x31c8, { 0xa1, 0x3a, 0x3a, 0xf2, 0xfc, 0x1c, 0x39, 0x32} };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchSpiPpiGuid = {0xdade7ce3, 0x6971, 0x4b75, {0x82, 0x5e, 0xe, 0xe0, 0xeb, 0x17, 0x72, 0x2d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid = { 0x49edb1c1, 0xbf21, 0x4761, { 0xbb, 0x12, 0xeb, 0x0, 0x31, 0xaa, 0xbb, 0x39 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid = { 0xea7ca24b, 0xded5, 0x4dad, { 0xa3, 0x89, 0xbf, 0x82, 0x7e, 0x8f, 0x9b, 0x38 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gWdtPpiGuid = {0xf38d1338, 0xaf7a, 0x4fb6, {0x91, 0xdb, 0x1a, 0x9c, 0x21, 0x83, 0x57, 0x0d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid = { 0x2ab86ef5, 0xecb5, 0x4134, { 0xb5, 0x56, 0x38, 0x54, 0xca, 0x1f, 0xe1, 0xb4 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTopOfTemporaryRamPpiGuid = { 0x2f3962b2, 0x57c5, 0x44ec, { 0x9e, 0xfc, 0xa6, 0x9f, 0xd3, 0x02, 0x03, 0x2b } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFspTempRamExitPpiGuid = { 0xbc1cfbdb, 0x7e50, 0x42be, {0xb4, 0x87, 0x22, 0xe0, 0xa9, 0x0c, 0xb0, 0x52}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFsptUpdLocationPpiGuid = { 0xfc4dd4f2, 0x179e, 0x41f8, { 0x9d, 0x6d, 0xfa, 0xd6, 0xf9, 0xd7, 0xb8, 0xb9 }};

// Definition of SkuId Array
GLOBAL_REMOVE_IF_UNREFERENCED UINT64 _gPcd_SkuId_Array[] = {0x0,0x1,0x0,0x2,0x0,0x3,0x0};

// Definition of PCDs used in this module
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPeiTemporaryRamStackSize = _PCD_VALUE_PcdPeiTemporaryRamStackSize;

// Definition of PCDs used in libraries

#define _PCD_TOKEN_PcdDebugPrintErrorLevel  717U
#define _PCD_SIZE_PcdDebugPrintErrorLevel 4
#define _PCD_GET_MODE_SIZE_PcdDebugPrintErrorLevel  _PCD_SIZE_PcdDebugPrintErrorLevel 
#define _PCD_VALUE_PcdDebugPrintErrorLevel  0x80000044U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel = _PCD_VALUE_PcdDebugPrintErrorLevel;
extern const  UINT32  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel;
#define _PCD_GET_MODE_32_PcdDebugPrintErrorLevel  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel
//#define _PCD_SET_MODE_32_PcdDebugPrintErrorLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPostCodePropertyMask  729U
#define _PCD_SIZE_PcdPostCodePropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdPostCodePropertyMask  _PCD_SIZE_PcdPostCodePropertyMask 
#define _PCD_VALUE_PcdPostCodePropertyMask  0x08U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdPostCodePropertyMask = _PCD_VALUE_PcdPostCodePropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdPostCodePropertyMask;
#define _PCD_GET_MODE_8_PcdPostCodePropertyMask  _gPcd_FixedAtBuild_PcdPostCodePropertyMask
//#define _PCD_SET_MODE_8_PcdPostCodePropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress = _PCD_VALUE_PcdPciExpressBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiHpetBaseAddress  978U
#define _PCD_SIZE_PcdSiHpetBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdSiHpetBaseAddress  _PCD_SIZE_PcdSiHpetBaseAddress 
#define _PCD_VALUE_PcdSiHpetBaseAddress  0xFED00000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSiHpetBaseAddress = _PCD_VALUE_PcdSiHpetBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSiHpetBaseAddress;
#define _PCD_GET_MODE_32_PcdSiHpetBaseAddress  _gPcd_FixedAtBuild_PcdSiHpetBaseAddress
//#define _PCD_SET_MODE_32_PcdSiHpetBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiIoApicBaseAddress  979U
#define _PCD_SIZE_PcdSiIoApicBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdSiIoApicBaseAddress  _PCD_SIZE_PcdSiIoApicBaseAddress 
#define _PCD_VALUE_PcdSiIoApicBaseAddress  0xFEC00000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSiIoApicBaseAddress = _PCD_VALUE_PcdSiIoApicBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSiIoApicBaseAddress;
#define _PCD_GET_MODE_32_PcdSiIoApicBaseAddress  _gPcd_FixedAtBuild_PcdSiIoApicBaseAddress
//#define _PCD_SET_MODE_32_PcdSiIoApicBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSoftwareGuardEnable  996U
#define _PCD_SIZE_PcdSoftwareGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdSoftwareGuardEnable  _PCD_SIZE_PcdSoftwareGuardEnable 
#define _PCD_VALUE_PcdSoftwareGuardEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdSoftwareGuardEnable = _PCD_VALUE_PcdSoftwareGuardEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdSoftwareGuardEnable  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdSoftwareGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress  2097154U
#define _PCD_TOKEN_PcdSiPciExpressBaseAddress  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress
#define _PCD_GET_MODE_64_PcdSiPciExpressBaseAddress  LibPcdGetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdSiPciExpressBaseAddress LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_SET_MODE_64_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))

#define _PCD_TOKEN_PcdSpinLockTimeout  732U
#define _PCD_SIZE_PcdSpinLockTimeout 4
#define _PCD_GET_MODE_SIZE_PcdSpinLockTimeout  _PCD_SIZE_PcdSpinLockTimeout 
#define _PCD_VALUE_PcdSpinLockTimeout  10000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSpinLockTimeout = _PCD_VALUE_PcdSpinLockTimeout;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSpinLockTimeout;
#define _PCD_GET_MODE_32_PcdSpinLockTimeout  _gPcd_FixedAtBuild_PcdSpinLockTimeout
//#define _PCD_SET_MODE_32_PcdSpinLockTimeout  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdRegBarBaseAddress  956U
#define _PCD_SIZE_PcdRegBarBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdRegBarBaseAddress  _PCD_SIZE_PcdRegBarBaseAddress 
#define _PCD_VALUE_PcdRegBarBaseAddress  0xFB000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdRegBarBaseAddress = _PCD_VALUE_PcdRegBarBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdRegBarBaseAddress;
#define _PCD_GET_MODE_32_PcdRegBarBaseAddress  _gPcd_FixedAtBuild_PcdRegBarBaseAddress
//#define _PCD_SET_MODE_32_PcdRegBarBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuPcieEnable  916U
#define _PCD_SIZE_PcdCpuPcieEnable 1
#define _PCD_GET_MODE_SIZE_PcdCpuPcieEnable  _PCD_SIZE_PcdCpuPcieEnable 
#define _PCD_VALUE_PcdCpuPcieEnable  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdCpuPcieEnable = _PCD_VALUE_PcdCpuPcieEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdCpuPcieEnable;
#define _PCD_GET_MODE_BOOL_PcdCpuPcieEnable  _gPcd_FixedAtBuild_PcdCpuPcieEnable
//#define _PCD_SET_MODE_BOOL_PcdCpuPcieEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdBiosGuardEnable  914U
#define _PCD_SIZE_PcdBiosGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdBiosGuardEnable  _PCD_SIZE_PcdBiosGuardEnable 
#define _PCD_VALUE_PcdBiosGuardEnable  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdBiosGuardEnable = _PCD_VALUE_PcdBiosGuardEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdBiosGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdBiosGuardEnable  _gPcd_FixedAtBuild_PcdBiosGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdBiosGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiBaseAddress  905U
#define _PCD_SIZE_PcdAcpiBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdAcpiBaseAddress  _PCD_SIZE_PcdAcpiBaseAddress 
#define _PCD_VALUE_PcdAcpiBaseAddress  0x1800U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiBaseAddress = _PCD_VALUE_PcdAcpiBaseAddress;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiBaseAddress;
#define _PCD_GET_MODE_16_PcdAcpiBaseAddress  _gPcd_FixedAtBuild_PcdAcpiBaseAddress
//#define _PCD_SET_MODE_16_PcdAcpiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTcoBaseAddress  1004U
#define _PCD_SIZE_PcdTcoBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdTcoBaseAddress  _PCD_SIZE_PcdTcoBaseAddress 
#define _PCD_VALUE_PcdTcoBaseAddress  0x400U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdTcoBaseAddress = _PCD_VALUE_PcdTcoBaseAddress;
extern const  UINT16  _gPcd_FixedAtBuild_PcdTcoBaseAddress;
#define _PCD_GET_MODE_16_PcdTcoBaseAddress  _gPcd_FixedAtBuild_PcdTcoBaseAddress
//#define _PCD_SET_MODE_16_PcdTcoBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEmbeddedEnable  932U
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable  _PCD_SIZE_PcdEmbeddedEnable 
#define _PCD_VALUE_PcdEmbeddedEnable  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable = _PCD_VALUE_PcdEmbeddedEnable;
extern const  UINT8  _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdUartDefaultDataBits  734U
#define _PCD_SIZE_PcdUartDefaultDataBits 1
#define _PCD_GET_MODE_SIZE_PcdUartDefaultDataBits  _PCD_SIZE_PcdUartDefaultDataBits 
#define _PCD_VALUE_PcdUartDefaultDataBits  8U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdUartDefaultDataBits = _PCD_VALUE_PcdUartDefaultDataBits;
extern const  UINT8  _gPcd_FixedAtBuild_PcdUartDefaultDataBits;
#define _PCD_GET_MODE_8_PcdUartDefaultDataBits  _gPcd_FixedAtBuild_PcdUartDefaultDataBits
//#define _PCD_SET_MODE_8_PcdUartDefaultDataBits  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdUartDefaultParity  735U
#define _PCD_SIZE_PcdUartDefaultParity 1
#define _PCD_GET_MODE_SIZE_PcdUartDefaultParity  _PCD_SIZE_PcdUartDefaultParity 
#define _PCD_VALUE_PcdUartDefaultParity  1U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdUartDefaultParity = _PCD_VALUE_PcdUartDefaultParity;
extern const  UINT8  _gPcd_FixedAtBuild_PcdUartDefaultParity;
#define _PCD_GET_MODE_8_PcdUartDefaultParity  _gPcd_FixedAtBuild_PcdUartDefaultParity
//#define _PCD_SET_MODE_8_PcdUartDefaultParity  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdUartDefaultStopBits  737U
#define _PCD_SIZE_PcdUartDefaultStopBits 1
#define _PCD_GET_MODE_SIZE_PcdUartDefaultStopBits  _PCD_SIZE_PcdUartDefaultStopBits 
#define _PCD_VALUE_PcdUartDefaultStopBits  1U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdUartDefaultStopBits = _PCD_VALUE_PcdUartDefaultStopBits;
extern const  UINT8  _gPcd_FixedAtBuild_PcdUartDefaultStopBits;
#define _PCD_GET_MODE_8_PcdUartDefaultStopBits  _gPcd_FixedAtBuild_PcdUartDefaultStopBits
//#define _PCD_SET_MODE_8_PcdUartDefaultStopBits  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdUartDefaultBaudRate  733U
#define _PCD_SIZE_PcdUartDefaultBaudRate 8
#define _PCD_GET_MODE_SIZE_PcdUartDefaultBaudRate  _PCD_SIZE_PcdUartDefaultBaudRate 
#define _PCD_VALUE_PcdUartDefaultBaudRate  115200ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdUartDefaultBaudRate = _PCD_VALUE_PcdUartDefaultBaudRate;
extern const  UINT64  _gPcd_FixedAtBuild_PcdUartDefaultBaudRate;
#define _PCD_GET_MODE_64_PcdUartDefaultBaudRate  _gPcd_FixedAtBuild_PcdUartDefaultBaudRate
//#define _PCD_SET_MODE_64_PcdUartDefaultBaudRate  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartTimeOut  976U
#define _PCD_SIZE_PcdSerialIoUartTimeOut 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartTimeOut  _PCD_SIZE_PcdSerialIoUartTimeOut 
#define _PCD_VALUE_PcdSerialIoUartTimeOut  1000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartTimeOut = _PCD_VALUE_PcdSerialIoUartTimeOut;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSerialIoUartTimeOut;
#define _PCD_GET_MODE_32_PcdSerialIoUartTimeOut  _gPcd_FixedAtBuild_PcdSerialIoUartTimeOut
//#define _PCD_SET_MODE_32_PcdSerialIoUartTimeOut  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartLibSkipMmioCheck  969U
#define _PCD_SIZE_PcdSerialIoUartLibSkipMmioCheck 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartLibSkipMmioCheck  _PCD_SIZE_PcdSerialIoUartLibSkipMmioCheck 
#define _PCD_VALUE_PcdSerialIoUartLibSkipMmioCheck  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdSerialIoUartLibSkipMmioCheck = _PCD_VALUE_PcdSerialIoUartLibSkipMmioCheck;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSerialIoUartLibSkipMmioCheck;
#define _PCD_GET_MODE_BOOL_PcdSerialIoUartLibSkipMmioCheck  _gPcd_FixedAtBuild_PcdSerialIoUartLibSkipMmioCheck
//#define _PCD_SET_MODE_BOOL_PcdSerialIoUartLibSkipMmioCheck  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartNumber  971U
#define _PCD_SIZE_PcdSerialIoUartNumber 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartNumber  _PCD_SIZE_PcdSerialIoUartNumber 
#define _PCD_VALUE_PcdSerialIoUartNumber  2U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartNumber = _PCD_VALUE_PcdSerialIoUartNumber;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialIoUartNumber;
#define _PCD_GET_MODE_8_PcdSerialIoUartNumber  _gPcd_FixedAtBuild_PcdSerialIoUartNumber
//#define _PCD_SET_MODE_8_PcdSerialIoUartNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialBaudRate  686U
#define _PCD_SIZE_PcdSerialBaudRate 4
#define _PCD_GET_MODE_SIZE_PcdSerialBaudRate  _PCD_SIZE_PcdSerialBaudRate 
#define _PCD_VALUE_PcdSerialBaudRate  115200U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSerialBaudRate = _PCD_VALUE_PcdSerialBaudRate;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSerialBaudRate;
#define _PCD_GET_MODE_32_PcdSerialBaudRate  _gPcd_FixedAtBuild_PcdSerialBaudRate
//#define _PCD_SET_MODE_32_PcdSerialBaudRate  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdStatusCodeFlags  892U
#define _PCD_SIZE_PcdStatusCodeFlags 1
#define _PCD_GET_MODE_SIZE_PcdStatusCodeFlags  _PCD_SIZE_PcdStatusCodeFlags 
#define _PCD_VALUE_PcdStatusCodeFlags  0x82U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdStatusCodeFlags = _PCD_VALUE_PcdStatusCodeFlags;
extern const  UINT8  _gPcd_FixedAtBuild_PcdStatusCodeFlags;
#define _PCD_GET_MODE_8_PcdStatusCodeFlags  _gPcd_FixedAtBuild_PcdStatusCodeFlags
//#define _PCD_SET_MODE_8_PcdStatusCodeFlags  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMaximumAsciiStringLength  722U
#define _PCD_SIZE_PcdMaximumAsciiStringLength 4
#define _PCD_GET_MODE_SIZE_PcdMaximumAsciiStringLength  _PCD_SIZE_PcdMaximumAsciiStringLength 
#define _PCD_VALUE_PcdMaximumAsciiStringLength  1000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMaximumAsciiStringLength = _PCD_VALUE_PcdMaximumAsciiStringLength;
extern const  UINT32  _gPcd_FixedAtBuild_PcdMaximumAsciiStringLength;
#define _PCD_GET_MODE_32_PcdMaximumAsciiStringLength  _gPcd_FixedAtBuild_PcdMaximumAsciiStringLength
//#define _PCD_SET_MODE_32_PcdMaximumAsciiStringLength  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMaximumUnicodeStringLength  726U
#define _PCD_SIZE_PcdMaximumUnicodeStringLength 4
#define _PCD_GET_MODE_SIZE_PcdMaximumUnicodeStringLength  _PCD_SIZE_PcdMaximumUnicodeStringLength 
#define _PCD_VALUE_PcdMaximumUnicodeStringLength  1000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMaximumUnicodeStringLength = _PCD_VALUE_PcdMaximumUnicodeStringLength;
extern const  UINT32  _gPcd_FixedAtBuild_PcdMaximumUnicodeStringLength;
#define _PCD_GET_MODE_32_PcdMaximumUnicodeStringLength  _gPcd_FixedAtBuild_PcdMaximumUnicodeStringLength
//#define _PCD_SET_MODE_32_PcdMaximumUnicodeStringLength  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialUseHardwareFlowControl  691U
#define _PCD_SIZE_PcdSerialUseHardwareFlowControl 1
#define _PCD_GET_MODE_SIZE_PcdSerialUseHardwareFlowControl  _PCD_SIZE_PcdSerialUseHardwareFlowControl 
#define _PCD_VALUE_PcdSerialUseHardwareFlowControl  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdSerialUseHardwareFlowControl = _PCD_VALUE_PcdSerialUseHardwareFlowControl;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSerialUseHardwareFlowControl;
#define _PCD_GET_MODE_BOOL_PcdSerialUseHardwareFlowControl  _gPcd_FixedAtBuild_PcdSerialUseHardwareFlowControl
//#define _PCD_SET_MODE_BOOL_PcdSerialUseHardwareFlowControl  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialDetectCable  687U
#define _PCD_SIZE_PcdSerialDetectCable 1
#define _PCD_GET_MODE_SIZE_PcdSerialDetectCable  _PCD_SIZE_PcdSerialDetectCable 
#define _PCD_VALUE_PcdSerialDetectCable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdSerialDetectCable = _PCD_VALUE_PcdSerialDetectCable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSerialDetectCable;
#define _PCD_GET_MODE_BOOL_PcdSerialDetectCable  _gPcd_FixedAtBuild_PcdSerialDetectCable
//#define _PCD_SET_MODE_BOOL_PcdSerialDetectCable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialFifoControl  688U
#define _PCD_SIZE_PcdSerialFifoControl 1
#define _PCD_GET_MODE_SIZE_PcdSerialFifoControl  _PCD_SIZE_PcdSerialFifoControl 
#define _PCD_VALUE_PcdSerialFifoControl  0x07U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialFifoControl = _PCD_VALUE_PcdSerialFifoControl;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialFifoControl;
#define _PCD_GET_MODE_8_PcdSerialFifoControl  _gPcd_FixedAtBuild_PcdSerialFifoControl
//#define _PCD_SET_MODE_8_PcdSerialFifoControl  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialLineControl  689U
#define _PCD_SIZE_PcdSerialLineControl 1
#define _PCD_GET_MODE_SIZE_PcdSerialLineControl  _PCD_SIZE_PcdSerialLineControl 
#define _PCD_VALUE_PcdSerialLineControl  0x03U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialLineControl = _PCD_VALUE_PcdSerialLineControl;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialLineControl;
#define _PCD_GET_MODE_8_PcdSerialLineControl  _gPcd_FixedAtBuild_PcdSerialLineControl
//#define _PCD_SET_MODE_8_PcdSerialLineControl  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialRegisterBase  690U
#define _PCD_SIZE_PcdSerialRegisterBase 8
#define _PCD_GET_MODE_SIZE_PcdSerialRegisterBase  _PCD_SIZE_PcdSerialRegisterBase 
#define _PCD_VALUE_PcdSerialRegisterBase  0x3F8ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdSerialRegisterBase = _PCD_VALUE_PcdSerialRegisterBase;
extern const  UINT64  _gPcd_FixedAtBuild_PcdSerialRegisterBase;
#define _PCD_GET_MODE_64_PcdSerialRegisterBase  _gPcd_FixedAtBuild_PcdSerialRegisterBase
//#define _PCD_SET_MODE_64_PcdSerialRegisterBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdVerifyNodeInList  742U
#define _PCD_SIZE_PcdVerifyNodeInList 1
#define _PCD_GET_MODE_SIZE_PcdVerifyNodeInList  _PCD_SIZE_PcdVerifyNodeInList 
#define _PCD_VALUE_PcdVerifyNodeInList  ((BOOLEAN)0U)
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdVerifyNodeInList = _PCD_VALUE_PcdVerifyNodeInList;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdVerifyNodeInList;
#define _PCD_GET_MODE_BOOL_PcdVerifyNodeInList  _gPcd_FixedAtBuild_PcdVerifyNodeInList
//#define _PCD_SET_MODE_BOOL_PcdVerifyNodeInList  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMaximumLinkedListLength  725U
#define _PCD_SIZE_PcdMaximumLinkedListLength 4
#define _PCD_GET_MODE_SIZE_PcdMaximumLinkedListLength  _PCD_SIZE_PcdMaximumLinkedListLength 
#define _PCD_VALUE_PcdMaximumLinkedListLength  1000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMaximumLinkedListLength = _PCD_VALUE_PcdMaximumLinkedListLength;
extern const  UINT32  _gPcd_FixedAtBuild_PcdMaximumLinkedListLength;
#define _PCD_GET_MODE_32_PcdMaximumLinkedListLength  _gPcd_FixedAtBuild_PcdMaximumLinkedListLength
//#define _PCD_SET_MODE_32_PcdMaximumLinkedListLength  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdControlFlowEnforcementPropertyMask  715U
#define _PCD_SIZE_PcdControlFlowEnforcementPropertyMask 4
#define _PCD_GET_MODE_SIZE_PcdControlFlowEnforcementPropertyMask  _PCD_SIZE_PcdControlFlowEnforcementPropertyMask 
#define _PCD_VALUE_PcdControlFlowEnforcementPropertyMask  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdControlFlowEnforcementPropertyMask = _PCD_VALUE_PcdControlFlowEnforcementPropertyMask;
extern const  UINT32  _gPcd_FixedAtBuild_PcdControlFlowEnforcementPropertyMask;
#define _PCD_GET_MODE_32_PcdControlFlowEnforcementPropertyMask  _gPcd_FixedAtBuild_PcdControlFlowEnforcementPropertyMask
//#define _PCD_SET_MODE_32_PcdControlFlowEnforcementPropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSpeculationBarrierType  731U
#define _PCD_SIZE_PcdSpeculationBarrierType 1
#define _PCD_GET_MODE_SIZE_PcdSpeculationBarrierType  _PCD_SIZE_PcdSpeculationBarrierType 
#define _PCD_VALUE_PcdSpeculationBarrierType  0x01U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSpeculationBarrierType = _PCD_VALUE_PcdSpeculationBarrierType;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSpeculationBarrierType;
#define _PCD_GET_MODE_8_PcdSpeculationBarrierType  _gPcd_FixedAtBuild_PcdSpeculationBarrierType
//#define _PCD_SET_MODE_8_PcdSpeculationBarrierType  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDebugClearMemoryValue  716U
#define _PCD_SIZE_PcdDebugClearMemoryValue 1
#define _PCD_GET_MODE_SIZE_PcdDebugClearMemoryValue  _PCD_SIZE_PcdDebugClearMemoryValue 
#define _PCD_VALUE_PcdDebugClearMemoryValue  0xAFU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdDebugClearMemoryValue = _PCD_VALUE_PcdDebugClearMemoryValue;
extern const  UINT8  _gPcd_FixedAtBuild_PcdDebugClearMemoryValue;
#define _PCD_GET_MODE_8_PcdDebugClearMemoryValue  _gPcd_FixedAtBuild_PcdDebugClearMemoryValue
//#define _PCD_SET_MODE_8_PcdDebugClearMemoryValue  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDebugPropertyMask  718U
#define _PCD_SIZE_PcdDebugPropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdDebugPropertyMask  _PCD_SIZE_PcdDebugPropertyMask 
#define _PCD_VALUE_PcdDebugPropertyMask  0x00U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdDebugPropertyMask = _PCD_VALUE_PcdDebugPropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdDebugPropertyMask;
#define _PCD_GET_MODE_8_PcdDebugPropertyMask  _gPcd_FixedAtBuild_PcdDebugPropertyMask
//#define _PCD_SET_MODE_8_PcdDebugPropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFixedDebugPrintErrorLevel  721U
#define _PCD_SIZE_PcdFixedDebugPrintErrorLevel 4
#define _PCD_GET_MODE_SIZE_PcdFixedDebugPrintErrorLevel  _PCD_SIZE_PcdFixedDebugPrintErrorLevel 
#define _PCD_VALUE_PcdFixedDebugPrintErrorLevel  0xFFFFFFFFU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFixedDebugPrintErrorLevel = _PCD_VALUE_PcdFixedDebugPrintErrorLevel;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFixedDebugPrintErrorLevel;
#define _PCD_GET_MODE_32_PcdFixedDebugPrintErrorLevel  _gPcd_FixedAtBuild_PcdFixedDebugPrintErrorLevel
//#define _PCD_SET_MODE_32_PcdFixedDebugPrintErrorLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPciBusNumber  834U
#define _PCD_SIZE_PcdAcpiIoPciBusNumber 1
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPciBusNumber  _PCD_SIZE_PcdAcpiIoPciBusNumber 
#define _PCD_VALUE_PcdAcpiIoPciBusNumber  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdAcpiIoPciBusNumber = _PCD_VALUE_PcdAcpiIoPciBusNumber;
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiIoPciBusNumber;
#define _PCD_GET_MODE_8_PcdAcpiIoPciBusNumber  _gPcd_FixedAtBuild_PcdAcpiIoPciBusNumber
//#define _PCD_SET_MODE_8_PcdAcpiIoPciBusNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPciDeviceNumber  835U
#define _PCD_SIZE_PcdAcpiIoPciDeviceNumber 1
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPciDeviceNumber  _PCD_SIZE_PcdAcpiIoPciDeviceNumber 
#define _PCD_VALUE_PcdAcpiIoPciDeviceNumber  0x1FU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdAcpiIoPciDeviceNumber = _PCD_VALUE_PcdAcpiIoPciDeviceNumber;
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiIoPciDeviceNumber;
#define _PCD_GET_MODE_8_PcdAcpiIoPciDeviceNumber  _gPcd_FixedAtBuild_PcdAcpiIoPciDeviceNumber
//#define _PCD_SET_MODE_8_PcdAcpiIoPciDeviceNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPciFunctionNumber  837U
#define _PCD_SIZE_PcdAcpiIoPciFunctionNumber 1
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPciFunctionNumber  _PCD_SIZE_PcdAcpiIoPciFunctionNumber 
#define _PCD_VALUE_PcdAcpiIoPciFunctionNumber  0x2U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdAcpiIoPciFunctionNumber = _PCD_VALUE_PcdAcpiIoPciFunctionNumber;
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiIoPciFunctionNumber;
#define _PCD_GET_MODE_8_PcdAcpiIoPciFunctionNumber  _gPcd_FixedAtBuild_PcdAcpiIoPciFunctionNumber
//#define _PCD_SET_MODE_8_PcdAcpiIoPciFunctionNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPciEnableRegisterOffset  836U
#define _PCD_SIZE_PcdAcpiIoPciEnableRegisterOffset 2
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPciEnableRegisterOffset  _PCD_SIZE_PcdAcpiIoPciEnableRegisterOffset 
#define _PCD_VALUE_PcdAcpiIoPciEnableRegisterOffset  0x44U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiIoPciEnableRegisterOffset = _PCD_VALUE_PcdAcpiIoPciEnableRegisterOffset;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiIoPciEnableRegisterOffset;
#define _PCD_GET_MODE_16_PcdAcpiIoPciEnableRegisterOffset  _gPcd_FixedAtBuild_PcdAcpiIoPciEnableRegisterOffset
//#define _PCD_SET_MODE_16_PcdAcpiIoPciEnableRegisterOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoBarEnableMask  832U
#define _PCD_SIZE_PcdAcpiIoBarEnableMask 1
#define _PCD_GET_MODE_SIZE_PcdAcpiIoBarEnableMask  _PCD_SIZE_PcdAcpiIoBarEnableMask 
#define _PCD_VALUE_PcdAcpiIoBarEnableMask  0x80U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdAcpiIoBarEnableMask = _PCD_VALUE_PcdAcpiIoBarEnableMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiIoBarEnableMask;
#define _PCD_GET_MODE_8_PcdAcpiIoBarEnableMask  _gPcd_FixedAtBuild_PcdAcpiIoBarEnableMask
//#define _PCD_SET_MODE_8_PcdAcpiIoBarEnableMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPciBarRegisterOffset  833U
#define _PCD_SIZE_PcdAcpiIoPciBarRegisterOffset 2
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPciBarRegisterOffset  _PCD_SIZE_PcdAcpiIoPciBarRegisterOffset 
#define _PCD_VALUE_PcdAcpiIoPciBarRegisterOffset  0x00U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiIoPciBarRegisterOffset = _PCD_VALUE_PcdAcpiIoPciBarRegisterOffset;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiIoPciBarRegisterOffset;
#define _PCD_GET_MODE_16_PcdAcpiIoPciBarRegisterOffset  _gPcd_FixedAtBuild_PcdAcpiIoPciBarRegisterOffset
//#define _PCD_SET_MODE_16_PcdAcpiIoPciBarRegisterOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPortBaseAddress  838U
#define _PCD_SIZE_PcdAcpiIoPortBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPortBaseAddress  _PCD_SIZE_PcdAcpiIoPortBaseAddress 
#define _PCD_VALUE_PcdAcpiIoPortBaseAddress  0x1800U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddress = _PCD_VALUE_PcdAcpiIoPortBaseAddress;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddress;
#define _PCD_GET_MODE_16_PcdAcpiIoPortBaseAddress  _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddress
//#define _PCD_SET_MODE_16_PcdAcpiIoPortBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiPm1TmrOffset  840U
#define _PCD_SIZE_PcdAcpiPm1TmrOffset 2
#define _PCD_GET_MODE_SIZE_PcdAcpiPm1TmrOffset  _PCD_SIZE_PcdAcpiPm1TmrOffset 
#define _PCD_VALUE_PcdAcpiPm1TmrOffset  0x08U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiPm1TmrOffset = _PCD_VALUE_PcdAcpiPm1TmrOffset;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiPm1TmrOffset;
#define _PCD_GET_MODE_16_PcdAcpiPm1TmrOffset  _gPcd_FixedAtBuild_PcdAcpiPm1TmrOffset
//#define _PCD_SET_MODE_16_PcdAcpiPm1TmrOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPortBaseAddressMask  839U
#define _PCD_SIZE_PcdAcpiIoPortBaseAddressMask 2
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPortBaseAddressMask  _PCD_SIZE_PcdAcpiIoPortBaseAddressMask 
#define _PCD_VALUE_PcdAcpiIoPortBaseAddressMask  0xFFFCU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddressMask = _PCD_VALUE_PcdAcpiIoPortBaseAddressMask;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddressMask;
#define _PCD_GET_MODE_16_PcdAcpiIoPortBaseAddressMask  _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddressMask
//#define _PCD_SET_MODE_16_PcdAcpiIoPortBaseAddressMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspmBaseAddress  784U
#define _PCD_SIZE_PcdFspmBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdFspmBaseAddress  _PCD_SIZE_PcdFspmBaseAddress 
#define _PCD_VALUE_PcdFspmBaseAddress  0xffe69000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFspmBaseAddress = _PCD_VALUE_PcdFspmBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFspmBaseAddress;
#define _PCD_GET_MODE_32_PcdFspmBaseAddress  _gPcd_FixedAtBuild_PcdFspmBaseAddress
//#define _PCD_SET_MODE_32_PcdFspmBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress  4097U
#define _PCD_TOKEN_PcdFspsBaseAddress  _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress
#define _PCD_GET_MODE_32_PcdFspsBaseAddress  LibPcdGetEx32(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdFspsBaseAddress LibPcdGetExSize(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress)
#define _PCD_SET_MODE_32_PcdFspsBaseAddress(Value)  LibPcdSetEx32(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspsBaseAddress(Value)  LibPcdSetEx32S(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress, (Value))

#define _PCD_TOKEN_PcdTemporaryRamBase  775U
#define _PCD_SIZE_PcdTemporaryRamBase 4
#define _PCD_GET_MODE_SIZE_PcdTemporaryRamBase  _PCD_SIZE_PcdTemporaryRamBase 
#define _PCD_VALUE_PcdTemporaryRamBase  0xFEF00000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdTemporaryRamBase = _PCD_VALUE_PcdTemporaryRamBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdTemporaryRamBase;
#define _PCD_GET_MODE_32_PcdTemporaryRamBase  _gPcd_FixedAtBuild_PcdTemporaryRamBase
//#define _PCD_SET_MODE_32_PcdTemporaryRamBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTemporaryRamSize  776U
#define _PCD_SIZE_PcdTemporaryRamSize 4
#define _PCD_GET_MODE_SIZE_PcdTemporaryRamSize  _PCD_SIZE_PcdTemporaryRamSize 
#define _PCD_VALUE_PcdTemporaryRamSize  0x00080000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdTemporaryRamSize = _PCD_VALUE_PcdTemporaryRamSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdTemporaryRamSize;
#define _PCD_GET_MODE_32_PcdTemporaryRamSize  _gPcd_FixedAtBuild_PcdTemporaryRamSize
//#define _PCD_SET_MODE_32_PcdTemporaryRamSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFrameworkCompatibilitySupport  646U
#define _PCD_SIZE_PcdFrameworkCompatibilitySupport 1
#define _PCD_GET_MODE_SIZE_PcdFrameworkCompatibilitySupport  _PCD_SIZE_PcdFrameworkCompatibilitySupport 
#define _PCD_VALUE_PcdFrameworkCompatibilitySupport  ((BOOLEAN)0U)
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdFrameworkCompatibilitySupport = _PCD_VALUE_PcdFrameworkCompatibilitySupport;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFrameworkCompatibilitySupport;
#define _PCD_GET_MODE_BOOL_PcdFrameworkCompatibilitySupport  _gPcd_FixedAtBuild_PcdFrameworkCompatibilitySupport
//#define _PCD_SET_MODE_BOOL_PcdFrameworkCompatibilitySupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdLpcIoDecodeRange  612U
#define _PCD_SIZE_PcdLpcIoDecodeRange 2
#define _PCD_GET_MODE_SIZE_PcdLpcIoDecodeRange  _PCD_SIZE_PcdLpcIoDecodeRange 
#define _PCD_VALUE_PcdLpcIoDecodeRange  0x0010U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdLpcIoDecodeRange = _PCD_VALUE_PcdLpcIoDecodeRange;
extern const  UINT16  _gPcd_FixedAtBuild_PcdLpcIoDecodeRange;
#define _PCD_GET_MODE_16_PcdLpcIoDecodeRange  _gPcd_FixedAtBuild_PcdLpcIoDecodeRange
//#define _PCD_SET_MODE_16_PcdLpcIoDecodeRange  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PchLpcIoEnableDecoding  619U
#define _PCD_SIZE_PchLpcIoEnableDecoding 2
#define _PCD_GET_MODE_SIZE_PchLpcIoEnableDecoding  _PCD_SIZE_PchLpcIoEnableDecoding 
#define _PCD_VALUE_PchLpcIoEnableDecoding  0x3c03U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PchLpcIoEnableDecoding = _PCD_VALUE_PchLpcIoEnableDecoding;
extern const  UINT16  _gPcd_FixedAtBuild_PchLpcIoEnableDecoding;
#define _PCD_GET_MODE_16_PchLpcIoEnableDecoding  _gPcd_FixedAtBuild_PchLpcIoEnableDecoding
//#define _PCD_SET_MODE_16_PchLpcIoEnableDecoding  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdNct677FPresent  871U
#define _PCD_SIZE_PcdNct677FPresent 1
#define _PCD_GET_MODE_SIZE_PcdNct677FPresent  _PCD_SIZE_PcdNct677FPresent 
#define _PCD_VALUE_PcdNct677FPresent  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdNct677FPresent = _PCD_VALUE_PcdNct677FPresent;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdNct677FPresent;
#define _PCD_GET_MODE_BOOL_PcdNct677FPresent  _gPcd_FixedAtBuild_PcdNct677FPresent
//#define _PCD_SET_MODE_BOOL_PcdNct677FPresent  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuInitIpiDelayInMicroSeconds  1031U
#define _PCD_SIZE_PcdCpuInitIpiDelayInMicroSeconds 4
#define _PCD_GET_MODE_SIZE_PcdCpuInitIpiDelayInMicroSeconds  _PCD_SIZE_PcdCpuInitIpiDelayInMicroSeconds 
#define _PCD_VALUE_PcdCpuInitIpiDelayInMicroSeconds  10000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuInitIpiDelayInMicroSeconds = _PCD_VALUE_PcdCpuInitIpiDelayInMicroSeconds;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuInitIpiDelayInMicroSeconds;
#define _PCD_GET_MODE_32_PcdCpuInitIpiDelayInMicroSeconds  _gPcd_FixedAtBuild_PcdCpuInitIpiDelayInMicroSeconds
//#define _PCD_SET_MODE_32_PcdCpuInitIpiDelayInMicroSeconds  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuLocalApicBaseAddress  1033U
#define _PCD_SIZE_PcdCpuLocalApicBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdCpuLocalApicBaseAddress  _PCD_SIZE_PcdCpuLocalApicBaseAddress 
#define _PCD_VALUE_PcdCpuLocalApicBaseAddress  0xfee00000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuLocalApicBaseAddress = _PCD_VALUE_PcdCpuLocalApicBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuLocalApicBaseAddress;
#define _PCD_GET_MODE_32_PcdCpuLocalApicBaseAddress  _gPcd_FixedAtBuild_PcdCpuLocalApicBaseAddress
//#define _PCD_SET_MODE_32_PcdCpuLocalApicBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuMicrocodePatchAddress  777U
#define _PCD_SIZE_PcdCpuMicrocodePatchAddress 8
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchAddress  _PCD_SIZE_PcdCpuMicrocodePatchAddress 
#define _PCD_VALUE_PcdCpuMicrocodePatchAddress  0xffc80400ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdCpuMicrocodePatchAddress = _PCD_VALUE_PcdCpuMicrocodePatchAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdCpuMicrocodePatchAddress;
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchAddress  _gPcd_FixedAtBuild_PcdCpuMicrocodePatchAddress
//#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize  778U
#define _PCD_SIZE_PcdCpuMicrocodePatchRegionSize 8
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchRegionSize  _PCD_SIZE_PcdCpuMicrocodePatchRegionSize 
#define _PCD_VALUE_PcdCpuMicrocodePatchRegionSize  0xbfc00ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdCpuMicrocodePatchRegionSize = _PCD_VALUE_PcdCpuMicrocodePatchRegionSize;
extern const  UINT64  _gPcd_FixedAtBuild_PcdCpuMicrocodePatchRegionSize;
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchRegionSize  _gPcd_FixedAtBuild_PcdCpuMicrocodePatchRegionSize
//#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchRegionSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashMicrocodeOffset  781U
#define _PCD_SIZE_PcdFlashMicrocodeOffset 4
#define _PCD_GET_MODE_SIZE_PcdFlashMicrocodeOffset  _PCD_SIZE_PcdFlashMicrocodeOffset 
#define _PCD_VALUE_PcdFlashMicrocodeOffset  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashMicrocodeOffset = _PCD_VALUE_PcdFlashMicrocodeOffset;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashMicrocodeOffset;
#define _PCD_GET_MODE_32_PcdFlashMicrocodeOffset  _gPcd_FixedAtBuild_PcdFlashMicrocodeOffset
//#define _PCD_SET_MODE_32_PcdFlashMicrocodeOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashCodeCacheAddress  779U
#define _PCD_SIZE_PcdFlashCodeCacheAddress 4
#define _PCD_GET_MODE_SIZE_PcdFlashCodeCacheAddress  _PCD_SIZE_PcdFlashCodeCacheAddress 
#define _PCD_VALUE_PcdFlashCodeCacheAddress  0xff000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashCodeCacheAddress = _PCD_VALUE_PcdFlashCodeCacheAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashCodeCacheAddress;
#define _PCD_GET_MODE_32_PcdFlashCodeCacheAddress  _gPcd_FixedAtBuild_PcdFlashCodeCacheAddress
//#define _PCD_SET_MODE_32_PcdFlashCodeCacheAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashCodeCacheSize  780U
#define _PCD_SIZE_PcdFlashCodeCacheSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashCodeCacheSize  _PCD_SIZE_PcdFlashCodeCacheSize 
#define _PCD_VALUE_PcdFlashCodeCacheSize  0x1000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashCodeCacheSize = _PCD_VALUE_PcdFlashCodeCacheSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashCodeCacheSize;
#define _PCD_GET_MODE_32_PcdFlashCodeCacheSize  _gPcd_FixedAtBuild_PcdFlashCodeCacheSize
//#define _PCD_SET_MODE_32_PcdFlashCodeCacheSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFaultToleranceOffset  864U
#define _PCD_SIZE_PcdFaultToleranceOffset 4
#define _PCD_GET_MODE_SIZE_PcdFaultToleranceOffset  _PCD_SIZE_PcdFaultToleranceOffset 
#define _PCD_VALUE_PcdFaultToleranceOffset  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFaultToleranceOffset = _PCD_VALUE_PcdFaultToleranceOffset;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFaultToleranceOffset;
#define _PCD_GET_MODE_32_PcdFaultToleranceOffset  _gPcd_FixedAtBuild_PcdFaultToleranceOffset
//#define _PCD_SET_MODE_32_PcdFaultToleranceOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFtCpuMicrocodePatchAddress  866U
#define _PCD_SIZE_PcdFtCpuMicrocodePatchAddress 4
#define _PCD_GET_MODE_SIZE_PcdFtCpuMicrocodePatchAddress  _PCD_SIZE_PcdFtCpuMicrocodePatchAddress 
#define _PCD_VALUE_PcdFtCpuMicrocodePatchAddress  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFtCpuMicrocodePatchAddress = _PCD_VALUE_PcdFtCpuMicrocodePatchAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFtCpuMicrocodePatchAddress;
#define _PCD_GET_MODE_32_PcdFtCpuMicrocodePatchAddress  _gPcd_FixedAtBuild_PcdFtCpuMicrocodePatchAddress
//#define _PCD_SET_MODE_32_PcdFtCpuMicrocodePatchAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspModeSelection  783U
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection  _PCD_SIZE_PcdFspModeSelection 
#define _PCD_VALUE_PcdFspModeSelection  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdFspModeSelection = _PCD_VALUE_PcdFspModeSelection;
extern const  UINT8  _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartDebugEnable  965U
#define _PCD_SIZE_PcdSerialIoUartDebugEnable 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartDebugEnable  _PCD_SIZE_PcdSerialIoUartDebugEnable 
#define _PCD_VALUE_PcdSerialIoUartDebugEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartDebugEnable = _PCD_VALUE_PcdSerialIoUartDebugEnable;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialIoUartDebugEnable;
#define _PCD_GET_MODE_8_PcdSerialIoUartDebugEnable  _gPcd_FixedAtBuild_PcdSerialIoUartDebugEnable
//#define _PCD_SET_MODE_8_PcdSerialIoUartDebugEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartMode  970U
#define _PCD_SIZE_PcdSerialIoUartMode 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartMode  _PCD_SIZE_PcdSerialIoUartMode 
#define _PCD_VALUE_PcdSerialIoUartMode  2U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartMode = _PCD_VALUE_PcdSerialIoUartMode;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialIoUartMode;
#define _PCD_GET_MODE_8_PcdSerialIoUartMode  _gPcd_FixedAtBuild_PcdSerialIoUartMode
//#define _PCD_SET_MODE_8_PcdSerialIoUartMode  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartBaudRate  962U
#define _PCD_SIZE_PcdSerialIoUartBaudRate 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartBaudRate  _PCD_SIZE_PcdSerialIoUartBaudRate 
#define _PCD_VALUE_PcdSerialIoUartBaudRate  115200U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartBaudRate = _PCD_VALUE_PcdSerialIoUartBaudRate;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSerialIoUartBaudRate;
#define _PCD_GET_MODE_32_PcdSerialIoUartBaudRate  _gPcd_FixedAtBuild_PcdSerialIoUartBaudRate
//#define _PCD_SET_MODE_32_PcdSerialIoUartBaudRate  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTemporaryPciExpressRegionLength  1005U
#define _PCD_SIZE_PcdTemporaryPciExpressRegionLength 4
#define _PCD_GET_MODE_SIZE_PcdTemporaryPciExpressRegionLength  _PCD_SIZE_PcdTemporaryPciExpressRegionLength 
#define _PCD_VALUE_PcdTemporaryPciExpressRegionLength  0x10000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdTemporaryPciExpressRegionLength = _PCD_VALUE_PcdTemporaryPciExpressRegionLength;
extern const  UINT32  _gPcd_FixedAtBuild_PcdTemporaryPciExpressRegionLength;
#define _PCD_GET_MODE_32_PcdTemporaryPciExpressRegionLength  _gPcd_FixedAtBuild_PcdTemporaryPciExpressRegionLength
//#define _PCD_SET_MODE_32_PcdTemporaryPciExpressRegionLength  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartParity  972U
#define _PCD_SIZE_PcdSerialIoUartParity 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartParity  _PCD_SIZE_PcdSerialIoUartParity 
#define _PCD_VALUE_PcdSerialIoUartParity  1U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartParity = _PCD_VALUE_PcdSerialIoUartParity;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialIoUartParity;
#define _PCD_GET_MODE_8_PcdSerialIoUartParity  _gPcd_FixedAtBuild_PcdSerialIoUartParity
//#define _PCD_SET_MODE_8_PcdSerialIoUartParity  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartDataBits  964U
#define _PCD_SIZE_PcdSerialIoUartDataBits 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartDataBits  _PCD_SIZE_PcdSerialIoUartDataBits 
#define _PCD_VALUE_PcdSerialIoUartDataBits  8U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartDataBits = _PCD_VALUE_PcdSerialIoUartDataBits;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialIoUartDataBits;
#define _PCD_GET_MODE_8_PcdSerialIoUartDataBits  _gPcd_FixedAtBuild_PcdSerialIoUartDataBits
//#define _PCD_SET_MODE_8_PcdSerialIoUartDataBits  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartStopBits  975U
#define _PCD_SIZE_PcdSerialIoUartStopBits 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartStopBits  _PCD_SIZE_PcdSerialIoUartStopBits 
#define _PCD_VALUE_PcdSerialIoUartStopBits  1U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartStopBits = _PCD_VALUE_PcdSerialIoUartStopBits;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialIoUartStopBits;
#define _PCD_GET_MODE_8_PcdSerialIoUartStopBits  _gPcd_FixedAtBuild_PcdSerialIoUartStopBits
//#define _PCD_SET_MODE_8_PcdSerialIoUartStopBits  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartAutoFlow  961U
#define _PCD_SIZE_PcdSerialIoUartAutoFlow 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartAutoFlow  _PCD_SIZE_PcdSerialIoUartAutoFlow 
#define _PCD_VALUE_PcdSerialIoUartAutoFlow  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartAutoFlow = _PCD_VALUE_PcdSerialIoUartAutoFlow;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialIoUartAutoFlow;
#define _PCD_GET_MODE_8_PcdSerialIoUartAutoFlow  _gPcd_FixedAtBuild_PcdSerialIoUartAutoFlow
//#define _PCD_SET_MODE_8_PcdSerialIoUartAutoFlow  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartRxPinMux  974U
#define _PCD_SIZE_PcdSerialIoUartRxPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartRxPinMux  _PCD_SIZE_PcdSerialIoUartRxPinMux 
#define _PCD_VALUE_PcdSerialIoUartRxPinMux  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartRxPinMux = _PCD_VALUE_PcdSerialIoUartRxPinMux;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSerialIoUartRxPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartRxPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartRxPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartRxPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartTxPinMux  977U
#define _PCD_SIZE_PcdSerialIoUartTxPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartTxPinMux  _PCD_SIZE_PcdSerialIoUartTxPinMux 
#define _PCD_VALUE_PcdSerialIoUartTxPinMux  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartTxPinMux = _PCD_VALUE_PcdSerialIoUartTxPinMux;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSerialIoUartTxPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartTxPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartTxPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartTxPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartRtsPinMux  973U
#define _PCD_SIZE_PcdSerialIoUartRtsPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartRtsPinMux  _PCD_SIZE_PcdSerialIoUartRtsPinMux 
#define _PCD_VALUE_PcdSerialIoUartRtsPinMux  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartRtsPinMux = _PCD_VALUE_PcdSerialIoUartRtsPinMux;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSerialIoUartRtsPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartRtsPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartRtsPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartRtsPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartCtsPinMux  963U
#define _PCD_SIZE_PcdSerialIoUartCtsPinMux 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartCtsPinMux  _PCD_SIZE_PcdSerialIoUartCtsPinMux 
#define _PCD_VALUE_PcdSerialIoUartCtsPinMux  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartCtsPinMux = _PCD_VALUE_PcdSerialIoUartCtsPinMux;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSerialIoUartCtsPinMux;
#define _PCD_GET_MODE_32_PcdSerialIoUartCtsPinMux  _gPcd_FixedAtBuild_PcdSerialIoUartCtsPinMux
//#define _PCD_SET_MODE_32_PcdSerialIoUartCtsPinMux  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartDebugMmioBase  966U
#define _PCD_SIZE_PcdSerialIoUartDebugMmioBase 4
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartDebugMmioBase  _PCD_SIZE_PcdSerialIoUartDebugMmioBase 
#define _PCD_VALUE_PcdSerialIoUartDebugMmioBase  0xFE036000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSerialIoUartDebugMmioBase = _PCD_VALUE_PcdSerialIoUartDebugMmioBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSerialIoUartDebugMmioBase;
#define _PCD_GET_MODE_32_PcdSerialIoUartDebugMmioBase  _gPcd_FixedAtBuild_PcdSerialIoUartDebugMmioBase
//#define _PCD_SET_MODE_32_PcdSerialIoUartDebugMmioBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdLpcUartDebugEnable  947U
#define _PCD_SIZE_PcdLpcUartDebugEnable 1
#define _PCD_GET_MODE_SIZE_PcdLpcUartDebugEnable  _PCD_SIZE_PcdLpcUartDebugEnable 
#define _PCD_VALUE_PcdLpcUartDebugEnable  0x1U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdLpcUartDebugEnable = _PCD_VALUE_PcdLpcUartDebugEnable;
extern const  UINT8  _gPcd_FixedAtBuild_PcdLpcUartDebugEnable;
#define _PCD_GET_MODE_8_PcdLpcUartDebugEnable  _gPcd_FixedAtBuild_PcdLpcUartDebugEnable
//#define _PCD_SET_MODE_8_PcdLpcUartDebugEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDebugInterfaceFlags  929U
#define _PCD_SIZE_PcdDebugInterfaceFlags 1
#define _PCD_GET_MODE_SIZE_PcdDebugInterfaceFlags  _PCD_SIZE_PcdDebugInterfaceFlags 
#define _PCD_VALUE_PcdDebugInterfaceFlags  0x02U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdDebugInterfaceFlags = _PCD_VALUE_PcdDebugInterfaceFlags;
extern const  UINT8  _gPcd_FixedAtBuild_PcdDebugInterfaceFlags;
#define _PCD_GET_MODE_8_PcdDebugInterfaceFlags  _gPcd_FixedAtBuild_PcdDebugInterfaceFlags
//#define _PCD_SET_MODE_8_PcdDebugInterfaceFlags  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialDebugLevel  960U
#define _PCD_SIZE_PcdSerialDebugLevel 1
#define _PCD_GET_MODE_SIZE_PcdSerialDebugLevel  _PCD_SIZE_PcdSerialDebugLevel 
#define _PCD_VALUE_PcdSerialDebugLevel  3U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialDebugLevel = _PCD_VALUE_PcdSerialDebugLevel;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialDebugLevel;
#define _PCD_GET_MODE_8_PcdSerialDebugLevel  _gPcd_FixedAtBuild_PcdSerialDebugLevel
//#define _PCD_SET_MODE_8_PcdSerialDebugLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdIsaSerialUartBase  945U
#define _PCD_SIZE_PcdIsaSerialUartBase 1
#define _PCD_GET_MODE_SIZE_PcdIsaSerialUartBase  _PCD_SIZE_PcdIsaSerialUartBase 
#define _PCD_VALUE_PcdIsaSerialUartBase  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdIsaSerialUartBase = _PCD_VALUE_PcdIsaSerialUartBase;
extern const  UINT8  _gPcd_FixedAtBuild_PcdIsaSerialUartBase;
#define _PCD_GET_MODE_8_PcdIsaSerialUartBase  _gPcd_FixedAtBuild_PcdIsaSerialUartBase
//#define _PCD_SET_MODE_8_PcdIsaSerialUartBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTopMemoryCacheSize  1008U
#define _PCD_SIZE_PcdTopMemoryCacheSize 4
#define _PCD_GET_MODE_SIZE_PcdTopMemoryCacheSize  _PCD_SIZE_PcdTopMemoryCacheSize 
#define _PCD_VALUE_PcdTopMemoryCacheSize  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdTopMemoryCacheSize = _PCD_VALUE_PcdTopMemoryCacheSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdTopMemoryCacheSize;
#define _PCD_GET_MODE_32_PcdTopMemoryCacheSize  _gPcd_FixedAtBuild_PcdTopMemoryCacheSize
//#define _PCD_SET_MODE_32_PcdTopMemoryCacheSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdBiosAreaBaseAddress  913U
#define _PCD_SIZE_PcdBiosAreaBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdBiosAreaBaseAddress  _PCD_SIZE_PcdBiosAreaBaseAddress 
#define _PCD_VALUE_PcdBiosAreaBaseAddress  0xff000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdBiosAreaBaseAddress = _PCD_VALUE_PcdBiosAreaBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdBiosAreaBaseAddress;
#define _PCD_GET_MODE_32_PcdBiosAreaBaseAddress  _gPcd_FixedAtBuild_PcdBiosAreaBaseAddress
//#define _PCD_SET_MODE_32_PcdBiosAreaBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvFspMOffset  797U
#define _PCD_SIZE_PcdFlashFvFspMOffset 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFspMOffset  _PCD_SIZE_PcdFlashFvFspMOffset 
#define _PCD_VALUE_PcdFlashFvFspMOffset  0xe69000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFspMOffset = _PCD_VALUE_PcdFlashFvFspMOffset;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvFspMOffset;
#define _PCD_GET_MODE_32_PcdFlashFvFspMOffset  _gPcd_FixedAtBuild_PcdFlashFvFspMOffset
//#define _PCD_SET_MODE_32_PcdFlashFvFspMOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFsptBaseAddress  785U
#define _PCD_SIZE_PcdFsptBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdFsptBaseAddress  _PCD_SIZE_PcdFsptBaseAddress 
#define _PCD_VALUE_PcdFsptBaseAddress  0xfff39000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFsptBaseAddress = _PCD_VALUE_PcdFsptBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFsptBaseAddress;
#define _PCD_GET_MODE_32_PcdFsptBaseAddress  _gPcd_FixedAtBuild_PcdFsptBaseAddress
//#define _PCD_SET_MODE_32_PcdFsptBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspTemporaryRamSize  773U
#define _PCD_SIZE_PcdFspTemporaryRamSize 4
#define _PCD_GET_MODE_SIZE_PcdFspTemporaryRamSize  _PCD_SIZE_PcdFspTemporaryRamSize 
#define _PCD_VALUE_PcdFspTemporaryRamSize  0x00040000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFspTemporaryRamSize = _PCD_VALUE_PcdFspTemporaryRamSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFspTemporaryRamSize;
#define _PCD_GET_MODE_32_PcdFspTemporaryRamSize  _gPcd_FixedAtBuild_PcdFspTemporaryRamSize
//#define _PCD_SET_MODE_32_PcdFspTemporaryRamSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD


RETURN_STATUS
EFIAPI
BaseDebugLibSerialPortConstructor (
  VOID
  );

RETURN_STATUS
EFIAPI
AcpiTimerLibConstructor (
  VOID
  );


VOID
EFIAPI
ProcessLibraryConstructorList (
  VOID
  )
{
  RETURN_STATUS  Status;

  Status = BaseDebugLibSerialPortConstructor ();
  ASSERT_RETURN_ERROR (Status);

  Status = AcpiTimerLibConstructor ();
  ASSERT_RETURN_ERROR (Status);

}



VOID
EFIAPI
ProcessLibraryDestructorList (
  VOID
  )
{

}
