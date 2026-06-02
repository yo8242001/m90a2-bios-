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


GLOBAL_REMOVE_IF_UNREFERENCED GUID gEfiCallerIdGuid = {0x59ADD62D, 0xA1C0, 0x44C5, {0xA9, 0x0F, 0xA1, 0x16, 0x87, 0x70, 0x46, 0x8C}};

GLOBAL_REMOVE_IF_UNREFERENCED CHAR8 *gEfiCallerBaseName = "PlatformInitPostMem";

// Guids
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeSpecificDataGuid = { 0x335984BD, 0xE805, 0x409A, { 0xB8, 0xF8, 0xD2, 0x7E, 0xCE, 0x5F, 0xF7, 0xA6 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeDataTypeDebugGuid = { 0x9A4E9246, 0xD553, 0x11D5, { 0x87, 0xE2, 0x00, 0x06, 0x29, 0x45, 0xC3, 0xB9 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdePkgTokenSpaceGuid = { 0x914AEBE7, 0x4635, 0x459b, { 0xAA, 0x1C, 0x11, 0xE2, 0x19, 0xB0, 0x3A, 0x10 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiChipsetPkgTokenSpaceGuid = {0xb1fbf84a, 0xc091, 0x4a80, {0xa7, 0x44, 0x23, 0x44, 0x2a, 0x2b, 0x7b, 0xdf}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid = {0xe938c9be,0xcfc2,0x4a9d,{0xa3,0xcd,0x96,0x53,0xd8,0x13,0x30,0x09}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcAtChipsetPkgTokenSpaceGuid = { 0x326ae723, 0xae32, 0x4589, { 0x98, 0xb8, 0xca, 0xc2, 0x3c, 0xdc, 0xc1, 0xb1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiMemoryInfoDataGuid = { 0x9b2071d4, 0xb054, 0x4e0c, { 0x8d, 0x09, 0x11, 0xcf, 0x8b, 0x9f, 0x03, 0x23 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPkgTokenSpaceGuid = {0x977c97c1, 0x47e1, 0x4b6b, {0x96, 0x69, 0x43, 0x66, 0x99, 0xcb, 0xe4, 0x5b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGpioCheckConflictHobGuid = {0x5603f872, 0xefac, 0x40ae, {0xb9, 0x7e, 0x13, 0xb2, 0xf8, 0x07, 0x80, 0x21}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGpioLibUnlockHobGuid = { 0xA7892E49, 0x0F9F, 0x4166, { 0xB8, 0xD6, 0x8A, 0x9B, 0xD9, 0x8B, 0x17, 0x38 }};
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
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBoardDetectGuid = {0x1792429d, 0x9d94, 0x4e08, {0xa0, 0x99, 0x73, 0xa2, 0x86, 0xae, 0xb4, 0x35}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBoardPreMemInitGuid = {0x191dcfcf, 0xe16e, 0x43bb, {0x9b, 0xc3, 0x6e, 0xee, 0x6f, 0xab, 0x3a, 0x27}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBoardPostMemInitGuid = {0xa0e933ea, 0xa69, 0x47fb,  {0xb2, 0xab, 0xa1, 0x6f, 0x71, 0x2d, 0x6f, 0x58}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBoardNotificationInitGuid = {0x78dbcabf, 0xc544, 0x4e6f, {0xaf, 0x3a, 0x71, 0x17, 0xd9, 0x42, 0x4e, 0xd1}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gDTbtInfoHobGuid = {0xc2d628a1, 0xdd7a, 0x4865, {0xa8, 0xec, 0x89, 0x61, 0xf3, 0x57, 0xf8, 0x63}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMinPlatformPkgTokenSpaceGuid = {0x69d13bf0, 0xaf91, 0x4d96, {0xaa, 0x9f, 0x21, 0x84, 0xc5, 0xce, 0x3b, 0xc0}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSecurityPkgTokenSpaceGuid = { 0xd3fb176, 0x9569, 0x4d51, { 0xa3, 0xef, 0x7d, 0x61, 0xc6, 0x4f, 0xea, 0xba }};

// PPIs
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiEndOfPeiSignalPpiGuid = {0x605EA650, 0xC65C, 0x42e1, {0xBA, 0x80, 0x91, 0xA5, 0x2A, 0xB6, 0x18, 0xC6 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid = { 0x2ab86ef5, 0xecb5, 0x4134, { 0xb5, 0x56, 0x38, 0x54, 0xca, 0x1f, 0xe1, 0xb4 } };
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

// Definition of SkuId Array
GLOBAL_REMOVE_IF_UNREFERENCED UINT64 _gPcd_SkuId_Array[] = {0x0,0x1,0x0,0x2,0x0,0x3,0x0};

// Definition of PCDs used in libraries

#define _PCD_TOKEN_PcdReportStatusCodePropertyMask  730U
#define _PCD_SIZE_PcdReportStatusCodePropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdReportStatusCodePropertyMask  _PCD_SIZE_PcdReportStatusCodePropertyMask 
#define _PCD_VALUE_PcdReportStatusCodePropertyMask  0x07U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask = _PCD_VALUE_PcdReportStatusCodePropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask;
#define _PCD_GET_MODE_8_PcdReportStatusCodePropertyMask  _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask
//#define _PCD_SET_MODE_8_PcdReportStatusCodePropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress = _PCD_VALUE_PcdPciExpressBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdEmbeddedEnable  932U
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable  _PCD_SIZE_PcdEmbeddedEnable 
#define _PCD_VALUE_PcdEmbeddedEnable  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable = _PCD_VALUE_PcdEmbeddedEnable;
extern const  UINT8  _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDebugPrintErrorLevel  717U
#define _PCD_SIZE_PcdDebugPrintErrorLevel 4
#define _PCD_GET_MODE_SIZE_PcdDebugPrintErrorLevel  _PCD_SIZE_PcdDebugPrintErrorLevel 
#define _PCD_VALUE_PcdDebugPrintErrorLevel  0x80000044U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel = _PCD_VALUE_PcdDebugPrintErrorLevel;
extern const  UINT32  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel;
#define _PCD_GET_MODE_32_PcdDebugPrintErrorLevel  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel
//#define _PCD_SET_MODE_32_PcdDebugPrintErrorLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdSataPortsEnable0  232U
#define _PCD_GET_MODE_8_PcdSataPortsEnable0  LibPcdGet8(_PCD_TOKEN_PcdSataPortsEnable0)
#define _PCD_GET_MODE_SIZE_PcdSataPortsEnable0  LibPcdGetSize(_PCD_TOKEN_PcdSataPortsEnable0)
#define _PCD_SET_MODE_8_PcdSataPortsEnable0(Value)  LibPcdSet8(_PCD_TOKEN_PcdSataPortsEnable0, (Value))
#define _PCD_SET_MODE_8_S_PcdSataPortsEnable0(Value)  LibPcdSet8S(_PCD_TOKEN_PcdSataPortsEnable0, (Value))

#define _PCD_TOKEN_PcdBoardPmcPdEnable  31U
#define _PCD_GET_MODE_BOOL_PcdBoardPmcPdEnable  LibPcdGetBool(_PCD_TOKEN_PcdBoardPmcPdEnable)
#define _PCD_GET_MODE_SIZE_PcdBoardPmcPdEnable  LibPcdGetSize(_PCD_TOKEN_PcdBoardPmcPdEnable)
#define _PCD_SET_MODE_BOOL_PcdBoardPmcPdEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdBoardPmcPdEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdBoardPmcPdEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdBoardPmcPdEnable, (Value))

#define _PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort0  50U
#define _PCD_GET_MODE_8_PcdCpuUsb30OverCurrentPinPort0  LibPcdGet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort0)
#define _PCD_GET_MODE_SIZE_PcdCpuUsb30OverCurrentPinPort0  LibPcdGetSize(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort0)
#define _PCD_SET_MODE_8_PcdCpuUsb30OverCurrentPinPort0(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort0, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuUsb30OverCurrentPinPort0(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort0, (Value))

#define _PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort1  51U
#define _PCD_GET_MODE_8_PcdCpuUsb30OverCurrentPinPort1  LibPcdGet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort1)
#define _PCD_GET_MODE_SIZE_PcdCpuUsb30OverCurrentPinPort1  LibPcdGetSize(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort1)
#define _PCD_SET_MODE_8_PcdCpuUsb30OverCurrentPinPort1(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort1, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuUsb30OverCurrentPinPort1(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort1, (Value))

#define _PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort2  52U
#define _PCD_GET_MODE_8_PcdCpuUsb30OverCurrentPinPort2  LibPcdGet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort2)
#define _PCD_GET_MODE_SIZE_PcdCpuUsb30OverCurrentPinPort2  LibPcdGetSize(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort2)
#define _PCD_SET_MODE_8_PcdCpuUsb30OverCurrentPinPort2(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort2, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuUsb30OverCurrentPinPort2(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort2, (Value))

#define _PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort3  53U
#define _PCD_GET_MODE_8_PcdCpuUsb30OverCurrentPinPort3  LibPcdGet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort3)
#define _PCD_GET_MODE_SIZE_PcdCpuUsb30OverCurrentPinPort3  LibPcdGetSize(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort3)
#define _PCD_SET_MODE_8_PcdCpuUsb30OverCurrentPinPort3(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort3, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuUsb30OverCurrentPinPort3(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort3, (Value))

#define _PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort4  54U
#define _PCD_GET_MODE_8_PcdCpuUsb30OverCurrentPinPort4  LibPcdGet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort4)
#define _PCD_GET_MODE_SIZE_PcdCpuUsb30OverCurrentPinPort4  LibPcdGetSize(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort4)
#define _PCD_SET_MODE_8_PcdCpuUsb30OverCurrentPinPort4(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort4, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuUsb30OverCurrentPinPort4(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort4, (Value))

#define _PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort5  55U
#define _PCD_GET_MODE_8_PcdCpuUsb30OverCurrentPinPort5  LibPcdGet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort5)
#define _PCD_GET_MODE_SIZE_PcdCpuUsb30OverCurrentPinPort5  LibPcdGetSize(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort5)
#define _PCD_SET_MODE_8_PcdCpuUsb30OverCurrentPinPort5(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort5, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuUsb30OverCurrentPinPort5(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuUsb30OverCurrentPinPort5, (Value))

#define _PCD_TOKEN_PcdCpuUsb30PortEnable  56U
#define _PCD_GET_MODE_8_PcdCpuUsb30PortEnable  LibPcdGet8(_PCD_TOKEN_PcdCpuUsb30PortEnable)
#define _PCD_GET_MODE_SIZE_PcdCpuUsb30PortEnable  LibPcdGetSize(_PCD_TOKEN_PcdCpuUsb30PortEnable)
#define _PCD_SET_MODE_8_PcdCpuUsb30PortEnable(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuUsb30PortEnable, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuUsb30PortEnable(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuUsb30PortEnable, (Value))

#define _PCD_TOKEN_PcdDTbtControllerNumber  57U
#define _PCD_GET_MODE_8_PcdDTbtControllerNumber  LibPcdGet8(_PCD_TOKEN_PcdDTbtControllerNumber)
#define _PCD_GET_MODE_SIZE_PcdDTbtControllerNumber  LibPcdGetSize(_PCD_TOKEN_PcdDTbtControllerNumber)
#define _PCD_SET_MODE_8_PcdDTbtControllerNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdDTbtControllerNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdDTbtControllerNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdDTbtControllerNumber, (Value))

#define _PCD_TOKEN_PcdITbtRootPortNumber  87U
#define _PCD_GET_MODE_8_PcdITbtRootPortNumber  LibPcdGet8(_PCD_TOKEN_PcdITbtRootPortNumber)
#define _PCD_GET_MODE_SIZE_PcdITbtRootPortNumber  LibPcdGetSize(_PCD_TOKEN_PcdITbtRootPortNumber)
#define _PCD_SET_MODE_8_PcdITbtRootPortNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdITbtRootPortNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdITbtRootPortNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdITbtRootPortNumber, (Value))

#define _PCD_TOKEN_PcdCpuFanPwmPortSelect  48U
#define _PCD_GET_MODE_8_PcdCpuFanPwmPortSelect  LibPcdGet8(_PCD_TOKEN_PcdCpuFanPwmPortSelect)
#define _PCD_GET_MODE_SIZE_PcdCpuFanPwmPortSelect  LibPcdGetSize(_PCD_TOKEN_PcdCpuFanPwmPortSelect)
#define _PCD_SET_MODE_8_PcdCpuFanPwmPortSelect(Value)  LibPcdSet8(_PCD_TOKEN_PcdCpuFanPwmPortSelect, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuFanPwmPortSelect(Value)  LibPcdSet8S(_PCD_TOKEN_PcdCpuFanPwmPortSelect, (Value))

#define _PCD_TOKEN_PcdTpm2Enable  829U
#define _PCD_SIZE_PcdTpm2Enable 1
#define _PCD_GET_MODE_SIZE_PcdTpm2Enable  _PCD_SIZE_PcdTpm2Enable 
#define _PCD_VALUE_PcdTpm2Enable  ((BOOLEAN)0U)
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdTpm2Enable = _PCD_VALUE_PcdTpm2Enable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdTpm2Enable;
#define _PCD_GET_MODE_BOOL_PcdTpm2Enable  _gPcd_FixedAtBuild_PcdTpm2Enable
//#define _PCD_SET_MODE_BOOL_PcdTpm2Enable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTpm2CurrentIrqNum  299U
#define _PCD_GET_MODE_32_PcdTpm2CurrentIrqNum  LibPcdGet32(_PCD_TOKEN_PcdTpm2CurrentIrqNum)
#define _PCD_GET_MODE_SIZE_PcdTpm2CurrentIrqNum  LibPcdGetSize(_PCD_TOKEN_PcdTpm2CurrentIrqNum)
#define _PCD_SET_MODE_32_PcdTpm2CurrentIrqNum(Value)  LibPcdSet32(_PCD_TOKEN_PcdTpm2CurrentIrqNum, (Value))
#define _PCD_SET_MODE_32_S_PcdTpm2CurrentIrqNum(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTpm2CurrentIrqNum, (Value))

#define _PCD_TOKEN_PcdSataLedEnable  231U
#define _PCD_GET_MODE_BOOL_PcdSataLedEnable  LibPcdGetBool(_PCD_TOKEN_PcdSataLedEnable)
#define _PCD_GET_MODE_SIZE_PcdSataLedEnable  LibPcdGetSize(_PCD_TOKEN_PcdSataLedEnable)
#define _PCD_SET_MODE_BOOL_PcdSataLedEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSataLedEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSataLedEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSataLedEnable, (Value))

#define _PCD_TOKEN_PcdVrAlertEnable  280U
#define _PCD_GET_MODE_BOOL_PcdVrAlertEnable  LibPcdGetBool(_PCD_TOKEN_PcdVrAlertEnable)
#define _PCD_GET_MODE_SIZE_PcdVrAlertEnable  LibPcdGetSize(_PCD_TOKEN_PcdVrAlertEnable)
#define _PCD_SET_MODE_BOOL_PcdVrAlertEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdVrAlertEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdVrAlertEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdVrAlertEnable, (Value))

#define _PCD_TOKEN_PcdPchThermalHotEnable  159U
#define _PCD_GET_MODE_BOOL_PcdPchThermalHotEnable  LibPcdGetBool(_PCD_TOKEN_PcdPchThermalHotEnable)
#define _PCD_GET_MODE_SIZE_PcdPchThermalHotEnable  LibPcdGetSize(_PCD_TOKEN_PcdPchThermalHotEnable)
#define _PCD_SET_MODE_BOOL_PcdPchThermalHotEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchThermalHotEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchThermalHotEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchThermalHotEnable, (Value))

#define _PCD_TOKEN_PcdMemoryThermalSensorGpioCPmsyncEnable  89U
#define _PCD_GET_MODE_BOOL_PcdMemoryThermalSensorGpioCPmsyncEnable  LibPcdGetBool(_PCD_TOKEN_PcdMemoryThermalSensorGpioCPmsyncEnable)
#define _PCD_GET_MODE_SIZE_PcdMemoryThermalSensorGpioCPmsyncEnable  LibPcdGetSize(_PCD_TOKEN_PcdMemoryThermalSensorGpioCPmsyncEnable)
#define _PCD_SET_MODE_BOOL_PcdMemoryThermalSensorGpioCPmsyncEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMemoryThermalSensorGpioCPmsyncEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMemoryThermalSensorGpioCPmsyncEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMemoryThermalSensorGpioCPmsyncEnable, (Value))

#define _PCD_TOKEN_PcdMemoryThermalSensorGpioDPmsyncEnable  90U
#define _PCD_GET_MODE_BOOL_PcdMemoryThermalSensorGpioDPmsyncEnable  LibPcdGetBool(_PCD_TOKEN_PcdMemoryThermalSensorGpioDPmsyncEnable)
#define _PCD_GET_MODE_SIZE_PcdMemoryThermalSensorGpioDPmsyncEnable  LibPcdGetSize(_PCD_TOKEN_PcdMemoryThermalSensorGpioDPmsyncEnable)
#define _PCD_SET_MODE_BOOL_PcdMemoryThermalSensorGpioDPmsyncEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMemoryThermalSensorGpioDPmsyncEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMemoryThermalSensorGpioDPmsyncEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMemoryThermalSensorGpioDPmsyncEnable, (Value))

#define _PCD_TOKEN_PcdHdaVerbTable  85U
#define _PCD_GET_MODE_32_PcdHdaVerbTable  LibPcdGet32(_PCD_TOKEN_PcdHdaVerbTable)
#define _PCD_GET_MODE_SIZE_PcdHdaVerbTable  LibPcdGetSize(_PCD_TOKEN_PcdHdaVerbTable)
#define _PCD_SET_MODE_32_PcdHdaVerbTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdHdaVerbTable, (Value))
#define _PCD_SET_MODE_32_S_PcdHdaVerbTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdHdaVerbTable, (Value))

#define _PCD_TOKEN_PcdHdaVerbTable2  86U
#define _PCD_GET_MODE_32_PcdHdaVerbTable2  LibPcdGet32(_PCD_TOKEN_PcdHdaVerbTable2)
#define _PCD_GET_MODE_SIZE_PcdHdaVerbTable2  LibPcdGetSize(_PCD_TOKEN_PcdHdaVerbTable2)
#define _PCD_SET_MODE_32_PcdHdaVerbTable2(Value)  LibPcdSet32(_PCD_TOKEN_PcdHdaVerbTable2, (Value))
#define _PCD_SET_MODE_32_S_PcdHdaVerbTable2(Value)  LibPcdSet32S(_PCD_TOKEN_PcdHdaVerbTable2, (Value))

#define _PCD_TOKEN_PcdDisplayAudioHdaVerbTable  60U
#define _PCD_GET_MODE_32_PcdDisplayAudioHdaVerbTable  LibPcdGet32(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable)
#define _PCD_GET_MODE_SIZE_PcdDisplayAudioHdaVerbTable  LibPcdGetSize(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable)
#define _PCD_SET_MODE_32_PcdDisplayAudioHdaVerbTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable, (Value))
#define _PCD_SET_MODE_32_S_PcdDisplayAudioHdaVerbTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable, (Value))

#define _PCD_TOKEN_PcdCommonHdaVerbTable1  44U
#define _PCD_GET_MODE_32_PcdCommonHdaVerbTable1  LibPcdGet32(_PCD_TOKEN_PcdCommonHdaVerbTable1)
#define _PCD_GET_MODE_SIZE_PcdCommonHdaVerbTable1  LibPcdGetSize(_PCD_TOKEN_PcdCommonHdaVerbTable1)
#define _PCD_SET_MODE_32_PcdCommonHdaVerbTable1(Value)  LibPcdSet32(_PCD_TOKEN_PcdCommonHdaVerbTable1, (Value))
#define _PCD_SET_MODE_32_S_PcdCommonHdaVerbTable1(Value)  LibPcdSet32S(_PCD_TOKEN_PcdCommonHdaVerbTable1, (Value))

#define _PCD_TOKEN_PcdCommonHdaVerbTable2  45U
#define _PCD_GET_MODE_32_PcdCommonHdaVerbTable2  LibPcdGet32(_PCD_TOKEN_PcdCommonHdaVerbTable2)
#define _PCD_GET_MODE_SIZE_PcdCommonHdaVerbTable2  LibPcdGetSize(_PCD_TOKEN_PcdCommonHdaVerbTable2)
#define _PCD_SET_MODE_32_PcdCommonHdaVerbTable2(Value)  LibPcdSet32(_PCD_TOKEN_PcdCommonHdaVerbTable2, (Value))
#define _PCD_SET_MODE_32_S_PcdCommonHdaVerbTable2(Value)  LibPcdSet32S(_PCD_TOKEN_PcdCommonHdaVerbTable2, (Value))

#define _PCD_TOKEN_PcdCommonHdaVerbTable3  46U
#define _PCD_GET_MODE_32_PcdCommonHdaVerbTable3  LibPcdGet32(_PCD_TOKEN_PcdCommonHdaVerbTable3)
#define _PCD_GET_MODE_SIZE_PcdCommonHdaVerbTable3  LibPcdGetSize(_PCD_TOKEN_PcdCommonHdaVerbTable3)
#define _PCD_SET_MODE_32_PcdCommonHdaVerbTable3(Value)  LibPcdSet32(_PCD_TOKEN_PcdCommonHdaVerbTable3, (Value))
#define _PCD_SET_MODE_32_S_PcdCommonHdaVerbTable3(Value)  LibPcdSet32S(_PCD_TOKEN_PcdCommonHdaVerbTable3, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableTouchPanel1  23U
#define _PCD_GET_MODE_32_PcdBoardGpioTableTouchPanel1  LibPcdGet32(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableTouchPanel1  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1)
#define _PCD_SET_MODE_32_PcdBoardGpioTableTouchPanel1(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableTouchPanel1(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableTouchPanel1Size  24U
#define _PCD_GET_MODE_16_PcdBoardGpioTableTouchPanel1Size  LibPcdGet16(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1Size)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableTouchPanel1Size  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1Size)
#define _PCD_SET_MODE_16_PcdBoardGpioTableTouchPanel1Size(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1Size, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableTouchPanel1Size(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardGpioTableTouchPanel1Size, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableTouchPanel2  25U
#define _PCD_GET_MODE_32_PcdBoardGpioTableTouchPanel2  LibPcdGet32(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableTouchPanel2  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2)
#define _PCD_SET_MODE_32_PcdBoardGpioTableTouchPanel2(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableTouchPanel2(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableTouchPanel2Size  26U
#define _PCD_GET_MODE_16_PcdBoardGpioTableTouchPanel2Size  LibPcdGet16(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2Size)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableTouchPanel2Size  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2Size)
#define _PCD_SET_MODE_16_PcdBoardGpioTableTouchPanel2Size(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2Size, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableTouchPanel2Size(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardGpioTableTouchPanel2Size, (Value))

#define _PCD_TOKEN_PcdFuncPeiBoardSpecificInitPostMem  78U
#define _PCD_GET_MODE_32_PcdFuncPeiBoardSpecificInitPostMem  LibPcdGet32(_PCD_TOKEN_PcdFuncPeiBoardSpecificInitPostMem)
#define _PCD_GET_MODE_SIZE_PcdFuncPeiBoardSpecificInitPostMem  LibPcdGetSize(_PCD_TOKEN_PcdFuncPeiBoardSpecificInitPostMem)
#define _PCD_SET_MODE_32_PcdFuncPeiBoardSpecificInitPostMem(Value)  LibPcdSet32(_PCD_TOKEN_PcdFuncPeiBoardSpecificInitPostMem, (Value))
#define _PCD_SET_MODE_32_S_PcdFuncPeiBoardSpecificInitPostMem(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFuncPeiBoardSpecificInitPostMem, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioNo  133U
#define _PCD_GET_MODE_32_PcdPchPCIeSlot1PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot1PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPchPCIeSlot1PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchPCIeSlot1PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioPolarity  134U
#define _PCD_GET_MODE_BOOL_PcdPchPCIeSlot1PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot1PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchPCIeSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchPCIeSlot1PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchPCIeSlot1PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot1RstGpioNo  135U
#define _PCD_GET_MODE_32_PcdPchPCIeSlot1RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot1RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioNo)
#define _PCD_SET_MODE_32_PcdPchPCIeSlot1RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchPCIeSlot1RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot1RstGpioPolarity  136U
#define _PCD_GET_MODE_BOOL_PcdPchPCIeSlot1RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot1RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchPCIeSlot1RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchPCIeSlot1RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchPCIeSlot1RstGpioPolarity, (Value))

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

#define _PCD_TOKEN_PcdPcieSlot1WakeGpioPin  184U
#define _PCD_GET_MODE_32_PcdPcieSlot1WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot1WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPcieSlot1WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot1WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot1WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot1WakeGpioPin, (Value))

#define _PCD_TOKEN_PcdPcieSlot1RootPort  183U
#define _PCD_GET_MODE_8_PcdPcieSlot1RootPort  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot1RootPort)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot1RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot1RootPort)
#define _PCD_SET_MODE_8_PcdPcieSlot1RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot1RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot1RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot1RootPort, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioNo  137U
#define _PCD_GET_MODE_32_PcdPchPCIeSlot2PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot2PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPchPCIeSlot2PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchPCIeSlot2PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioPolarity  138U
#define _PCD_GET_MODE_BOOL_PcdPchPCIeSlot2PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot2PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchPCIeSlot2PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchPCIeSlot2PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchPCIeSlot2PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot2RstGpioNo  139U
#define _PCD_GET_MODE_32_PcdPchPCIeSlot2RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot2RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioNo)
#define _PCD_SET_MODE_32_PcdPchPCIeSlot2RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchPCIeSlot2RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPchPCIeSlot2RstGpioPolarity  140U
#define _PCD_GET_MODE_BOOL_PcdPchPCIeSlot2RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchPCIeSlot2RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchPCIeSlot2RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchPCIeSlot2RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchPCIeSlot2RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPcieSlot2WakeGpioPin  186U
#define _PCD_GET_MODE_32_PcdPcieSlot2WakeGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPcieSlot2WakeGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot2WakeGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot2WakeGpioPin)
#define _PCD_SET_MODE_32_PcdPcieSlot2WakeGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPcieSlot2WakeGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPcieSlot2WakeGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPcieSlot2WakeGpioPin, (Value))

#define _PCD_TOKEN_PcdPcieSlot2RootPort  185U
#define _PCD_GET_MODE_8_PcdPcieSlot2RootPort  LibPcdGet8(_PCD_TOKEN_PcdPcieSlot2RootPort)
#define _PCD_GET_MODE_SIZE_PcdPcieSlot2RootPort  LibPcdGetSize(_PCD_TOKEN_PcdPcieSlot2RootPort)
#define _PCD_SET_MODE_8_PcdPcieSlot2RootPort(Value)  LibPcdSet8(_PCD_TOKEN_PcdPcieSlot2RootPort, (Value))
#define _PCD_SET_MODE_8_S_PcdPcieSlot2RootPort(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPcieSlot2RootPort, (Value))

#define _PCD_TOKEN_PcdPchSsdPwrEnableGpioNo  155U
#define _PCD_GET_MODE_32_PcdPchSsdPwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchSsdPwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchSsdPwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchSsdPwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPchSsdPwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchSsdPwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchSsdPwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchSsdPwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPchSsdPwrEnableGpioPolarity  156U
#define _PCD_GET_MODE_BOOL_PcdPchSsdPwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchSsdPwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchSsdPwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchSsdPwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchSsdPwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchSsdPwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchSsdPwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchSsdPwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchSsdRstGpioNo  157U
#define _PCD_GET_MODE_32_PcdPchSsdRstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchSsdRstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchSsdRstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchSsdRstGpioNo)
#define _PCD_SET_MODE_32_PcdPchSsdRstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchSsdRstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchSsdRstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchSsdRstGpioNo, (Value))

#define _PCD_TOKEN_PcdPchSsdRstGpioPolarity  158U
#define _PCD_GET_MODE_BOOL_PcdPchSsdRstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchSsdRstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchSsdRstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchSsdRstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchSsdRstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchSsdRstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchSsdRstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchSsdRstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchSsd2PwrEnableGpioNo  151U
#define _PCD_GET_MODE_32_PcdPchSsd2PwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchSsd2PwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPchSsd2PwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchSsd2PwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPchSsd2PwrEnableGpioPolarity  152U
#define _PCD_GET_MODE_BOOL_PcdPchSsd2PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchSsd2PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchSsd2PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchSsd2PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchSsd2PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchSsd2RstGpioNo  153U
#define _PCD_GET_MODE_32_PcdPchSsd2RstGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchSsd2RstGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchSsd2RstGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchSsd2RstGpioNo)
#define _PCD_SET_MODE_32_PcdPchSsd2RstGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchSsd2RstGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchSsd2RstGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchSsd2RstGpioNo, (Value))

#define _PCD_TOKEN_PcdPchSsd2RstGpioPolarity  154U
#define _PCD_GET_MODE_BOOL_PcdPchSsd2RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchSsd2RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchSsd2RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchSsd2RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchSsd2RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchSsd2RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchSsd2RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchSsd2RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdPchSataPortPwrEnableGpioNo  141U
#define _PCD_GET_MODE_32_PcdPchSataPortPwrEnableGpioNo  LibPcdGet32(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioNo)
#define _PCD_GET_MODE_SIZE_PcdPchSataPortPwrEnableGpioNo  LibPcdGetSize(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioNo)
#define _PCD_SET_MODE_32_PcdPchSataPortPwrEnableGpioNo(Value)  LibPcdSet32(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioNo, (Value))
#define _PCD_SET_MODE_32_S_PcdPchSataPortPwrEnableGpioNo(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioNo, (Value))

#define _PCD_TOKEN_PcdPchSataPortPwrEnableGpioPolarity  142U
#define _PCD_GET_MODE_BOOL_PcdPchSataPortPwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdPchSataPortPwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdPchSataPortPwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPchSataPortPwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPchSataPortPwrEnableGpioPolarity, (Value))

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

#define _PCD_TOKEN_PcdWlanWakeGpio  283U
#define _PCD_GET_MODE_32_PcdWlanWakeGpio  LibPcdGet32(_PCD_TOKEN_PcdWlanWakeGpio)
#define _PCD_GET_MODE_SIZE_PcdWlanWakeGpio  LibPcdGetSize(_PCD_TOKEN_PcdWlanWakeGpio)
#define _PCD_SET_MODE_32_PcdWlanWakeGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWlanWakeGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWlanWakeGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWlanWakeGpio, (Value))

#define _PCD_TOKEN_PcdWlanRootPortNumber  282U
#define _PCD_GET_MODE_8_PcdWlanRootPortNumber  LibPcdGet8(_PCD_TOKEN_PcdWlanRootPortNumber)
#define _PCD_GET_MODE_SIZE_PcdWlanRootPortNumber  LibPcdGetSize(_PCD_TOKEN_PcdWlanRootPortNumber)
#define _PCD_SET_MODE_8_PcdWlanRootPortNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdWlanRootPortNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdWlanRootPortNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWlanRootPortNumber, (Value))

#define _PCD_TOKEN_PcdCnviEnGpio  42U
#define _PCD_GET_MODE_32_PcdCnviEnGpio  LibPcdGet32(_PCD_TOKEN_PcdCnviEnGpio)
#define _PCD_GET_MODE_SIZE_PcdCnviEnGpio  LibPcdGetSize(_PCD_TOKEN_PcdCnviEnGpio)
#define _PCD_SET_MODE_32_PcdCnviEnGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdCnviEnGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdCnviEnGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdCnviEnGpio, (Value))

#define _PCD_TOKEN_PcdCnviEnGpioPolarity  43U
#define _PCD_GET_MODE_BOOL_PcdCnviEnGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdCnviEnGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdCnviEnGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdCnviEnGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdCnviEnGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdCnviEnGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdCnviEnGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdCnviEnGpioPolarity, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableCnvd  21U
#define _PCD_GET_MODE_32_PcdBoardGpioTableCnvd  LibPcdGet32(_PCD_TOKEN_PcdBoardGpioTableCnvd)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableCnvd  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableCnvd)
#define _PCD_SET_MODE_32_PcdBoardGpioTableCnvd(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardGpioTableCnvd, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardGpioTableCnvd(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardGpioTableCnvd, (Value))

#define _PCD_TOKEN_PcdBoardGpioTableCnvdSize  22U
#define _PCD_GET_MODE_16_PcdBoardGpioTableCnvdSize  LibPcdGet16(_PCD_TOKEN_PcdBoardGpioTableCnvdSize)
#define _PCD_GET_MODE_SIZE_PcdBoardGpioTableCnvdSize  LibPcdGetSize(_PCD_TOKEN_PcdBoardGpioTableCnvdSize)
#define _PCD_SET_MODE_16_PcdBoardGpioTableCnvdSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardGpioTableCnvdSize, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardGpioTableCnvdSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardGpioTableCnvdSize, (Value))

#define _PCD_TOKEN_PcdFoxLanEnableGpio  76U
#define _PCD_GET_MODE_32_PcdFoxLanEnableGpio  LibPcdGet32(_PCD_TOKEN_PcdFoxLanEnableGpio)
#define _PCD_GET_MODE_SIZE_PcdFoxLanEnableGpio  LibPcdGetSize(_PCD_TOKEN_PcdFoxLanEnableGpio)
#define _PCD_SET_MODE_32_PcdFoxLanEnableGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdFoxLanEnableGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdFoxLanEnableGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFoxLanEnableGpio, (Value))

#define _PCD_TOKEN_PcdFoxLanWakeGpio  77U
#define _PCD_GET_MODE_32_PcdFoxLanWakeGpio  LibPcdGet32(_PCD_TOKEN_PcdFoxLanWakeGpio)
#define _PCD_GET_MODE_SIZE_PcdFoxLanWakeGpio  LibPcdGetSize(_PCD_TOKEN_PcdFoxLanWakeGpio)
#define _PCD_SET_MODE_32_PcdFoxLanWakeGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdFoxLanWakeGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdFoxLanWakeGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFoxLanWakeGpio, (Value))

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

#define _PCD_TOKEN_PcdTouchpanelPwrEnableGpio  250U
#define _PCD_GET_MODE_32_PcdTouchpanelPwrEnableGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanelPwrEnableGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelPwrEnableGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelPwrEnableGpio)
#define _PCD_SET_MODE_32_PcdTouchpanelPwrEnableGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanelPwrEnableGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanelPwrEnableGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanelPwrEnableGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanelRstGpio  252U
#define _PCD_GET_MODE_32_PcdTouchpanelRstGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanelRstGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelRstGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelRstGpio)
#define _PCD_SET_MODE_32_PcdTouchpanelRstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanelRstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanelRstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanelRstGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanelPwrEnableGpioPolarity  251U
#define _PCD_GET_MODE_BOOL_PcdTouchpanelPwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanelPwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelPwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelPwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanelPwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanelPwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanelPwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanelPwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpanelRstGpioPolarity  253U
#define _PCD_GET_MODE_BOOL_PcdTouchpanelRstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanelRstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelRstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelRstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanelRstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanelRstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanelRstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanelRstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpadIrqGpioPolarity  241U
#define _PCD_GET_MODE_BOOL_PcdTouchpadIrqGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpadIrqGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpadIrqGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpadIrqGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpadIrqGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpadIrqGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpadIrqGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpadIrqGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpanelIrqGpioPolarity  249U
#define _PCD_GET_MODE_BOOL_PcdTouchpanelIrqGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanelIrqGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelIrqGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelIrqGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanelIrqGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanelIrqGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanelIrqGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanelIrqGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpadIrqGpio  240U
#define _PCD_GET_MODE_32_PcdTouchpadIrqGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpadIrqGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpadIrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpadIrqGpio)
#define _PCD_SET_MODE_32_PcdTouchpadIrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpadIrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpadIrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpadIrqGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanelIrqGpio  248U
#define _PCD_GET_MODE_32_PcdTouchpanelIrqGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanelIrqGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanelIrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanelIrqGpio)
#define _PCD_SET_MODE_32_PcdTouchpanelIrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanelIrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanelIrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanelIrqGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanel1PwrEnableGpio  244U
#define _PCD_GET_MODE_32_PcdTouchpanel1PwrEnableGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1PwrEnableGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpio)
#define _PCD_SET_MODE_32_PcdTouchpanel1PwrEnableGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanel1PwrEnableGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanel1RstGpio  246U
#define _PCD_GET_MODE_32_PcdTouchpanel1RstGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanel1RstGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1RstGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1RstGpio)
#define _PCD_SET_MODE_32_PcdTouchpanel1RstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanel1RstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanel1RstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanel1RstGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanel1IrqGpio  242U
#define _PCD_GET_MODE_32_PcdTouchpanel1IrqGpio  LibPcdGet32(_PCD_TOKEN_PcdTouchpanel1IrqGpio)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1IrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1IrqGpio)
#define _PCD_SET_MODE_32_PcdTouchpanel1IrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdTouchpanel1IrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdTouchpanel1IrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTouchpanel1IrqGpio, (Value))

#define _PCD_TOKEN_PcdTouchpanel1PwrEnableGpioPolarity  245U
#define _PCD_GET_MODE_BOOL_PcdTouchpanel1PwrEnableGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1PwrEnableGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanel1PwrEnableGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanel1PwrEnableGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanel1PwrEnableGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpanel1RstGpioPolarity  247U
#define _PCD_GET_MODE_BOOL_PcdTouchpanel1RstGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanel1RstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1RstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1RstGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanel1RstGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanel1RstGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanel1RstGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanel1RstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdTouchpanel1IrqGpioPolarity  243U
#define _PCD_GET_MODE_BOOL_PcdTouchpanel1IrqGpioPolarity  LibPcdGetBool(_PCD_TOKEN_PcdTouchpanel1IrqGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdTouchpanel1IrqGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdTouchpanel1IrqGpioPolarity)
#define _PCD_SET_MODE_BOOL_PcdTouchpanel1IrqGpioPolarity(Value)  LibPcdSetBool(_PCD_TOKEN_PcdTouchpanel1IrqGpioPolarity, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdTouchpanel1IrqGpioPolarity(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdTouchpanel1IrqGpioPolarity, (Value))

#define _PCD_TOKEN_PcdWwanFullCardPowerOffGpio  286U
#define _PCD_GET_MODE_32_PcdWwanFullCardPowerOffGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanFullCardPowerOffGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio)
#define _PCD_SET_MODE_32_PcdWwanFullCardPowerOffGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanFullCardPowerOffGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanFullCardPowerOffGpio, (Value))

#define _PCD_TOKEN_PcdWwanPerstGpio  289U
#define _PCD_GET_MODE_32_PcdWwanPerstGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanPerstGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanPerstGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanPerstGpio)
#define _PCD_SET_MODE_32_PcdWwanPerstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanPerstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanPerstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanPerstGpio, (Value))

#define _PCD_TOKEN_PcdWwanBbrstGpio  284U
#define _PCD_GET_MODE_32_PcdWwanBbrstGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanBbrstGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanBbrstGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanBbrstGpio)
#define _PCD_SET_MODE_32_PcdWwanBbrstGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanBbrstGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanBbrstGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanBbrstGpio, (Value))

#define _PCD_TOKEN_PcdWwanPerstGpioPolarity  290U
#define _PCD_GET_MODE_8_PcdWwanPerstGpioPolarity  LibPcdGet8(_PCD_TOKEN_PcdWwanPerstGpioPolarity)
#define _PCD_GET_MODE_SIZE_PcdWwanPerstGpioPolarity  LibPcdGetSize(_PCD_TOKEN_PcdWwanPerstGpioPolarity)
#define _PCD_SET_MODE_8_PcdWwanPerstGpioPolarity(Value)  LibPcdSet8(_PCD_TOKEN_PcdWwanPerstGpioPolarity, (Value))
#define _PCD_SET_MODE_8_S_PcdWwanPerstGpioPolarity(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWwanPerstGpioPolarity, (Value))

#define _PCD_TOKEN_PcdXhciAcpiTableSignature  293U
#define _PCD_GET_MODE_64_PcdXhciAcpiTableSignature  LibPcdGet64(_PCD_TOKEN_PcdXhciAcpiTableSignature)
#define _PCD_GET_MODE_SIZE_PcdXhciAcpiTableSignature  LibPcdGetSize(_PCD_TOKEN_PcdXhciAcpiTableSignature)
#define _PCD_SET_MODE_64_PcdXhciAcpiTableSignature(Value)  LibPcdSet64(_PCD_TOKEN_PcdXhciAcpiTableSignature, (Value))
#define _PCD_SET_MODE_64_S_PcdXhciAcpiTableSignature(Value)  LibPcdSet64S(_PCD_TOKEN_PcdXhciAcpiTableSignature, (Value))

#define _PCD_TOKEN_PcdPreferredPmProfile  214U
#define _PCD_GET_MODE_8_PcdPreferredPmProfile  LibPcdGet8(_PCD_TOKEN_PcdPreferredPmProfile)
#define _PCD_GET_MODE_SIZE_PcdPreferredPmProfile  LibPcdGetSize(_PCD_TOKEN_PcdPreferredPmProfile)
#define _PCD_SET_MODE_8_PcdPreferredPmProfile(Value)  LibPcdSet8(_PCD_TOKEN_PcdPreferredPmProfile, (Value))
#define _PCD_SET_MODE_8_S_PcdPreferredPmProfile(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPreferredPmProfile, (Value))

#define _PCD_TOKEN_PcdFingerPrintIrqGpio  74U
#define _PCD_GET_MODE_32_PcdFingerPrintIrqGpio  LibPcdGet32(_PCD_TOKEN_PcdFingerPrintIrqGpio)
#define _PCD_GET_MODE_SIZE_PcdFingerPrintIrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdFingerPrintIrqGpio)
#define _PCD_SET_MODE_32_PcdFingerPrintIrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdFingerPrintIrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdFingerPrintIrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFingerPrintIrqGpio, (Value))

#define _PCD_TOKEN_PcdFingerPrintSleepGpio  75U
#define _PCD_GET_MODE_32_PcdFingerPrintSleepGpio  LibPcdGet32(_PCD_TOKEN_PcdFingerPrintSleepGpio)
#define _PCD_GET_MODE_SIZE_PcdFingerPrintSleepGpio  LibPcdGetSize(_PCD_TOKEN_PcdFingerPrintSleepGpio)
#define _PCD_SET_MODE_32_PcdFingerPrintSleepGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdFingerPrintSleepGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdFingerPrintSleepGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFingerPrintSleepGpio, (Value))

#define _PCD_TOKEN_PcdHdaI2sCodecIrqGpio  84U
#define _PCD_GET_MODE_32_PcdHdaI2sCodecIrqGpio  LibPcdGet32(_PCD_TOKEN_PcdHdaI2sCodecIrqGpio)
#define _PCD_GET_MODE_SIZE_PcdHdaI2sCodecIrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdHdaI2sCodecIrqGpio)
#define _PCD_SET_MODE_32_PcdHdaI2sCodecIrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdHdaI2sCodecIrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdHdaI2sCodecIrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdHdaI2sCodecIrqGpio, (Value))

#define _PCD_TOKEN_PcdHdaI2sCodecI2cBusNumber  83U
#define _PCD_GET_MODE_8_PcdHdaI2sCodecI2cBusNumber  LibPcdGet8(_PCD_TOKEN_PcdHdaI2sCodecI2cBusNumber)
#define _PCD_GET_MODE_SIZE_PcdHdaI2sCodecI2cBusNumber  LibPcdGetSize(_PCD_TOKEN_PcdHdaI2sCodecI2cBusNumber)
#define _PCD_SET_MODE_8_PcdHdaI2sCodecI2cBusNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdHdaI2sCodecI2cBusNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdHdaI2sCodecI2cBusNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdHdaI2sCodecI2cBusNumber, (Value))

#define _PCD_TOKEN_PcdWwanModemBaseBandResetGpio  288U
#define _PCD_GET_MODE_32_PcdWwanModemBaseBandResetGpio  LibPcdGet32(_PCD_TOKEN_PcdWwanModemBaseBandResetGpio)
#define _PCD_GET_MODE_SIZE_PcdWwanModemBaseBandResetGpio  LibPcdGetSize(_PCD_TOKEN_PcdWwanModemBaseBandResetGpio)
#define _PCD_SET_MODE_32_PcdWwanModemBaseBandResetGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdWwanModemBaseBandResetGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdWwanModemBaseBandResetGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdWwanModemBaseBandResetGpio, (Value))

#define _PCD_TOKEN_PcdBleUsbPortNumber  19U
#define _PCD_GET_MODE_8_PcdBleUsbPortNumber  LibPcdGet8(_PCD_TOKEN_PcdBleUsbPortNumber)
#define _PCD_GET_MODE_SIZE_PcdBleUsbPortNumber  LibPcdGetSize(_PCD_TOKEN_PcdBleUsbPortNumber)
#define _PCD_SET_MODE_8_PcdBleUsbPortNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdBleUsbPortNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdBleUsbPortNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBleUsbPortNumber, (Value))

#define _PCD_TOKEN_PcdDiscreteBtModule  59U
#define _PCD_GET_MODE_8_PcdDiscreteBtModule  LibPcdGet8(_PCD_TOKEN_PcdDiscreteBtModule)
#define _PCD_GET_MODE_SIZE_PcdDiscreteBtModule  LibPcdGetSize(_PCD_TOKEN_PcdDiscreteBtModule)
#define _PCD_SET_MODE_8_PcdDiscreteBtModule(Value)  LibPcdSet8(_PCD_TOKEN_PcdDiscreteBtModule, (Value))
#define _PCD_SET_MODE_8_S_PcdDiscreteBtModule(Value)  LibPcdSet8S(_PCD_TOKEN_PcdDiscreteBtModule, (Value))

#define _PCD_TOKEN_PcdBtRfKillGpio  40U
#define _PCD_GET_MODE_32_PcdBtRfKillGpio  LibPcdGet32(_PCD_TOKEN_PcdBtRfKillGpio)
#define _PCD_GET_MODE_SIZE_PcdBtRfKillGpio  LibPcdGetSize(_PCD_TOKEN_PcdBtRfKillGpio)
#define _PCD_SET_MODE_32_PcdBtRfKillGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdBtRfKillGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdBtRfKillGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBtRfKillGpio, (Value))

#define _PCD_TOKEN_PcdBtIrqGpio  39U
#define _PCD_GET_MODE_32_PcdBtIrqGpio  LibPcdGet32(_PCD_TOKEN_PcdBtIrqGpio)
#define _PCD_GET_MODE_SIZE_PcdBtIrqGpio  LibPcdGetSize(_PCD_TOKEN_PcdBtIrqGpio)
#define _PCD_SET_MODE_32_PcdBtIrqGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdBtIrqGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdBtIrqGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBtIrqGpio, (Value))

#define _PCD_TOKEN_PcdPssReadSN  217U
#define _PCD_GET_MODE_BOOL_PcdPssReadSN  LibPcdGetBool(_PCD_TOKEN_PcdPssReadSN)
#define _PCD_GET_MODE_SIZE_PcdPssReadSN  LibPcdGetSize(_PCD_TOKEN_PcdPssReadSN)
#define _PCD_SET_MODE_BOOL_PcdPssReadSN(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPssReadSN, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPssReadSN(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPssReadSN, (Value))

#define _PCD_TOKEN_PcdPssI2cBusNumber  215U
#define _PCD_GET_MODE_8_PcdPssI2cBusNumber  LibPcdGet8(_PCD_TOKEN_PcdPssI2cBusNumber)
#define _PCD_GET_MODE_SIZE_PcdPssI2cBusNumber  LibPcdGetSize(_PCD_TOKEN_PcdPssI2cBusNumber)
#define _PCD_SET_MODE_8_PcdPssI2cBusNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdPssI2cBusNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdPssI2cBusNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPssI2cBusNumber, (Value))

#define _PCD_TOKEN_PcdPssI2cSlaveAddress  216U
#define _PCD_GET_MODE_8_PcdPssI2cSlaveAddress  LibPcdGet8(_PCD_TOKEN_PcdPssI2cSlaveAddress)
#define _PCD_GET_MODE_SIZE_PcdPssI2cSlaveAddress  LibPcdGetSize(_PCD_TOKEN_PcdPssI2cSlaveAddress)
#define _PCD_SET_MODE_8_PcdPssI2cSlaveAddress(Value)  LibPcdSet8(_PCD_TOKEN_PcdPssI2cSlaveAddress, (Value))
#define _PCD_SET_MODE_8_S_PcdPssI2cSlaveAddress(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPssI2cSlaveAddress, (Value))

#define _PCD_TOKEN_PcdBoardRtd3TableSignature  33U
#define _PCD_GET_MODE_64_PcdBoardRtd3TableSignature  LibPcdGet64(_PCD_TOKEN_PcdBoardRtd3TableSignature)
#define _PCD_GET_MODE_SIZE_PcdBoardRtd3TableSignature  LibPcdGetSize(_PCD_TOKEN_PcdBoardRtd3TableSignature)
#define _PCD_SET_MODE_64_PcdBoardRtd3TableSignature(Value)  LibPcdSet64(_PCD_TOKEN_PcdBoardRtd3TableSignature, (Value))
#define _PCD_SET_MODE_64_S_PcdBoardRtd3TableSignature(Value)  LibPcdSet64S(_PCD_TOKEN_PcdBoardRtd3TableSignature, (Value))

#define _PCD_TOKEN_PcdEcSmiGpio  73U
#define _PCD_GET_MODE_32_PcdEcSmiGpio  LibPcdGet32(_PCD_TOKEN_PcdEcSmiGpio)
#define _PCD_GET_MODE_SIZE_PcdEcSmiGpio  LibPcdGetSize(_PCD_TOKEN_PcdEcSmiGpio)
#define _PCD_SET_MODE_32_PcdEcSmiGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdEcSmiGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdEcSmiGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdEcSmiGpio, (Value))

#define _PCD_TOKEN_PcdEcLowPowerExitGpio  69U
#define _PCD_GET_MODE_32_PcdEcLowPowerExitGpio  LibPcdGet32(_PCD_TOKEN_PcdEcLowPowerExitGpio)
#define _PCD_GET_MODE_SIZE_PcdEcLowPowerExitGpio  LibPcdGetSize(_PCD_TOKEN_PcdEcLowPowerExitGpio)
#define _PCD_SET_MODE_32_PcdEcLowPowerExitGpio(Value)  LibPcdSet32(_PCD_TOKEN_PcdEcLowPowerExitGpio, (Value))
#define _PCD_SET_MODE_32_S_PcdEcLowPowerExitGpio(Value)  LibPcdSet32S(_PCD_TOKEN_PcdEcLowPowerExitGpio, (Value))

#define _PCD_TOKEN_PcdSpdAddressOverride  236U
#define _PCD_GET_MODE_BOOL_PcdSpdAddressOverride  LibPcdGetBool(_PCD_TOKEN_PcdSpdAddressOverride)
#define _PCD_GET_MODE_SIZE_PcdSpdAddressOverride  LibPcdGetSize(_PCD_TOKEN_PcdSpdAddressOverride)
#define _PCD_SET_MODE_BOOL_PcdSpdAddressOverride(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSpdAddressOverride, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSpdAddressOverride(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSpdAddressOverride, (Value))

#define _PCD_TOKEN_PcdUsbTypeCEcLess  265U
#define _PCD_GET_MODE_8_PcdUsbTypeCEcLess  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCEcLess)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCEcLess  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCEcLess)
#define _PCD_SET_MODE_8_PcdUsbTypeCEcLess(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCEcLess, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCEcLess(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCEcLess, (Value))

#define _PCD_TOKEN_PcdTypeCPortsSupported  254U
#define _PCD_GET_MODE_8_PcdTypeCPortsSupported  LibPcdGet8(_PCD_TOKEN_PcdTypeCPortsSupported)
#define _PCD_GET_MODE_SIZE_PcdTypeCPortsSupported  LibPcdGetSize(_PCD_TOKEN_PcdTypeCPortsSupported)
#define _PCD_SET_MODE_8_PcdTypeCPortsSupported(Value)  LibPcdSet8(_PCD_TOKEN_PcdTypeCPortsSupported, (Value))
#define _PCD_SET_MODE_8_S_PcdTypeCPortsSupported(Value)  LibPcdSet8S(_PCD_TOKEN_PcdTypeCPortsSupported, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort1  266U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort1  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort1)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort1  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort1)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort1(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort1, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort1(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort1, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort1Pch  267U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort1Pch  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort1Pch)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort1Pch  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort1Pch)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort1Pch(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort1Pch, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort1Pch(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort1Pch, (Value))

#define _PCD_TOKEN_PcdUsbCPort1Properties  258U
#define _PCD_GET_MODE_8_PcdUsbCPort1Properties  LibPcdGet8(_PCD_TOKEN_PcdUsbCPort1Properties)
#define _PCD_GET_MODE_SIZE_PcdUsbCPort1Properties  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPort1Properties)
#define _PCD_SET_MODE_8_PcdUsbCPort1Properties(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbCPort1Properties, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbCPort1Properties(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbCPort1Properties, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort2  268U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort2  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort2)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort2  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort2)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort2(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort2, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort2(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort2, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort2Pch  269U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort2Pch  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort2Pch)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort2Pch  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort2Pch)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort2Pch(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort2Pch, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort2Pch(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort2Pch, (Value))

#define _PCD_TOKEN_PcdUsbCPort2Properties  259U
#define _PCD_GET_MODE_8_PcdUsbCPort2Properties  LibPcdGet8(_PCD_TOKEN_PcdUsbCPort2Properties)
#define _PCD_GET_MODE_SIZE_PcdUsbCPort2Properties  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPort2Properties)
#define _PCD_SET_MODE_8_PcdUsbCPort2Properties(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbCPort2Properties, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbCPort2Properties(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbCPort2Properties, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort3  270U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort3  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort3)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort3  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort3)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort3(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort3, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort3(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort3, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort3Pch  271U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort3Pch  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort3Pch)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort3Pch  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort3Pch)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort3Pch(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort3Pch, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort3Pch(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort3Pch, (Value))

#define _PCD_TOKEN_PcdUsbCPort3Properties  260U
#define _PCD_GET_MODE_8_PcdUsbCPort3Properties  LibPcdGet8(_PCD_TOKEN_PcdUsbCPort3Properties)
#define _PCD_GET_MODE_SIZE_PcdUsbCPort3Properties  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPort3Properties)
#define _PCD_SET_MODE_8_PcdUsbCPort3Properties(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbCPort3Properties, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbCPort3Properties(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbCPort3Properties, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort4  272U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort4  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort4)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort4  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort4)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort4(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort4, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort4(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort4, (Value))

#define _PCD_TOKEN_PcdUsbTypeCPort4Pch  273U
#define _PCD_GET_MODE_8_PcdUsbTypeCPort4Pch  LibPcdGet8(_PCD_TOKEN_PcdUsbTypeCPort4Pch)
#define _PCD_GET_MODE_SIZE_PcdUsbTypeCPort4Pch  LibPcdGetSize(_PCD_TOKEN_PcdUsbTypeCPort4Pch)
#define _PCD_SET_MODE_8_PcdUsbTypeCPort4Pch(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbTypeCPort4Pch, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbTypeCPort4Pch(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbTypeCPort4Pch, (Value))

#define _PCD_TOKEN_PcdUsbCPort4Properties  261U
#define _PCD_GET_MODE_8_PcdUsbCPort4Properties  LibPcdGet8(_PCD_TOKEN_PcdUsbCPort4Properties)
#define _PCD_GET_MODE_SIZE_PcdUsbCPort4Properties  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPort4Properties)
#define _PCD_SET_MODE_8_PcdUsbCPort4Properties(Value)  LibPcdSet8(_PCD_TOKEN_PcdUsbCPort4Properties, (Value))
#define _PCD_SET_MODE_8_S_PcdUsbCPort4Properties(Value)  LibPcdSet8S(_PCD_TOKEN_PcdUsbCPort4Properties, (Value))

#define _PCD_TOKEN_PcdUsbCPsonOverrideN  262U
#define _PCD_GET_MODE_32_PcdUsbCPsonOverrideN  LibPcdGet32(_PCD_TOKEN_PcdUsbCPsonOverrideN)
#define _PCD_GET_MODE_SIZE_PcdUsbCPsonOverrideN  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPsonOverrideN)
#define _PCD_SET_MODE_32_PcdUsbCPsonOverrideN(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsbCPsonOverrideN, (Value))
#define _PCD_SET_MODE_32_S_PcdUsbCPsonOverrideN(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsbCPsonOverrideN, (Value))

#define _PCD_TOKEN_PcdUsbCPsonS0ixEntryReq  264U
#define _PCD_GET_MODE_32_PcdUsbCPsonS0ixEntryReq  LibPcdGet32(_PCD_TOKEN_PcdUsbCPsonS0ixEntryReq)
#define _PCD_GET_MODE_SIZE_PcdUsbCPsonS0ixEntryReq  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPsonS0ixEntryReq)
#define _PCD_SET_MODE_32_PcdUsbCPsonS0ixEntryReq(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsbCPsonS0ixEntryReq, (Value))
#define _PCD_SET_MODE_32_S_PcdUsbCPsonS0ixEntryReq(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsbCPsonS0ixEntryReq, (Value))

#define _PCD_TOKEN_PcdUsbCPsonS0ixEntryAck  263U
#define _PCD_GET_MODE_32_PcdUsbCPsonS0ixEntryAck  LibPcdGet32(_PCD_TOKEN_PcdUsbCPsonS0ixEntryAck)
#define _PCD_GET_MODE_SIZE_PcdUsbCPsonS0ixEntryAck  LibPcdGetSize(_PCD_TOKEN_PcdUsbCPsonS0ixEntryAck)
#define _PCD_SET_MODE_32_PcdUsbCPsonS0ixEntryAck(Value)  LibPcdSet32(_PCD_TOKEN_PcdUsbCPsonS0ixEntryAck, (Value))
#define _PCD_SET_MODE_32_S_PcdUsbCPsonS0ixEntryAck(Value)  LibPcdSet32S(_PCD_TOKEN_PcdUsbCPsonS0ixEntryAck, (Value))

#define _PCD_TOKEN_PcdDetectPs2KbOnCmdAck  58U
#define _PCD_GET_MODE_BOOL_PcdDetectPs2KbOnCmdAck  LibPcdGetBool(_PCD_TOKEN_PcdDetectPs2KbOnCmdAck)
#define _PCD_GET_MODE_SIZE_PcdDetectPs2KbOnCmdAck  LibPcdGetSize(_PCD_TOKEN_PcdDetectPs2KbOnCmdAck)
#define _PCD_SET_MODE_BOOL_PcdDetectPs2KbOnCmdAck(Value)  LibPcdSetBool(_PCD_TOKEN_PcdDetectPs2KbOnCmdAck, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdDetectPs2KbOnCmdAck(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdDetectPs2KbOnCmdAck, (Value))

#define _PCD_TOKEN_PcdBatteryPresent  16U
#define _PCD_GET_MODE_8_PcdBatteryPresent  LibPcdGet8(_PCD_TOKEN_PcdBatteryPresent)
#define _PCD_GET_MODE_SIZE_PcdBatteryPresent  LibPcdGetSize(_PCD_TOKEN_PcdBatteryPresent)
#define _PCD_SET_MODE_8_PcdBatteryPresent(Value)  LibPcdSet8(_PCD_TOKEN_PcdBatteryPresent, (Value))
#define _PCD_SET_MODE_8_S_PcdBatteryPresent(Value)  LibPcdSet8S(_PCD_TOKEN_PcdBatteryPresent, (Value))

#define _PCD_TOKEN_PcdRealBattery1Control  218U
#define _PCD_GET_MODE_8_PcdRealBattery1Control  LibPcdGet8(_PCD_TOKEN_PcdRealBattery1Control)
#define _PCD_GET_MODE_SIZE_PcdRealBattery1Control  LibPcdGetSize(_PCD_TOKEN_PcdRealBattery1Control)
#define _PCD_SET_MODE_8_PcdRealBattery1Control(Value)  LibPcdSet8(_PCD_TOKEN_PcdRealBattery1Control, (Value))
#define _PCD_SET_MODE_8_S_PcdRealBattery1Control(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRealBattery1Control, (Value))

#define _PCD_TOKEN_PcdRealBattery2Control  219U
#define _PCD_GET_MODE_8_PcdRealBattery2Control  LibPcdGet8(_PCD_TOKEN_PcdRealBattery2Control)
#define _PCD_GET_MODE_SIZE_PcdRealBattery2Control  LibPcdGetSize(_PCD_TOKEN_PcdRealBattery2Control)
#define _PCD_SET_MODE_8_PcdRealBattery2Control(Value)  LibPcdSet8(_PCD_TOKEN_PcdRealBattery2Control, (Value))
#define _PCD_SET_MODE_8_S_PcdRealBattery2Control(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRealBattery2Control, (Value))

#define _PCD_TOKEN_PcdMipiCamSensor  92U
#define _PCD_GET_MODE_BOOL_PcdMipiCamSensor  LibPcdGetBool(_PCD_TOKEN_PcdMipiCamSensor)
#define _PCD_GET_MODE_SIZE_PcdMipiCamSensor  LibPcdGetSize(_PCD_TOKEN_PcdMipiCamSensor)
#define _PCD_SET_MODE_BOOL_PcdMipiCamSensor(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMipiCamSensor, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMipiCamSensor(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMipiCamSensor, (Value))

#define _PCD_TOKEN_PcdH8S2113SIO  82U
#define _PCD_GET_MODE_BOOL_PcdH8S2113SIO  LibPcdGetBool(_PCD_TOKEN_PcdH8S2113SIO)
#define _PCD_GET_MODE_SIZE_PcdH8S2113SIO  LibPcdGetSize(_PCD_TOKEN_PcdH8S2113SIO)
#define _PCD_SET_MODE_BOOL_PcdH8S2113SIO(Value)  LibPcdSetBool(_PCD_TOKEN_PcdH8S2113SIO, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdH8S2113SIO(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdH8S2113SIO, (Value))

#define _PCD_TOKEN_PcdNCT6776FCOM  127U
#define _PCD_GET_MODE_BOOL_PcdNCT6776FCOM  LibPcdGetBool(_PCD_TOKEN_PcdNCT6776FCOM)
#define _PCD_GET_MODE_SIZE_PcdNCT6776FCOM  LibPcdGetSize(_PCD_TOKEN_PcdNCT6776FCOM)
#define _PCD_SET_MODE_BOOL_PcdNCT6776FCOM(Value)  LibPcdSetBool(_PCD_TOKEN_PcdNCT6776FCOM, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdNCT6776FCOM(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdNCT6776FCOM, (Value))

#define _PCD_TOKEN_PcdNCT6776FSIO  129U
#define _PCD_GET_MODE_BOOL_PcdNCT6776FSIO  LibPcdGetBool(_PCD_TOKEN_PcdNCT6776FSIO)
#define _PCD_GET_MODE_SIZE_PcdNCT6776FSIO  LibPcdGetSize(_PCD_TOKEN_PcdNCT6776FSIO)
#define _PCD_SET_MODE_BOOL_PcdNCT6776FSIO(Value)  LibPcdSetBool(_PCD_TOKEN_PcdNCT6776FSIO, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdNCT6776FSIO(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdNCT6776FSIO, (Value))

#define _PCD_TOKEN_PcdNCT6776FHWMON  128U
#define _PCD_GET_MODE_BOOL_PcdNCT6776FHWMON  LibPcdGetBool(_PCD_TOKEN_PcdNCT6776FHWMON)
#define _PCD_GET_MODE_SIZE_PcdNCT6776FHWMON  LibPcdGetSize(_PCD_TOKEN_PcdNCT6776FHWMON)
#define _PCD_SET_MODE_BOOL_PcdNCT6776FHWMON(Value)  LibPcdSetBool(_PCD_TOKEN_PcdNCT6776FHWMON, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdNCT6776FHWMON(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdNCT6776FHWMON, (Value))

#define _PCD_TOKEN_PcdZPoddConfig  294U
#define _PCD_GET_MODE_8_PcdZPoddConfig  LibPcdGet8(_PCD_TOKEN_PcdZPoddConfig)
#define _PCD_GET_MODE_SIZE_PcdZPoddConfig  LibPcdGetSize(_PCD_TOKEN_PcdZPoddConfig)
#define _PCD_SET_MODE_8_PcdZPoddConfig(Value)  LibPcdSet8(_PCD_TOKEN_PcdZPoddConfig, (Value))
#define _PCD_SET_MODE_8_S_PcdZPoddConfig(Value)  LibPcdSet8S(_PCD_TOKEN_PcdZPoddConfig, (Value))

#define _PCD_TOKEN_PcdSmcRuntimeSciPin  235U
#define _PCD_GET_MODE_32_PcdSmcRuntimeSciPin  LibPcdGet32(_PCD_TOKEN_PcdSmcRuntimeSciPin)
#define _PCD_GET_MODE_SIZE_PcdSmcRuntimeSciPin  LibPcdGetSize(_PCD_TOKEN_PcdSmcRuntimeSciPin)
#define _PCD_SET_MODE_32_PcdSmcRuntimeSciPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdSmcRuntimeSciPin, (Value))
#define _PCD_SET_MODE_32_S_PcdSmcRuntimeSciPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdSmcRuntimeSciPin, (Value))

#define _PCD_TOKEN_PcdConvertableDockSupport  47U
#define _PCD_GET_MODE_BOOL_PcdConvertableDockSupport  LibPcdGetBool(_PCD_TOKEN_PcdConvertableDockSupport)
#define _PCD_GET_MODE_SIZE_PcdConvertableDockSupport  LibPcdGetSize(_PCD_TOKEN_PcdConvertableDockSupport)
#define _PCD_SET_MODE_BOOL_PcdConvertableDockSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdConvertableDockSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdConvertableDockSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdConvertableDockSupport, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF3Support  63U
#define _PCD_GET_MODE_8_PcdEcHotKeyF3Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF3Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF3Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF3Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF3Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF3Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF3Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF3Support, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF4Support  64U
#define _PCD_GET_MODE_8_PcdEcHotKeyF4Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF4Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF4Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF4Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF4Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF4Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF4Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF4Support, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF5Support  65U
#define _PCD_GET_MODE_8_PcdEcHotKeyF5Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF5Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF5Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF5Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF5Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF5Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF5Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF5Support, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF6Support  66U
#define _PCD_GET_MODE_8_PcdEcHotKeyF6Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF6Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF6Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF6Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF6Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF6Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF6Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF6Support, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF7Support  67U
#define _PCD_GET_MODE_8_PcdEcHotKeyF7Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF7Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF7Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF7Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF7Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF7Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF7Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF7Support, (Value))

#define _PCD_TOKEN_PcdEcHotKeyF8Support  68U
#define _PCD_GET_MODE_8_PcdEcHotKeyF8Support  LibPcdGet8(_PCD_TOKEN_PcdEcHotKeyF8Support)
#define _PCD_GET_MODE_SIZE_PcdEcHotKeyF8Support  LibPcdGetSize(_PCD_TOKEN_PcdEcHotKeyF8Support)
#define _PCD_SET_MODE_8_PcdEcHotKeyF8Support(Value)  LibPcdSet8(_PCD_TOKEN_PcdEcHotKeyF8Support, (Value))
#define _PCD_SET_MODE_8_S_PcdEcHotKeyF8Support(Value)  LibPcdSet8S(_PCD_TOKEN_PcdEcHotKeyF8Support, (Value))

#define _PCD_TOKEN_PcdVirtualButtonVolumeUpSupport  278U
#define _PCD_GET_MODE_BOOL_PcdVirtualButtonVolumeUpSupport  LibPcdGetBool(_PCD_TOKEN_PcdVirtualButtonVolumeUpSupport)
#define _PCD_GET_MODE_SIZE_PcdVirtualButtonVolumeUpSupport  LibPcdGetSize(_PCD_TOKEN_PcdVirtualButtonVolumeUpSupport)
#define _PCD_SET_MODE_BOOL_PcdVirtualButtonVolumeUpSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdVirtualButtonVolumeUpSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdVirtualButtonVolumeUpSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdVirtualButtonVolumeUpSupport, (Value))

#define _PCD_TOKEN_PcdVirtualButtonVolumeDownSupport  277U
#define _PCD_GET_MODE_BOOL_PcdVirtualButtonVolumeDownSupport  LibPcdGetBool(_PCD_TOKEN_PcdVirtualButtonVolumeDownSupport)
#define _PCD_GET_MODE_SIZE_PcdVirtualButtonVolumeDownSupport  LibPcdGetSize(_PCD_TOKEN_PcdVirtualButtonVolumeDownSupport)
#define _PCD_SET_MODE_BOOL_PcdVirtualButtonVolumeDownSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdVirtualButtonVolumeDownSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdVirtualButtonVolumeDownSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdVirtualButtonVolumeDownSupport, (Value))

#define _PCD_TOKEN_PcdVirtualButtonHomeButtonSupport  275U
#define _PCD_GET_MODE_BOOL_PcdVirtualButtonHomeButtonSupport  LibPcdGetBool(_PCD_TOKEN_PcdVirtualButtonHomeButtonSupport)
#define _PCD_GET_MODE_SIZE_PcdVirtualButtonHomeButtonSupport  LibPcdGetSize(_PCD_TOKEN_PcdVirtualButtonHomeButtonSupport)
#define _PCD_SET_MODE_BOOL_PcdVirtualButtonHomeButtonSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdVirtualButtonHomeButtonSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdVirtualButtonHomeButtonSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdVirtualButtonHomeButtonSupport, (Value))

#define _PCD_TOKEN_PcdVirtualButtonRotationLockSupport  276U
#define _PCD_GET_MODE_BOOL_PcdVirtualButtonRotationLockSupport  LibPcdGetBool(_PCD_TOKEN_PcdVirtualButtonRotationLockSupport)
#define _PCD_GET_MODE_SIZE_PcdVirtualButtonRotationLockSupport  LibPcdGetSize(_PCD_TOKEN_PcdVirtualButtonRotationLockSupport)
#define _PCD_SET_MODE_BOOL_PcdVirtualButtonRotationLockSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdVirtualButtonRotationLockSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdVirtualButtonRotationLockSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdVirtualButtonRotationLockSupport, (Value))

#define _PCD_TOKEN_PcdSlateModeSwitchSupport  233U
#define _PCD_GET_MODE_BOOL_PcdSlateModeSwitchSupport  LibPcdGetBool(_PCD_TOKEN_PcdSlateModeSwitchSupport)
#define _PCD_GET_MODE_SIZE_PcdSlateModeSwitchSupport  LibPcdGetSize(_PCD_TOKEN_PcdSlateModeSwitchSupport)
#define _PCD_SET_MODE_BOOL_PcdSlateModeSwitchSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSlateModeSwitchSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSlateModeSwitchSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSlateModeSwitchSupport, (Value))

#define _PCD_TOKEN_PcdVirtualGpioButtonSupport  279U
#define _PCD_GET_MODE_BOOL_PcdVirtualGpioButtonSupport  LibPcdGetBool(_PCD_TOKEN_PcdVirtualGpioButtonSupport)
#define _PCD_GET_MODE_SIZE_PcdVirtualGpioButtonSupport  LibPcdGetSize(_PCD_TOKEN_PcdVirtualGpioButtonSupport)
#define _PCD_SET_MODE_BOOL_PcdVirtualGpioButtonSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdVirtualGpioButtonSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdVirtualGpioButtonSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdVirtualGpioButtonSupport, (Value))

#define _PCD_TOKEN_PcdAcDcAutoSwitchSupport  13U
#define _PCD_GET_MODE_BOOL_PcdAcDcAutoSwitchSupport  LibPcdGetBool(_PCD_TOKEN_PcdAcDcAutoSwitchSupport)
#define _PCD_GET_MODE_SIZE_PcdAcDcAutoSwitchSupport  LibPcdGetSize(_PCD_TOKEN_PcdAcDcAutoSwitchSupport)
#define _PCD_SET_MODE_BOOL_PcdAcDcAutoSwitchSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdAcDcAutoSwitchSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAcDcAutoSwitchSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdAcDcAutoSwitchSupport, (Value))

#define _PCD_TOKEN_PcdPmPowerButtonGpioPin  213U
#define _PCD_GET_MODE_32_PcdPmPowerButtonGpioPin  LibPcdGet32(_PCD_TOKEN_PcdPmPowerButtonGpioPin)
#define _PCD_GET_MODE_SIZE_PcdPmPowerButtonGpioPin  LibPcdGetSize(_PCD_TOKEN_PcdPmPowerButtonGpioPin)
#define _PCD_SET_MODE_32_PcdPmPowerButtonGpioPin(Value)  LibPcdSet32(_PCD_TOKEN_PcdPmPowerButtonGpioPin, (Value))
#define _PCD_SET_MODE_32_S_PcdPmPowerButtonGpioPin(Value)  LibPcdSet32S(_PCD_TOKEN_PcdPmPowerButtonGpioPin, (Value))

#define _PCD_TOKEN_PcdAcpiEnableAllButtonSupport  14U
#define _PCD_GET_MODE_BOOL_PcdAcpiEnableAllButtonSupport  LibPcdGetBool(_PCD_TOKEN_PcdAcpiEnableAllButtonSupport)
#define _PCD_GET_MODE_SIZE_PcdAcpiEnableAllButtonSupport  LibPcdGetSize(_PCD_TOKEN_PcdAcpiEnableAllButtonSupport)
#define _PCD_SET_MODE_BOOL_PcdAcpiEnableAllButtonSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdAcpiEnableAllButtonSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAcpiEnableAllButtonSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdAcpiEnableAllButtonSupport, (Value))

#define _PCD_TOKEN_PcdAcpiHidDriverButtonSupport  15U
#define _PCD_GET_MODE_BOOL_PcdAcpiHidDriverButtonSupport  LibPcdGetBool(_PCD_TOKEN_PcdAcpiHidDriverButtonSupport)
#define _PCD_GET_MODE_SIZE_PcdAcpiHidDriverButtonSupport  LibPcdGetSize(_PCD_TOKEN_PcdAcpiHidDriverButtonSupport)
#define _PCD_SET_MODE_BOOL_PcdAcpiHidDriverButtonSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdAcpiHidDriverButtonSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAcpiHidDriverButtonSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdAcpiHidDriverButtonSupport, (Value))

#define _PCD_TOKEN_PcdBoardUcmcGpio1  35U
#define _PCD_GET_MODE_32_PcdBoardUcmcGpio1  LibPcdGet32(_PCD_TOKEN_PcdBoardUcmcGpio1)
#define _PCD_GET_MODE_SIZE_PcdBoardUcmcGpio1  LibPcdGetSize(_PCD_TOKEN_PcdBoardUcmcGpio1)
#define _PCD_SET_MODE_32_PcdBoardUcmcGpio1(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardUcmcGpio1, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardUcmcGpio1(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardUcmcGpio1, (Value))

#define _PCD_TOKEN_PcdBoardUcmcGpio2  36U
#define _PCD_GET_MODE_32_PcdBoardUcmcGpio2  LibPcdGet32(_PCD_TOKEN_PcdBoardUcmcGpio2)
#define _PCD_GET_MODE_SIZE_PcdBoardUcmcGpio2  LibPcdGetSize(_PCD_TOKEN_PcdBoardUcmcGpio2)
#define _PCD_SET_MODE_32_PcdBoardUcmcGpio2(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardUcmcGpio2, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardUcmcGpio2(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardUcmcGpio2, (Value))

#define _PCD_TOKEN_PcdBoardUcmcGpio3  37U
#define _PCD_GET_MODE_32_PcdBoardUcmcGpio3  LibPcdGet32(_PCD_TOKEN_PcdBoardUcmcGpio3)
#define _PCD_GET_MODE_SIZE_PcdBoardUcmcGpio3  LibPcdGetSize(_PCD_TOKEN_PcdBoardUcmcGpio3)
#define _PCD_SET_MODE_32_PcdBoardUcmcGpio3(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardUcmcGpio3, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardUcmcGpio3(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardUcmcGpio3, (Value))

#define _PCD_TOKEN_PcdBoardUcmcGpio4  38U
#define _PCD_GET_MODE_32_PcdBoardUcmcGpio4  LibPcdGet32(_PCD_TOKEN_PcdBoardUcmcGpio4)
#define _PCD_GET_MODE_SIZE_PcdBoardUcmcGpio4  LibPcdGetSize(_PCD_TOKEN_PcdBoardUcmcGpio4)
#define _PCD_SET_MODE_32_PcdBoardUcmcGpio4(Value)  LibPcdSet32(_PCD_TOKEN_PcdBoardUcmcGpio4, (Value))
#define _PCD_SET_MODE_32_S_PcdBoardUcmcGpio4(Value)  LibPcdSet32S(_PCD_TOKEN_PcdBoardUcmcGpio4, (Value))


RETURN_STATUS
EFIAPI
AcpiTimerLibConstructor (
  VOID
  );

RETURN_STATUS
EFIAPI
PeiRklSMultiBoardInitLibConstructor (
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

  Status = PeiRklSMultiBoardInitLibConstructor ();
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
  return PlatformInitPostMemEntryPoint (FileHandle, PeiServices);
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
