/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.c
  Abstract:       Auto-generated AutoGen.c for building module or library.
**/
#include <PiDxe.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiDriverEntryPoint.h>
#ifndef ASSERT_RETURN_ERROR
#define ASSERT_RETURN_ERROR ASSERT_EFI_ERROR
#endif


GLOBAL_REMOVE_IF_UNREFERENCED GUID gEfiCallerIdGuid = {0xA2DF5376, 0xC2ED, 0x49C0, {0x90, 0xFF, 0x8B, 0x17, 0x3B, 0x0F, 0xD0, 0x66}};

GLOBAL_REMOVE_IF_UNREFERENCED CHAR8 *gEfiCallerBaseName = "EsaFull";

// Guids
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseSetupEnterGuid = { 0x71202EEE, 0x5F53, 0x40d9, { 0xAB, 0x3D, 0x9E, 0x0C, 0x26, 0xD9, 0x66, 0x57 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseAfterFirstBootOptionGuid = { 0xC48D651C, 0x9D0E, 0x4ce7, {0xAD, 0x39, 0xED, 0xD1, 0xAB, 0x83, 0x6B, 0x30 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseEventBeforeBootGuid = { 0x3677770f, 0xefb2, 0x43b2, {0xb8, 0xae, 0xb3, 0x2, 0xe9, 0x60, 0x48, 0x82 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseEventAfterBootGuid = { 0x8c12a959, 0x70bc, 0x4362, {0xb4, 0x37, 0xb8, 0x05, 0x14, 0xa1, 0x91, 0x6e}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseBootOrderChangeGuid = { 0x1b6bc809, 0xc986, 0x4937, {0x93, 0x4f, 0x1e, 0xa5, 0x86, 0x22, 0xfe, 0x50 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseNVRAMUpdateGuid = { 0xd84beff0, 0x159a, 0x4b60, {0x9a, 0xb9, 0xac, 0x5c, 0x47, 0x4b, 0xd3, 0xb1 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTsePasswordPromptEnterGuid = { 0x73e7e01, 0x2611, 0x4e85, {0xb8, 0x96, 0xa3, 0xb6, 0x76, 0x7c, 0xba, 0x0 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTsePasswordPromptExitGuid = { 0xb9b038b0, 0xe2b6, 0x4aab, {0x94, 0x35, 0x41, 0x65, 0xec, 0xfe, 0xd0, 0x32 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseUserPasswordValidGuid = { 0xab1404ca, 0x4801, 0x4208, {0x98, 0xbf, 0x30, 0xd5, 0x21, 0xda, 0xd4, 0xd3 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseAdminPasswordValidGuid = { 0x541d5a75, 0x95ee, 0x43c7, {0x9e, 0x5d, 0x23, 0x94, 0xdc, 0x48, 0x62, 0x49 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseInvalidPasswordGuid = { 0xd69240c0, 0xdd40, 0x4f2d, {0x98, 0x63, 0x48, 0x48, 0xda, 0x6e, 0x61, 0x5f }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseBeforeTimeOutGuid = { 0x1cbfc9b6, 0x7f1e, 0x4e9e, {0x80, 0x1f, 0xfb, 0xce, 0x4d, 0x92, 0xa7, 0x6d }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseAfterTimeOutGuid = { 0xcad40d6e, 0xc871, 0x4398, {0x91, 0xd, 0x2d, 0x74, 0xee, 0x94, 0x71, 0x1a }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseOemTSEVarGuid = { 0xF4B2C007, 0x94A1, 0x4cd5, {0xA7, 0x10, 0xf4, 0x14, 0x1f, 0xce, 0xbc, 0xA0 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseOemPortingVar1Guid = { 0xEDA2B104, 0x7A10, 0x4519, {0xB0, 0xA1, 0xEB, 0xA5, 0xC5, 0x2A, 0xCF, 0xCE }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseOemPortingVar2Guid = { 0xEF402953, 0xB819, 0x4CC2, {0xA4, 0x4C, 0x4C, 0x9B, 0x4C, 0xFB, 0xC8, 0x89 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseOemPortingVar3Guid = { 0x1D6F853E, 0x0006, 0x40d8, {0x9B, 0x4B, 0x79, 0x61, 0x8A, 0x57, 0x33, 0xB0 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseOemPortingVar4Guid = { 0x47E87E67, 0xFBC0, 0x4c01, {0x90, 0x02, 0x4A, 0x0A, 0x6E, 0xCB, 0x92, 0xFF }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseOemPortingVar5Guid = { 0x2799A453, 0xFC10, 0x4334, {0x9E, 0x66, 0xD3, 0xD6, 0xEF, 0x09, 0xD0, 0xEE }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseOemPortingGuid1 = { 0xecfd4bce, 0x4279, 0x40f8, {0xba, 0xf2, 0xdc, 0xb7, 0x96, 0x38, 0xd4, 0x1e }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseOemPortingGuid2 = { 0x23f69cd0, 0xff46, 0x4db6, {0xb9, 0x82, 0x63, 0xed, 0xf1, 0xa9, 0x1, 0xff }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gDTbtInfoHobGuid = {0xc2d628a1, 0xdd7a, 0x4865, {0xa8, 0xec, 0x89, 0x61, 0xf3, 0x57, 0xf8, 0x63}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeSetupVariableGuid = {0x5432122d, 0xd034, 0x49d2, {0xa6, 0xde, 0x65, 0xa8, 0x29, 0xeb, 0x4c, 0x74}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmtDxeConfigGuid = {0x3f12ab6b, 0xb04d, 0x4824, {0xbf, 0xb6, 0x3e, 0xe7, 0x5d, 0x02, 0x0b, 0x84}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmtMebxDataGuid = { 0x912e1538, 0x371d, 0x4ea6, { 0xa8, 0x41, 0xd7, 0x6a, 0x8, 0x93, 0x3a, 0x70}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmtPolicyHobGuid = {0x703eb2cd, 0x5ca8, 0x4233, {0x9d, 0xa3, 0x0d, 0x2d, 0x57, 0xe6, 0x73, 0x34}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeBiosPayloadHobGuid = {0x992c52c8, 0xbc01, 0x4ecd, {0x20, 0xbf, 0xf9, 0x57, 0x16, 0x0e, 0x9e, 0xf7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSetupCompleteRedrawGuid = { 0x12cadd30, 0x6007, 0x4c83,{ 0x89, 0xd7, 0xff, 0x23, 0x7f, 0x7b, 0x94, 0x7a }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEvaluateDefaults4FirstBootGuid = { 0x4b4d31be, 0x88c6, 0x446a,{ 0xa4, 0xa9, 0x4a, 0xd0, 0xf6, 0x12, 0xb3, 0x2e }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPlatformRecoveryOrderGuid = {0x73995a5c, 0xc2ab, 0x48cc, { 0xa4, 0x4, 0xe3, 0x9b, 0x38, 0x50, 0x5c, 0x56 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gNvramPreserveStatusGuid = { 0x2dc6ea3a, 0xc7d5, 0x487c, { 0x9d, 0x35, 0x51, 0xb4, 0x9e, 0xb, 0x72, 0xbd }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseEventBeforeLegacyBootGuid = { 0x285fa29c, 0x732a, 0x44ab, {0xa7, 0xd4, 0x7d, 0xdd, 0x77, 0x1e, 0x76, 0x6d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseEventAfterLegacyBootGuid = { 0xb4ff0fe6, 0xa6f2, 0x4f3f, {0x83, 0x9c, 0x4d, 0x66, 0xc, 0x5d, 0x64, 0x38}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseProcessCapsuleGuid = {0x7a05e20a, 0x90f3, 0x47b5, {0xb3, 0xd1, 0xd4, 0x89, 0xd3, 0x11, 0x7b, 0x87}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiImageSecurityDatabaseGuid = { 0xd719b2cb, 0x3d3a, 0x4596, {0xa3, 0xbc, 0xda, 0xd0,  0xe, 0x67, 0x65, 0x6f }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGlobalVariableGuid = { 0x8BE4DF61, 0x93CA, 0x11D2, { 0xAA, 0x0D, 0x00, 0xE0, 0x98, 0x03, 0x2B, 0x8C }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiCertX509Guid = { 0xa5c059a1, 0x94e4, 0x4aa7, {0x87, 0xb5, 0xab, 0x15, 0x5c, 0x2b, 0xf0, 0x72 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiCertRsa2048Guid = { 0x3c5766e8, 0x269c, 0x4e34, {0xaa, 0x14, 0xed, 0x77, 0x6e, 0x85, 0xb3, 0xb6 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHashAlgorithmSha256Guid = { 0x51AA59DE, 0xFDF2, 0x4EA3, { 0xBC, 0x63, 0x87, 0x5F, 0xB7, 0x84, 0x2E, 0xE9 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDeploymentModeNvGuid = { 0x97e8965f, 0xc761, 0x4f48, {0xb6, 0xe4, 0x9f, 0xfa, 0x9c, 0xb2, 0xa2, 0xd6 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiVendorKeysNvGuid = { 0x550e42e1, 0xb6fa, 0x4e99, {0xbb, 0xd9, 0x1a, 0x90, 0x1f, 0x00, 0x1d, 0x7a }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiSigOwherGuid = { 0x26DC4851, 0x195F, 0x4AE1, {0x9A, 0x19, 0xFB, 0xF8, 0x83, 0xBB, 0xB3, 0x5E }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTcgInternalflagGuid = { 0x70fff0ff, 0xa543, 0x45b9, {0x8b, 0xe3, 0x1b, 0xdb, 0x90, 0x41, 0x20, 0x80} };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPpiGuid = {0x1bb13967, 0x8b24, 0x411b, { 0x98, 0x28, 0x18, 0xd2, 0x85, 0xa9, 0xcc, 0x4d } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLenovoPasswordUpdateGuid = {0x9ca66e26, 0x5ce6, 0x4fc7, { 0xa4, 0xa1, 0x9e, 0x8a, 0xfc, 0x88, 0x21, 0xc5 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLenovoPkgTokenSpaceGuid = { 0x4eb8362f, 0xb3cd, 0x4f61, { 0x84, 0x44, 0x75, 0x87, 0x36, 0xb3, 0xc4, 0x83 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTseSetupVarGuid = { 0xc811fa38, 0x42c8, 0x4579, {0xa9, 0xbb, 0x60, 0xe9, 0x4e, 0xdd, 0xfb, 0x34 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLenovoGlobalSmiFlashSaveVarGuid = {0xcb394d2c, 0x44a4, 0x43ef, { 0x9d, 0xbe, 0xc4, 0x41, 0x4, 0xe5, 0xaf, 0xbd } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLEMPostErrorDetectGuid = {0xc81f3059, 0x4f8a, 0x414a, {0x8d, 0x9c, 0x5d, 0xa9, 0xaf, 0x8d, 0x5e, 0x7f } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiManufactureModeVarGuid = {0xc3af0d99, 0x9701, 0x42f0, {0x81, 0xee, 0x1c, 0xa3, 0xae, 0xb5, 0x5a, 0x80 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLEMHddSecurityConfigVariableGuid = {0xaed21355, 0x636a, 0x42bb, {0x9c, 0xc0, 0x10, 0x31, 0x7e, 0xed, 0xa6, 0x10 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchSetupVariableGuid = {0x4570b7f1, 0xade8, 0x4943, {0x8d, 0xc3, 0x40, 0x64, 0x72, 0x84, 0x23, 0x84}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLenovoGlobalVariableGuid = {0xe102c8aa, 0xf10, 0x4a0e, { 0x90, 0xa7, 0xa6, 0xf8, 0x16, 0x8, 0x9b, 0xb7 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLemTseSetupSaveAndResetEventGuid = { 0xec44b351, 0xa439, 0x4d6f, { 0xb2, 0x5a, 0x8b, 0x2b, 0x75, 0xad, 0xf0, 0x93 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLemTseSetupPressESCResetEventGuid = { 0xb95ac658, 0x902d, 0x4e61, { 0xaf, 0xfb, 0x8b, 0xd5, 0x96, 0xe0, 0xc0, 0xf1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiRecoveryImageHobGuid = { 0xdac3cb98, 0x2295, 0x412e, { 0x82, 0x6d, 0xfd, 0xee, 0xa3, 0x20, 0xcf, 0x31 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gExBootManagerGuid = {0xef7eae21, 0x2830, 0x4fb0, {0x98, 0xaf, 0x11, 0x96, 0xc, 0xad, 0xbb, 0x4b } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSaSetupVariableGuid = {0x72c5e28c, 0x7783, 0x43a1, {0x87, 0x67, 0xfa, 0xd7, 0x3f, 0xcc, 0xaf, 0xa4}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuSetupVariableGuid = {0xb08f97ff, 0xe6e8, 0x4193, {0xa9, 0x97, 0x5e, 0x9e, 0x9b, 0xa,  0xdb, 0x32}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiIntelFrameworkModulePkgTokenSpaceGuid = { 0xD3705011, 0xBC19, 0x4af7, { 0xBE, 0x16, 0xF6, 0x80, 0x30, 0x37, 0x8C, 0x15 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTsePkgTokenSpaceGuid = { 0x8d44c8c2, 0x80e5, 0x49e7, { 0xbc, 0x12, 0xae, 0x8, 0x9e, 0x48, 0xfa, 0x42 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdeModulePkgTokenSpaceGuid = { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGpioCheckConflictHobGuid = {0x5603f872, 0xefac, 0x40ae, {0xb9, 0x7e, 0x13, 0xb2, 0xf8, 0x07, 0x80, 0x21}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPkgTokenSpaceGuid = {0x977c97c1, 0x47e1, 0x4b6b, {0x96, 0x69, 0x43, 0x66, 0x99, 0xcb, 0xe4, 0x5b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcAtChipsetPkgTokenSpaceGuid = { 0x326ae723, 0xae32, 0x4589, { 0x98, 0xb8, 0xca, 0xc2, 0x3c, 0xdc, 0xc1, 0xb1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid = {0xe938c9be,0xcfc2,0x4a9d,{0xa3,0xcd,0x96,0x53,0xd8,0x13,0x30,0x09}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiMemoryInfoDataGuid = { 0x9b2071d4, 0xb054, 0x4e0c, { 0x8d, 0x09, 0x11, 0xcf, 0x8b, 0x9f, 0x03, 0x23 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdePkgTokenSpaceGuid = { 0x914AEBE7, 0x4635, 0x459b, { 0xAA, 0x1C, 0x11, 0xE2, 0x19, 0xB0, 0x3A, 0x10 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiScheduleResetHobGuid = { 0xEA0597FF, 0x8858, 0x41CA, { 0xBB, 0xC1, 0xFE, 0x18, 0xFC, 0xD2, 0x8E, 0x22 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTwoLmInfoHobGuid = { 0x7b348c7a, 0x6eae, 0x454e, { 0x9f, 0x06, 0xee, 0x71, 0x9b, 0x33, 0xaf, 0xf2}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchDmiConfigGuid = {0xB3A61210, 0x1CD3, 0x4797, {0x8E, 0xE6, 0xD3, 0x42, 0x9C, 0x4F, 0x17, 0xBD}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeSpecificDataGuid = { 0x335984BD, 0xE805, 0x409A, { 0xB8, 0xF8, 0xD2, 0x7E, 0xCE, 0x5F, 0xF7, 0xA6 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeDataTypeDebugGuid = { 0x9A4E9246, 0xD553, 0x11D5, { 0x87, 0xE2, 0x00, 0x06, 0x29, 0x45, 0xC3, 0xB9 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiVTUTF8Guid = { 0xAD15A0D6, 0x8BEC, 0x4ACF, { 0xA0, 0x73, 0xD0, 0x1D, 0xE7, 0x7E, 0x2D, 0x88 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiVT100Guid = { 0xDFA66065, 0xB419, 0x11D3, { 0x9A, 0x2D, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiVT100PlusGuid = { 0x7BAEC70B, 0x57E0, 0x4C76, { 0x8E, 0x87, 0x2F, 0x9E, 0x28, 0x08, 0x83, 0x43 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPcAnsiGuid = { 0xE0C14753, 0xF9BE, 0x11D2, { 0x9A, 0x0C, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiUartDevicePathGuid = { 0x37499a9d, 0x542f, 0x4c89, { 0xa0, 0x26, 0x35, 0xda, 0x14, 0x20, 0x94, 0xe4 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSasDevicePathGuid = { 0xd487ddb4, 0x008b, 0x11d9, { 0xaf, 0xdc, 0x00, 0x10, 0x83, 0xff, 0xca, 0x4d }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiVirtualDiskGuid = { 0x77AB535A, 0x45FC, 0x624B, {0x55, 0x60, 0xF7, 0xB2, 0x81, 0xD1, 0xF9, 0x6E }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiVirtualCdGuid = { 0x3D5ABD30, 0x4175, 0x87CE, {0x6D, 0x64, 0xD2, 0xAD, 0xE5, 0x23, 0xC4, 0xBB }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPersistentVirtualDiskGuid = { 0x5CEA02C9, 0x4D07, 0x69D3, {0x26, 0x9F ,0x44, 0x96, 0xFB, 0xE0, 0x96, 0xF9 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPersistentVirtualCdGuid = { 0x08018188, 0x42CD, 0xBB48, {0x10, 0x0F, 0x53, 0x87, 0xD5, 0x3D, 0xED, 0x3D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiPerformanceMeasurementProtocolGuid = { 0xc85d06be, 0x5f75, 0x48ce, { 0xa8, 0x0f, 0x12, 0x36, 0xba, 0x3b, 0x87, 0xb1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiGlobalVariableGuid = { 0x1368881, 0xc4ad, 0x4b1d, { 0xb6, 0x31, 0xd5, 0x7a, 0x8e, 0xc8, 0xdb, 0x6b } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiChipsetPkgTokenSpaceGuid = {0xb1fbf84a, 0xc091, 0x4a80, {0xa7, 0x44, 0x23, 0x44, 0x2a, 0x2b, 0x7b, 0xdf}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiEventReadyToBootGuid = { 0x7CE88FB3, 0x4BD7, 0x4679, { 0x87, 0xA8, 0xA8, 0xD8, 0xDE, 0xE5, 0x0D, 0x2B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiEventLegacyBootGuid = { 0x2A571201, 0x4966, 0x47F6, { 0x8B, 0x86, 0xF3, 0x1E, 0x41, 0xF3, 0x2F, 0x10 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiAcpi20TableGuid = { 0x8868E871, 0xE4F1, 0x11D3, { 0xBC, 0x22, 0x00, 0x80, 0xC7, 0x3C, 0x88, 0x81 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiAcpi10TableGuid = { 0xEB9D2D30, 0x2D88, 0x11D3, { 0x9A, 0x16, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobListGuid = { 0x7739F24C, 0x93D7, 0x11D4, { 0x9A, 0x3A, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gChassisIntrudeDetHobGuid = {0xdea43de2, 0x756b, 0x4b3b, {0x75, 0x1c, 0xad, 0xeb, 0x8d, 0xff, 0x56, 0xa3}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSetupVariableGuid = {0xEC87D643, 0xEBA4, 0x4BB5, { 0xA1, 0xE5, 0x3F, 0x3E, 0x36, 0xB2, 0x0D, 0xA9}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPlatformModuleTokenSpaceGuid = {0x69d13bf0, 0xaf91, 0x4d96, {0xaa, 0x9f, 0x21, 0x84, 0xc5, 0xce, 0x3b, 0xc0}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeFwHobGuid = {0x52885e62, 0x4c4d, 0x9546, {0x2d, 0xba, 0x2a, 0x84, 0x89, 0xee, 0xa8, 0xa3 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeFirmwareVersionHobGuid = {0xd597fbcb, 0x12b7, 0x44f6, {0x86, 0x61, 0x8c, 0x89, 0x7a, 0x67, 0x80, 0x68}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiIfrBitVarstoreGuid = {0x82DDD68B, 0x9163, 0x4187, {0x9B, 0x27, 0x20, 0xA8, 0xFD, 0x60,0xA7, 0x1D}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFileInfoGuid = { 0x09576E92, 0x6D3F, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDxeServicesTableGuid = { 0x05AD34BA, 0x6F02, 0x4214, { 0x95, 0x2E, 0x4D, 0xA0, 0x39, 0x8E, 0x2B, 0xB9 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFileSystemInfoGuid = { 0x09576E93, 0x6D3F, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiSetupVariableGuid = {0xAAF8E719, 0x48F8, 0x4099, {0xA6, 0xF7, 0x64, 0x5F, 0xBD, 0x69, 0x4C, 0x3D}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeDataTypeStringGuid = { 0x92D11080, 0x496F, 0x4D95, { 0xBE, 0x7E, 0x03, 0x74, 0x88, 0x38, 0x2B, 0x0A }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchGlobalResetGuid = { 0x9db31b4c, 0xf5ef, 0x48bb, { 0x94, 0x2b, 0x18, 0x1f, 0x7e, 0x3a, 0x3e, 0x40 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMePeiPreMemConfigGuid = {0x67ed113b, 0xd4ab, 0x43f5, {0x9c, 0x3c, 0x35, 0x44, 0x15, 0xaa, 0x47, 0x5c}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMePeiConfigGuid = {0x9bad5628, 0x657b, 0x48e3, {0xb1, 0x11, 0xc3, 0xb9, 0xeb, 0xea, 0xee, 0x17}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeDxeConfigGuid = {0xad08bacc, 0x4906, 0x4d9b, {0xbe, 0xd1, 0x81, 0xa5, 0x2c, 0x13, 0xdb, 0xf8}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeEopDoneHobGuid = {0x247323af, 0xc8f1, 0x4b8c, {0x90, 0x87, 0xaa, 0x4b, 0xa7, 0xb7, 0x6d, 0x6a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMePreMemPolicyHobGuid = {0xe6de74a5, 0x21b, 0x4f78, {0xa3, 0xcd, 0x34, 0xd6, 0x7e, 0xe4, 0x82, 0xbf}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMePolicyHobGuid = {0x0341cf17, 0xbc8f, 0x4a20, {0xac, 0x28, 0x6c, 0x3c, 0x32, 0x4c, 0xd4, 0x17}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiConsoleOutDeviceGuid = { 0xD3B36F2C, 0xD551, 0x11D4, { 0x9A, 0x46, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiCertPkcs7Guid = { 0x4aafd29d, 0x68df, 0x49ee, {0x8a, 0xa9, 0x34, 0x7d, 0x37, 0x56, 0x65, 0xa7 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPkFileGuid = { 0xCC0F8A3F, 0x3DEA, 0x4376, {0x96, 0x79, 0x54, 0x26, 0xba, 0x0a, 0x90, 0x7e }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiKekFileGuid = { 0x9fe7de69, 0x0aea, 0x470a, {0xb5, 0x0a, 0x13, 0x98, 0x13, 0x64, 0x91, 0x89 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDbFileGuid = { 0xfbf95065, 0x427f, 0x47b3, {0x80, 0x77, 0xd1, 0x3c, 0x60, 0x71, 0x09, 0x98 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDbxFileGuid = { 0x9d7a05e9, 0xf740, 0x44c3, {0x85, 0x8b, 0x75, 0x58, 0x6a, 0x8f, 0x9c, 0x8e }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDbtFileGuid = { 0xC246FBBF, 0xF75C, 0x43F7, {0x88, 0xa6, 0xb5, 0xfd, 0x0c, 0xf1, 0xdb, 0x7f }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDbrFileGuid = { 0x5f7ce43d, 0x565a, 0x4420, {0xb4, 0xf8, 0x22, 0xec, 0xa7, 0x24, 0x57, 0x55 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiCertX509Sha256Guid = { 0x3bd2a492, 0x96c0, 0x4079, {0xb4, 0x20, 0xfc, 0xf9, 0x8e, 0xf1, 0x03, 0xed }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiCertX509Sha384Guid = { 0x7076876e, 0x80c2, 0x4ee6, {0xaa, 0xd2, 0x28, 0xb3, 0x49, 0xa6, 0x86, 0x5b }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiCertX509Sha512Guid = { 0x446dbf63, 0x2502, 0x4cda, {0xbc, 0xfa, 0x24, 0x65, 0xd2, 0xb0, 0xfe, 0x9d }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiCertSha256Guid = { 0xc1c41626, 0x504c, 0x4092, {0xac, 0xa9, 0x41, 0xf9, 0x36, 0x93, 0x43, 0x28 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTcgEfiGlobalVariableGuid = { 0x135902e7, 0x9709, 0x4b41, {0x8f, 0xd2, 0x40, 0x69, 0xda, 0xf0, 0x54, 0x6a} };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID TcgPasswordAuthenticationGuid = {0xB093BDD6, 0x2DE2, 0x4871, { 0x87,0x68, 0xEE,0x1D, 0xA5, 0x72, 0x49, 0xB4 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLenovoDmVariableGuid = {0x27A0192B, 0xF890, 0x43E7, { 0xAD, 0xBE, 0xE9, 0x37, 0x2A, 0x64, 0x5E, 0x6 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiCapsuleVendorGuid = { 0x711C703F, 0xC285, 0x4B10, { 0xA3, 0xB0, 0x36, 0xEC, 0xBD, 0x3C, 0x8B, 0xE2 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMemoryTypeInformationGuid = { 0x4C19049F, 0x4137, 0x4DD3, { 0x9C, 0x10, 0x8B, 0x97, 0xA8, 0x3F, 0xFD, 0xFA }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiStatusCodeDataTypeVariableGuid = { 0xf6ee6dbb, 0xd67f, 0x4ea0, { 0x8b, 0x96, 0x6a, 0x71, 0xb1, 0x9d, 0x84, 0xad }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDiskInfoAhciInterfaceGuid = { 0x9e498932, 0x4abc, 0x45af, { 0xa3, 0x4d, 0x02, 0x47, 0x78, 0x7b, 0xe7, 0xc6 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDiskInfoIdeInterfaceGuid = { 0x5E948FE3, 0x26D3, 0x42B5, { 0xAF, 0x17, 0x61, 0x02, 0x87, 0x18, 0x8D, 0xEC }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDiskInfoScsiInterfaceGuid = { 0x08F74BAA, 0xEA36, 0x41D9, { 0x95, 0x21, 0x21, 0xA7, 0x0F, 0x87, 0x80, 0xBC }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDiskInfoSdMmcInterfaceGuid = { 0x8deec992, 0xd39c, 0x4a5c, { 0xab, 0x6b, 0x98, 0x6e, 0x14, 0x24, 0x2b, 0x9d }};

// Protocols
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiConsoleControlProtocolGuid = { 0xf42f7782, 0x012e, 0x4c12, { 0x99, 0x56, 0x49, 0xf9, 0x43, 0x04, 0xf7, 0x21 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFirmwareVolume2ProtocolGuid = { 0x220e73b6, 0x6bdb, 0x4413, { 0x84, 0x5, 0xb9, 0x74, 0xb1, 0x8, 0x61, 0x9a } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiUnicodeCollation2ProtocolGuid = {0xa4c751fc, 0x23ae, 0x4c3e, { 0x92, 0xe9, 0x49, 0x64, 0xcf, 0x63, 0xf3, 0x49 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiUnicodeCollationProtocolGuid = { 0x1D85CD7F, 0xF43D, 0x11D2, { 0x9A, 0x0C, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiOEMBadgingProtocolGuid = { 0x170E13C0, 0xBF1B, 0x4218, { 0x87, 0x1D, 0x2A, 0xBD, 0xC6, 0xF8, 0x87, 0xBC }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSimpleFileSystemProtocolGuid = { 0x964E5B22, 0x6459, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiBlockIoProtocolGuid = { 0x964E5B21, 0x6459, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLegacyBiosProtocolGuid = { 0xdb9a1e3d, 0x45cb, 0x4abb, { 0x85, 0x3b, 0xe5, 0x38, 0x7f, 0xdb, 0x2e, 0x2d }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFirmwareVolumeProtocolGuid = { 0x389F751F, 0x1838, 0x4388, { 0x83, 0x90, 0xcd, 0x81, 0x54, 0xbd, 0x27, 0xf8 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSimpleTextInProtocolGuid = { 0x387477C1, 0x69C7, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLoadedImageProtocolGuid = { 0x5B1B31A1, 0x9562, 0x11D2, { 0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPostManagerProtocolGuid = { 0x8A91B1E1, 0x56C7, 0x4ADC, { 0xAB, 0xEB, 0x1C, 0x2C, 0xA1, 0x72, 0x9E, 0xFF }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTSEInvalidateBgrtStatusProtocolGuid = { 0x73905351, 0xEB4D, 0x4637, {0xA8, 0x3B, 0xD1, 0xBF, 0x6C, 0x1C, 0x48, 0xEB }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEsaInterfacesForTseProtocolGuid = { 0x113fd31a, 0xbe8b, 0x418b, { 0xb0, 0x34, 0x7e, 0xaf, 0xe5, 0xc6, 0xc, 0x99 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gDataSourceProtocolGuid = { 0xb0c1621f, 0x8c63, 0x4655, {0x83, 0xf6, 0xb4, 0xb4, 0xbe, 0xfa, 0x1d, 0x75 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTrustedDeviceSetupExtensionProtocolGuid = { 0x855a45b1, 0x36b7, 0x42c5, { 0x89, 0x97, 0xec, 0xec, 0xf8, 0x1a, 0x47, 0x9c} };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gDxeAmtPolicyGuid = {0x6725e645, 0x4a7f, 0x9969, {0x82, 0xec, 0xd1, 0x87, 0x21, 0xde, 0x5a, 0x57}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAlertStandardFormatProtocolGuid = {0x45de9920, 0xcd54, 0x446a, {0xa0, 0x3c, 0x22, 0xe6, 0xfb, 0xb4, 0x51, 0xe4}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciProtocolGuid = {0x3c7bc880, 0x41f8, 0x4869, {0xae, 0xfc, 0x87, 0x0a, 0x3e, 0xd2, 0x82, 0x99}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmtWrapperProtocolGuid = {0x919383de, 0xebac, 0x4924, {0x01, 0x94, 0x52, 0x59, 0xe0, 0x0d, 0x65, 0x7a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTSEScreenMgmtProtocolGuid = { 0xd6eb696b, 0x7ec3, 0x4d1b, {0xaa, 0x28, 0x67, 0x75, 0x74, 0x4c, 0x9e, 0xb5 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHiiDatabaseProtocolGuid = {0xef9fc172, 0xa1b2, 0x4693, {0xb3, 0x27, 0x6d, 0x32, 0xfc, 0x41, 0x60, 0x42}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHiiStringProtocolGuid = {0x0fd96974, 0x23aa, 0x4cdc, {0xb9, 0xcb, 0x98, 0xd1, 0x77, 0x50, 0x32, 0x2a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHiiConfigRoutingProtocolGuid = {0x587e72d7, 0xcc50, 0x4f79, {0x82, 0x09, 0xca, 0x29, 0x1f, 0xc1, 0xa1, 0x0f}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFormBrowser2ProtocolGuid = {0xb9d4c360, 0xbcfb, 0x4f9b, {0x92, 0x98, 0x53, 0xc1, 0x36, 0x98, 0x22, 0x58}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDigitalSignatureProtocolGuid = { 0x5f87ba17, 0x957d, 0x433d, {0x9e, 0x15, 0xc0, 0xe7, 0xc8, 0x79, 0x88, 0x99 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDeviceGuardSecBootApiGuid = { 0xdaeeafc8, 0xd2a8, 0x4d9f, {0xb0, 0x93, 0x34, 0x38, 0x98, 0x4e, 0x5f, 0xdd }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTcgPlatformSetupPolicyGuid = {  0xbb6cbeff, 0xe072, 0x40d2, { 0xa6, 0xeb, 0xba, 0xb7, 0x5b, 0xde, 0x87, 0xe7 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gRomHoleReplacementProtocolGuid = { 0x5b088f02, 0x1966, 0x4d64, { 0x96, 0x8b, 0xd6, 0x52, 0x9c, 0xe7, 0x57, 0x5f } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLEMPostFlagProtocolGuid = {0x18430208, 0x8f1a, 0x43b0, { 0x8f, 0x58, 0x1b, 0xb5, 0xc0, 0xda, 0x0, 0xd1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCollectBootInfoProtocolGuid = { 0x91267ce5, 0x68ce, 0x4d6d, { 0xb3, 0x28, 0xf5, 0x0, 0x5d, 0xba, 0xbb, 0x4f } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTseInterfacesUsedOnLEMProtocolGuid = {0x7a3f0a78, 0x1b78, 0x4e7c, { 0xb9, 0x2c, 0x2e, 0x55, 0x8e, 0x19, 0x17, 0x2 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLenovoKeyboardLayoutProtocolGuid = {0x97e05f73, 0xb45b, 0x4415, {0x8d, 0x84, 0xb6, 0xec, 0x89, 0x9f, 0x91, 0xdd} };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLenovoGamingFunctionProtocolGuid = {0xdf147568, 0x6df9, 0x45fd, {0x80, 0x36, 0x89, 0x71, 0xdc, 0x5a, 0xf2, 0xb5} };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAssetIDProtocolGuid = {0x71fd0c86, 0xe19b, 0x4f9c, { 0x81, 0x5d, 0xcc, 0x98, 0x31, 0xdc, 0xba, 0xfa } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSimpleTextInputExProtocolGuid = {0xdd9e7534, 0x7762, 0x4698, { 0x8c, 0x14, 0xf5, 0x85, 0x17, 0xa6, 0x25, 0xaa } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSimpleTextOutProtocolGuid = { 0x387477C2, 0x69C7, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiUsbIoProtocolGuid = { 0x2B2F68D6, 0x0CD2, 0x44CF, { 0x8E, 0x8B, 0xBB, 0xA2, 0x0B, 0x1B, 0x5B, 0x75 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLEMDiskRelatedProtocolGuid = {0xb01523c9, 0xec8b, 0x43dc, { 0x97, 0xed, 0x43, 0xbb, 0xe, 0x91, 0x8e, 0xfc } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPciIoProtocolGuid = { 0x4CF5B200, 0x68B8, 0x4CA5, { 0x9E, 0xEC, 0xB2, 0x3E, 0x3F, 0x50, 0x02, 0x9A }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLenovoPasswordEncodeProtocolGuid = {0x9c146b6c, 0xbb96, 0x4a46, { 0x92, 0xda, 0xdb, 0xe1, 0x8e, 0xba, 0x1e, 0xda } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLEMBeforeBootLaunchBootOptionEventGuid = { 0xa65593ce, 0x55d2, 0x4ac8, { 0x9c, 0x5, 0x1d, 0x28, 0x11, 0xc4, 0x9f, 0xc9 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiAcpiTableProtocolGuid = { 0xFFE06BDD, 0x6107, 0x46A6, { 0x7B, 0xB2, 0x5A, 0x9C, 0x7E, 0xC5, 0x27, 0x5C }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSmmBase2ProtocolGuid = { 0xf4ccbfb7, 0xf6e0, 0x47fd, { 0x9d, 0xd4, 0x10, 0xa8, 0xf1, 0x50, 0xc1, 0x91 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcdProtocolGuid = { 0x11B34006, 0xD85B, 0x4D0A, { 0xA2, 0x90, 0xD5, 0xA5, 0x71, 0x31, 0x0E, 0xF7 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPcdProtocolGuid = { 0x13a3f0f6, 0x264a, 0x3ef0, { 0xf2, 0xe0, 0xde, 0xc5, 0x12, 0x34, 0x2f, 0x34 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGetPcdInfoProtocolGuid = { 0x5be40f57, 0xfa68, 0x4610, { 0xbb, 0xbf, 0xe9, 0xc5, 0xfc, 0xda, 0xd3, 0x65 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGetPcdInfoProtocolGuid = { 0xfd0f4478,  0xefd, 0x461d, { 0xba, 0x2d, 0xe5, 0x8c, 0x45, 0xfd, 0x5f, 0x5e } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeRuntimeProtocolGuid = { 0xD2B2B828, 0x0826, 0x48A7, { 0xB3, 0xDF, 0x98, 0x3C, 0x00, 0x60, 0x24, 0xF0 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDevicePathProtocolGuid = { 0x09576E91, 0x6D3F, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDebugPortProtocolGuid = { 0xEBA4E8D2, 0x3858, 0x41EC, { 0xA2, 0x81, 0x26, 0x47, 0xBA, 0x96, 0x60, 0xD0 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDebugServiceProtocolGuid = { 0x36232936, 0xe76, 0x31c8, { 0xa1, 0x3a, 0x3a, 0xf2, 0xfc, 0x1c, 0x39, 0x32 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiSmmDebugServiceProtocolGuid = { 0x441ffa18, 0x8714, 0x421e, { 0x8c, 0x95, 0x58, 0x70, 0x80, 0x79, 0x6f, 0xee } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDriverBindingProtocolGuid = { 0x18A031AB, 0xB443, 0x4D1A, { 0xA5, 0xC0, 0x0C, 0x09, 0x26, 0x1E, 0x9F, 0x71 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGraphicsOutputProtocolGuid = { 0x9042A9DE, 0x23DC, 0x4A38, { 0x96, 0xFB, 0x7A, 0xDE, 0xD0, 0x80, 0x51, 0x6A }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHiiFontProtocolGuid = {0xe9ca4775, 0x8657, 0x47fc, {0x97, 0xe7, 0x7e, 0xd6, 0x5a, 0x08, 0x43, 0x24}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiUgaDrawProtocolGuid = { 0x982C298B, 0xF4FA, 0x41CB, { 0xB8, 0x38, 0x77, 0xAA, 0x68, 0x8F, 0xB8, 0x39 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiComponentNameProtocolGuid = { 0x107A772C, 0xD5E1, 0x11D4, { 0x9A, 0x46, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiComponentName2ProtocolGuid = { 0x6A7A5CFF, 0xE8D9, 0x4F70, { 0xBA, 0xDA, 0x75, 0xAB, 0x30, 0x25, 0xCE, 0x14 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDriverConfigurationProtocolGuid = { 0x107A772B, 0xD5E1, 0x11D4, { 0x9A, 0x46, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDriverConfiguration2ProtocolGuid = { 0xBFD7DC1D, 0x24F1, 0x40D9, { 0x82, 0xE7, 0x2E, 0x09, 0xBB, 0x6B, 0x4E, 0xBE }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDriverDiagnosticsProtocolGuid = { 0x0784924F, 0xE296, 0x11D4, { 0x9A, 0x49, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDriverDiagnostics2ProtocolGuid = { 0x4D330321, 0x025F, 0x4AAC, { 0x90, 0xD8, 0x5E, 0xD9, 0x00, 0x17, 0x3B, 0x63 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHiiImageProtocolGuid = {0x31a6406a, 0x6bdf, 0x4e46, {0xb2, 0xa2, 0xeb, 0xaa, 0x89, 0xc4, 0x09, 0x20}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMemInfoProtocolGuid = {0xd4d2f201, 0x50e8, 0x4d45, {0x8e, 0x5,  0xfd, 0x49, 0xa8, 0x2a, 0x15, 0x69}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciAccessProtocolGuid = {0x3a5aab32, 0xd5a7, 0x4ce8, {0x88, 0xe2, 0xed, 0x8f, 0x7b, 0x43, 0x23, 0x9d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciControlProtocolGuid = {0xd86381d8, 0xff7e, 0x462e, {0x9b, 0x55, 0x02, 0x0a, 0x64, 0x1b, 0xe3, 0x4f}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciAccessSmmProtocolGuid = {0x5da6182c, 0xf679, 0x49eb, {0x96, 0xf5, 0xe6, 0x24, 0x9b, 0x54, 0x0b, 0x96}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciControlSmmProtocolGuid = {0x7e1e508d, 0x7def, 0x4d69, {0xa9, 0xb3, 0xa5, 0x23, 0xe8, 0x48, 0xc6, 0x98}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSmmHeciProtocolGuid = {0x7a305c6c, 0x61ae, 0x4bec, {0xa7, 0xad, 0xec, 0xe3, 0xfb, 0x8f, 0xef, 0xd1}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLoadFileProtocolGuid = { 0x56EC3091, 0x954C, 0x11D2, { 0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLoadFile2ProtocolGuid = { 0x4006c0c1, 0xfcb3, 0x403e, {0x99, 0x6d, 0x4a, 0x6c, 0x87, 0x24, 0xe0, 0x6d }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDevicePathFromTextProtocolGuid = { 0x05C99A21, 0xC70F, 0x4AD2, { 0x8A, 0x5F, 0x35, 0xDF, 0x33, 0x43, 0xF5, 0x1E }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFirmwareVolumeBlockProtocolGuid = { 0x8f644fa9, 0xe850, 0x4db1, {0x9c, 0xe2, 0xb, 0x44, 0x69, 0x8e, 0x8d, 0xa4 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSimplePointerProtocolGuid = { 0x31878C87, 0x0B75, 0x11D5, { 0x9A, 0x4F, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiTimestampProtocolGuid = { 0xafbfde41, 0x2e6e, 0x4262, {0xba, 0x65, 0x62, 0xb9, 0x23, 0x6e, 0x54, 0x95 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gDxeMePolicyGuid = {0xa0b5dc52, 0x4f34, 0x3990, {0xd4, 0x91, 0x10, 0x8b, 0xe8, 0xba, 0x75, 0x42}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPlatformMeHookProtocolGuid = {0xbc52476e, 0xf67e, 0x4301, {0xb2, 0x62, 0x36, 0x9c, 0x48, 0x78, 0xaa, 0xc2}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gWdtProtocolGuid = {0xb42b8d12, 0x2acb, 0x499a, {0xa9, 0x20, 0xdd, 0x5b, 0xe6, 0xcf, 0x09, 0xb1}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeEopDoneProtocolGuid = {0x8d9b3387, 0x73db, 0x456f, {0x88, 0x9d, 0x6f, 0xfe, 0x90, 0x82, 0x64, 0x09}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEsaFileBrowserProtocolGuid = {0xb898d2ff, 0x5c34, 0x49d7, {0xa4, 0x95, 0x45, 0xa9, 0x3d, 0xa8, 0xd6, 0x34}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDiskIoProtocolGuid = { 0xCE345171, 0xBA0B, 0x11D2, { 0x8E, 0x4F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDriverHealthProtocolGuid = { 0x2a534210, 0x9280, 0x41d8, {0xae, 0x79, 0xca, 0xda, 0x1, 0xa2, 0xb1, 0x27 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiAhciBusProtocolGuid = { 0xB2FA4764, 0x3B6E, 0x43D3, { 0x91, 0xDF, 0x87, 0xD1, 0x5A, 0x3E, 0x56, 0x68 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDiskInfoProtocolGuid = { 0xD432A67F, 0x14DC, 0x484B, { 0xB3, 0xBB, 0x3F, 0x02, 0x91, 0x84, 0x93, 0x27 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiHddSecurityEndProtocolGuid = { 0xad77ae29, 0x4c20, 0x4fdd, { 0x85, 0x04, 0x81, 0x76, 0x61, 0x9b, 0x67, 0x6a } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiHddSecurityProtocolGuid = { 0xF4F63529, 0x281E, 0x4040, { 0xA3, 0x13, 0xC1, 0xD6, 0x76, 0x63, 0x84, 0xBE } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiHddPasswordVerifiedGuid = { 0x1fd29be6, 0x70d0, 0x42a4, { 0xa6, 0xe7, 0xe5, 0xd1, 0x0e, 0x6a, 0xc3, 0x76 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTcgStorageSecurityProtocolGuid = { 0xb396da3a, 0x52b2, 0x4cd6, { 0xa8, 0x9a, 0x13, 0xe7, 0xc4, 0xae, 0x97, 0x90 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiTrEEProtocolGuid = {0x607f766c, 0x7455, 0x42be, { 0x93, 0x0b, 0xe4, 0xd7, 0x6d, 0xb2, 0x72, 0x0f }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSmmControl2ProtocolGuid = { 0x843dc720, 0xab1e, 0x42cb, { 0x93, 0x57, 0x8a, 0x0, 0x78, 0xf3, 0x56, 0x1b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBdsAllDriversConnectedProtocolGuid = { 0xdbc9fd21, 0xfad8, 0x45b0, { 0x9e, 0x78, 0x27, 0x15, 0x88, 0x67, 0xcc, 0x93 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLemPasswordStoreProtocolGuid = {0x36A2CA34, 0x82FE, 0x4D2C, { 0xAD, 0x55, 0xE4, 0xF3, 0x8B, 0x3D, 0xD9, 0xD9 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLemPasswordTseStoreProtocolGuid = { 0x1a4fdea2, 0xef1, 0x4ecd, { 0xa7, 0x63, 0x79, 0xc3, 0x8a, 0x7b, 0x98, 0xdd } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLenovoPasswordEncodeTseProtocolGuid = {0x405ef37f, 0xf462, 0x4518, { 0x9c, 0xfd, 0x53, 0x13, 0xa9, 0xb9, 0xa3, 0xec } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSetupItemLinkageTseProtocolGuid = { 0xd07fd2ed, 0xb101, 0x4436, { 0x8b, 0xef, 0x67, 0x8b, 0xac, 0xa1, 0xd3, 0x82 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiCpuInfoProtocolGuid = { 0xf109f361, 0x370c, 0x4d9c, { 0xb1, 0xab, 0x7c, 0xa2, 0xd4, 0xc8, 0xb3, 0xff } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiSmbiosProtocolGuid = { 0x5e90a50d, 0x6955, 0x4a49, { 0x90, 0x32, 0xda, 0x38, 0x12, 0xf8, 0xe8, 0xe5 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLEMHddPasswordStringProtocolGuid = {0x1CA198FA, 0x665B, 0x421F, { 0x96, 0x14, 0xEE, 0x27, 0x4, 0x83, 0xCA, 0xA6 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLEMSataPortOverrideProtocolGuid = {0x8d432c0f, 0xa1ee, 0x492f, { 0x85, 0x5, 0x30, 0x3b, 0x44, 0x89, 0xe9, 0xdd } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLemHdpBackupToNvramProtocolGuid = { 0xdb86e99a, 0x460b, 0x458e, { 0xbe, 0x51, 0x41, 0x5d, 0x7e, 0x6e, 0x45, 0xa7 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiNvmeControllerProtocolGuid = { 0xafa4cf3f, 0xaf71, 0x4c30, { 0xa4, 0xfb, 0x29, 0x10, 0xe7, 0x71, 0xf9, 0xb0 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLEMDiskRelated2ProtocolGuid = {0xa370e852, 0xa6c5, 0x4da9, { 0xa8, 0xa3, 0x68, 0xfb, 0x9e, 0x92, 0xfc, 0x4e } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLEMSataPortOverride2ProtocolGuid = {0xa736bf35, 0x261, 0x4fde, { 0x82, 0x75, 0xda, 0xf2, 0xdb, 0x79, 0x16, 0xe2 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLEMFingerPrintProtocolGuid = { 0x2AD8C7A8, 0x7DB2, 0x47CA, { 0x9E, 0x9B, 0x32, 0xA3, 0x15, 0x94, 0x84, 0xA9 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLemRomLayoutProtocolGuid = { 0xa367338b, 0x26dd, 0x42a2, { 0xb6, 0x13, 0xfd, 0x1e, 0x36, 0x6f, 0xc6, 0x7e } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPciRootBridgeIoProtocolGuid = { 0x2F707EBB, 0x4A1A, 0x11D4, { 0x9A, 0x38, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSimpleNetworkProtocolGuid = { 0xA19832B9, 0xAC25, 0x11D3, { 0x9A, 0x2D, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiBootLogoProtocolGuid = { 0xcdea2bd3, 0xfc25, 0x4c1c, { 0xb9, 0x7c, 0xb3, 0x11, 0x86, 0x6, 0x49, 0x90 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiVariableLockProtocolGuid = { 0xcd3d0a05, 0x9e24, 0x437c, { 0xa8, 0x91, 0x1e, 0xe0, 0x53, 0xdb, 0x76, 0x38 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiNvmExpressPassThruProtocolGuid = { 0x52c78312, 0x8edc, 0x4233, { 0x98, 0xf2, 0x1a, 0x1a, 0xa5, 0xe3, 0x88, 0xa5 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiRamDiskProtocolGuid = { 0xab38a0df, 0x6873, 0x44a9, { 0x87, 0xe6, 0xd4, 0xeb, 0x56, 0x14, 0x84, 0x49 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDeferredImageLoadProtocolGuid = { 0x15853d7c, 0x3ddf, 0x43e0, {0xa1, 0xcb, 0xeb, 0xf8, 0x5b, 0x8f, 0x87, 0x2c }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiPlatformBootManagerProtocolGuid = { 0xaa17add4, 0x756c, 0x460d, { 0x94, 0xb8, 0x43, 0x88, 0xd7, 0xfb, 0x3e, 0x59 } };

// PPIs
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciAccessPpiGuid = {0x3a5aab32, 0xd5a7, 0x4ce8, {0x88, 0xe2, 0xed, 0x8f, 0x7b, 0x43, 0x23, 0x9d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciControlPpiGuid = {0xd86381d8, 0xff7e, 0x462e, {0x9b, 0x55, 0x02, 0x0a, 0x64, 0x1b, 0xe3, 0x4f}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciPpiGuid = {0xd14319e2, 0x407a, 0x9580, {0x8d, 0xe5, 0x51, 0xa8, 0xff, 0xc6, 0xd7, 0xd7}};

// Definition of SkuId Array
GLOBAL_REMOVE_IF_UNREFERENCED UINT64 _gPcd_SkuId_Array[] = {0x0,0x1,0x0,0x2,0x0,0x3,0x0};

// Definition of PCDs used in this module
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdShellFile[16] = { 0xB7, 0xD6, 0x7A, 0xC5, 0x15, 0x05, 0xA8, 0x40, 0x9D, 0x21, 0x55, 0x16, 0x52, 0x85, 0x4E, 0x37 };
GLOBAL_REMOVE_IF_UNREFERENCED const UINTN _gPcd_FixedAtBuild_Size_PcdShellFile = 16;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_AmiTsePcdResetType = _PCD_VALUE_AmiTsePcdResetType;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_AmiTsePcdPasswordPolicy = _PCD_VALUE_AmiTsePcdPasswordPolicy;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdProgressCodeOsLoaderLoad = _PCD_VALUE_PcdProgressCodeOsLoaderLoad;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdProgressCodeOsLoaderStart = _PCD_VALUE_PcdProgressCodeOsLoaderStart;

// Definition of PCDs used in libraries

#define _PCD_TOKEN_PcdEmbeddedEnable  819U
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable  _PCD_SIZE_PcdEmbeddedEnable 
#define _PCD_VALUE_PcdEmbeddedEnable  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable = _PCD_VALUE_PcdEmbeddedEnable;
extern const  UINT8  _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdHpetMsiEnable  755U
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

#define _PCD_TOKEN_PcdPciExpressBaseAddress  684U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress = _PCD_VALUE_PcdPciExpressBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength  2097153U
#define _PCD_TOKEN_PcdPciExpressRegionLength  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength
#define _PCD_GET_MODE_32_PcdPciExpressRegionLength  LibPcdGetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_GET_MODE_SIZE_PcdPciExpressRegionLength LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_SET_MODE_32_PcdPciExpressRegionLength(Value)  LibPcdSetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_SET_MODE_32_S_PcdPciExpressRegionLength(Value)  LibPcdSetEx32S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))

#define _PCD_TOKEN_PcdSbPwrLossData  6U
#define _PCD_GET_MODE_16_PcdSbPwrLossData  LibPcdGet16(_PCD_TOKEN_PcdSbPwrLossData)
#define _PCD_GET_MODE_SIZE_PcdSbPwrLossData  LibPcdGetSize(_PCD_TOKEN_PcdSbPwrLossData)
#define _PCD_SET_MODE_16_PcdSbPwrLossData(Value)  LibPcdSet16(_PCD_TOKEN_PcdSbPwrLossData, (Value))
#define _PCD_SET_MODE_16_S_PcdSbPwrLossData(Value)  LibPcdSet16S(_PCD_TOKEN_PcdSbPwrLossData, (Value))

#define _PCD_TOKEN_PcdSbPwrLossDataMask  547U
#define _PCD_SIZE_PcdSbPwrLossDataMask 2
#define _PCD_GET_MODE_SIZE_PcdSbPwrLossDataMask  _PCD_SIZE_PcdSbPwrLossDataMask 
#define _PCD_VALUE_PcdSbPwrLossDataMask  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdSbPwrLossDataMask = _PCD_VALUE_PcdSbPwrLossDataMask;
extern const  UINT16  _gPcd_FixedAtBuild_PcdSbPwrLossDataMask;
#define _PCD_GET_MODE_16_PcdSbPwrLossDataMask  _gPcd_FixedAtBuild_PcdSbPwrLossDataMask
//#define _PCD_SET_MODE_16_PcdSbPwrLossDataMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSoftwareGuardEnable  860U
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

#define _PCD_TOKEN_PcdSpinLockTimeout  689U
#define _PCD_SIZE_PcdSpinLockTimeout 4
#define _PCD_GET_MODE_SIZE_PcdSpinLockTimeout  _PCD_SIZE_PcdSpinLockTimeout 
#define _PCD_VALUE_PcdSpinLockTimeout  10000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSpinLockTimeout = _PCD_VALUE_PcdSpinLockTimeout;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSpinLockTimeout;
#define _PCD_GET_MODE_32_PcdSpinLockTimeout  _gPcd_FixedAtBuild_PcdSpinLockTimeout
//#define _PCD_SET_MODE_32_PcdSpinLockTimeout  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdRegBarBaseAddress  835U
#define _PCD_SIZE_PcdRegBarBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdRegBarBaseAddress  _PCD_SIZE_PcdRegBarBaseAddress 
#define _PCD_VALUE_PcdRegBarBaseAddress  0xFB000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdRegBarBaseAddress = _PCD_VALUE_PcdRegBarBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdRegBarBaseAddress;
#define _PCD_GET_MODE_32_PcdRegBarBaseAddress  _gPcd_FixedAtBuild_PcdRegBarBaseAddress
//#define _PCD_SET_MODE_32_PcdRegBarBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuPcieEnable  808U
#define _PCD_SIZE_PcdCpuPcieEnable 1
#define _PCD_GET_MODE_SIZE_PcdCpuPcieEnable  _PCD_SIZE_PcdCpuPcieEnable 
#define _PCD_VALUE_PcdCpuPcieEnable  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdCpuPcieEnable = _PCD_VALUE_PcdCpuPcieEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdCpuPcieEnable;
#define _PCD_GET_MODE_BOOL_PcdCpuPcieEnable  _gPcd_FixedAtBuild_PcdCpuPcieEnable
//#define _PCD_SET_MODE_BOOL_PcdCpuPcieEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdBiosGuardEnable  806U
#define _PCD_SIZE_PcdBiosGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdBiosGuardEnable  _PCD_SIZE_PcdBiosGuardEnable 
#define _PCD_VALUE_PcdBiosGuardEnable  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdBiosGuardEnable = _PCD_VALUE_PcdBiosGuardEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdBiosGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdBiosGuardEnable  _gPcd_FixedAtBuild_PcdBiosGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdBiosGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiBaseAddress  798U
#define _PCD_SIZE_PcdAcpiBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdAcpiBaseAddress  _PCD_SIZE_PcdAcpiBaseAddress 
#define _PCD_VALUE_PcdAcpiBaseAddress  0x1800U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiBaseAddress = _PCD_VALUE_PcdAcpiBaseAddress;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiBaseAddress;
#define _PCD_GET_MODE_16_PcdAcpiBaseAddress  _gPcd_FixedAtBuild_PcdAcpiBaseAddress
//#define _PCD_SET_MODE_16_PcdAcpiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiHpetBaseAddress  842U
#define _PCD_SIZE_PcdSiHpetBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdSiHpetBaseAddress  _PCD_SIZE_PcdSiHpetBaseAddress 
#define _PCD_VALUE_PcdSiHpetBaseAddress  0xFED00000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSiHpetBaseAddress = _PCD_VALUE_PcdSiHpetBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSiHpetBaseAddress;
#define _PCD_GET_MODE_32_PcdSiHpetBaseAddress  _gPcd_FixedAtBuild_PcdSiHpetBaseAddress
//#define _PCD_SET_MODE_32_PcdSiHpetBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiIoApicBaseAddress  843U
#define _PCD_SIZE_PcdSiIoApicBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdSiIoApicBaseAddress  _PCD_SIZE_PcdSiIoApicBaseAddress 
#define _PCD_VALUE_PcdSiIoApicBaseAddress  0xFEC00000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSiIoApicBaseAddress = _PCD_VALUE_PcdSiIoApicBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSiIoApicBaseAddress;
#define _PCD_GET_MODE_32_PcdSiIoApicBaseAddress  _gPcd_FixedAtBuild_PcdSiIoApicBaseAddress
//#define _PCD_SET_MODE_32_PcdSiIoApicBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTcoBaseAddress  867U
#define _PCD_SIZE_PcdTcoBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdTcoBaseAddress  _PCD_SIZE_PcdTcoBaseAddress 
#define _PCD_VALUE_PcdTcoBaseAddress  0x400U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdTcoBaseAddress = _PCD_VALUE_PcdTcoBaseAddress;
extern const  UINT16  _gPcd_FixedAtBuild_PcdTcoBaseAddress;
#define _PCD_GET_MODE_16_PcdTcoBaseAddress  _gPcd_FixedAtBuild_PcdTcoBaseAddress
//#define _PCD_SET_MODE_16_PcdTcoBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTraceHubDebugLibMaster  869U
#define _PCD_SIZE_PcdTraceHubDebugLibMaster 4
#define _PCD_GET_MODE_SIZE_PcdTraceHubDebugLibMaster  _PCD_SIZE_PcdTraceHubDebugLibMaster 
#define _PCD_VALUE_PcdTraceHubDebugLibMaster  0x48U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdTraceHubDebugLibMaster = _PCD_VALUE_PcdTraceHubDebugLibMaster;
extern const  UINT32  _gPcd_FixedAtBuild_PcdTraceHubDebugLibMaster;
#define _PCD_GET_MODE_32_PcdTraceHubDebugLibMaster  _gPcd_FixedAtBuild_PcdTraceHubDebugLibMaster
//#define _PCD_SET_MODE_32_PcdTraceHubDebugLibMaster  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTraceHubDebugLibChannel  868U
#define _PCD_SIZE_PcdTraceHubDebugLibChannel 4
#define _PCD_GET_MODE_SIZE_PcdTraceHubDebugLibChannel  _PCD_SIZE_PcdTraceHubDebugLibChannel 
#define _PCD_VALUE_PcdTraceHubDebugLibChannel  0xEU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdTraceHubDebugLibChannel = _PCD_VALUE_PcdTraceHubDebugLibChannel;
extern const  UINT32  _gPcd_FixedAtBuild_PcdTraceHubDebugLibChannel;
#define _PCD_GET_MODE_32_PcdTraceHubDebugLibChannel  _gPcd_FixedAtBuild_PcdTraceHubDebugLibChannel
//#define _PCD_SET_MODE_32_PcdTraceHubDebugLibChannel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDebugPrintErrorLevel  675U
#define _PCD_SIZE_PcdDebugPrintErrorLevel 4
#define _PCD_GET_MODE_SIZE_PcdDebugPrintErrorLevel  _PCD_SIZE_PcdDebugPrintErrorLevel 
#define _PCD_VALUE_PcdDebugPrintErrorLevel  0x80000044U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel = _PCD_VALUE_PcdDebugPrintErrorLevel;
extern const  UINT32  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel;
#define _PCD_GET_MODE_32_PcdDebugPrintErrorLevel  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel
//#define _PCD_SET_MODE_32_PcdDebugPrintErrorLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPostCodePropertyMask  686U
#define _PCD_SIZE_PcdPostCodePropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdPostCodePropertyMask  _PCD_SIZE_PcdPostCodePropertyMask 
#define _PCD_VALUE_PcdPostCodePropertyMask  0x08U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdPostCodePropertyMask = _PCD_VALUE_PcdPostCodePropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdPostCodePropertyMask;
#define _PCD_GET_MODE_8_PcdPostCodePropertyMask  _gPcd_FixedAtBuild_PcdPostCodePropertyMask
//#define _PCD_SET_MODE_8_PcdPostCodePropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdReportStatusCodePropertyMask  687U
#define _PCD_SIZE_PcdReportStatusCodePropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdReportStatusCodePropertyMask  _PCD_SIZE_PcdReportStatusCodePropertyMask 
#define _PCD_VALUE_PcdReportStatusCodePropertyMask  0x07U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask = _PCD_VALUE_PcdReportStatusCodePropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask;
#define _PCD_GET_MODE_8_PcdReportStatusCodePropertyMask  _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask
//#define _PCD_SET_MODE_8_PcdReportStatusCodePropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMaximumAsciiStringLength  680U
#define _PCD_SIZE_PcdMaximumAsciiStringLength 4
#define _PCD_GET_MODE_SIZE_PcdMaximumAsciiStringLength  _PCD_SIZE_PcdMaximumAsciiStringLength 
#define _PCD_VALUE_PcdMaximumAsciiStringLength  1000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMaximumAsciiStringLength = _PCD_VALUE_PcdMaximumAsciiStringLength;
extern const  UINT32  _gPcd_FixedAtBuild_PcdMaximumAsciiStringLength;
#define _PCD_GET_MODE_32_PcdMaximumAsciiStringLength  _gPcd_FixedAtBuild_PcdMaximumAsciiStringLength
//#define _PCD_SET_MODE_32_PcdMaximumAsciiStringLength  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMaximumUnicodeStringLength  683U
#define _PCD_SIZE_PcdMaximumUnicodeStringLength 4
#define _PCD_GET_MODE_SIZE_PcdMaximumUnicodeStringLength  _PCD_SIZE_PcdMaximumUnicodeStringLength 
#define _PCD_VALUE_PcdMaximumUnicodeStringLength  1000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMaximumUnicodeStringLength = _PCD_VALUE_PcdMaximumUnicodeStringLength;
extern const  UINT32  _gPcd_FixedAtBuild_PcdMaximumUnicodeStringLength;
#define _PCD_GET_MODE_32_PcdMaximumUnicodeStringLength  _gPcd_FixedAtBuild_PcdMaximumUnicodeStringLength
//#define _PCD_SET_MODE_32_PcdMaximumUnicodeStringLength  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMaximumDevicePathNodeCount  681U
#define _PCD_SIZE_PcdMaximumDevicePathNodeCount 4
#define _PCD_GET_MODE_SIZE_PcdMaximumDevicePathNodeCount  _PCD_SIZE_PcdMaximumDevicePathNodeCount 
#define _PCD_VALUE_PcdMaximumDevicePathNodeCount  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMaximumDevicePathNodeCount = _PCD_VALUE_PcdMaximumDevicePathNodeCount;
extern const  UINT32  _gPcd_FixedAtBuild_PcdMaximumDevicePathNodeCount;
#define _PCD_GET_MODE_32_PcdMaximumDevicePathNodeCount  _gPcd_FixedAtBuild_PcdMaximumDevicePathNodeCount
//#define _PCD_SET_MODE_32_PcdMaximumDevicePathNodeCount  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPerformanceLibraryPropertyMask  685U
#define _PCD_SIZE_PcdPerformanceLibraryPropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdPerformanceLibraryPropertyMask  _PCD_SIZE_PcdPerformanceLibraryPropertyMask 
#define _PCD_VALUE_PcdPerformanceLibraryPropertyMask  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdPerformanceLibraryPropertyMask = _PCD_VALUE_PcdPerformanceLibraryPropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdPerformanceLibraryPropertyMask;
#define _PCD_GET_MODE_8_PcdPerformanceLibraryPropertyMask  _gPcd_FixedAtBuild_PcdPerformanceLibraryPropertyMask
//#define _PCD_SET_MODE_8_PcdPerformanceLibraryPropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdVerifyNodeInList  699U
#define _PCD_SIZE_PcdVerifyNodeInList 1
#define _PCD_GET_MODE_SIZE_PcdVerifyNodeInList  _PCD_SIZE_PcdVerifyNodeInList 
#define _PCD_VALUE_PcdVerifyNodeInList  ((BOOLEAN)0U)
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdVerifyNodeInList = _PCD_VALUE_PcdVerifyNodeInList;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdVerifyNodeInList;
#define _PCD_GET_MODE_BOOL_PcdVerifyNodeInList  _gPcd_FixedAtBuild_PcdVerifyNodeInList
//#define _PCD_SET_MODE_BOOL_PcdVerifyNodeInList  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMaximumLinkedListLength  682U
#define _PCD_SIZE_PcdMaximumLinkedListLength 4
#define _PCD_GET_MODE_SIZE_PcdMaximumLinkedListLength  _PCD_SIZE_PcdMaximumLinkedListLength 
#define _PCD_VALUE_PcdMaximumLinkedListLength  1000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMaximumLinkedListLength = _PCD_VALUE_PcdMaximumLinkedListLength;
extern const  UINT32  _gPcd_FixedAtBuild_PcdMaximumLinkedListLength;
#define _PCD_GET_MODE_32_PcdMaximumLinkedListLength  _gPcd_FixedAtBuild_PcdMaximumLinkedListLength
//#define _PCD_SET_MODE_32_PcdMaximumLinkedListLength  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdControlFlowEnforcementPropertyMask  673U
#define _PCD_SIZE_PcdControlFlowEnforcementPropertyMask 4
#define _PCD_GET_MODE_SIZE_PcdControlFlowEnforcementPropertyMask  _PCD_SIZE_PcdControlFlowEnforcementPropertyMask 
#define _PCD_VALUE_PcdControlFlowEnforcementPropertyMask  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdControlFlowEnforcementPropertyMask = _PCD_VALUE_PcdControlFlowEnforcementPropertyMask;
extern const  UINT32  _gPcd_FixedAtBuild_PcdControlFlowEnforcementPropertyMask;
#define _PCD_GET_MODE_32_PcdControlFlowEnforcementPropertyMask  _gPcd_FixedAtBuild_PcdControlFlowEnforcementPropertyMask
//#define _PCD_SET_MODE_32_PcdControlFlowEnforcementPropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSpeculationBarrierType  688U
#define _PCD_SIZE_PcdSpeculationBarrierType 1
#define _PCD_GET_MODE_SIZE_PcdSpeculationBarrierType  _PCD_SIZE_PcdSpeculationBarrierType 
#define _PCD_VALUE_PcdSpeculationBarrierType  0x01U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSpeculationBarrierType = _PCD_VALUE_PcdSpeculationBarrierType;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSpeculationBarrierType;
#define _PCD_GET_MODE_8_PcdSpeculationBarrierType  _gPcd_FixedAtBuild_PcdSpeculationBarrierType
//#define _PCD_SET_MODE_8_PcdSpeculationBarrierType  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_AmiPcdAcpiIoPortBaseAddress  548U
#define _PCD_SIZE_AmiPcdAcpiIoPortBaseAddress 2
#define _PCD_GET_MODE_SIZE_AmiPcdAcpiIoPortBaseAddress  _PCD_SIZE_AmiPcdAcpiIoPortBaseAddress 
#define _PCD_VALUE_AmiPcdAcpiIoPortBaseAddress  0x1800U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_AmiPcdAcpiIoPortBaseAddress = _PCD_VALUE_AmiPcdAcpiIoPortBaseAddress;
extern const  UINT16  _gPcd_FixedAtBuild_AmiPcdAcpiIoPortBaseAddress;
#define _PCD_GET_MODE_16_AmiPcdAcpiIoPortBaseAddress  _gPcd_FixedAtBuild_AmiPcdAcpiIoPortBaseAddress
//#define _PCD_SET_MODE_16_AmiPcdAcpiIoPortBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDebugClearMemoryValue  674U
#define _PCD_SIZE_PcdDebugClearMemoryValue 1
#define _PCD_GET_MODE_SIZE_PcdDebugClearMemoryValue  _PCD_SIZE_PcdDebugClearMemoryValue 
#define _PCD_VALUE_PcdDebugClearMemoryValue  0xAFU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdDebugClearMemoryValue = _PCD_VALUE_PcdDebugClearMemoryValue;
extern const  UINT8  _gPcd_FixedAtBuild_PcdDebugClearMemoryValue;
#define _PCD_GET_MODE_8_PcdDebugClearMemoryValue  _gPcd_FixedAtBuild_PcdDebugClearMemoryValue
//#define _PCD_SET_MODE_8_PcdDebugClearMemoryValue  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDebugPropertyMask  676U
#define _PCD_SIZE_PcdDebugPropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdDebugPropertyMask  _PCD_SIZE_PcdDebugPropertyMask 
#define _PCD_VALUE_PcdDebugPropertyMask  0x00U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdDebugPropertyMask = _PCD_VALUE_PcdDebugPropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdDebugPropertyMask;
#define _PCD_GET_MODE_8_PcdDebugPropertyMask  _gPcd_FixedAtBuild_PcdDebugPropertyMask
//#define _PCD_SET_MODE_8_PcdDebugPropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFixedDebugPrintErrorLevel  679U
#define _PCD_SIZE_PcdFixedDebugPrintErrorLevel 4
#define _PCD_GET_MODE_SIZE_PcdFixedDebugPrintErrorLevel  _PCD_SIZE_PcdFixedDebugPrintErrorLevel 
#define _PCD_VALUE_PcdFixedDebugPrintErrorLevel  0xFFFFFFFFU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFixedDebugPrintErrorLevel = _PCD_VALUE_PcdFixedDebugPrintErrorLevel;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFixedDebugPrintErrorLevel;
#define _PCD_GET_MODE_32_PcdFixedDebugPrintErrorLevel  _gPcd_FixedAtBuild_PcdFixedDebugPrintErrorLevel
//#define _PCD_SET_MODE_32_PcdFixedDebugPrintErrorLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDriverDiagnosticsDisable  678U
#define _PCD_SIZE_PcdDriverDiagnosticsDisable 1
#define _PCD_GET_MODE_SIZE_PcdDriverDiagnosticsDisable  _PCD_SIZE_PcdDriverDiagnosticsDisable 
#define _PCD_VALUE_PcdDriverDiagnosticsDisable  ((BOOLEAN)0U)
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdDriverDiagnosticsDisable = _PCD_VALUE_PcdDriverDiagnosticsDisable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdDriverDiagnosticsDisable;
#define _PCD_GET_MODE_BOOL_PcdDriverDiagnosticsDisable  _gPcd_FixedAtBuild_PcdDriverDiagnosticsDisable
//#define _PCD_SET_MODE_BOOL_PcdDriverDiagnosticsDisable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdComponentNameDisable  672U
#define _PCD_SIZE_PcdComponentNameDisable 1
#define _PCD_GET_MODE_SIZE_PcdComponentNameDisable  _PCD_SIZE_PcdComponentNameDisable 
#define _PCD_VALUE_PcdComponentNameDisable  ((BOOLEAN)0U)
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdComponentNameDisable = _PCD_VALUE_PcdComponentNameDisable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdComponentNameDisable;
#define _PCD_GET_MODE_BOOL_PcdComponentNameDisable  _gPcd_FixedAtBuild_PcdComponentNameDisable
//#define _PCD_SET_MODE_BOOL_PcdComponentNameDisable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDriverDiagnostics2Disable  677U
#define _PCD_SIZE_PcdDriverDiagnostics2Disable 1
#define _PCD_GET_MODE_SIZE_PcdDriverDiagnostics2Disable  _PCD_SIZE_PcdDriverDiagnostics2Disable 
#define _PCD_VALUE_PcdDriverDiagnostics2Disable  ((BOOLEAN)0U)
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdDriverDiagnostics2Disable = _PCD_VALUE_PcdDriverDiagnostics2Disable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdDriverDiagnostics2Disable;
#define _PCD_GET_MODE_BOOL_PcdDriverDiagnostics2Disable  _gPcd_FixedAtBuild_PcdDriverDiagnostics2Disable
//#define _PCD_SET_MODE_BOOL_PcdDriverDiagnostics2Disable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdComponentName2Disable  671U
#define _PCD_SIZE_PcdComponentName2Disable 1
#define _PCD_GET_MODE_SIZE_PcdComponentName2Disable  _PCD_SIZE_PcdComponentName2Disable 
#define _PCD_VALUE_PcdComponentName2Disable  ((BOOLEAN)0U)
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdComponentName2Disable = _PCD_VALUE_PcdComponentName2Disable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdComponentName2Disable;
#define _PCD_GET_MODE_BOOL_PcdComponentName2Disable  _gPcd_FixedAtBuild_PcdComponentName2Disable
//#define _PCD_SET_MODE_BOOL_PcdComponentName2Disable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdUgaConsumeSupport  698U
#define _PCD_SIZE_PcdUgaConsumeSupport 1
#define _PCD_GET_MODE_SIZE_PcdUgaConsumeSupport  _PCD_SIZE_PcdUgaConsumeSupport 
#define _PCD_VALUE_PcdUgaConsumeSupport  ((BOOLEAN)1U)
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdUgaConsumeSupport = _PCD_VALUE_PcdUgaConsumeSupport;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdUgaConsumeSupport;
#define _PCD_GET_MODE_BOOL_PcdUgaConsumeSupport  _gPcd_FixedAtBuild_PcdUgaConsumeSupport
//#define _PCD_SET_MODE_BOOL_PcdUgaConsumeSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdUefiLibMaxPrintBufferSize  696U
#define _PCD_SIZE_PcdUefiLibMaxPrintBufferSize 4
#define _PCD_GET_MODE_SIZE_PcdUefiLibMaxPrintBufferSize  _PCD_SIZE_PcdUefiLibMaxPrintBufferSize 
#define _PCD_VALUE_PcdUefiLibMaxPrintBufferSize  320U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdUefiLibMaxPrintBufferSize = _PCD_VALUE_PcdUefiLibMaxPrintBufferSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdUefiLibMaxPrintBufferSize;
#define _PCD_GET_MODE_32_PcdUefiLibMaxPrintBufferSize  _gPcd_FixedAtBuild_PcdUefiLibMaxPrintBufferSize
//#define _PCD_SET_MODE_32_PcdUefiLibMaxPrintBufferSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPciBusNumber  745U
#define _PCD_SIZE_PcdAcpiIoPciBusNumber 1
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPciBusNumber  _PCD_SIZE_PcdAcpiIoPciBusNumber 
#define _PCD_VALUE_PcdAcpiIoPciBusNumber  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdAcpiIoPciBusNumber = _PCD_VALUE_PcdAcpiIoPciBusNumber;
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiIoPciBusNumber;
#define _PCD_GET_MODE_8_PcdAcpiIoPciBusNumber  _gPcd_FixedAtBuild_PcdAcpiIoPciBusNumber
//#define _PCD_SET_MODE_8_PcdAcpiIoPciBusNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPciDeviceNumber  746U
#define _PCD_SIZE_PcdAcpiIoPciDeviceNumber 1
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPciDeviceNumber  _PCD_SIZE_PcdAcpiIoPciDeviceNumber 
#define _PCD_VALUE_PcdAcpiIoPciDeviceNumber  0x1FU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdAcpiIoPciDeviceNumber = _PCD_VALUE_PcdAcpiIoPciDeviceNumber;
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiIoPciDeviceNumber;
#define _PCD_GET_MODE_8_PcdAcpiIoPciDeviceNumber  _gPcd_FixedAtBuild_PcdAcpiIoPciDeviceNumber
//#define _PCD_SET_MODE_8_PcdAcpiIoPciDeviceNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPciFunctionNumber  748U
#define _PCD_SIZE_PcdAcpiIoPciFunctionNumber 1
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPciFunctionNumber  _PCD_SIZE_PcdAcpiIoPciFunctionNumber 
#define _PCD_VALUE_PcdAcpiIoPciFunctionNumber  0x2U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdAcpiIoPciFunctionNumber = _PCD_VALUE_PcdAcpiIoPciFunctionNumber;
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiIoPciFunctionNumber;
#define _PCD_GET_MODE_8_PcdAcpiIoPciFunctionNumber  _gPcd_FixedAtBuild_PcdAcpiIoPciFunctionNumber
//#define _PCD_SET_MODE_8_PcdAcpiIoPciFunctionNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPciEnableRegisterOffset  747U
#define _PCD_SIZE_PcdAcpiIoPciEnableRegisterOffset 2
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPciEnableRegisterOffset  _PCD_SIZE_PcdAcpiIoPciEnableRegisterOffset 
#define _PCD_VALUE_PcdAcpiIoPciEnableRegisterOffset  0x44U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiIoPciEnableRegisterOffset = _PCD_VALUE_PcdAcpiIoPciEnableRegisterOffset;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiIoPciEnableRegisterOffset;
#define _PCD_GET_MODE_16_PcdAcpiIoPciEnableRegisterOffset  _gPcd_FixedAtBuild_PcdAcpiIoPciEnableRegisterOffset
//#define _PCD_SET_MODE_16_PcdAcpiIoPciEnableRegisterOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoBarEnableMask  743U
#define _PCD_SIZE_PcdAcpiIoBarEnableMask 1
#define _PCD_GET_MODE_SIZE_PcdAcpiIoBarEnableMask  _PCD_SIZE_PcdAcpiIoBarEnableMask 
#define _PCD_VALUE_PcdAcpiIoBarEnableMask  0x80U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdAcpiIoBarEnableMask = _PCD_VALUE_PcdAcpiIoBarEnableMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdAcpiIoBarEnableMask;
#define _PCD_GET_MODE_8_PcdAcpiIoBarEnableMask  _gPcd_FixedAtBuild_PcdAcpiIoBarEnableMask
//#define _PCD_SET_MODE_8_PcdAcpiIoBarEnableMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPciBarRegisterOffset  744U
#define _PCD_SIZE_PcdAcpiIoPciBarRegisterOffset 2
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPciBarRegisterOffset  _PCD_SIZE_PcdAcpiIoPciBarRegisterOffset 
#define _PCD_VALUE_PcdAcpiIoPciBarRegisterOffset  0x00U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiIoPciBarRegisterOffset = _PCD_VALUE_PcdAcpiIoPciBarRegisterOffset;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiIoPciBarRegisterOffset;
#define _PCD_GET_MODE_16_PcdAcpiIoPciBarRegisterOffset  _gPcd_FixedAtBuild_PcdAcpiIoPciBarRegisterOffset
//#define _PCD_SET_MODE_16_PcdAcpiIoPciBarRegisterOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPortBaseAddress  749U
#define _PCD_SIZE_PcdAcpiIoPortBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPortBaseAddress  _PCD_SIZE_PcdAcpiIoPortBaseAddress 
#define _PCD_VALUE_PcdAcpiIoPortBaseAddress  0x1800U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddress = _PCD_VALUE_PcdAcpiIoPortBaseAddress;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddress;
#define _PCD_GET_MODE_16_PcdAcpiIoPortBaseAddress  _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddress
//#define _PCD_SET_MODE_16_PcdAcpiIoPortBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiPm1TmrOffset  751U
#define _PCD_SIZE_PcdAcpiPm1TmrOffset 2
#define _PCD_GET_MODE_SIZE_PcdAcpiPm1TmrOffset  _PCD_SIZE_PcdAcpiPm1TmrOffset 
#define _PCD_VALUE_PcdAcpiPm1TmrOffset  0x08U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiPm1TmrOffset = _PCD_VALUE_PcdAcpiPm1TmrOffset;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiPm1TmrOffset;
#define _PCD_GET_MODE_16_PcdAcpiPm1TmrOffset  _gPcd_FixedAtBuild_PcdAcpiPm1TmrOffset
//#define _PCD_SET_MODE_16_PcdAcpiPm1TmrOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAcpiIoPortBaseAddressMask  750U
#define _PCD_SIZE_PcdAcpiIoPortBaseAddressMask 2
#define _PCD_GET_MODE_SIZE_PcdAcpiIoPortBaseAddressMask  _PCD_SIZE_PcdAcpiIoPortBaseAddressMask 
#define _PCD_VALUE_PcdAcpiIoPortBaseAddressMask  0xFFFCU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddressMask = _PCD_VALUE_PcdAcpiIoPortBaseAddressMask;
extern const  UINT16  _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddressMask;
#define _PCD_GET_MODE_16_PcdAcpiIoPortBaseAddressMask  _gPcd_FixedAtBuild_PcdAcpiIoPortBaseAddressMask
//#define _PCD_SET_MODE_16_PcdAcpiIoPortBaseAddressMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSetupConfigPatchTable  450U
#define _PCD_GET_MODE_64_PcdSetupConfigPatchTable  LibPcdGet64(_PCD_TOKEN_PcdSetupConfigPatchTable)
#define _PCD_GET_MODE_SIZE_PcdSetupConfigPatchTable  LibPcdGetSize(_PCD_TOKEN_PcdSetupConfigPatchTable)
#define _PCD_SET_MODE_64_PcdSetupConfigPatchTable(Value)  LibPcdSet64(_PCD_TOKEN_PcdSetupConfigPatchTable, (Value))
#define _PCD_SET_MODE_64_S_PcdSetupConfigPatchTable(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSetupConfigPatchTable, (Value))

#define _PCD_TOKEN_PcdSetupConfigPatchTableSize  451U
#define _PCD_GET_MODE_64_PcdSetupConfigPatchTableSize  LibPcdGet64(_PCD_TOKEN_PcdSetupConfigPatchTableSize)
#define _PCD_GET_MODE_SIZE_PcdSetupConfigPatchTableSize  LibPcdGetSize(_PCD_TOKEN_PcdSetupConfigPatchTableSize)
#define _PCD_SET_MODE_64_PcdSetupConfigPatchTableSize(Value)  LibPcdSet64(_PCD_TOKEN_PcdSetupConfigPatchTableSize, (Value))
#define _PCD_SET_MODE_64_S_PcdSetupConfigPatchTableSize(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSetupConfigPatchTableSize, (Value))

#define _PCD_TOKEN_PcdSaSetupConfigPatchTable  448U
#define _PCD_GET_MODE_64_PcdSaSetupConfigPatchTable  LibPcdGet64(_PCD_TOKEN_PcdSaSetupConfigPatchTable)
#define _PCD_GET_MODE_SIZE_PcdSaSetupConfigPatchTable  LibPcdGetSize(_PCD_TOKEN_PcdSaSetupConfigPatchTable)
#define _PCD_SET_MODE_64_PcdSaSetupConfigPatchTable(Value)  LibPcdSet64(_PCD_TOKEN_PcdSaSetupConfigPatchTable, (Value))
#define _PCD_SET_MODE_64_S_PcdSaSetupConfigPatchTable(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSaSetupConfigPatchTable, (Value))

#define _PCD_TOKEN_PcdSaSetupConfigPatchTableSize  449U
#define _PCD_GET_MODE_64_PcdSaSetupConfigPatchTableSize  LibPcdGet64(_PCD_TOKEN_PcdSaSetupConfigPatchTableSize)
#define _PCD_GET_MODE_SIZE_PcdSaSetupConfigPatchTableSize  LibPcdGetSize(_PCD_TOKEN_PcdSaSetupConfigPatchTableSize)
#define _PCD_SET_MODE_64_PcdSaSetupConfigPatchTableSize(Value)  LibPcdSet64(_PCD_TOKEN_PcdSaSetupConfigPatchTableSize, (Value))
#define _PCD_SET_MODE_64_S_PcdSaSetupConfigPatchTableSize(Value)  LibPcdSet64S(_PCD_TOKEN_PcdSaSetupConfigPatchTableSize, (Value))

#define _PCD_TOKEN_PcdCpuSetupConfigPatchTable  439U
#define _PCD_GET_MODE_64_PcdCpuSetupConfigPatchTable  LibPcdGet64(_PCD_TOKEN_PcdCpuSetupConfigPatchTable)
#define _PCD_GET_MODE_SIZE_PcdCpuSetupConfigPatchTable  LibPcdGetSize(_PCD_TOKEN_PcdCpuSetupConfigPatchTable)
#define _PCD_SET_MODE_64_PcdCpuSetupConfigPatchTable(Value)  LibPcdSet64(_PCD_TOKEN_PcdCpuSetupConfigPatchTable, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuSetupConfigPatchTable(Value)  LibPcdSet64S(_PCD_TOKEN_PcdCpuSetupConfigPatchTable, (Value))

#define _PCD_TOKEN_PcdCpuSetupConfigPatchTableSize  440U
#define _PCD_GET_MODE_64_PcdCpuSetupConfigPatchTableSize  LibPcdGet64(_PCD_TOKEN_PcdCpuSetupConfigPatchTableSize)
#define _PCD_GET_MODE_SIZE_PcdCpuSetupConfigPatchTableSize  LibPcdGetSize(_PCD_TOKEN_PcdCpuSetupConfigPatchTableSize)
#define _PCD_SET_MODE_64_PcdCpuSetupConfigPatchTableSize(Value)  LibPcdSet64(_PCD_TOKEN_PcdCpuSetupConfigPatchTableSize, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuSetupConfigPatchTableSize(Value)  LibPcdSet64S(_PCD_TOKEN_PcdCpuSetupConfigPatchTableSize, (Value))

#define _PCD_TOKEN_PcdPchSetupConfigPatchTable  444U
#define _PCD_GET_MODE_64_PcdPchSetupConfigPatchTable  LibPcdGet64(_PCD_TOKEN_PcdPchSetupConfigPatchTable)
#define _PCD_GET_MODE_SIZE_PcdPchSetupConfigPatchTable  LibPcdGetSize(_PCD_TOKEN_PcdPchSetupConfigPatchTable)
#define _PCD_SET_MODE_64_PcdPchSetupConfigPatchTable(Value)  LibPcdSet64(_PCD_TOKEN_PcdPchSetupConfigPatchTable, (Value))
#define _PCD_SET_MODE_64_S_PcdPchSetupConfigPatchTable(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPchSetupConfigPatchTable, (Value))

#define _PCD_TOKEN_PcdPchSetupConfigPatchTableSize  445U
#define _PCD_GET_MODE_64_PcdPchSetupConfigPatchTableSize  LibPcdGet64(_PCD_TOKEN_PcdPchSetupConfigPatchTableSize)
#define _PCD_GET_MODE_SIZE_PcdPchSetupConfigPatchTableSize  LibPcdGetSize(_PCD_TOKEN_PcdPchSetupConfigPatchTableSize)
#define _PCD_SET_MODE_64_PcdPchSetupConfigPatchTableSize(Value)  LibPcdSet64(_PCD_TOKEN_PcdPchSetupConfigPatchTableSize, (Value))
#define _PCD_SET_MODE_64_S_PcdPchSetupConfigPatchTableSize(Value)  LibPcdSet64S(_PCD_TOKEN_PcdPchSetupConfigPatchTableSize, (Value))

#define _PCD_TOKEN_PcdMeSetupConfigPatchTable  442U
#define _PCD_GET_MODE_64_PcdMeSetupConfigPatchTable  LibPcdGet64(_PCD_TOKEN_PcdMeSetupConfigPatchTable)
#define _PCD_GET_MODE_SIZE_PcdMeSetupConfigPatchTable  LibPcdGetSize(_PCD_TOKEN_PcdMeSetupConfigPatchTable)
#define _PCD_SET_MODE_64_PcdMeSetupConfigPatchTable(Value)  LibPcdSet64(_PCD_TOKEN_PcdMeSetupConfigPatchTable, (Value))
#define _PCD_SET_MODE_64_S_PcdMeSetupConfigPatchTable(Value)  LibPcdSet64S(_PCD_TOKEN_PcdMeSetupConfigPatchTable, (Value))

#define _PCD_TOKEN_PcdMeSetupConfigPatchTableSize  443U
#define _PCD_GET_MODE_64_PcdMeSetupConfigPatchTableSize  LibPcdGet64(_PCD_TOKEN_PcdMeSetupConfigPatchTableSize)
#define _PCD_GET_MODE_SIZE_PcdMeSetupConfigPatchTableSize  LibPcdGetSize(_PCD_TOKEN_PcdMeSetupConfigPatchTableSize)
#define _PCD_SET_MODE_64_PcdMeSetupConfigPatchTableSize(Value)  LibPcdSet64(_PCD_TOKEN_PcdMeSetupConfigPatchTableSize, (Value))
#define _PCD_SET_MODE_64_S_PcdMeSetupConfigPatchTableSize(Value)  LibPcdSet64S(_PCD_TOKEN_PcdMeSetupConfigPatchTableSize, (Value))

#define _PCD_TOKEN_PcdResetOnMemoryTypeInformationChange  429U
#define _PCD_GET_MODE_BOOL_PcdResetOnMemoryTypeInformationChange  LibPcdGetBool(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange)
#define _PCD_GET_MODE_SIZE_PcdResetOnMemoryTypeInformationChange  LibPcdGetSize(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange)
#define _PCD_SET_MODE_BOOL_PcdResetOnMemoryTypeInformationChange(Value)  LibPcdSetBool(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdResetOnMemoryTypeInformationChange(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdResetOnMemoryTypeInformationChange, (Value))

#define _PCD_TOKEN_PcdErrorCodeSetVariable  614U
#define _PCD_SIZE_PcdErrorCodeSetVariable 4
#define _PCD_GET_MODE_SIZE_PcdErrorCodeSetVariable  _PCD_SIZE_PcdErrorCodeSetVariable 
#define _PCD_VALUE_PcdErrorCodeSetVariable  0x03058002U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdErrorCodeSetVariable = _PCD_VALUE_PcdErrorCodeSetVariable;
extern const  UINT32  _gPcd_FixedAtBuild_PcdErrorCodeSetVariable;
#define _PCD_GET_MODE_32_PcdErrorCodeSetVariable  _gPcd_FixedAtBuild_PcdErrorCodeSetVariable
//#define _PCD_SET_MODE_32_PcdErrorCodeSetVariable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdBootManagerMenuFile  601U
#define _PCD_VALUE_PcdBootManagerMenuFile  (VOID *)_gPcd_FixedAtBuild_PcdBootManagerMenuFile
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdBootManagerMenuFile[16] = { 0xdc, 0x5b, 0xc2, 0xee, 0xf2, 0x67, 0x95, 0x4d, 0xb1, 0xd5, 0xf8, 0x1b, 0x20, 0x39, 0xd1, 0x1d };
extern const UINT8 _gPcd_FixedAtBuild_PcdBootManagerMenuFile[16];
#define _PCD_GET_MODE_PTR_PcdBootManagerMenuFile  (VOID *)_gPcd_FixedAtBuild_PcdBootManagerMenuFile
#define _PCD_SIZE_PcdBootManagerMenuFile 16
#define _PCD_GET_MODE_SIZE_PcdBootManagerMenuFile  _PCD_SIZE_PcdBootManagerMenuFile 
GLOBAL_REMOVE_IF_UNREFERENCED const UINTN _gPcd_FixedAtBuild_Size_PcdBootManagerMenuFile = 16;
//#define _PCD_SET_MODE_PTR_PcdBootManagerMenuFile  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDriverHealthConfigureForm  610U
#define _PCD_VALUE_PcdDriverHealthConfigureForm  (VOID *)_gPcd_FixedAtBuild_PcdDriverHealthConfigureForm
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdDriverHealthConfigureForm[16] = { 0xf4, 0xd9, 0x96, 0x42, 0xfc, 0xf6, 0xde, 0x4d, 0x86, 0x85, 0x8c, 0xe2, 0xd7, 0x9d, 0x90, 0xf0 };
extern const UINT8 _gPcd_FixedAtBuild_PcdDriverHealthConfigureForm[16];
#define _PCD_GET_MODE_PTR_PcdDriverHealthConfigureForm  (VOID *)_gPcd_FixedAtBuild_PcdDriverHealthConfigureForm
#define _PCD_SIZE_PcdDriverHealthConfigureForm 16
#define _PCD_GET_MODE_SIZE_PcdDriverHealthConfigureForm  _PCD_SIZE_PcdDriverHealthConfigureForm 
GLOBAL_REMOVE_IF_UNREFERENCED const UINTN _gPcd_FixedAtBuild_Size_PcdDriverHealthConfigureForm = 16;
//#define _PCD_SET_MODE_PTR_PcdDriverHealthConfigureForm  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMaxRepairCount  633U
#define _PCD_SIZE_PcdMaxRepairCount 4
#define _PCD_GET_MODE_SIZE_PcdMaxRepairCount  _PCD_SIZE_PcdMaxRepairCount 
#define _PCD_VALUE_PcdMaxRepairCount  0x00U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMaxRepairCount = _PCD_VALUE_PcdMaxRepairCount;
extern const  UINT32  _gPcd_FixedAtBuild_PcdMaxRepairCount;
#define _PCD_GET_MODE_32_PcdMaxRepairCount  _gPcd_FixedAtBuild_PcdMaxRepairCount
//#define _PCD_SET_MODE_32_PcdMaxRepairCount  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD


EFI_STATUS
EFIAPI
UefiBootServicesTableLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );

EFI_STATUS
EFIAPI
UefiRuntimeServicesTableLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );

EFI_STATUS
EFIAPI
AmiCspLibDxeConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );

EFI_STATUS
EFIAPI
UefiLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );

EFI_STATUS
EFIAPI
HobLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );

EFI_STATUS
EFIAPI
DxeAcpiTimerLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );

EFI_STATUS
EFIAPI
__wchar_construct (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );

RETURN_STATUS
EFIAPI
BaseResetSystemLibConstructor (
  VOID
  );

EFI_STATUS
EFIAPI
UefiHiiServicesLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );

RETURN_STATUS
EFIAPI
MeUtilsLibConstructor (
  VOID
  );

EFI_STATUS
EFIAPI
DxeServicesTableLibConstructor (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


VOID
EFIAPI
ProcessLibraryConstructorList (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS  Status;

  Status = UefiBootServicesTableLibConstructor (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

  Status = UefiRuntimeServicesTableLibConstructor (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

  Status = AmiCspLibDxeConstructor (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

  Status = UefiLibConstructor (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

  Status = HobLibConstructor (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

  Status = DxeAcpiTimerLibConstructor (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

  Status = __wchar_construct (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

  Status = BaseResetSystemLibConstructor ();
  ASSERT_RETURN_ERROR (Status);

  Status = UefiHiiServicesLibConstructor (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

  Status = MeUtilsLibConstructor ();
  ASSERT_RETURN_ERROR (Status);

  Status = DxeServicesTableLibConstructor (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

}


EFI_STATUS
EFIAPI
__wchar_deconstruct (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );


VOID
EFIAPI
ProcessLibraryDestructorList (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{
  EFI_STATUS  Status;

  Status = __wchar_deconstruct (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

}

const UINT32 _gUefiDriverRevision = 0x00000000U;
const UINT32 _gDxeRevision = 0x00000000U;


EFI_STATUS
EFIAPI
ProcessModuleEntryPointList (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )

{
  return MiniSetupApplication (ImageHandle, SystemTable);
}

VOID
EFIAPI
ExitDriver (
  IN EFI_STATUS  Status
  )
{
  if (EFI_ERROR (Status)) {
    ProcessLibraryDestructorList (gImageHandle, gST);
  }
  gBS->Exit (gImageHandle, Status, 0, NULL);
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
