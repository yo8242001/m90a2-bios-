/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.c
  Abstract:       Auto-generated AutoGen.c for building module or library.
**/
#include <PiPei.h>
#include <Library/DebugLib.h>
#include <Library/PeimEntryPoint.h>
#ifndef ASSERT_RETURN_ERROR
#define ASSERT_RETURN_ERROR ASSERT_EFI_ERROR
#endif


GLOBAL_REMOVE_IF_UNREFERENCED GUID gEfiCallerIdGuid = {0xEEEE611D, 0xF78F, 0x4FB9, {0xB8, 0x68, 0x55, 0x90, 0x7F, 0x16, 0x92, 0x80}};

GLOBAL_REMOVE_IF_UNREFERENCED CHAR8 *gEfiCallerBaseName = "PlatformInitPreMem";

// Guids
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMemoryTypeInformationGuid = { 0x4C19049F, 0x4137, 0x4DD3, { 0x9C, 0x10, 0x8B, 0x97, 0xA8, 0x3F, 0xFD, 0xFA }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMinPlatformPkgTokenSpaceGuid = {0x69d13bf0, 0xaf91, 0x4d96, {0xaa, 0x9f, 0x21, 0x84, 0xc5, 0xce, 0x3b, 0xc0}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdePkgTokenSpaceGuid = { 0x914AEBE7, 0x4635, 0x459b, { 0xAA, 0x1C, 0x11, 0xE2, 0x19, 0xB0, 0x3A, 0x10 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGpioCheckConflictHobGuid = {0x5603f872, 0xefac, 0x40ae, {0xb9, 0x7e, 0x13, 0xb2, 0xf8, 0x07, 0x80, 0x21}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGpioLibUnlockHobGuid = { 0xA7892E49, 0x0F9F, 0x4166, { 0xB8, 0xD6, 0x8A, 0x9B, 0xD9, 0x8B, 0x17, 0x38 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeSpecificDataGuid = { 0x335984BD, 0xE805, 0x409A, { 0xB8, 0xF8, 0xD2, 0x7E, 0xCE, 0x5F, 0xF7, 0xA6 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeDataTypeDebugGuid = { 0x9A4E9246, 0xD553, 0x11D5, { 0x87, 0xE2, 0x00, 0x06, 0x29, 0x45, 0xC3, 0xB9 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPkgTokenSpaceGuid = {0x977c97c1, 0x47e1, 0x4b6b, {0x96, 0x69, 0x43, 0x66, 0x99, 0xcb, 0xe4, 0x5b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiChipsetPkgTokenSpaceGuid = {0xb1fbf84a, 0xc091, 0x4a80, {0xa7, 0x44, 0x23, 0x44, 0x2a, 0x2b, 0x7b, 0xdf}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid = {0xe938c9be,0xcfc2,0x4a9d,{0xa3,0xcd,0x96,0x53,0xd8,0x13,0x30,0x09}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcAtChipsetPkgTokenSpaceGuid = { 0x326ae723, 0xae32, 0x4589, { 0x98, 0xb8, 0xca, 0xc2, 0x3c, 0xdc, 0xc1, 0xb1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiMemoryInfoDataGuid = { 0x9b2071d4, 0xb054, 0x4e0c, { 0x8d, 0x09, 0x11, 0xcf, 0x8b, 0x9f, 0x03, 0x23 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiScheduleResetHobGuid = { 0xEA0597FF, 0x8858, 0x41CA, { 0xBB, 0xC1, 0xFE, 0x18, 0xFC, 0xD2, 0x8E, 0x22 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTwoLmInfoHobGuid = { 0x7b348c7a, 0x6eae, 0x454e, { 0x9f, 0x06, 0xee, 0x71, 0x9b, 0x33, 0xaf, 0xf2}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchDmiConfigGuid = {0xB3A61210, 0x1CD3, 0x4797, {0x8E, 0xE6, 0xD3, 0x42, 0x9C, 0x4F, 0x17, 0xBD}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFirmwareFileSystem2Guid = { 0x8c8ce578, 0x8a3d, 0x4f1c, { 0x99, 0x35, 0x89, 0x61, 0x85, 0xc3, 0x2d, 0xd3 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocStackGuid = { 0x4ED4BF27, 0x4092, 0x42E9, { 0x80, 0x7D, 0x52, 0x7B, 0x1D, 0x00, 0xC9, 0xBD }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocBspStoreGuid = { 0x564B33CD, 0xC92A, 0x4593, { 0x90, 0xBF, 0x24, 0x73, 0xE4, 0x3C, 0x63, 0x22 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocModuleGuid = { 0xF8E21975, 0x0899, 0x4F58, { 0xA4, 0xBE, 0x55, 0x25, 0xA9, 0xC6, 0xD7, 0x7A }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiGlobalVariableGuid = { 0x1368881, 0xc4ad, 0x4b1d, { 0xb6, 0x31, 0xd5, 0x7a, 0x8e, 0xc8, 0xdb, 0x6b } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBoardModuleTokenSpaceGuid = {0x72d1fff7, 0xa42a, 0x4219, {0xb9, 0x95, 0x5a, 0x67, 0x53, 0x6e, 0xa4, 0x2a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSetupVariableGuid = {0xEC87D643, 0xEBA4, 0x4BB5, { 0xA1, 0xE5, 0x3F, 0x3E, 0x36, 0xB2, 0x0D, 0xA9}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBootStateAfterCapsuleGuid = { 0xe3600c53, 0x3f83, 0x4a0f, { 0xb0, 0xb2, 0x39, 0x77, 0xf,  0xe2, 0xc0, 0x5 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdeModulePkgTokenSpaceGuid = { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPlatformModuleTokenSpaceGuid = {0x69d13bf0, 0xaf91, 0x4d96, {0xaa, 0x9f, 0x21, 0x84, 0xc5, 0xce, 0x3b, 0xc0}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeSetupVariableGuid = {0x5432122d, 0xd034, 0x49d2, {0xa6, 0xde, 0x65, 0xa8, 0x29, 0xeb, 0x4c, 0x74}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuSetupVariableGuid = {0xb08f97ff, 0xe6e8, 0x4193, {0xa9, 0x97, 0x5e, 0x9e, 0x9b, 0xa,  0xdb, 0x32}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSaSetupVariableGuid = {0x72c5e28c, 0x7783, 0x43a1, {0x87, 0x67, 0xfa, 0xd7, 0x3f, 0xcc, 0xaf, 0xa4}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchSetupVariableGuid = {0x4570b7f1, 0xade8, 0x4943, {0x8d, 0xc3, 0x40, 0x64, 0x72, 0x84, 0x23, 0x84}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiSetupVariableGuid = {0xAAF8E719, 0x48F8, 0x4099, {0xA6, 0xF7, 0x64, 0x5F, 0xBD, 0x69, 0x4C, 0x3D}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gDebugConfigVariableGuid = {0xDE0A5E74, 0x4E3E, 0x3D96, {0xA4, 0x40, 0x2C, 0x96, 0xEC, 0xBD, 0x3C, 0x97}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFastBootExceptionInfoHobGuid = {0x4ed88276, 0xd4df, 0x4d03, {0x86, 0x61, 0x29, 0x58, 0x01, 0xb2, 0xda, 0x58}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBootStateGuid = {0x60b5e939, 0x0fcf, 0x4227, {0xba, 0x83, 0x6b, 0xbe, 0xd4, 0x5b, 0xc0, 0xe3}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGlobalVariableGuid = { 0x8BE4DF61, 0x93CA, 0x11D2, { 0xAA, 0x0D, 0x00, 0xE0, 0x98, 0x03, 0x2B, 0x8C }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gChassisIntrudeDetHobGuid = {0xdea43de2, 0x756b, 0x4b3b, {0x75, 0x1c, 0xad, 0xeb, 0x8d, 0xff, 0x56, 0xa3}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBiosIdGuid = { 0xC3E36D09, 0x8294, 0x4b97, { 0xA8, 0x57, 0xD5, 0x28, 0x8F, 0xE3, 0x3E, 0x28 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBoardDetectGuid = {0x1792429d, 0x9d94, 0x4e08, {0xa0, 0x99, 0x73, 0xa2, 0x86, 0xae, 0xb4, 0x35}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBoardPreMemInitGuid = {0x191dcfcf, 0xe16e, 0x43bb, {0x9b, 0xc3, 0x6e, 0xee, 0x6f, 0xab, 0x3a, 0x27}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBoardPostMemInitGuid = {0xa0e933ea, 0xa69, 0x47fb,  {0xb2, 0xab, 0xa1, 0x6f, 0x71, 0x2d, 0x6f, 0x58}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBoardNotificationInitGuid = {0x78dbcabf, 0xc544, 0x4e6f, {0xaf, 0x3a, 0x71, 0x17, 0xd9, 0x42, 0x4e, 0xd1}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBiosInfoRecoveryGuid = {0x230f6679, 0xf703, 0x4dc2, {0xb2, 0xb7, 0x41, 0xc6, 0x70, 0xbc, 0xc0, 0xd1}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFspNonVolatileStorageHobGuid = { 0x721acf02, 0x4d77, 0x4c2a, { 0xb3, 0xdc, 0x27, 0x0b, 0x7b, 0xa9, 0xe4, 0xb0 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMemoryOverwriteControlDataGuid = { 0xe20939be, 0x32d4, 0x41be, {0xa1, 0x50, 0x89, 0x7f, 0x85, 0xd4, 0x98, 0x29 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIntelFsp2PkgTokenSpaceGuid = { 0xed6e0531, 0xf715, 0x4a3d, { 0x9b, 0x12, 0xc1, 0xca, 0x5e, 0xf6, 0x98, 0xa2 } };

// PPIs
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid = {0xf894643d, 0xc449, 0x42d1, {0x8e, 0xa8, 0x85, 0xbd, 0xd8, 0xc6, 0x5b, 0xde } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiMasterBootModePpiGuid = { 0x7408d748, 0xfc8c, 0x4ee6, {0x92, 0x88, 0xc4, 0xbe, 0xc0, 0x92, 0xa4, 0x10 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiBootInRecoveryModePpiGuid = { 0x17ee496a, 0xd8e4, 0x4b9a, {0x94, 0xd1, 0xce, 0x82, 0x72, 0x30, 0x8, 0x50 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPlatformInitTempRamExitPpiGuid = {0xbae23646, 0xbd60, 0x4f8b, {0xb3, 0xf9, 0xf3, 0x91, 0xee, 0x7e, 0xe6, 0xc8}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid = { 0x2ab86ef5, 0xecb5, 0x4134, { 0xb5, 0x56, 0x38, 0x54, 0xca, 0x1f, 0xe1, 0xb4 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiBaseMemoryTestPpiGuid = {0xb6ec423c, 0x21d2, 0x490d, {0x85, 0xc6, 0xdd, 0x58, 0x64, 0xea, 0xa6, 0x74}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiPlatformMemorySizePpiGuid = {0x9a7ef41e, 0xc140, 0x4bd1, {0xb8, 0x84, 0x1e, 0x11, 0x24, 0x0b, 0x4c, 0xe6}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchSpiPpiGuid = {0xdade7ce3, 0x6971, 0x4b75, {0x82, 0x5e, 0xe, 0xe0, 0xeb, 0x17, 0x72, 0x2d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcdPpiGuid = { 0x6e81c58, 0x4ad7, 0x44bc, { 0x83, 0x90, 0xf1, 0x2, 0x65, 0xf7, 0x24, 0x80 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiPcdPpiGuid = { 0x1f34d25, 0x4de2, 0x23ad, { 0x3f, 0xf3, 0x36, 0x35, 0x3f, 0xf3, 0x23, 0xf1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGetPcdInfoPpiGuid = { 0x4d8b155b, 0xc059, 0x4c8f, { 0x89, 0x26,  0x6, 0xfd, 0x43, 0x31, 0xdb, 0x8a } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGetPcdInfoPpiGuid = { 0xa60c6b59, 0xe459, 0x425d, { 0x9c, 0x69,  0xb, 0xcc, 0x9c, 0xb2, 0x7d, 0x81 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid = { 0x49edb1c1, 0xbf21, 0x4761, { 0xbb, 0x12, 0xeb, 0x0, 0x31, 0xaa, 0xbb, 0x39 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid = { 0xea7ca24b, 0xded5, 0x4dad, { 0xa3, 0x89, 0xbf, 0x82, 0x7e, 0x8f, 0x9b, 0x38 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDebugServicePpiGuid = {0x36232936, 0xe76, 0x31c8, { 0xa1, 0x3a, 0x3a, 0xf2, 0xfc, 0x1c, 0x39, 0x32} };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPeiSbCustomPpiGuid = {0x38965bb5,0x8097,0x40f5,{0xb7,0x42,0x8c,0xc1,0x4a,0x64,0x9b,0x64}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPeiEndOfMemDetectGuid = {0x633194be, 0x1697, 0x11e1, {0xb5, 0xf0, 0x2c, 0xb2, 0x48, 0x24, 0x01, 0x9b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiCapsulePpiGuid = { 0x3acf33ee, 0xd892, 0x40f4, { 0xa2, 0xfc, 0x38, 0x54, 0xd2, 0xe1, 0x32, 0x3d }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiBootInNonS3ModePpiGuid = { 0x667ef084, 0x74ef, 0x4707, { 0x90, 0xb3, 0x75, 0x14, 0x59, 0x20, 0xb3, 0x9c }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiFvCnvDispatchFlagPpiGuid = {0x2ea45093, 0xa4e6, 0x42ac, {0x86, 0xcf, 0x5e, 0xc6, 0xbf, 0xfb, 0x88, 0x85}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPatchConfigurationDataPreMemPpiGuid = {0xa09b1a0c, 0x690c, 0x4d48, {0xa8, 0x98, 0xa1, 0x2c, 0x94, 0x26, 0xd7, 0x06}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSetupVariablesReadyPpiGuid = {0xda549f2b, 0xb2ed, 0x43a2, {0xb2, 0x4d, 0xc3, 0x67, 0x67, 0xa8, 0xcf, 0x27}};

// Definition of SkuId Array
GLOBAL_REMOVE_IF_UNREFERENCED UINT64 _gPcd_SkuId_Array[] = {0x0,0x1,0x0,0x2,0x0,0x3,0x0};

// Definition of PCDs used in this module
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiAcpiReclaimMemorySize = _PCD_VALUE_PcdPlatformEfiAcpiReclaimMemorySize;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiAcpiNvsMemorySize = _PCD_VALUE_PcdPlatformEfiAcpiNvsMemorySize;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiReservedMemorySize = _PCD_VALUE_PcdPlatformEfiReservedMemorySize;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiRtDataMemorySize = _PCD_VALUE_PcdPlatformEfiRtDataMemorySize;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiRtCodeMemorySize = _PCD_VALUE_PcdPlatformEfiRtCodeMemorySize;
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdFspWrapperBootMode = _PCD_VALUE_PcdFspWrapperBootMode;
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdStopAfterDebugInit = _PCD_VALUE_PcdStopAfterDebugInit;
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdStopAfterMemInit = _PCD_VALUE_PcdStopAfterMemInit;

// Definition of PCDs used in libraries

#define _PCD_TOKEN_PcdDebugPrintErrorLevel  717U
#define _PCD_SIZE_PcdDebugPrintErrorLevel 4
#define _PCD_GET_MODE_SIZE_PcdDebugPrintErrorLevel  _PCD_SIZE_PcdDebugPrintErrorLevel 
#define _PCD_VALUE_PcdDebugPrintErrorLevel  0x80000044U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel = _PCD_VALUE_PcdDebugPrintErrorLevel;
extern const  UINT32  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel;
#define _PCD_GET_MODE_32_PcdDebugPrintErrorLevel  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel
//#define _PCD_SET_MODE_32_PcdDebugPrintErrorLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress = _PCD_VALUE_PcdPciExpressBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdReportStatusCodePropertyMask  730U
#define _PCD_SIZE_PcdReportStatusCodePropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdReportStatusCodePropertyMask  _PCD_SIZE_PcdReportStatusCodePropertyMask 
#define _PCD_VALUE_PcdReportStatusCodePropertyMask  0x07U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask = _PCD_VALUE_PcdReportStatusCodePropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask;
#define _PCD_GET_MODE_8_PcdReportStatusCodePropertyMask  _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask
//#define _PCD_SET_MODE_8_PcdReportStatusCodePropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEmbeddedEnable  932U
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable  _PCD_SIZE_PcdEmbeddedEnable 
#define _PCD_VALUE_PcdEmbeddedEnable  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable = _PCD_VALUE_PcdEmbeddedEnable;
extern const  UINT8  _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdAcpiIoPortBaseAddress  550U
#define _PCD_SIZE_AmiPcdAcpiIoPortBaseAddress 2
#define _PCD_GET_MODE_SIZE_AmiPcdAcpiIoPortBaseAddress  _PCD_SIZE_AmiPcdAcpiIoPortBaseAddress 
#define _PCD_VALUE_AmiPcdAcpiIoPortBaseAddress  0x1800U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_AmiPcdAcpiIoPortBaseAddress = _PCD_VALUE_AmiPcdAcpiIoPortBaseAddress;
extern const  UINT16  _gPcd_FixedAtBuild_AmiPcdAcpiIoPortBaseAddress;
#define _PCD_GET_MODE_16_AmiPcdAcpiIoPortBaseAddress  _gPcd_FixedAtBuild_AmiPcdAcpiIoPortBaseAddress
//#define _PCD_SET_MODE_16_AmiPcdAcpiIoPortBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSbPwrLossData  6U
#define _PCD_GET_MODE_16_PcdSbPwrLossData  LibPcdGet16(_PCD_TOKEN_PcdSbPwrLossData)
#define _PCD_GET_MODE_SIZE_PcdSbPwrLossData  LibPcdGetSize(_PCD_TOKEN_PcdSbPwrLossData)
#define _PCD_SET_MODE_16_PcdSbPwrLossData(Value)  LibPcdSet16(_PCD_TOKEN_PcdSbPwrLossData, (Value))
#define _PCD_SET_MODE_16_S_PcdSbPwrLossData(Value)  LibPcdSet16S(_PCD_TOKEN_PcdSbPwrLossData, (Value))

#define _PCD_TOKEN_PcdSbPwrLossDataMask  548U
#define _PCD_SIZE_PcdSbPwrLossDataMask 2
#define _PCD_GET_MODE_SIZE_PcdSbPwrLossDataMask  _PCD_SIZE_PcdSbPwrLossDataMask 
#define _PCD_VALUE_PcdSbPwrLossDataMask  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdSbPwrLossDataMask = _PCD_VALUE_PcdSbPwrLossDataMask;
extern const  UINT16  _gPcd_FixedAtBuild_PcdSbPwrLossDataMask;
#define _PCD_GET_MODE_16_PcdSbPwrLossDataMask  _gPcd_FixedAtBuild_PcdSbPwrLossDataMask
//#define _PCD_SET_MODE_16_PcdSbPwrLossDataMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdHpetMsiEnable  844U
#define _PCD_SIZE_PcdHpetMsiEnable 1
#define _PCD_GET_MODE_SIZE_PcdHpetMsiEnable  _PCD_SIZE_PcdHpetMsiEnable 
#define _PCD_VALUE_PcdHpetMsiEnable  ((BOOLEAN)1U)
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdHpetMsiEnable = _PCD_VALUE_PcdHpetMsiEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdHpetMsiEnable;
#define _PCD_GET_MODE_BOOL_PcdHpetMsiEnable  _gPcd_FixedAtBuild_PcdHpetMsiEnable
//#define _PCD_SET_MODE_BOOL_PcdHpetMsiEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSbWakeType  7U
#define _PCD_GET_MODE_8_PcdSbWakeType  LibPcdGet8(_PCD_TOKEN_PcdSbWakeType)
#define _PCD_GET_MODE_SIZE_PcdSbWakeType  LibPcdGetSize(_PCD_TOKEN_PcdSbWakeType)
#define _PCD_SET_MODE_8_PcdSbWakeType(Value)  LibPcdSet8(_PCD_TOKEN_PcdSbWakeType, (Value))
#define _PCD_SET_MODE_8_S_PcdSbWakeType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdSbWakeType, (Value))

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength  2097153U
#define _PCD_TOKEN_PcdPciExpressRegionLength  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength
#define _PCD_GET_MODE_32_PcdPciExpressRegionLength  LibPcdGetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_GET_MODE_SIZE_PcdPciExpressRegionLength LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_SET_MODE_32_PcdPciExpressRegionLength(Value)  LibPcdSetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_SET_MODE_32_S_PcdPciExpressRegionLength(Value)  LibPcdSetEx32S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))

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

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress  2097154U
#define _PCD_TOKEN_PcdSiPciExpressBaseAddress  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress
#define _PCD_GET_MODE_64_PcdSiPciExpressBaseAddress  LibPcdGetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdSiPciExpressBaseAddress LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_SET_MODE_64_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))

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

#define _PCD_TOKEN_PcdSoftwareGuardEnable  996U
#define _PCD_SIZE_PcdSoftwareGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdSoftwareGuardEnable  _PCD_SIZE_PcdSoftwareGuardEnable 
#define _PCD_VALUE_PcdSoftwareGuardEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdSoftwareGuardEnable = _PCD_VALUE_PcdSoftwareGuardEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdSoftwareGuardEnable  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdSoftwareGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSpinLockTimeout  732U
#define _PCD_SIZE_PcdSpinLockTimeout 4
#define _PCD_GET_MODE_SIZE_PcdSpinLockTimeout  _PCD_SIZE_PcdSpinLockTimeout 
#define _PCD_VALUE_PcdSpinLockTimeout  10000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSpinLockTimeout = _PCD_VALUE_PcdSpinLockTimeout;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSpinLockTimeout;
#define _PCD_GET_MODE_32_PcdSpinLockTimeout  _gPcd_FixedAtBuild_PcdSpinLockTimeout
//#define _PCD_SET_MODE_32_PcdSpinLockTimeout  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdBiosGuardEnable  914U
#define _PCD_SIZE_PcdBiosGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdBiosGuardEnable  _PCD_SIZE_PcdBiosGuardEnable 
#define _PCD_VALUE_PcdBiosGuardEnable  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdBiosGuardEnable = _PCD_VALUE_PcdBiosGuardEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdBiosGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdBiosGuardEnable  _gPcd_FixedAtBuild_PcdBiosGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdBiosGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdPostCodePropertyMask  729U
#define _PCD_SIZE_PcdPostCodePropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdPostCodePropertyMask  _PCD_SIZE_PcdPostCodePropertyMask 
#define _PCD_VALUE_PcdPostCodePropertyMask  0x08U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdPostCodePropertyMask = _PCD_VALUE_PcdPostCodePropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdPostCodePropertyMask;
#define _PCD_GET_MODE_8_PcdPostCodePropertyMask  _gPcd_FixedAtBuild_PcdPostCodePropertyMask
//#define _PCD_SET_MODE_8_PcdPostCodePropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEcPresent  72U
#define _PCD_GET_MODE_BOOL_PcdEcPresent  LibPcdGetBool(_PCD_TOKEN_PcdEcPresent)
#define _PCD_GET_MODE_SIZE_PcdEcPresent  LibPcdGetSize(_PCD_TOKEN_PcdEcPresent)
#define _PCD_SET_MODE_BOOL_PcdEcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdEcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdEcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdEcPresent, (Value))

#define _PCD_TOKEN_PcdBoardId  29U
#define _PCD_GET_MODE_16_PcdBoardId  LibPcdGet16(_PCD_TOKEN_PcdBoardId)
#define _PCD_GET_MODE_SIZE_PcdBoardId  LibPcdGetSize(_PCD_TOKEN_PcdBoardId)
#define _PCD_SET_MODE_16_PcdBoardId(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardId, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardId(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardId, (Value))

#define _PCD_TOKEN_PcdAcpiDefaultOemTableId  295U
#define _PCD_GET_MODE_64_PcdAcpiDefaultOemTableId  LibPcdGet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_GET_MODE_SIZE_PcdAcpiDefaultOemTableId  LibPcdGetSize(_PCD_TOKEN_PcdAcpiDefaultOemTableId)
#define _PCD_SET_MODE_64_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))
#define _PCD_SET_MODE_64_S_PcdAcpiDefaultOemTableId(Value)  LibPcdSet64S(_PCD_TOKEN_PcdAcpiDefaultOemTableId, (Value))

#define _PCD_TOKEN_PcdEcMajorRevision  70U
#define _PCD_GET_MODE_8_PcdEcMajorRevision  LibPcdGet8(_PCD_TOKEN_PcdEcMajorRevision)
#define _PCD_GET_MODE_SIZE_PcdEcMajorRevision  LibPcdGetSize(_PCD_TOKEN_PcdEcMajorRevision)
#define _PCD_SET_MODE_8_PcdEcMajorRevision(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcMajorRevision, (Value))
#define _PCD_SET_MODE_8_S_PcdEcMajorRevision(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcMajorRevision, (Value))

#define _PCD_TOKEN_PcdEcMinorRevision  71U
#define _PCD_GET_MODE_8_PcdEcMinorRevision  LibPcdGet8(_PCD_TOKEN_PcdEcMinorRevision)
#define _PCD_GET_MODE_SIZE_PcdEcMinorRevision  LibPcdGetSize(_PCD_TOKEN_PcdEcMinorRevision)
#define _PCD_SET_MODE_8_PcdEcMinorRevision(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcMinorRevision, (Value))
#define _PCD_SET_MODE_8_S_PcdEcMinorRevision(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcMinorRevision, (Value))

#define _PCD_TOKEN_PcdEcEspiFlashSharingMode  62U
#define _PCD_GET_MODE_8_PcdEcEspiFlashSharingMode  LibPcdGet8(_PCD_TOKEN_PcdEcEspiFlashSharingMode)
#define _PCD_GET_MODE_SIZE_PcdEcEspiFlashSharingMode  LibPcdGetSize(_PCD_TOKEN_PcdEcEspiFlashSharingMode)
#define _PCD_SET_MODE_8_PcdEcEspiFlashSharingMode(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcEspiFlashSharingMode, (Value))
#define _PCD_SET_MODE_8_S_PcdEcEspiFlashSharingMode(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcEspiFlashSharingMode, (Value))

#define _PCD_TOKEN_PcdBoardBomId  20U
#define _PCD_GET_MODE_16_PcdBoardBomId  LibPcdGet16(_PCD_TOKEN_PcdBoardBomId)
#define _PCD_GET_MODE_SIZE_PcdBoardBomId  LibPcdGetSize(_PCD_TOKEN_PcdBoardBomId)
#define _PCD_SET_MODE_16_PcdBoardBomId(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardBomId, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardBomId(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardBomId, (Value))

#define _PCD_TOKEN_PcdBoardRev  32U
#define _PCD_GET_MODE_16_PcdBoardRev  LibPcdGet16(_PCD_TOKEN_PcdBoardRev)
#define _PCD_GET_MODE_SIZE_PcdBoardRev  LibPcdGetSize(_PCD_TOKEN_PcdBoardRev)
#define _PCD_SET_MODE_16_PcdBoardRev(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardRev, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardRev(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardRev, (Value))

#define _PCD_TOKEN_PcdSpdPresent  237U
#define _PCD_GET_MODE_BOOL_PcdSpdPresent  LibPcdGetBool(_PCD_TOKEN_PcdSpdPresent)
#define _PCD_GET_MODE_SIZE_PcdSpdPresent  LibPcdGetSize(_PCD_TOKEN_PcdSpdPresent)
#define _PCD_SET_MODE_BOOL_PcdSpdPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSpdPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSpdPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSpdPresent, (Value))

#define _PCD_TOKEN_PcdBoardName  30U
#define _PCD_GET_MODE_PTR_PcdBoardName  LibPcdGetPtr(_PCD_TOKEN_PcdBoardName)
#define _PCD_GET_MODE_SIZE_PcdBoardName  LibPcdGetSize(_PCD_TOKEN_PcdBoardName)
#define _PCD_SET_MODE_PTR_PcdBoardName(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdBoardName, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdBoardName(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdBoardName, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdBoardType  34U
#define _PCD_GET_MODE_8_PcdBoardType  LibPcdGet8(_PCD_TOKEN_PcdBoardType)
#define _PCD_GET_MODE_SIZE_PcdBoardType  LibPcdGetSize(_PCD_TOKEN_PcdBoardType)
#define _PCD_SET_MODE_8_PcdBoardType(Value)  LibPcdSet8(_PCD_TOKEN_PcdBoardType, (Value))
#define _PCD_SET_MODE_8_S_PcdBoardType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBoardType, (Value))

#define _PCD_TOKEN_PcdPlatformType  212U
#define _PCD_GET_MODE_8_PcdPlatformType  LibPcdGet8(_PCD_TOKEN_PcdPlatformType)
#define _PCD_GET_MODE_SIZE_PcdPlatformType  LibPcdGetSize(_PCD_TOKEN_PcdPlatformType)
#define _PCD_SET_MODE_8_PcdPlatformType(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformType, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformType, (Value))

#define _PCD_TOKEN_PcdPlatformFlavor  210U
#define _PCD_GET_MODE_8_PcdPlatformFlavor  LibPcdGet8(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_GET_MODE_SIZE_PcdPlatformFlavor  LibPcdGetSize(_PCD_TOKEN_PcdPlatformFlavor)
#define _PCD_SET_MODE_8_PcdPlatformFlavor(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformFlavor, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformFlavor(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformFlavor, (Value))

#define _PCD_TOKEN_PcdDockAttached  61U
#define _PCD_GET_MODE_BOOL_PcdDockAttached  LibPcdGetBool(_PCD_TOKEN_PcdDockAttached)
#define _PCD_GET_MODE_SIZE_PcdDockAttached  LibPcdGetSize(_PCD_TOKEN_PcdDockAttached)
#define _PCD_SET_MODE_BOOL_PcdDockAttached(Value)  LibPcdSetBool(_PCD_TOKEN_PcdDockAttached, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdDockAttached(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdDockAttached, (Value))

#define _PCD_TOKEN_PcdPlatformGeneration  211U
#define _PCD_GET_MODE_8_PcdPlatformGeneration  LibPcdGet8(_PCD_TOKEN_PcdPlatformGeneration)
#define _PCD_GET_MODE_SIZE_PcdPlatformGeneration  LibPcdGetSize(_PCD_TOKEN_PcdPlatformGeneration)
#define _PCD_SET_MODE_8_PcdPlatformGeneration(Value)  LibPcdSet8(_PCD_TOKEN_PcdPlatformGeneration, (Value))
#define _PCD_SET_MODE_8_S_PcdPlatformGeneration(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPlatformGeneration, (Value))

#define _PCD_TOKEN_PcdUsbTypeCSupport  274U
#define _PCD_GET_MODE_BOOL_PcdUsbTypeCSupport  LibPcdGetBool(_PCD_TOKEN_PcdUsbTypeCSupport)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCSupport  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCSupport)
#define _PCD_SET_MODE_BOOL_PcdUsbTypeCSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdUsbTypeCSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdUsbTypeCSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdUsbTypeCSupport, (Value))

#define _PCD_TOKEN_PcdCapsuleEnable  852U
#define _PCD_SIZE_PcdCapsuleEnable 1
#define _PCD_GET_MODE_SIZE_PcdCapsuleEnable  _PCD_SIZE_PcdCapsuleEnable 
#define _PCD_VALUE_PcdCapsuleEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdCapsuleEnable = _PCD_VALUE_PcdCapsuleEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdCapsuleEnable;
#define _PCD_GET_MODE_BOOL_PcdCapsuleEnable  _gPcd_FixedAtBuild_PcdCapsuleEnable
//#define _PCD_SET_MODE_BOOL_PcdCapsuleEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdGpioGroupToGpeDw0  79U
#define _PCD_GET_MODE_32_PcdGpioGroupToGpeDw0  LibPcdGet32(_PCD_TOKEN_PcdGpioGroupToGpeDw0)
#define _PCD_GET_MODE_SIZE_PcdGpioGroupToGpeDw0  LibPcdGetSize(_PCD_TOKEN_PcdGpioGroupToGpeDw0)
#define _PCD_SET_MODE_32_PcdGpioGroupToGpeDw0(Value)  LibPcdSet32(_PCD_TOKEN_PcdGpioGroupToGpeDw0, (Value))
#define _PCD_SET_MODE_32_S_PcdGpioGroupToGpeDw0(Value)  LibPcdSet32S(_PCD_TOKEN_PcdGpioGroupToGpeDw0, (Value))

#define _PCD_TOKEN_PcdGpioGroupToGpeDw1  80U
#define _PCD_GET_MODE_32_PcdGpioGroupToGpeDw1  LibPcdGet32(_PCD_TOKEN_PcdGpioGroupToGpeDw1)
#define _PCD_GET_MODE_SIZE_PcdGpioGroupToGpeDw1  LibPcdGetSize(_PCD_TOKEN_PcdGpioGroupToGpeDw1)
#define _PCD_SET_MODE_32_PcdGpioGroupToGpeDw1(Value)  LibPcdSet32(_PCD_TOKEN_PcdGpioGroupToGpeDw1, (Value))
#define _PCD_SET_MODE_32_S_PcdGpioGroupToGpeDw1(Value)  LibPcdSet32S(_PCD_TOKEN_PcdGpioGroupToGpeDw1, (Value))

#define _PCD_TOKEN_PcdGpioGroupToGpeDw2  81U
#define _PCD_GET_MODE_32_PcdGpioGroupToGpeDw2  LibPcdGet32(_PCD_TOKEN_PcdGpioGroupToGpeDw2)
#define _PCD_GET_MODE_SIZE_PcdGpioGroupToGpeDw2  LibPcdGetSize(_PCD_TOKEN_PcdGpioGroupToGpeDw2)
#define _PCD_SET_MODE_32_PcdGpioGroupToGpeDw2(Value)  LibPcdSet32(_PCD_TOKEN_PcdGpioGroupToGpeDw2, (Value))
#define _PCD_SET_MODE_32_S_PcdGpioGroupToGpeDw2(Value)  LibPcdSet32S(_PCD_TOKEN_PcdGpioGroupToGpeDw2, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdDisableVpdGpioTable  1342177301U
#define _PCD_TOKEN_PcdDisableVpdGpioTable  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdDisableVpdGpioTable
#define _PCD_GET_MODE_BOOL_PcdDisableVpdGpioTable  LibPcdGetExBool(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdDisableVpdGpioTable)
#define _PCD_GET_MODE_SIZE_PcdDisableVpdGpioTable LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdDisableVpdGpioTable)
#define _PCD_SET_MODE_BOOL_PcdDisableVpdGpioTable(Value)  LibPcdSetExBool(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdDisableVpdGpioTable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdDisableVpdGpioTable(Value)  LibPcdSetExBoolS(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdDisableVpdGpioTable, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTable  1342177305U
#define _PCD_TOKEN_PcdBoardGpioTable  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTable
#define _PCD_GET_MODE_PTR_PcdBoardGpioTable  LibPcdGetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTable)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTable LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTable)
#define _PCD_SET_MODE_PTR_PcdBoardGpioTable(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTable, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdBoardGpioTable(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTable, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTablePreMem  1342177303U
#define _PCD_TOKEN_PcdBoardGpioTablePreMem  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTablePreMem
#define _PCD_GET_MODE_PTR_PcdBoardGpioTablePreMem  LibPcdGetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTablePreMem LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem)
#define _PCD_SET_MODE_PTR_PcdBoardGpioTablePreMem(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdBoardGpioTablePreMem(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTablePreMem, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdSetupEnable  618U
#define _PCD_SIZE_PcdSetupEnable 1
#define _PCD_GET_MODE_SIZE_PcdSetupEnable  _PCD_SIZE_PcdSetupEnable 
#define _PCD_VALUE_PcdSetupEnable  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdSetupEnable = _PCD_VALUE_PcdSetupEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSetupEnable;
#define _PCD_GET_MODE_BOOL_PcdSetupEnable  _gPcd_FixedAtBuild_PcdSetupEnable
//#define _PCD_SET_MODE_BOOL_PcdSetupEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdRecoveryModeGpio  220U
#define _PCD_GET_MODE_64_PcdRecoveryModeGpio  LibPcdGet64(_PCD_TOKEN_PcdRecoveryModeGpio)
#define _PCD_GET_MODE_SIZE_PcdRecoveryModeGpio  LibPcdGetSize(_PCD_TOKEN_PcdRecoveryModeGpio)
#define _PCD_SET_MODE_64_PcdRecoveryModeGpio(Value)  LibPcdSet64(_PCD_TOKEN_PcdRecoveryModeGpio, (Value))
#define _PCD_SET_MODE_64_S_PcdRecoveryModeGpio(Value)  LibPcdSet64S(_PCD_TOKEN_PcdRecoveryModeGpio, (Value))

#define _PCD_TOKEN_PcdLocalApicAddress  814U
#define _PCD_SIZE_PcdLocalApicAddress 4
#define _PCD_GET_MODE_SIZE_PcdLocalApicAddress  _PCD_SIZE_PcdLocalApicAddress 
#define _PCD_VALUE_PcdLocalApicAddress  0xFEE00000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdLocalApicAddress = _PCD_VALUE_PcdLocalApicAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdLocalApicAddress;
#define _PCD_GET_MODE_32_PcdLocalApicAddress  _gPcd_FixedAtBuild_PcdLocalApicAddress
//#define _PCD_SET_MODE_32_PcdLocalApicAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdLocalApicMmioSize  815U
#define _PCD_SIZE_PcdLocalApicMmioSize 4
#define _PCD_GET_MODE_SIZE_PcdLocalApicMmioSize  _PCD_SIZE_PcdLocalApicMmioSize 
#define _PCD_VALUE_PcdLocalApicMmioSize  0x1000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdLocalApicMmioSize = _PCD_VALUE_PcdLocalApicMmioSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdLocalApicMmioSize;
#define _PCD_GET_MODE_32_PcdLocalApicMmioSize  _gPcd_FixedAtBuild_PcdLocalApicMmioSize
//#define _PCD_SET_MODE_32_PcdLocalApicMmioSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMchBaseAddress  948U
#define _PCD_SIZE_PcdMchBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdMchBaseAddress  _PCD_SIZE_PcdMchBaseAddress 
#define _PCD_VALUE_PcdMchBaseAddress  0xFED10000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdMchBaseAddress = _PCD_VALUE_PcdMchBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdMchBaseAddress;
#define _PCD_GET_MODE_64_PcdMchBaseAddress  _gPcd_FixedAtBuild_PcdMchBaseAddress
//#define _PCD_SET_MODE_64_PcdMchBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMchMmioSize  949U
#define _PCD_SIZE_PcdMchMmioSize 4
#define _PCD_GET_MODE_SIZE_PcdMchMmioSize  _PCD_SIZE_PcdMchMmioSize 
#define _PCD_VALUE_PcdMchMmioSize  0x10000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMchMmioSize = _PCD_VALUE_PcdMchMmioSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdMchMmioSize;
#define _PCD_GET_MODE_32_PcdMchMmioSize  _gPcd_FixedAtBuild_PcdMchMmioSize
//#define _PCD_SET_MODE_32_PcdMchMmioSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDmiBaseAddress  858U
#define _PCD_SIZE_PcdDmiBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdDmiBaseAddress  _PCD_SIZE_PcdDmiBaseAddress 
#define _PCD_VALUE_PcdDmiBaseAddress  0xFEDA0000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdDmiBaseAddress = _PCD_VALUE_PcdDmiBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdDmiBaseAddress;
#define _PCD_GET_MODE_64_PcdDmiBaseAddress  _gPcd_FixedAtBuild_PcdDmiBaseAddress
//#define _PCD_SET_MODE_64_PcdDmiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDmiMmioSize  859U
#define _PCD_SIZE_PcdDmiMmioSize 4
#define _PCD_GET_MODE_SIZE_PcdDmiMmioSize  _PCD_SIZE_PcdDmiMmioSize 
#define _PCD_VALUE_PcdDmiMmioSize  0x1000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdDmiMmioSize = _PCD_VALUE_PcdDmiMmioSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdDmiMmioSize;
#define _PCD_GET_MODE_32_PcdDmiMmioSize  _gPcd_FixedAtBuild_PcdDmiMmioSize
//#define _PCD_SET_MODE_32_PcdDmiMmioSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEpBaseAddress  862U
#define _PCD_SIZE_PcdEpBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdEpBaseAddress  _PCD_SIZE_PcdEpBaseAddress 
#define _PCD_VALUE_PcdEpBaseAddress  0xFEDA1000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdEpBaseAddress = _PCD_VALUE_PcdEpBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdEpBaseAddress;
#define _PCD_GET_MODE_64_PcdEpBaseAddress  _gPcd_FixedAtBuild_PcdEpBaseAddress
//#define _PCD_SET_MODE_64_PcdEpBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEpMmioSize  863U
#define _PCD_SIZE_PcdEpMmioSize 4
#define _PCD_GET_MODE_SIZE_PcdEpMmioSize  _PCD_SIZE_PcdEpMmioSize 
#define _PCD_VALUE_PcdEpMmioSize  0x1000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdEpMmioSize = _PCD_VALUE_PcdEpMmioSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdEpMmioSize;
#define _PCD_GET_MODE_32_PcdEpMmioSize  _gPcd_FixedAtBuild_PcdEpMmioSize
//#define _PCD_SET_MODE_32_PcdEpMmioSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashAreaBaseAddress  793U
#define _PCD_SIZE_PcdFlashAreaBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdFlashAreaBaseAddress  _PCD_SIZE_PcdFlashAreaBaseAddress 
#define _PCD_VALUE_PcdFlashAreaBaseAddress  0xff000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashAreaBaseAddress = _PCD_VALUE_PcdFlashAreaBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashAreaBaseAddress;
#define _PCD_GET_MODE_32_PcdFlashAreaBaseAddress  _gPcd_FixedAtBuild_PcdFlashAreaBaseAddress
//#define _PCD_SET_MODE_32_PcdFlashAreaBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashAreaSize  794U
#define _PCD_SIZE_PcdFlashAreaSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashAreaSize  _PCD_SIZE_PcdFlashAreaSize 
#define _PCD_VALUE_PcdFlashAreaSize  0x1000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashAreaSize = _PCD_VALUE_PcdFlashAreaSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashAreaSize;
#define _PCD_GET_MODE_32_PcdFlashAreaSize  _gPcd_FixedAtBuild_PcdFlashAreaSize
//#define _PCD_SET_MODE_32_PcdFlashAreaSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvFspTBase  798U
#define _PCD_SIZE_PcdFlashFvFspTBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFspTBase  _PCD_SIZE_PcdFlashFvFspTBase 
#define _PCD_VALUE_PcdFlashFvFspTBase  0xfff39000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFspTBase = _PCD_VALUE_PcdFlashFvFspTBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvFspTBase;
#define _PCD_GET_MODE_32_PcdFlashFvFspTBase  _gPcd_FixedAtBuild_PcdFlashFvFspTBase
//#define _PCD_SET_MODE_32_PcdFlashFvFspTBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvFspTSize  799U
#define _PCD_SIZE_PcdFlashFvFspTSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFspTSize  _PCD_SIZE_PcdFlashFvFspTSize 
#define _PCD_VALUE_PcdFlashFvFspTSize  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFspTSize = _PCD_VALUE_PcdFlashFvFspTSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvFspTSize;
#define _PCD_GET_MODE_32_PcdFlashFvFspTSize  _gPcd_FixedAtBuild_PcdFlashFvFspTSize
//#define _PCD_SET_MODE_32_PcdFlashFvFspTSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvPostMemoryBase  804U
#define _PCD_SIZE_PcdFlashFvPostMemoryBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvPostMemoryBase  _PCD_SIZE_PcdFlashFvPostMemoryBase 
#define _PCD_VALUE_PcdFlashFvPostMemoryBase  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvPostMemoryBase = _PCD_VALUE_PcdFlashFvPostMemoryBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvPostMemoryBase;
#define _PCD_GET_MODE_32_PcdFlashFvPostMemoryBase  _gPcd_FixedAtBuild_PcdFlashFvPostMemoryBase
//#define _PCD_SET_MODE_32_PcdFlashFvPostMemoryBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvPostMemorySize  805U
#define _PCD_SIZE_PcdFlashFvPostMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvPostMemorySize  _PCD_SIZE_PcdFlashFvPostMemorySize 
#define _PCD_VALUE_PcdFlashFvPostMemorySize  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvPostMemorySize = _PCD_VALUE_PcdFlashFvPostMemorySize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvPostMemorySize;
#define _PCD_GET_MODE_32_PcdFlashFvPostMemorySize  _gPcd_FixedAtBuild_PcdFlashFvPostMemorySize
//#define _PCD_SET_MODE_32_PcdFlashFvPostMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvUefiBootBase  810U
#define _PCD_SIZE_PcdFlashFvUefiBootBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvUefiBootBase  _PCD_SIZE_PcdFlashFvUefiBootBase 
#define _PCD_VALUE_PcdFlashFvUefiBootBase  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvUefiBootBase = _PCD_VALUE_PcdFlashFvUefiBootBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvUefiBootBase;
#define _PCD_GET_MODE_32_PcdFlashFvUefiBootBase  _gPcd_FixedAtBuild_PcdFlashFvUefiBootBase
//#define _PCD_SET_MODE_32_PcdFlashFvUefiBootBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvUefiBootSize  811U
#define _PCD_SIZE_PcdFlashFvUefiBootSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvUefiBootSize  _PCD_SIZE_PcdFlashFvUefiBootSize 
#define _PCD_VALUE_PcdFlashFvUefiBootSize  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvUefiBootSize = _PCD_VALUE_PcdFlashFvUefiBootSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvUefiBootSize;
#define _PCD_GET_MODE_32_PcdFlashFvUefiBootSize  _gPcd_FixedAtBuild_PcdFlashFvUefiBootSize
//#define _PCD_SET_MODE_32_PcdFlashFvUefiBootSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvOsBootBase  802U
#define _PCD_SIZE_PcdFlashFvOsBootBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvOsBootBase  _PCD_SIZE_PcdFlashFvOsBootBase 
#define _PCD_VALUE_PcdFlashFvOsBootBase  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvOsBootBase = _PCD_VALUE_PcdFlashFvOsBootBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvOsBootBase;
#define _PCD_GET_MODE_32_PcdFlashFvOsBootBase  _gPcd_FixedAtBuild_PcdFlashFvOsBootBase
//#define _PCD_SET_MODE_32_PcdFlashFvOsBootBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvOsBootSize  803U
#define _PCD_SIZE_PcdFlashFvOsBootSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvOsBootSize  _PCD_SIZE_PcdFlashFvOsBootSize 
#define _PCD_VALUE_PcdFlashFvOsBootSize  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvOsBootSize = _PCD_VALUE_PcdFlashFvOsBootSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvOsBootSize;
#define _PCD_GET_MODE_32_PcdFlashFvOsBootSize  _gPcd_FixedAtBuild_PcdFlashFvOsBootSize
//#define _PCD_SET_MODE_32_PcdFlashFvOsBootSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvSecurityBase  808U
#define _PCD_SIZE_PcdFlashFvSecurityBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvSecurityBase  _PCD_SIZE_PcdFlashFvSecurityBase 
#define _PCD_VALUE_PcdFlashFvSecurityBase  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvSecurityBase = _PCD_VALUE_PcdFlashFvSecurityBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvSecurityBase;
#define _PCD_GET_MODE_32_PcdFlashFvSecurityBase  _gPcd_FixedAtBuild_PcdFlashFvSecurityBase
//#define _PCD_SET_MODE_32_PcdFlashFvSecurityBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvSecuritySize  809U
#define _PCD_SIZE_PcdFlashFvSecuritySize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvSecuritySize  _PCD_SIZE_PcdFlashFvSecuritySize 
#define _PCD_VALUE_PcdFlashFvSecuritySize  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvSecuritySize = _PCD_VALUE_PcdFlashFvSecuritySize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvSecuritySize;
#define _PCD_GET_MODE_32_PcdFlashFvSecuritySize  _gPcd_FixedAtBuild_PcdFlashFvSecuritySize
//#define _PCD_SET_MODE_32_PcdFlashFvSecuritySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvAdvancedBase  795U
#define _PCD_SIZE_PcdFlashFvAdvancedBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvAdvancedBase  _PCD_SIZE_PcdFlashFvAdvancedBase 
#define _PCD_VALUE_PcdFlashFvAdvancedBase  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvAdvancedBase = _PCD_VALUE_PcdFlashFvAdvancedBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvAdvancedBase;
#define _PCD_GET_MODE_32_PcdFlashFvAdvancedBase  _gPcd_FixedAtBuild_PcdFlashFvAdvancedBase
//#define _PCD_SET_MODE_32_PcdFlashFvAdvancedBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvAdvancedSize  796U
#define _PCD_SIZE_PcdFlashFvAdvancedSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvAdvancedSize  _PCD_SIZE_PcdFlashFvAdvancedSize 
#define _PCD_VALUE_PcdFlashFvAdvancedSize  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvAdvancedSize = _PCD_VALUE_PcdFlashFvAdvancedSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvAdvancedSize;
#define _PCD_GET_MODE_32_PcdFlashFvAdvancedSize  _gPcd_FixedAtBuild_PcdFlashFvAdvancedSize
//#define _PCD_SET_MODE_32_PcdFlashFvAdvancedSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvMicrocodeBase  800U
#define _PCD_SIZE_PcdFlashFvMicrocodeBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvMicrocodeBase  _PCD_SIZE_PcdFlashFvMicrocodeBase 
#define _PCD_VALUE_PcdFlashFvMicrocodeBase  0xFFE60000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvMicrocodeBase = _PCD_VALUE_PcdFlashFvMicrocodeBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvMicrocodeBase;
#define _PCD_GET_MODE_32_PcdFlashFvMicrocodeBase  _gPcd_FixedAtBuild_PcdFlashFvMicrocodeBase
//#define _PCD_SET_MODE_32_PcdFlashFvMicrocodeBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvMicrocodeSize  801U
#define _PCD_SIZE_PcdFlashFvMicrocodeSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvMicrocodeSize  _PCD_SIZE_PcdFlashFvMicrocodeSize 
#define _PCD_VALUE_PcdFlashFvMicrocodeSize  0x000A0000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvMicrocodeSize = _PCD_VALUE_PcdFlashFvMicrocodeSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvMicrocodeSize;
#define _PCD_GET_MODE_32_PcdFlashFvMicrocodeSize  _gPcd_FixedAtBuild_PcdFlashFvMicrocodeSize
//#define _PCD_SET_MODE_32_PcdFlashFvMicrocodeSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvFirmwareBinariesBase  599U
#define _PCD_SIZE_PcdFlashFvFirmwareBinariesBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFirmwareBinariesBase  _PCD_SIZE_PcdFlashFvFirmwareBinariesBase 
#define _PCD_VALUE_PcdFlashFvFirmwareBinariesBase  0xfff40000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase = _PCD_VALUE_PcdFlashFvFirmwareBinariesBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase;
#define _PCD_GET_MODE_32_PcdFlashFvFirmwareBinariesBase  _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase
//#define _PCD_SET_MODE_32_PcdFlashFvFirmwareBinariesBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvFirmwareBinariesSize  600U
#define _PCD_SIZE_PcdFlashFvFirmwareBinariesSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFirmwareBinariesSize  _PCD_SIZE_PcdFlashFvFirmwareBinariesSize 
#define _PCD_VALUE_PcdFlashFvFirmwareBinariesSize  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesSize = _PCD_VALUE_PcdFlashFvFirmwareBinariesSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesSize;
#define _PCD_GET_MODE_32_PcdFlashFvFirmwareBinariesSize  _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesSize
//#define _PCD_SET_MODE_32_PcdFlashFvFirmwareBinariesSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvOptionalBase  601U
#define _PCD_SIZE_PcdFlashFvOptionalBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvOptionalBase  _PCD_SIZE_PcdFlashFvOptionalBase 
#define _PCD_VALUE_PcdFlashFvOptionalBase  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvOptionalBase = _PCD_VALUE_PcdFlashFvOptionalBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvOptionalBase;
#define _PCD_GET_MODE_32_PcdFlashFvOptionalBase  _gPcd_FixedAtBuild_PcdFlashFvOptionalBase
//#define _PCD_SET_MODE_32_PcdFlashFvOptionalBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvOptionalSize  602U
#define _PCD_SIZE_PcdFlashFvOptionalSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvOptionalSize  _PCD_SIZE_PcdFlashFvOptionalSize 
#define _PCD_VALUE_PcdFlashFvOptionalSize  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvOptionalSize = _PCD_VALUE_PcdFlashFvOptionalSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvOptionalSize;
#define _PCD_GET_MODE_32_PcdFlashFvOptionalSize  _gPcd_FixedAtBuild_PcdFlashFvOptionalSize
//#define _PCD_SET_MODE_32_PcdFlashFvOptionalSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdResiliencyEnable  957U
#define _PCD_SIZE_PcdResiliencyEnable 1
#define _PCD_GET_MODE_SIZE_PcdResiliencyEnable  _PCD_SIZE_PcdResiliencyEnable 
#define _PCD_VALUE_PcdResiliencyEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdResiliencyEnable = _PCD_VALUE_PcdResiliencyEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdResiliencyEnable;
#define _PCD_GET_MODE_BOOL_PcdResiliencyEnable  _gPcd_FixedAtBuild_PcdResiliencyEnable
//#define _PCD_SET_MODE_BOOL_PcdResiliencyEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvPreMemoryBase  806U
#define _PCD_SIZE_PcdFlashFvPreMemoryBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvPreMemoryBase  _PCD_SIZE_PcdFlashFvPreMemoryBase 
#define _PCD_VALUE_PcdFlashFvPreMemoryBase  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvPreMemoryBase = _PCD_VALUE_PcdFlashFvPreMemoryBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvPreMemoryBase;
#define _PCD_GET_MODE_32_PcdFlashFvPreMemoryBase  _gPcd_FixedAtBuild_PcdFlashFvPreMemoryBase
//#define _PCD_SET_MODE_32_PcdFlashFvPreMemoryBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvPreMemorySize  807U
#define _PCD_SIZE_PcdFlashFvPreMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvPreMemorySize  _PCD_SIZE_PcdFlashFvPreMemorySize 
#define _PCD_VALUE_PcdFlashFvPreMemorySize  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvPreMemorySize = _PCD_VALUE_PcdFlashFvPreMemorySize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvPreMemorySize;
#define _PCD_GET_MODE_32_PcdFlashFvPreMemorySize  _gPcd_FixedAtBuild_PcdFlashFvPreMemorySize
//#define _PCD_SET_MODE_32_PcdFlashFvPreMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdNetworkEnable  872U
#define _PCD_SIZE_PcdNetworkEnable 1
#define _PCD_GET_MODE_SIZE_PcdNetworkEnable  _PCD_SIZE_PcdNetworkEnable 
#define _PCD_VALUE_PcdNetworkEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdNetworkEnable = _PCD_VALUE_PcdNetworkEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdNetworkEnable;
#define _PCD_GET_MODE_BOOL_PcdNetworkEnable  _gPcd_FixedAtBuild_PcdNetworkEnable
//#define _PCD_SET_MODE_BOOL_PcdNetworkEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdLpcSioConfigDefaultPort  613U
#define _PCD_SIZE_PcdLpcSioConfigDefaultPort 2
#define _PCD_GET_MODE_SIZE_PcdLpcSioConfigDefaultPort  _PCD_SIZE_PcdLpcSioConfigDefaultPort 
#define _PCD_VALUE_PcdLpcSioConfigDefaultPort  0x164EU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdLpcSioConfigDefaultPort = _PCD_VALUE_PcdLpcSioConfigDefaultPort;
extern const  UINT16  _gPcd_FixedAtBuild_PcdLpcSioConfigDefaultPort;
#define _PCD_GET_MODE_16_PcdLpcSioConfigDefaultPort  _gPcd_FixedAtBuild_PcdLpcSioConfigDefaultPort
//#define _PCD_SET_MODE_16_PcdLpcSioConfigDefaultPort  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMrcSpdData  121U
#define _PCD_GET_MODE_32_PcdMrcSpdData  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData)
#define _PCD_SET_MODE_32_PcdMrcSpdData(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData, (Value))

#define _PCD_TOKEN_PcdMrcSpdData00  122U
#define _PCD_GET_MODE_32_PcdMrcSpdData00  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData00)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData00  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData00)
#define _PCD_SET_MODE_32_PcdMrcSpdData00(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData00, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData00(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData00, (Value))

#define _PCD_TOKEN_PcdMrcSpdData01  123U
#define _PCD_GET_MODE_32_PcdMrcSpdData01  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData01)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData01  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData01)
#define _PCD_SET_MODE_32_PcdMrcSpdData01(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData01, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData01(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData01, (Value))

#define _PCD_TOKEN_PcdMrcSpdData10  124U
#define _PCD_GET_MODE_32_PcdMrcSpdData10  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData10)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData10  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData10)
#define _PCD_SET_MODE_32_PcdMrcSpdData10(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData10, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData10(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData10, (Value))

#define _PCD_TOKEN_PcdMrcSpdData11  125U
#define _PCD_GET_MODE_32_PcdMrcSpdData11  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData11)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData11  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData11)
#define _PCD_SET_MODE_32_PcdMrcSpdData11(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData11, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData11(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData11, (Value))

#define _PCD_TOKEN_PcdMrcSpdDataSize  126U
#define _PCD_GET_MODE_16_PcdMrcSpdDataSize  LibPcdGet16(_PCD_TOKEN_PcdMrcSpdDataSize)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdDataSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdDataSize)
#define _PCD_SET_MODE_16_PcdMrcSpdDataSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcSpdDataSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcSpdDataSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcSpdDataSize, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable0  105U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable0  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable0)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable0  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable0)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable0(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable0, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable0(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable0, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable1  106U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable1  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable1)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable1  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable1)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable1(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable1, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable1(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable1, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable2  113U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable2  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable2)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable2  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable2)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable2(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable2, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable2(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable2, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable3  114U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable3  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable3)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable3  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable3)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable3(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable3, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable3(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable3, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable4  115U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable4  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable4)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable4  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable4)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable4(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable4, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable4(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable4, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable5  116U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable5  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable5)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable5  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable5)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable5(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable5, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable5(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable5, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable6  117U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable6  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable6)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable6  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable6)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable6(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable6, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable6(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable6, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable7  118U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable7  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable7)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable7  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable7)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable7(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable7, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable7(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable7, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable8  119U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable8  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable8)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable8  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable8)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable8(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable8, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable8(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable8, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable9  120U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable9  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable9)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable9  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable9)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable9(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable9, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable9(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable9, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable10  107U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable10  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable10)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable10  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable10)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable10(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable10, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable10(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable10, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable11  108U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable11  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable11)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable11  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable11)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable11(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable11, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable11(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable11, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable12  109U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable12  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable12)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable12  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable12)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable12(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable12, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable12(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable12, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable13  110U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable13  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable13)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable13  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable13)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable13(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable13, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable13(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable13, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable14  111U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable14  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable14)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable14  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable14)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable14(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable14, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable14(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable14, (Value))

#define _PCD_TOKEN_PcdMrcSpdAddressTable15  112U
#define _PCD_GET_MODE_8_PcdMrcSpdAddressTable15  LibPcdGet8(_PCD_TOKEN_PcdMrcSpdAddressTable15)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdAddressTable15  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdAddressTable15)
#define _PCD_SET_MODE_8_PcdMrcSpdAddressTable15(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcSpdAddressTable15, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcSpdAddressTable15(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcSpdAddressTable15, (Value))

#define _PCD_TOKEN_PcdMrcDqByteMap  95U
#define _PCD_GET_MODE_32_PcdMrcDqByteMap  LibPcdGet32(_PCD_TOKEN_PcdMrcDqByteMap)
#define _PCD_GET_MODE_SIZE_PcdMrcDqByteMap  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqByteMap)
#define _PCD_SET_MODE_32_PcdMrcDqByteMap(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqByteMap, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqByteMap(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqByteMap, (Value))

#define _PCD_TOKEN_PcdMrcDqByteMapSize  96U
#define _PCD_GET_MODE_16_PcdMrcDqByteMapSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqByteMapSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqByteMapSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqByteMapSize)
#define _PCD_SET_MODE_16_PcdMrcDqByteMapSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqByteMapSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqByteMapSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqByteMapSize, (Value))

#define _PCD_TOKEN_PcdMrcRcompResistor  103U
#define _PCD_GET_MODE_32_PcdMrcRcompResistor  LibPcdGet32(_PCD_TOKEN_PcdMrcRcompResistor)
#define _PCD_GET_MODE_SIZE_PcdMrcRcompResistor  LibPcdGetSize(_PCD_TOKEN_PcdMrcRcompResistor)
#define _PCD_SET_MODE_32_PcdMrcRcompResistor(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcRcompResistor, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcRcompResistor(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcRcompResistor, (Value))

#define _PCD_TOKEN_PcdMrcRcompTarget  104U
#define _PCD_GET_MODE_32_PcdMrcRcompTarget  LibPcdGet32(_PCD_TOKEN_PcdMrcRcompTarget)
#define _PCD_GET_MODE_SIZE_PcdMrcRcompTarget  LibPcdGetSize(_PCD_TOKEN_PcdMrcRcompTarget)
#define _PCD_SET_MODE_32_PcdMrcRcompTarget(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcRcompTarget, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcRcompTarget(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcRcompTarget, (Value))

#define _PCD_TOKEN_PcdMrcDqPinsInterleavedControl  100U
#define _PCD_GET_MODE_BOOL_PcdMrcDqPinsInterleavedControl  LibPcdGetBool(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl)
#define _PCD_GET_MODE_SIZE_PcdMrcDqPinsInterleavedControl  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl)
#define _PCD_SET_MODE_BOOL_PcdMrcDqPinsInterleavedControl(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMrcDqPinsInterleavedControl(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMrcDqPinsInterleavedControl, (Value))

#define _PCD_TOKEN_PcdMrcDqPinsInterleaved  99U
#define _PCD_GET_MODE_BOOL_PcdMrcDqPinsInterleaved  LibPcdGetBool(_PCD_TOKEN_PcdMrcDqPinsInterleaved)
#define _PCD_GET_MODE_SIZE_PcdMrcDqPinsInterleaved  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqPinsInterleaved)
#define _PCD_SET_MODE_BOOL_PcdMrcDqPinsInterleaved(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMrcDqPinsInterleaved, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMrcDqPinsInterleaved(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMrcDqPinsInterleaved, (Value))

#define _PCD_TOKEN_PcdMrcDqsMapCpu2DramSize  102U
#define _PCD_GET_MODE_16_PcdMrcDqsMapCpu2DramSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqsMapCpu2DramSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize)
#define _PCD_SET_MODE_16_PcdMrcDqsMapCpu2DramSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqsMapCpu2DramSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize, (Value))

#define _PCD_TOKEN_PcdMrcDqMapCpu2DramSize  98U
#define _PCD_GET_MODE_16_PcdMrcDqMapCpu2DramSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqMapCpu2DramSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize)
#define _PCD_SET_MODE_16_PcdMrcDqMapCpu2DramSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqMapCpu2DramSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize, (Value))

#define _PCD_TOKEN_PcdMrcDqsMapCpu2Dram  101U
#define _PCD_GET_MODE_32_PcdMrcDqsMapCpu2Dram  LibPcdGet32(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram)
#define _PCD_GET_MODE_SIZE_PcdMrcDqsMapCpu2Dram  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram)
#define _PCD_SET_MODE_32_PcdMrcDqsMapCpu2Dram(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqsMapCpu2Dram(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram, (Value))

#define _PCD_TOKEN_PcdMrcDqMapCpu2Dram  97U
#define _PCD_GET_MODE_32_PcdMrcDqMapCpu2Dram  LibPcdGet32(_PCD_TOKEN_PcdMrcDqMapCpu2Dram)
#define _PCD_GET_MODE_SIZE_PcdMrcDqMapCpu2Dram  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqMapCpu2Dram)
#define _PCD_SET_MODE_32_PcdMrcDqMapCpu2Dram(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqMapCpu2Dram, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqMapCpu2Dram(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqMapCpu2Dram, (Value))

#define _PCD_TOKEN_PcdMrcCaVrefConfig  94U
#define _PCD_GET_MODE_8_PcdMrcCaVrefConfig  LibPcdGet8(_PCD_TOKEN_PcdMrcCaVrefConfig)
#define _PCD_GET_MODE_SIZE_PcdMrcCaVrefConfig  LibPcdGetSize(_PCD_TOKEN_PcdMrcCaVrefConfig)
#define _PCD_SET_MODE_8_PcdMrcCaVrefConfig(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcCaVrefConfig, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcCaVrefConfig(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcCaVrefConfig, (Value))

#define _PCD_TOKEN_PcdSaMiscUserBd  230U
#define _PCD_GET_MODE_8_PcdSaMiscUserBd  LibPcdGet8(_PCD_TOKEN_PcdSaMiscUserBd)
#define _PCD_GET_MODE_SIZE_PcdSaMiscUserBd  LibPcdGetSize(_PCD_TOKEN_PcdSaMiscUserBd)
#define _PCD_SET_MODE_8_PcdSaMiscUserBd(Value)  LibPcdSet8(_PCD_TOKEN_PcdSaMiscUserBd, (Value))
#define _PCD_SET_MODE_8_S_PcdSaMiscUserBd(Value)  LibPcdSet8S(_PCD_TOKEN_PcdSaMiscUserBd, (Value))

#define _PCD_TOKEN_PcdSaDdrFreqLimit  226U
#define _PCD_GET_MODE_16_PcdSaDdrFreqLimit  LibPcdGet16(_PCD_TOKEN_PcdSaDdrFreqLimit)
#define _PCD_GET_MODE_SIZE_PcdSaDdrFreqLimit  LibPcdGetSize(_PCD_TOKEN_PcdSaDdrFreqLimit)
#define _PCD_SET_MODE_16_PcdSaDdrFreqLimit(Value)  LibPcdSet16(_PCD_TOKEN_PcdSaDdrFreqLimit, (Value))
#define _PCD_SET_MODE_16_S_PcdSaDdrFreqLimit(Value)  LibPcdSet16S(_PCD_TOKEN_PcdSaDdrFreqLimit, (Value))

#define _PCD_TOKEN_PcdOddPowerInitEnable  131U
#define _PCD_GET_MODE_BOOL_PcdOddPowerInitEnable  LibPcdGetBool(_PCD_TOKEN_PcdOddPowerInitEnable)
#define _PCD_GET_MODE_SIZE_PcdOddPowerInitEnable  LibPcdGetSize(_PCD_TOKEN_PcdOddPowerInitEnable)
#define _PCD_SET_MODE_BOOL_PcdOddPowerInitEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdOddPowerInitEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdOddPowerInitEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdOddPowerInitEnable, (Value))

#define _PCD_TOKEN_PcdPc8374SioKbcPresent  132U
#define _PCD_GET_MODE_BOOL_PcdPc8374SioKbcPresent  LibPcdGetBool(_PCD_TOKEN_PcdPc8374SioKbcPresent)
#define _PCD_GET_MODE_SIZE_PcdPc8374SioKbcPresent  LibPcdGetSize(_PCD_TOKEN_PcdPc8374SioKbcPresent)
#define _PCD_SET_MODE_BOOL_PcdPc8374SioKbcPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPc8374SioKbcPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPc8374SioKbcPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPc8374SioKbcPresent, (Value))

#define _PCD_TOKEN_PcdSmbusAlertEnable  234U
#define _PCD_GET_MODE_BOOL_PcdSmbusAlertEnable  LibPcdGetBool(_PCD_TOKEN_PcdSmbusAlertEnable)
#define _PCD_GET_MODE_SIZE_PcdSmbusAlertEnable  LibPcdGetSize(_PCD_TOKEN_PcdSmbusAlertEnable)
#define _PCD_SET_MODE_BOOL_PcdSmbusAlertEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSmbusAlertEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSmbusAlertEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSmbusAlertEnable, (Value))

#define _PCD_TOKEN_PcdWakeupType  281U
#define _PCD_GET_MODE_8_PcdWakeupType  LibPcdGet8(_PCD_TOKEN_PcdWakeupType)
#define _PCD_GET_MODE_SIZE_PcdWakeupType  LibPcdGetSize(_PCD_TOKEN_PcdWakeupType)
#define _PCD_SET_MODE_8_PcdWakeupType(Value)  LibPcdSet8(_PCD_TOKEN_PcdWakeupType, (Value))
#define _PCD_SET_MODE_8_S_PcdWakeupType(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWakeupType, (Value))

#define _PCD_TOKEN_PcdUsb2OverCurrentPinTable  255U
#define _PCD_GET_MODE_32_PcdUsb2OverCurrentPinTable  LibPcdGet32(_PCD_TOKEN_PcdUsb2OverCurrentPinTable)
#define _PCD_GET_MODE_SIZE_PcdUsb2OverCurrentPinTable  LibPcdGetSize(_PCD_TOKEN_PcdUsb2OverCurrentPinTable)
#define _PCD_SET_MODE_32_PcdUsb2OverCurrentPinTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsb2OverCurrentPinTable, (Value))
#define _PCD_SET_MODE_32_S_PcdUsb2OverCurrentPinTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsb2OverCurrentPinTable, (Value))

#define _PCD_TOKEN_PcdUsb3OverCurrentPinTable  257U
#define _PCD_GET_MODE_32_PcdUsb3OverCurrentPinTable  LibPcdGet32(_PCD_TOKEN_PcdUsb3OverCurrentPinTable)
#define _PCD_GET_MODE_SIZE_PcdUsb3OverCurrentPinTable  LibPcdGetSize(_PCD_TOKEN_PcdUsb3OverCurrentPinTable)
#define _PCD_SET_MODE_32_PcdUsb3OverCurrentPinTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsb3OverCurrentPinTable, (Value))
#define _PCD_SET_MODE_32_S_PcdUsb3OverCurrentPinTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsb3OverCurrentPinTable, (Value))

#define _PCD_TOKEN_PcdCpuUsb30PortEnable  56U
#define _PCD_GET_MODE_8_PcdCpuUsb30PortEnable  LibPcdGet8(_PCD_TOKEN_PcdCpuUsb30PortEnable)
#define _PCD_GET_MODE_SIZE_PcdCpuUsb30PortEnable  LibPcdGetSize(_PCD_TOKEN_PcdCpuUsb30PortEnable)
#define _PCD_SET_MODE_8_PcdCpuUsb30PortEnable(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuUsb30PortEnable, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuUsb30PortEnable(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuUsb30PortEnable, (Value))

#define _PCD_TOKEN_PcdCpuRatio  49U
#define _PCD_GET_MODE_8_PcdCpuRatio  LibPcdGet8(_PCD_TOKEN_PcdCpuRatio)
#define _PCD_GET_MODE_SIZE_PcdCpuRatio  LibPcdGetSize(_PCD_TOKEN_PcdCpuRatio)
#define _PCD_SET_MODE_8_PcdCpuRatio(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuRatio, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuRatio(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuRatio, (Value))

#define _PCD_TOKEN_PcdBiosGuard  17U
#define _PCD_GET_MODE_8_PcdBiosGuard  LibPcdGet8(_PCD_TOKEN_PcdBiosGuard)
#define _PCD_GET_MODE_SIZE_PcdBiosGuard  LibPcdGetSize(_PCD_TOKEN_PcdBiosGuard)
#define _PCD_SET_MODE_8_PcdBiosGuard(Value)  LibPcdSet8(_PCD_TOKEN_PcdBiosGuard, (Value))
#define _PCD_SET_MODE_8_S_PcdBiosGuard(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBiosGuard, (Value))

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

#define _PCD_TOKEN_PcdFspTemporaryRamSize  773U
#define _PCD_SIZE_PcdFspTemporaryRamSize 4
#define _PCD_GET_MODE_SIZE_PcdFspTemporaryRamSize  _PCD_SIZE_PcdFspTemporaryRamSize 
#define _PCD_VALUE_PcdFspTemporaryRamSize  0x00040000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFspTemporaryRamSize = _PCD_VALUE_PcdFspTemporaryRamSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFspTemporaryRamSize;
#define _PCD_GET_MODE_32_PcdFspTemporaryRamSize  _gPcd_FixedAtBuild_PcdFspTemporaryRamSize
//#define _PCD_SET_MODE_32_PcdFspTemporaryRamSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspReservedBufferSize  772U
#define _PCD_SIZE_PcdFspReservedBufferSize 4
#define _PCD_GET_MODE_SIZE_PcdFspReservedBufferSize  _PCD_SIZE_PcdFspReservedBufferSize 
#define _PCD_VALUE_PcdFspReservedBufferSize  0x100U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFspReservedBufferSize = _PCD_VALUE_PcdFspReservedBufferSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFspReservedBufferSize;
#define _PCD_GET_MODE_32_PcdFspReservedBufferSize  _gPcd_FixedAtBuild_PcdFspReservedBufferSize
//#define _PCD_SET_MODE_32_PcdFspReservedBufferSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdStackBase  238U
#define _PCD_GET_MODE_32_PcdStackBase  LibPcdGet32(_PCD_TOKEN_PcdStackBase)
#define _PCD_GET_MODE_SIZE_PcdStackBase  LibPcdGetSize(_PCD_TOKEN_PcdStackBase)
#define _PCD_SET_MODE_32_PcdStackBase(Value)  LibPcdSet32(_PCD_TOKEN_PcdStackBase, (Value))
#define _PCD_SET_MODE_32_S_PcdStackBase(Value)  LibPcdSet32S(_PCD_TOKEN_PcdStackBase, (Value))

#define _PCD_TOKEN_PcdStackSize  239U
#define _PCD_GET_MODE_32_PcdStackSize  LibPcdGet32(_PCD_TOKEN_PcdStackSize)
#define _PCD_GET_MODE_SIZE_PcdStackSize  LibPcdGetSize(_PCD_TOKEN_PcdStackSize)
#define _PCD_SET_MODE_32_PcdStackSize(Value)  LibPcdSet32(_PCD_TOKEN_PcdStackSize, (Value))
#define _PCD_SET_MODE_32_S_PcdStackSize(Value)  LibPcdSet32S(_PCD_TOKEN_PcdStackSize, (Value))

#define _PCD_TOKEN_PcdNvsBufferPtr  130U
#define _PCD_GET_MODE_32_PcdNvsBufferPtr  LibPcdGet32(_PCD_TOKEN_PcdNvsBufferPtr)
#define _PCD_GET_MODE_SIZE_PcdNvsBufferPtr  LibPcdGetSize(_PCD_TOKEN_PcdNvsBufferPtr)
#define _PCD_SET_MODE_32_PcdNvsBufferPtr(Value)  LibPcdSet32(_PCD_TOKEN_PcdNvsBufferPtr, (Value))
#define _PCD_SET_MODE_32_S_PcdNvsBufferPtr(Value)  LibPcdSet32S(_PCD_TOKEN_PcdNvsBufferPtr, (Value))

#define _PCD_TOKEN_PcdCleanMemory  41U
#define _PCD_GET_MODE_8_PcdCleanMemory  LibPcdGet8(_PCD_TOKEN_PcdCleanMemory)
#define _PCD_GET_MODE_SIZE_PcdCleanMemory  LibPcdGetSize(_PCD_TOKEN_PcdCleanMemory)
#define _PCD_SET_MODE_8_PcdCleanMemory(Value)  LibPcdSet8(_PCD_TOKEN_PcdCleanMemory, (Value))
#define _PCD_SET_MODE_8_S_PcdCleanMemory(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCleanMemory, (Value))

#define _PCD_TOKEN_PcdRootPortIndex  225U
#define _PCD_GET_MODE_8_PcdRootPortIndex  LibPcdGet8(_PCD_TOKEN_PcdRootPortIndex)
#define _PCD_GET_MODE_SIZE_PcdRootPortIndex  LibPcdGetSize(_PCD_TOKEN_PcdRootPortIndex)
#define _PCD_SET_MODE_8_PcdRootPortIndex(Value)  LibPcdSet8(_PCD_TOKEN_PcdRootPortIndex, (Value))
#define _PCD_SET_MODE_8_S_PcdRootPortIndex(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRootPortIndex, (Value))

#define _PCD_TOKEN_PcdPcieSlot1GpioSupport  176U
#define _PCD_GET_MODE_8_PcdPcieSlot1GpioSupport  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot1GpioSupport)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1GpioSupport  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1GpioSupport)
#define _PCD_SET_MODE_8_PcdPcieSlot1GpioSupport(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot1GpioSupport, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot1GpioSupport(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot1GpioSupport, (Value))

#define _PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo  177U
#define _PCD_GET_MODE_8_PcdPcieSlot1HoldRstExpanderNo  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1HoldRstExpanderNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo)
#define _PCD_SET_MODE_8_PcdPcieSlot1HoldRstExpanderNo(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot1HoldRstExpanderNo(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot1HoldRstExpanderNo, (Value))

#define _PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo  178U
#define _PCD_GET_MODE_32_PcdPcieSlot1HoldRstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1HoldRstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSlot1HoldRstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot1HoldRstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioNo, (Value))

#define _PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity  179U
#define _PCD_GET_MODE_BOOL_PcdPcieSlot1HoldRstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1HoldRstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSlot1HoldRstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSlot1HoldRstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSlot1HoldRstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo  180U
#define _PCD_GET_MODE_8_PcdPcieSlot1PwrEnableExpanderNo  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1PwrEnableExpanderNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo)
#define _PCD_SET_MODE_8_PcdPcieSlot1PwrEnableExpanderNo(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot1PwrEnableExpanderNo(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot1PwrEnableExpanderNo, (Value))

#define _PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo  181U
#define _PCD_GET_MODE_32_PcdPcieSlot1PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSlot1PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot1PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity  182U
#define _PCD_GET_MODE_BOOL_PcdPcieSlot1PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSlot1PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo  187U
#define _PCD_GET_MODE_32_PcdPcieSsd2PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSsd2PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSsd2PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPcieSsd2RstGpioNo  189U
#define _PCD_GET_MODE_32_PcdPcieSsd2RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPcieSsd2RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2RstGpioNo)
#define _PCD_SET_MODE_32_PcdPcieSsd2RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSsd2RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSsd2RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSsd2RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity  188U
#define _PCD_GET_MODE_BOOL_PcdPcieSsd2PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSsd2PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSsd2PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSsd2PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPcieSsd2RstGpioPolarity  190U
#define _PCD_GET_MODE_BOOL_PcdPcieSsd2RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPcieSsd2RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPcieSsd2RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieSsd2RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieSsd2RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo  192U
#define _PCD_GET_MODE_32_PcdPegSlot1PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot1PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot1PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity  193U
#define _PCD_GET_MODE_BOOL_PcdPegSlot1PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot1PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot1RstGpioNo  195U
#define _PCD_GET_MODE_32_PcdPegSlot1RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot1RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1RstGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot1RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot1RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot1RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot1RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot1RstGpioPolarity  196U
#define _PCD_GET_MODE_BOOL_PcdPegSlot1RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot1RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot1RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot1RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot1WakeGpioPin  197U
#define _PCD_GET_MODE_32_PcdPegSlot1WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPegSlot1WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPegSlot1WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot1WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot1WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot1WakeGpioPin, (Value))

#define _PCD_TOKEN_PcdPegSlot1RootPort  194U
#define _PCD_GET_MODE_8_PcdPegSlot1RootPort  LibPcdGet8(_PCD_TOKEN_PcdPegSlot1RootPort)
#define _PCD_GET_MODE_SIZE_PcdPegSlot1RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot1RootPort)
#define _PCD_SET_MODE_8_PcdPegSlot1RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPegSlot1RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPegSlot1RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPegSlot1RootPort, (Value))

#define _PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo  198U
#define _PCD_GET_MODE_32_PcdPegSlot2PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot2PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot2PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity  199U
#define _PCD_GET_MODE_BOOL_PcdPegSlot2PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot2PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot2PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot2PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot2RstGpioNo  201U
#define _PCD_GET_MODE_32_PcdPegSlot2RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot2RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2RstGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot2RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot2RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot2RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot2RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot2RstGpioPolarity  202U
#define _PCD_GET_MODE_BOOL_PcdPegSlot2RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot2RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot2RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot2RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot2WakeGpioPin  203U
#define _PCD_GET_MODE_32_PcdPegSlot2WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPegSlot2WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPegSlot2WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot2WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot2WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot2WakeGpioPin, (Value))

#define _PCD_TOKEN_PcdPegSlot2RootPort  200U
#define _PCD_GET_MODE_8_PcdPegSlot2RootPort  LibPcdGet8(_PCD_TOKEN_PcdPegSlot2RootPort)
#define _PCD_GET_MODE_SIZE_PcdPegSlot2RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot2RootPort)
#define _PCD_SET_MODE_8_PcdPegSlot2RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPegSlot2RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPegSlot2RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPegSlot2RootPort, (Value))

#define _PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo  204U
#define _PCD_GET_MODE_32_PcdPegSlot3PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot3PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot3PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity  205U
#define _PCD_GET_MODE_BOOL_PcdPegSlot3PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot3PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot3PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot3PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot3RstGpioNo  207U
#define _PCD_GET_MODE_32_PcdPegSlot3RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPegSlot3RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3RstGpioNo)
#define _PCD_SET_MODE_32_PcdPegSlot3RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot3RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot3RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot3RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPegSlot3RstGpioPolarity  208U
#define _PCD_GET_MODE_BOOL_PcdPegSlot3RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPegSlot3RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPegSlot3RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPegSlot3RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPegSlot3WakeGpioPin  209U
#define _PCD_GET_MODE_32_PcdPegSlot3WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPegSlot3WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPegSlot3WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPegSlot3WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPegSlot3WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPegSlot3WakeGpioPin, (Value))

#define _PCD_TOKEN_PcdPegSlot3RootPort  206U
#define _PCD_GET_MODE_8_PcdPegSlot3RootPort  LibPcdGet8(_PCD_TOKEN_PcdPegSlot3RootPort)
#define _PCD_GET_MODE_SIZE_PcdPegSlot3RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPegSlot3RootPort)
#define _PCD_SET_MODE_8_PcdPegSlot3RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPegSlot3RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPegSlot3RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPegSlot3RootPort, (Value))

#define _PCD_TOKEN_PcdPcieClock0  160U
#define _PCD_GET_MODE_64_PcdPcieClock0  LibPcdGet64(_PCD_TOKEN_PcdPcieClock0)
#define _PCD_GET_MODE_SIZE_PcdPcieClock0  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock0)
#define _PCD_SET_MODE_64_PcdPcieClock0(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock0, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock0(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock0, (Value))

#define _PCD_TOKEN_PcdPcieClock1  161U
#define _PCD_GET_MODE_64_PcdPcieClock1  LibPcdGet64(_PCD_TOKEN_PcdPcieClock1)
#define _PCD_GET_MODE_SIZE_PcdPcieClock1  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock1)
#define _PCD_SET_MODE_64_PcdPcieClock1(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock1, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock1(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock1, (Value))

#define _PCD_TOKEN_PcdPcieClock2  168U
#define _PCD_GET_MODE_64_PcdPcieClock2  LibPcdGet64(_PCD_TOKEN_PcdPcieClock2)
#define _PCD_GET_MODE_SIZE_PcdPcieClock2  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock2)
#define _PCD_SET_MODE_64_PcdPcieClock2(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock2, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock2(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock2, (Value))

#define _PCD_TOKEN_PcdPcieClock3  169U
#define _PCD_GET_MODE_64_PcdPcieClock3  LibPcdGet64(_PCD_TOKEN_PcdPcieClock3)
#define _PCD_GET_MODE_SIZE_PcdPcieClock3  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock3)
#define _PCD_SET_MODE_64_PcdPcieClock3(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock3, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock3(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock3, (Value))

#define _PCD_TOKEN_PcdPcieClock4  170U
#define _PCD_GET_MODE_64_PcdPcieClock4  LibPcdGet64(_PCD_TOKEN_PcdPcieClock4)
#define _PCD_GET_MODE_SIZE_PcdPcieClock4  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock4)
#define _PCD_SET_MODE_64_PcdPcieClock4(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock4, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock4(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock4, (Value))

#define _PCD_TOKEN_PcdPcieClock5  171U
#define _PCD_GET_MODE_64_PcdPcieClock5  LibPcdGet64(_PCD_TOKEN_PcdPcieClock5)
#define _PCD_GET_MODE_SIZE_PcdPcieClock5  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock5)
#define _PCD_SET_MODE_64_PcdPcieClock5(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock5, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock5(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock5, (Value))

#define _PCD_TOKEN_PcdPcieClock6  172U
#define _PCD_GET_MODE_64_PcdPcieClock6  LibPcdGet64(_PCD_TOKEN_PcdPcieClock6)
#define _PCD_GET_MODE_SIZE_PcdPcieClock6  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock6)
#define _PCD_SET_MODE_64_PcdPcieClock6(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock6, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock6(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock6, (Value))

#define _PCD_TOKEN_PcdPcieClock7  173U
#define _PCD_GET_MODE_64_PcdPcieClock7  LibPcdGet64(_PCD_TOKEN_PcdPcieClock7)
#define _PCD_GET_MODE_SIZE_PcdPcieClock7  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock7)
#define _PCD_SET_MODE_64_PcdPcieClock7(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock7, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock7(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock7, (Value))

#define _PCD_TOKEN_PcdPcieClock8  174U
#define _PCD_GET_MODE_64_PcdPcieClock8  LibPcdGet64(_PCD_TOKEN_PcdPcieClock8)
#define _PCD_GET_MODE_SIZE_PcdPcieClock8  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock8)
#define _PCD_SET_MODE_64_PcdPcieClock8(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock8, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock8(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock8, (Value))

#define _PCD_TOKEN_PcdPcieClock9  175U
#define _PCD_GET_MODE_64_PcdPcieClock9  LibPcdGet64(_PCD_TOKEN_PcdPcieClock9)
#define _PCD_GET_MODE_SIZE_PcdPcieClock9  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock9)
#define _PCD_SET_MODE_64_PcdPcieClock9(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock9, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock9(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock9, (Value))

#define _PCD_TOKEN_PcdPcieClock10  162U
#define _PCD_GET_MODE_64_PcdPcieClock10  LibPcdGet64(_PCD_TOKEN_PcdPcieClock10)
#define _PCD_GET_MODE_SIZE_PcdPcieClock10  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock10)
#define _PCD_SET_MODE_64_PcdPcieClock10(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock10, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock10(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock10, (Value))

#define _PCD_TOKEN_PcdPcieClock11  163U
#define _PCD_GET_MODE_64_PcdPcieClock11  LibPcdGet64(_PCD_TOKEN_PcdPcieClock11)
#define _PCD_GET_MODE_SIZE_PcdPcieClock11  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock11)
#define _PCD_SET_MODE_64_PcdPcieClock11(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock11, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock11(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock11, (Value))

#define _PCD_TOKEN_PcdPcieClock12  164U
#define _PCD_GET_MODE_64_PcdPcieClock12  LibPcdGet64(_PCD_TOKEN_PcdPcieClock12)
#define _PCD_GET_MODE_SIZE_PcdPcieClock12  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock12)
#define _PCD_SET_MODE_64_PcdPcieClock12(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock12, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock12(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock12, (Value))

#define _PCD_TOKEN_PcdPcieClock13  165U
#define _PCD_GET_MODE_64_PcdPcieClock13  LibPcdGet64(_PCD_TOKEN_PcdPcieClock13)
#define _PCD_GET_MODE_SIZE_PcdPcieClock13  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock13)
#define _PCD_SET_MODE_64_PcdPcieClock13(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock13, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock13(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock13, (Value))

#define _PCD_TOKEN_PcdPcieClock14  166U
#define _PCD_GET_MODE_64_PcdPcieClock14  LibPcdGet64(_PCD_TOKEN_PcdPcieClock14)
#define _PCD_GET_MODE_SIZE_PcdPcieClock14  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock14)
#define _PCD_SET_MODE_64_PcdPcieClock14(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock14, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock14(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock14, (Value))

#define _PCD_TOKEN_PcdPcieClock15  167U
#define _PCD_GET_MODE_64_PcdPcieClock15  LibPcdGet64(_PCD_TOKEN_PcdPcieClock15)
#define _PCD_GET_MODE_SIZE_PcdPcieClock15  LibPcdGetSize(_PCD_TOKEN_PcdPcieClock15)
#define _PCD_SET_MODE_64_PcdPcieClock15(Value)  LibPcdSet64(_PCD_TOKEN_PcdPcieClock15, (Value))
#define _PCD_SET_MODE_64_S_PcdPcieClock15(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPcieClock15, (Value))

#define _PCD_TOKEN_PcdUsb2PhyTuningTable  256U
#define _PCD_GET_MODE_32_PcdUsb2PhyTuningTable  LibPcdGet32(_PCD_TOKEN_PcdUsb2PhyTuningTable)
#define _PCD_GET_MODE_SIZE_PcdUsb2PhyTuningTable  LibPcdGetSize(_PCD_TOKEN_PcdUsb2PhyTuningTable)
#define _PCD_SET_MODE_32_PcdUsb2PhyTuningTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsb2PhyTuningTable, (Value))
#define _PCD_SET_MODE_32_S_PcdUsb2PhyTuningTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsb2PhyTuningTable, (Value))

#define _PCD_TOKEN_PcdWwanFullCardPowerOffGpio  286U
#define _PCD_GET_MODE_32_PcdWwanFullCardPowerOffGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanFullCardPowerOffGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio)
#define _PCD_SET_MODE_32_PcdWwanFullCardPowerOffGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanFullCardPowerOffGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio, (Value))

#define _PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity  287U
#define _PCD_GET_MODE_BOOL_PcdWwanFullCardPowerOffGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdWwanFullCardPowerOffGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdWwanFullCardPowerOffGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdWwanFullCardPowerOffGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdWwanFullCardPowerOffGpioPolarity, (Value))

#define _PCD_TOKEN_PcdWwanBbrstGpio  284U
#define _PCD_GET_MODE_32_PcdWwanBbrstGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanBbrstGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanBbrstGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanBbrstGpio)
#define _PCD_SET_MODE_32_PcdWwanBbrstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanBbrstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanBbrstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanBbrstGpio, (Value))

#define _PCD_TOKEN_PcdWwanBbrstGpioPolarity  285U
#define _PCD_GET_MODE_BOOL_PcdWwanBbrstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdWwanBbrstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdWwanBbrstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdWwanBbrstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdWwanBbrstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdWwanBbrstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdWwanBbrstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdWwanBbrstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdWwanPerstGpio  289U
#define _PCD_GET_MODE_32_PcdWwanPerstGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanPerstGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanPerstGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanPerstGpio)
#define _PCD_SET_MODE_32_PcdWwanPerstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanPerstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanPerstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanPerstGpio, (Value))

#define _PCD_TOKEN_PcdWwanPerstGpioPolarity  290U
#define _PCD_GET_MODE_8_PcdWwanPerstGpioPolarity  LibPcdGet8(_PCD_TOKEN_PcdWwanPerstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdWwanPerstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdWwanPerstGpioPolarity)
#define _PCD_SET_MODE_8_PcdWwanPerstGpioPolarity(Value)  LibPcdSet8(_PCD_TOKEN_PcdWwanPerstGpioPolarity, (Value))
#define _PCD_SET_MODE_8_S_PcdWwanPerstGpioPolarity(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWwanPerstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdWwanWakeGpio  292U
#define _PCD_GET_MODE_32_PcdWwanWakeGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanWakeGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanWakeGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanWakeGpio)
#define _PCD_SET_MODE_32_PcdWwanWakeGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanWakeGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanWakeGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanWakeGpio, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMem  277U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMem
#define _PCD_GET_MODE_32_PcdBoardGpioTableWwanOnEarlyPreMem  LibPcdGetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOnEarlyPreMem LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem)
#define _PCD_SET_MODE_32_PcdBoardGpioTableWwanOnEarlyPreMem(Value)  LibPcdSetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableWwanOnEarlyPreMem(Value)  LibPcdSetEx32S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMem, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMemSize  278U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOnEarlyPreMemSize
#define _PCD_GET_MODE_16_PcdBoardGpioTableWwanOnEarlyPreMemSize  LibPcdGetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOnEarlyPreMemSize LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize)
#define _PCD_SET_MODE_16_PcdBoardGpioTableWwanOnEarlyPreMemSize(Value)  LibPcdSetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableWwanOnEarlyPreMemSize(Value)  LibPcdSetEx16S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOnEarlyPreMemSize, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMem  279U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMem
#define _PCD_GET_MODE_32_PcdBoardGpioTableWwanOffEarlyPreMem  LibPcdGetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOffEarlyPreMem LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem)
#define _PCD_SET_MODE_32_PcdBoardGpioTableWwanOffEarlyPreMem(Value)  LibPcdSetEx32(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableWwanOffEarlyPreMem(Value)  LibPcdSetEx32S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMem, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMemSize  280U
#define _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdBoardGpioTableWwanOffEarlyPreMemSize
#define _PCD_GET_MODE_16_PcdBoardGpioTableWwanOffEarlyPreMemSize  LibPcdGetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableWwanOffEarlyPreMemSize LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize)
#define _PCD_SET_MODE_16_PcdBoardGpioTableWwanOffEarlyPreMemSize(Value)  LibPcdSetEx16(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableWwanOffEarlyPreMemSize(Value)  LibPcdSetEx16S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdBoardGpioTableWwanOffEarlyPreMemSize, (Value))

#define _PCD_TOKEN_PcdSaDisplayConfigTable  227U
#define _PCD_GET_MODE_32_PcdSaDisplayConfigTable  LibPcdGet32(_PCD_TOKEN_PcdSaDisplayConfigTable)
#define _PCD_GET_MODE_SIZE_PcdSaDisplayConfigTable  LibPcdGetSize(_PCD_TOKEN_PcdSaDisplayConfigTable)
#define _PCD_SET_MODE_32_PcdSaDisplayConfigTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdSaDisplayConfigTable, (Value))
#define _PCD_SET_MODE_32_S_PcdSaDisplayConfigTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdSaDisplayConfigTable, (Value))

#define _PCD_TOKEN_PcdSaDisplayConfigTableSize  228U
#define _PCD_GET_MODE_16_PcdSaDisplayConfigTableSize  LibPcdGet16(_PCD_TOKEN_PcdSaDisplayConfigTableSize)
#define _PCD_GET_MODE_SIZE_PcdSaDisplayConfigTableSize  LibPcdGetSize(_PCD_TOKEN_PcdSaDisplayConfigTableSize)
#define _PCD_SET_MODE_16_PcdSaDisplayConfigTableSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdSaDisplayConfigTableSize, (Value))
#define _PCD_SET_MODE_16_S_PcdSaDisplayConfigTableSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdSaDisplayConfigTableSize, (Value))

#define _PCD_TOKEN_PcdDesktopLpcSioDataDefaultPort  855U
#define _PCD_SIZE_PcdDesktopLpcSioDataDefaultPort 2
#define _PCD_GET_MODE_SIZE_PcdDesktopLpcSioDataDefaultPort  _PCD_SIZE_PcdDesktopLpcSioDataDefaultPort 
#define _PCD_VALUE_PcdDesktopLpcSioDataDefaultPort  0x2FU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdDesktopLpcSioDataDefaultPort = _PCD_VALUE_PcdDesktopLpcSioDataDefaultPort;
extern const  UINT16  _gPcd_FixedAtBuild_PcdDesktopLpcSioDataDefaultPort;
#define _PCD_GET_MODE_16_PcdDesktopLpcSioDataDefaultPort  _gPcd_FixedAtBuild_PcdDesktopLpcSioDataDefaultPort
//#define _PCD_SET_MODE_16_PcdDesktopLpcSioDataDefaultPort  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDesktopLpcSioIndexDefaultPort  856U
#define _PCD_SIZE_PcdDesktopLpcSioIndexDefaultPort 2
#define _PCD_GET_MODE_SIZE_PcdDesktopLpcSioIndexDefaultPort  _PCD_SIZE_PcdDesktopLpcSioIndexDefaultPort 
#define _PCD_VALUE_PcdDesktopLpcSioIndexDefaultPort  0x2EU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdDesktopLpcSioIndexDefaultPort = _PCD_VALUE_PcdDesktopLpcSioIndexDefaultPort;
extern const  UINT16  _gPcd_FixedAtBuild_PcdDesktopLpcSioIndexDefaultPort;
#define _PCD_GET_MODE_16_PcdDesktopLpcSioIndexDefaultPort  _gPcd_FixedAtBuild_PcdDesktopLpcSioIndexDefaultPort
//#define _PCD_SET_MODE_16_PcdDesktopLpcSioIndexDefaultPort  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionCpuTemp  281U
#define _PCD_TOKEN_PcdEcFailSafeActionCpuTemp  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionCpuTemp
#define _PCD_GET_MODE_8_PcdEcFailSafeActionCpuTemp  LibPcdGetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp)
#define _PCD_GET_MODE_SIZE_PcdEcFailSafeActionCpuTemp LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp)
#define _PCD_SET_MODE_8_PcdEcFailSafeActionCpuTemp(Value)  LibPcdSetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp, (Value))
#define _PCD_SET_MODE_8_S_PcdEcFailSafeActionCpuTemp(Value)  LibPcdSetEx8S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionCpuTemp, (Value))

#define _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionFanPwm  282U
#define _PCD_TOKEN_PcdEcFailSafeActionFanPwm  _PCD_TOKEN_gBoardModuleTokenSpaceGuid_PcdEcFailSafeActionFanPwm
#define _PCD_GET_MODE_8_PcdEcFailSafeActionFanPwm  LibPcdGetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm)
#define _PCD_GET_MODE_SIZE_PcdEcFailSafeActionFanPwm LibPcdGetExSize(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm)
#define _PCD_SET_MODE_8_PcdEcFailSafeActionFanPwm(Value)  LibPcdSetEx8(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm, (Value))
#define _PCD_SET_MODE_8_S_PcdEcFailSafeActionFanPwm(Value)  LibPcdSetEx8S(&gBoardModuleTokenSpaceGuid, _PCD_TOKEN_PcdEcFailSafeActionFanPwm, (Value))


RETURN_STATUS
EFIAPI
AcpiTimerLibConstructor (
  VOID
  );

RETURN_STATUS
EFIAPI
PeiRklSMultiBoardInitPreMemLibConstructor (
  VOID
  );


VOID
EFIAPI
ProcessLibraryConstructorList (
  IN       EFI_PEI_FILE_HANDLE       FileHandle,
  IN CONST EFI_PEI_SERVICES          **PeiServices
  )
{
  EFI_STATUS  Status;

  Status = AcpiTimerLibConstructor ();
  ASSERT_RETURN_ERROR (Status);

  Status = PeiRklSMultiBoardInitPreMemLibConstructor ();
  ASSERT_RETURN_ERROR (Status);

}



VOID
EFIAPI
ProcessLibraryDestructorList (
  IN       EFI_PEI_FILE_HANDLE       FileHandle,
  IN CONST EFI_PEI_SERVICES          **PeiServices
  )
{

}

GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPeimRevision = 0x00000000U;

EFI_STATUS
EFIAPI
ProcessModuleEntryPointList (
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
  )

{
  return PlatformInitPreMemEntryPoint (FileHandle, PeiServices);
}


GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gDriverUnloadImageCount = 0U;

EFI_STATUS
EFIAPI
ProcessModuleUnloadList (
  IN EFI_HANDLE        ImageHandle
  )
{
  return EFI_SUCCESS;
}
