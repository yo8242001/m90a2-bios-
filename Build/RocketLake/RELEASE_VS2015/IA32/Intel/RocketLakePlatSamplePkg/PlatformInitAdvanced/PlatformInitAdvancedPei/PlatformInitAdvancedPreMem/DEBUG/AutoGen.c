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


GLOBAL_REMOVE_IF_UNREFERENCED GUID gEfiCallerIdGuid = {0x56BBC314, 0xB442, 0x4D5A, {0xBA, 0x5C, 0xD8, 0x42, 0xDA, 0xFD, 0xBB, 0x24}};

GLOBAL_REMOVE_IF_UNREFERENCED CHAR8 *gEfiCallerBaseName = "PlatformInitAdvancedPreMem";

// Guids
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuSetupVariableGuid = {0xb08f97ff, 0xe6e8, 0x4193, {0xa9, 0x97, 0x5e, 0x9e, 0x9b, 0xa,  0xdb, 0x32}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFastBootFunctionEnabledHobGuid = {0x019fb1ca, 0xd411, 0x4948, {0xb7, 0x3c, 0x4c, 0x05, 0x4a, 0xba, 0x9e, 0x8e}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gDebugConfigHobGuid = {0x2f6a6bb7, 0x9dc7, 0x4bf6, {0x94, 0x04, 0x22, 0x70, 0xc0, 0xe3, 0xbe, 0x2f}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTcoWdtHobGuid = { 0x3e405418, 0x0d8c, 0x4f1a, { 0xb0, 0x55, 0xbe, 0xf9, 0x08, 0x41, 0x46, 0x8d }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFastBootExceptionInfoHobGuid = {0x4ed88276, 0xd4df, 0x4d03, {0x86, 0x61, 0x29, 0x58, 0x01, 0xb2, 0xda, 0x58}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gDebugConfigVariableGuid = {0xDE0A5E74, 0x4E3E, 0x3D96, {0xA4, 0x40, 0x2C, 0x96, 0xEC, 0xBD, 0x3C, 0x97}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchSetupVariableGuid = {0x4570b7f1, 0xade8, 0x4943, {0x8d, 0xc3, 0x40, 0x64, 0x72, 0x84, 0x23, 0x84}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSetupVariableGuid = {0xEC87D643, 0xEBA4, 0x4BB5, { 0xA1, 0xE5, 0x3F, 0x3E, 0x36, 0xB2, 0x0D, 0xA9}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSaSetupVariableGuid = {0x72c5e28c, 0x7783, 0x43a1, {0x87, 0x67, 0xfa, 0xd7, 0x3f, 0xcc, 0xaf, 0xa4}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGlobalVariableGuid = { 0x8BE4DF61, 0x93CA, 0x11D2, { 0xAA, 0x0D, 0x00, 0xE0, 0x98, 0x03, 0x2B, 0x8C }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSysFwUpdateProgressGuid = {0xf92b8157, 0xc647, 0x44d7, {0x8d, 0x94, 0x81, 0x7d, 0x18, 0xa2, 0x76, 0xdc}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFvTsnMacAddressGuid = {0x1A803C55, 0xF034, 0x4E60, {0xAD, 0x9E, 0x9D, 0x3F, 0x32, 0xCE, 0x27, 0x3C}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeDisabledEventHobGuid = {0x1500b6a7, 0xb82f, 0x456b, {0xba, 0x2b, 0x4, 0x72, 0x41, 0x6, 0xf, 0x7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdePkgTokenSpaceGuid = { 0x914AEBE7, 0x4635, 0x459b, { 0xAA, 0x1C, 0x11, 0xE2, 0x19, 0xB0, 0x3A, 0x10 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIntelFsp2WrapperTokenSpaceGuid = { 0xa34cf082, 0xf50, 0x4f0d,  { 0x89, 0x8a, 0x3d, 0x39, 0x30, 0x2b, 0xc5, 0x1e } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPlatformModuleTokenSpaceGuid = {0x69d13bf0, 0xaf91, 0x4d96, {0xaa, 0x9f, 0x21, 0x84, 0xc5, 0xce, 0x3b, 0xc0}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBoardModuleTokenSpaceGuid = {0x72d1fff7, 0xa42a, 0x4219, {0xb9, 0x95, 0x5a, 0x67, 0x53, 0x6e, 0xa4, 0x2a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPkgTokenSpaceGuid = {0x977c97c1, 0x47e1, 0x4b6b, {0x96, 0x69, 0x43, 0x66, 0x99, 0xcb, 0xe4, 0x5b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSecurityPkgTokenSpaceGuid = { 0xd3fb176, 0x9569, 0x4d51, { 0xa3, 0xef, 0x7d, 0x61, 0xc6, 0x4f, 0xea, 0xba }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdeModulePkgTokenSpaceGuid = { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gUefiCpuPkgTokenSpaceGuid = { 0xac05bf33, 0x995a, 0x4ed4, { 0xaa, 0xb8, 0xef, 0x7a, 0xe8, 0xf, 0x5c, 0xb0 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiS3SmmInitDoneGuid = { 0x8f9d4825, 0x797d, 0x48fc, { 0x84, 0x71, 0x84, 0x50, 0x25, 0x79, 0x2e, 0xf6 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiMicrocodePatchHobGuid = { 0xd178f11d, 0x8716, 0x418e, { 0xa1, 0x31, 0x96, 0x7d, 0x2a, 0xc4, 0x28, 0x43 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gOverclockingPreMemConfigGuid = {0xad151bbc, 0xd5a0, 0x481e, {0x9d, 0x19, 0xf6, 0x7b, 0x79, 0xe9, 0x8f, 0x68}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPowerMgmtVrConfigGuid = {0x254766c9, 0x929d, 0x4eac, {0x9e, 0xec, 0xdf, 0xa2, 0x2, 0x44, 0xb5, 0xea}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuTestConfigGuid = {0xd4dba957, 0xd9c, 0x4af2, {0x9d, 0x40, 0x35, 0xa8, 0x44, 0xe4, 0x93, 0xad}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPowerMgmtPsysConfigGuid = {0x4e7f850, 0x19b5, 0x47ba, {0x9d, 0x28, 0xb1, 0xe7, 0x5e, 0x1f, 0x48, 0x53}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiFpdtExtendedFirmwarePerformanceGuid = { 0x3b387bfd, 0x7abc, 0x4cf2, { 0xa0, 0xca, 0xb6, 0xa1, 0x6c, 0x1b, 0x1b, 0x25 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeBiosPayloadHobGuid = {0x992c52c8, 0xbc01, 0x4ecd, {0x20, 0xbf, 0xf9, 0x57, 0x16, 0x0e, 0x9e, 0xf7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeFwHobGuid = {0x52885e62, 0x4c4d, 0x9546, {0x2d, 0xba, 0x2a, 0x84, 0x89, 0xee, 0xa8, 0xa3 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMePreMemPolicyHobGuid = {0xe6de74a5, 0x21b, 0x4f78, {0xa3, 0xcd, 0x34, 0xd6, 0x7e, 0xe4, 0x82, 0xbf}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMePolicyHobGuid = {0x0341cf17, 0xbc8f, 0x4a20, {0xac, 0x28, 0x6c, 0x3c, 0x32, 0x4c, 0xd4, 0x17}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmtPolicyHobGuid = {0x703eb2cd, 0x5ca8, 0x4233, {0x9d, 0xa3, 0x0d, 0x2d, 0x57, 0xe6, 0x73, 0x34}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMePeiPreMemConfigGuid = {0x67ed113b, 0xd4ab, 0x43f5, {0x9c, 0x3c, 0x35, 0x44, 0x15, 0xaa, 0x47, 0x5c}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMePeiConfigGuid = {0x9bad5628, 0x657b, 0x48e3, {0xb1, 0x11, 0xc3, 0xb9, 0xeb, 0xea, 0xee, 0x17}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmtPeiConfigGuid = {0x7254546a, 0xace3, 0x4a32, {0x9a, 0xc2, 0xf0, 0xcc, 0x28, 0x4e, 0x1e, 0x4d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeFirmwareVersionHobGuid = {0xd597fbcb, 0x12b7, 0x44f6, {0x86, 0x61, 0x8c, 0x89, 0x7a, 0x67, 0x80, 0x68}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeSavedPmconHobGuid = {0xb8baee93, 0xea15, 0x4ddc, {0x90, 0xb8, 0x44, 0x12, 0xd2, 0xea, 0xcf, 0x4f}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTxtInfoHobGuid = {0x2986883f, 0x88e0, 0x48d0, {0x4b, 0x82, 0x20, 0xc2, 0x69, 0x48, 0xdd, 0xac}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuSgxConfigGuid = {0xc30bc5ac, 0x828a, 0x45ae, {0x83, 0x1b, 0x8e, 0xb, 0x73, 0x9a, 0xb2, 0xf2}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuSecurityPreMemConfigGuid = {0xfd5c346, 0x8260, 0x4067, {0x94, 0x69, 0xcf, 0x91, 0x68, 0xa3, 0x42, 0x90}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuTxtPreMemConfigGuid = {0x20b4db03, 0xd160, 0x4f83, {0xa4, 0x1, 0x9a, 0x8a, 0xa8, 0x88, 0x68, 0x14}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuConfigGuid = {0x48c3aac9, 0xd66c, 0x42e4, {0x9b, 0x1d, 0x39, 0x4, 0x5f, 0x46, 0x53, 0x41}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPowerMgmtBasicConfigGuid = {0xa021e31d, 0x7c14, 0x47da, {0xb5, 0xec, 0xca, 0xbb, 0x4d, 0x76, 0xed, 0xc8}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuConfigLibPreMemConfigGuid = {0xfc1c0ec2, 0xc6b4, 0x4f05, {0xbb, 0x85, 0xc8, 0x0, 0x8d, 0x5b, 0x4a, 0xb7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuInitDataHobGuid = {0x266e31cc, 0x13c5, 0x4807, {0xb9, 0xdc, 0x39, 0xa6, 0xba, 0x88, 0xff, 0x1a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPowerMgmtCustomConfigGuid = {0x562fa1c8, 0x55ee, 0x4e2f, {0x91, 0xca, 0x8d, 0x84, 0x50, 0x3, 0x2f, 0xe}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPowerMgmtTestConfigGuid = {0x5161ed3d, 0x90bf, 0x436f, {0xb8, 0x33, 0xd7, 0x17, 0x89, 0xb3, 0x48, 0xc1}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTcssHobGuid = { 0x455702ce, 0x4adb, 0x45d9, { 0x8b, 0x27, 0xf7, 0xb0, 0xd9, 0x79, 0x8a, 0xe0}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSaConfigHobGuid = {0x762fa2e6, 0xea3b, 0x41c8, { 0x8c, 0x52, 0x63, 0x76, 0x6d, 0x70, 0x39, 0xe0}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchGlobalResetGuid = { 0x9db31b4c, 0xf5ef, 0x48bb, { 0x94, 0x2b, 0x18, 0x1f, 0x7e, 0x3a, 0x3e, 0x40 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTxtPrivateBaseHobGuid = {0x651EBDB4, 0x4E1D, 0x422A, {0x82, 0xFB, 0x1E, 0xDA, 0x66, 0x71, 0x6C, 0x0B}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiEventReadyToBootGuid = { 0x7CE88FB3, 0x4BD7, 0x4679, { 0x87, 0xA8, 0xA8, 0xD8, 0xDE, 0xE5, 0x0D, 0x2B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTxtAcmInfoTableGuid = {0x7FC03AAA, 0x46A7, 0x18DB, {0x2E, 0xAC, 0x69, 0x8F, 0x8D, 0x41, 0x7F, 0x5A}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBiosGuardConfigGuid = {0x762f9ddb, 0x1c89, 0x4612, {0x84, 0x6b, 0xee, 0xdc, 0x8f, 0x62, 0x25, 0x45}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIntelSmbiosDataHobGuid = { 0x798e722e, 0x15b2, 0x4e13, { 0x8a, 0xe9, 0x6b, 0xa3, 0x0f, 0xf7, 0xf1, 0x67 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHtBistHobGuid = {0xbe644001, 0xe7d4, 0x48b1, {0xb0, 0x96, 0x8b, 0xa0, 0x47, 0xbc, 0x7a, 0xe7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSmramCpuDataHeaderGuid = {0x5848fd2d, 0xd6af, 0x474b, {0x82, 0x75, 0x95, 0xdd, 0xe7, 0x0a, 0xe8, 0x23}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiAcpiCpuDataGuid = { 0x7682bbef, 0xb0b6, 0x4939, { 0xae, 0x66, 0x1b, 0x3d, 0xf2, 0xf6, 0xaa, 0xf3 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiCpuFeaturesSetDoneGuid = { 0xa82485ce, 0xad6b, 0x4101, { 0x99, 0xd3, 0xe1, 0x35, 0x8c, 0x9e, 0x7e, 0x37 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGpioCheckConflictHobGuid = {0x5603f872, 0xefac, 0x40ae, {0xb9, 0x7e, 0x13, 0xb2, 0xf8, 0x07, 0x80, 0x21}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGpioLibUnlockHobGuid = { 0xA7892E49, 0x0F9F, 0x4166, { 0xB8, 0xD6, 0x8A, 0x9B, 0xD9, 0x8B, 0x17, 0x38 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeSpecificDataGuid = { 0x335984BD, 0xE805, 0x409A, { 0xB8, 0xF8, 0xD2, 0x7E, 0xCE, 0x5F, 0xF7, 0xA6 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeDataTypeDebugGuid = { 0x9A4E9246, 0xD553, 0x11D5, { 0x87, 0xE2, 0x00, 0x06, 0x29, 0x45, 0xC3, 0xB9 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiChipsetPkgTokenSpaceGuid = {0xb1fbf84a, 0xc091, 0x4a80, {0xa7, 0x44, 0x23, 0x44, 0x2a, 0x2b, 0x7b, 0xdf}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiChipsetModulePkgTokenSpaceGuid = {0xe938c9be,0xcfc2,0x4a9d,{0xa3,0xcd,0x96,0x53,0xd8,0x13,0x30,0x09}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcAtChipsetPkgTokenSpaceGuid = { 0x326ae723, 0xae32, 0x4589, { 0x98, 0xb8, 0xca, 0xc2, 0x3c, 0xdc, 0xc1, 0xb1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiMemoryInfoDataGuid = { 0x9b2071d4, 0xb054, 0x4e0c, { 0x8d, 0x09, 0x11, 0xcf, 0x8b, 0x9f, 0x03, 0x23 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcieRpPreMemConfigGuid = {0x8377AB38, 0xF8B0, 0x476A, { 0x9C, 0xA1, 0x68, 0xEA, 0x78, 0x57, 0xD8, 0x2A}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPreMemConfigGuid = {0xb94c004c, 0xa0ab, 0x40f0, {0x9b, 0x61, 0x0b, 0x25, 0x88, 0xbe, 0xfd, 0xc6}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPciePreMemConfigGuid = {0xd0f9c2a9, 0x7332, 0x4733, {0x8d, 0xb1, 0x98, 0x79, 0x27, 0x60, 0xda, 0xe6}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHybridStorageConfigGuid = {0x265CE069, 0xD8CF, 0x48BE, {0xAE, 0x12, 0x02, 0x4C, 0x25, 0x12, 0xFA, 0xF8}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHybridStorageHobGuid = {0xFF91F620, 0x069E, 0x4191, {0x83, 0x73, 0x11, 0x60, 0x9F, 0x24, 0x90, 0xEB}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPcieHobGuid = {0x440ab2e5, 0xa3ea, 0x466f, { 0x84, 0x96, 0xdf, 0xb1, 0x3b, 0x75, 0x29, 0x95}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchPcieConfigGuid = {0x0A53B507, 0x988B, 0x475C, {0xBF, 0x76, 0x33, 0xDE, 0x10, 0x6D, 0x94, 0x84}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gVtdConfigGuid = {0x03e5cf63, 0xbebb, 0x4041, { 0xb7, 0xe7, 0xbf, 0x54, 0x61, 0x20, 0xf1, 0xc5}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPciImrHobGuid = {0x49b1eac3, 0x0cd6, 0x451e, {0x96, 0x30, 0x92, 0x4b, 0xc2, 0x69, 0x35, 0x86}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPmConfigGuid = {0x93826157, 0xDC85, 0x4E34, {0xAE, 0xD9, 0x6E, 0xA1, 0x0D, 0xF9, 0xE3, 0xA7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFivrConfigGuid = {0x68EE8BD4, 0x05F2, 0x4656, {0xAE, 0xE4, 0xAD, 0x10, 0xC7, 0x22, 0xC3, 0x4F}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiConfigGuid = {0x4ed6d282, 0x22f3, 0x4fe1, {0xa6, 0x61, 0x6, 0x1a, 0x97, 0x38, 0x59, 0xd8}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gP2sbConfigGuid = {0x2474DCB8, 0x4BB4, 0x49DA, {0x87, 0x83, 0x7C, 0xD3, 0xD3, 0x85, 0xFF, 0x07}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchGeneralConfigGuid = {0x6ED94C8C, 0x25F7, 0x4686, {0xB2, 0x46, 0xCA, 0x4D, 0xE2, 0x95, 0x4B, 0x5D}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gInterruptConfigGuid = {0x09A2B815, 0xBE29, 0x45EF, {0xBF, 0xBF, 0x58, 0xEA, 0xAC, 0x5E, 0x29, 0x78}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIoApicConfigGuid = {0x2873D0F1, 0x00F6, 0x40AB, {0xAC, 0x36, 0x9A, 0x68, 0xBA, 0x87, 0x3E, 0x6C}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTraceHubDataHobGuid = { 0xf1187e54, 0x995f, 0x49d9, { 0xac, 0xee, 0xc5, 0x34, 0xf4, 0x5a, 0x18, 0xc7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIshPreMemConfigGuid = {0x7C24E649, 0xC1F0, 0x4CF9, {0x87, 0x96, 0xE7, 0xA0, 0xEE, 0x34, 0x43, 0xF8}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSpiConfigGuid = {0x150360EF, 0x99BE, 0x4E43, {0x94, 0xBB, 0xBD, 0x40, 0x26, 0xCA, 0x34, 0x57}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuDmiPreMemConfigGuid = { 0x30d12ad5, 0xa3c6, 0x49c7, { 0xa2, 0xfd, 0x35, 0x5c, 0xcb, 0x61, 0xcb, 0xcf}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHostBridgePeiPreMemConfigGuid = {0xbdef6805, 0x2080, 0x44ad, { 0x93, 0x2e, 0x00, 0x04, 0xf5, 0x2c, 0xb7, 0xa1}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHostBridgePeiConfigGuid = {0x3b6d998e, 0x8b6e, 0x4f53, { 0xbe, 0x41, 0x7, 0x41, 0x95, 0x53, 0x8a, 0xaf}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSerialIoConfigGuid = {0x6CC06EBF, 0x0D34, 0x4340, {0xBC, 0x16, 0xDA, 0x09, 0xE5, 0x78, 0x3A, 0xDB}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHybridGraphicsConfigGuid = { 0xc7956998, 0xc065, 0x46c4, { 0x8e, 0x2f, 0x58, 0x2b, 0x67, 0xeb, 0xbe, 0x2f}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSaPciePeiPreMemConfigGuid = { 0xfc5e01a3, 0x69f6, 0x4e35, { 0x9f, 0xcf, 0x6, 0x68, 0x7b, 0xab, 0x31, 0xd7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSaPciePeiConfigGuid = { 0xdaa929a9, 0x5ec9, 0x486a, { 0xb0, 0xf7, 0x82, 0x3a, 0x55, 0xc7, 0xb5, 0xb3}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPcieRpPrememConfigGuid = { 0x41aef892, 0xc800, 0x4ac0, {0xa9, 0x30, 0x84, 0xac, 0x47, 0xca, 0xca, 0x7e}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPcieRpConfigGuid = { 0x9749a5fb, 0x9130, 0x44f0, {0x8f, 0x61, 0xdb, 0xff, 0x8e, 0xf2, 0xca, 0xc7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTcssPeiConfigGuid = { 0xfb631590, 0x79c9, 0x4f0d, { 0xa9, 0x96, 0xee, 0xe2, 0x98, 0x66, 0xfa, 0xfd}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTcssPeiPreMemConfigGuid = { 0x514ed829, 0xb2bb, 0x46be, { 0xa9, 0x78, 0x6d, 0xc, 0x91, 0xc1, 0xeb, 0xe4}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGnaConfigGuid = { 0x53e0ef18, 0xb8a8, 0x4795, { 0xa6, 0x6d, 0xe4, 0x77, 0x2c, 0xc3, 0xae, 0x82}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPsfConfigGuid = {0x49B12CF6, 0x0A56, 0x4B9F, {0xA8, 0x4C, 0xF5, 0x7D, 0x21, 0x23, 0x8C, 0x77}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIntelSiliconPkgTokenSpaceGuid = { 0xa9f8d54e, 0x1107, 0x4f0a, { 0xad, 0xd0, 0x45, 0x87, 0xe7, 0xa4, 0xa7, 0x35 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gThcConfigGuid = {0x1B318AD1, 0xAA0D, 0x4764, {0x99, 0xFD, 0xBB, 0x2B, 0xF4, 0x7F, 0x7E, 0xD6}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchTraceHubPreMemConfigGuid = {0x8456c11, 0xdb85, 0x4914, {0x8d, 0x1a, 0xe5, 0xac, 0x64, 0x37, 0xe8, 0x96}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuTraceHubPreMemConfigGuid = { 0xf2e17477, 0x93f3, 0x430d, { 0x9e, 0x08, 0x3c, 0xcc, 0x6e, 0x2f, 0x6c, 0x4b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gWatchDogPreMemConfigGuid = {0xFBCE08CC, 0x60F2, 0x4BDF, {0xB7, 0x88, 0x09, 0xBB, 0x81, 0x65, 0x52, 0x2B}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gUsbConfigGuid = {0xB2DA9CCD, 0x6A8C, 0x4BB6, {0xB3, 0xE6, 0xCD, 0xFB, 0xB7, 0x66, 0x8B, 0xDE}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gUsb2PhyConfigGuid = {0x576C1134, 0x2E0C, 0xCB7D, {0xCD, 0x3F, 0xAC, 0x68, 0x2D, 0xAE, 0xD3, 0xF2}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gUsb3HsioConfigGuid = {0xF8AFC238, 0xF176, 0x12CE, {0xBE, 0xF4, 0x69, 0xF9, 0xB1, 0xAC, 0x40, 0xD5}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSmbusPreMemConfigGuid = {0x77A6E62C, 0x716B, 0x4386, {0x9E, 0x9C, 0x23, 0xA0, 0x2E, 0x13, 0x7B, 0x3A}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSdCardConfigGuid = {0xD6A3038E, 0x50AE, 0x44B0, {0x93, 0xE2, 0xF7, 0x93, 0xF5, 0x90, 0x50, 0x27}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEmmcConfigGuid = {0xE0C6FB5D, 0x5696, 0x47F3, {0x84, 0xE8, 0xCC, 0x6C, 0x68, 0xA4, 0xB2, 0x1D}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gUfsConfigGuid = {0x3AF25C55, 0x76B4, 0x4367, {0x85, 0xEF, 0x9D, 0x51, 0x2F, 0x2F, 0x8F, 0xA7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSataConfigGuid = {0xF5F87B4F, 0xCC3C, 0x408D, {0x89, 0xE3, 0x61, 0xC5, 0x9C, 0x54, 0x07, 0xC4}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchDmiConfigGuid = {0xB3A61210, 0x1CD3, 0x4797, {0x8E, 0xE6, 0xD3, 0x42, 0x9C, 0x4F, 0x17, 0xBD}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIshConfigGuid = {0x433AE2AA, 0xC5A6, 0x46ED, {0x94, 0x19, 0x1E, 0x5D, 0xB8, 0x1C, 0x57, 0x40}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIehConfigGuid = {0x42C4D7F3, 0x981D, 0x4475, {0xA2, 0xAE, 0xAD, 0xCD, 0xD5, 0xCE, 0x87, 0x1E}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHdAudioConfigGuid = {0x7EB3CE7E, 0x82E0, 0x4CD7, {0xBD, 0xE5, 0xB2, 0xBF, 0x4E, 0x91, 0xC3, 0x4C}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHdAudioPreMemConfigGuid = {0xD38F1E2B, 0x21B3, 0x43D1, {0x9F, 0xA8, 0xA5, 0xE1, 0x78, 0x73, 0x1E, 0x88}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGbeConfigGuid = {0x4B2DE99E, 0x7517, 0x4D04, {0x8C, 0x02, 0xF1, 0x1A, 0x59, 0x2B, 0x14, 0x2F}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEspiConfigGuid = {0x60FBF3B8, 0x96D4, 0x4187, {0x84, 0x9E, 0xAA, 0xF7, 0x5C, 0x4B, 0xE1, 0xE3}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gDciPreMemConfigGuid = {0xAB4AF366, 0x2250, 0x40C3, {0x92, 0xDB, 0x36, 0x61, 0xC6, 0x71, 0x3C, 0x5A}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCnviConfigGuid = {0xE53EBEF7, 0x103D, 0x4A70, {0x9B, 0x6A, 0x73, 0xEE, 0x5F, 0x4C, 0x8D, 0xF5}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gThermalConfigGuid = {0x4416506D, 0x1197, 0x4722, {0xA5, 0xB4, 0x46, 0x11, 0xF9, 0x23, 0x9E, 0xAE}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gRtcConfigGuid = {0x0E9259B8, 0x3DDE, 0x40C7, {0xAA, 0x5F, 0x94, 0x82, 0x9A, 0x86, 0x8F, 0xAF}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiITbtConfigGuid = {0xd7e7e1e6, 0xcbec, 0x4f5f, {0xae, 0xd3, 0xfd, 0xc0, 0xa8, 0xb0, 0x7e, 0x25}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGraphicsPeiPreMemConfigGuid = {0x0319c56b, 0xc43a, 0x42f1, { 0x80, 0xbe, 0xca, 0x5b, 0xd1, 0xd5, 0xc9, 0x28}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGraphicsPeiConfigGuid = {0x04249ac0, 0x0088, 0x439f, { 0xa7, 0x4e, 0xa7, 0x04, 0x2a, 0x06, 0x2f, 0x5d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSaMiscPeiPreMemConfigGuid = {0x4a525577, 0x3469, 0x4f11, { 0x99, 0xcf, 0xfb, 0xcd, 0x5e, 0xf1, 0x84, 0xe4}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSaMiscPeiConfigGuid = {0x1def8e6, 0xe998, 0x4e27, { 0x89, 0x98, 0x9c, 0xfa, 0xb2, 0x92, 0xbc, 0x50}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPciePeiPreMemConfigGuid = { 0x81baf3c9, 0xf295, 0x4572, { 0x8b, 0x21, 0x79, 0x3f, 0xa3, 0x1b, 0xa5, 0xdb}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPramPreMemConfigGuid = { 0xcf0b9b31, 0xa1a6, 0x46d9, { 0x8d, 0x14, 0xe3, 0xac, 0x69, 0x0f, 0x52, 0x3a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMemoryConfigGuid = { 0x26cf084c, 0xc9db, 0x41bb, { 0x92, 0xc6, 0xd1, 0x97, 0xb8, 0xa1, 0xe4, 0xbf}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMemoryConfigNoCrcGuid = { 0xc56c73d0, 0x1cdb, 0x4c0c, { 0xa9, 0x57, 0xea, 0x62, 0xa9, 0xe6, 0xf5, 0x0c}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTwoLmPreMemConfigGuid = { 0x8191af29, 0xc692, 0x4f89, { 0x81, 0xfa, 0x55, 0x21, 0xb6, 0x33, 0x41, 0x7b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gRstConfigGuid = {0x43B6F112, 0x3851, 0x4DDC, {0x81, 0xB9, 0xE4, 0x5A, 0x2B, 0xE, 0xB3, 0x25}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFlashProtectionConfigGuid = {0xD0F71512, 0x9E32, 0x4CC9, {0xA5, 0xA3, 0xAD, 0x67, 0x9A, 0x06, 0x67, 0xB8}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLockDownConfigGuid = {0x8A838E0A, 0xA639, 0x46F0, {0xA9, 0xCE, 0x70, 0xC4, 0x85, 0xFB, 0xA8, 0x0D}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSerialIrqConfigGuid = {0x251701E7, 0xE266, 0x4623, {0x99, 0x68, 0x73, 0x8C, 0xD2, 0x23, 0x10, 0x96}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHsioConfigGuid = {0xE53EBEE7, 0x103D, 0x4A71, {0x9B, 0x6A, 0x74, 0xEE, 0x5F, 0x4C, 0x8D, 0xF5}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchGeneralPreMemConfigGuid = {0xC65F62FA, 0x52B9, 0x4837, {0x86, 0xEB, 0x1A, 0xFB, 0xD4, 0xAD, 0xBB, 0x3E}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLpcPreMemConfigGuid = {0xA6E6032F, 0x1E58, 0x407E, {0x9A, 0xB8, 0xC6, 0x30, 0xC6, 0xC4, 0x11, 0x8E}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHsioPciePreMemConfigGuid = {0xE8FB0C12, 0x0DA1, 0x4A20, {0xB3, 0x36, 0xFB, 0x75, 0x93, 0x8C, 0xE0, 0x14}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHsioSataPreMemConfigGuid = {0x732260D0, 0xA5C1, 0x4119, {0xAA, 0x0C, 0x93, 0xDC, 0xAC, 0x67, 0x0A, 0x31}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAdrConfigGuid = {0x5B36A07C, 0x3BBF, 0x4D53, {0x8A, 0x2D, 0xE1, 0xCF, 0x97, 0x39, 0x0C, 0x65}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiScheduleResetHobGuid = { 0xEA0597FF, 0x8858, 0x41CA, { 0xBB, 0xC1, 0xFE, 0x18, 0xFC, 0xD2, 0x8E, 0x22 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTwoLmInfoHobGuid = { 0x7b348c7a, 0x6eae, 0x454e, { 0x9f, 0x06, 0xee, 0x71, 0x9b, 0x33, 0xaf, 0xf2}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFirmwareFileSystem2Guid = { 0x8c8ce578, 0x8a3d, 0x4f1c, { 0x99, 0x35, 0x89, 0x61, 0x85, 0xc3, 0x2d, 0xd3 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeEopDoneHobGuid = {0x247323af, 0xc8f1, 0x4b8c, {0x90, 0x87, 0xaa, 0x4b, 0xa7, 0xb7, 0x6d, 0x6a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeDidSentHobGuid = {0x4c3d3af1, 0x1720, 0x4c3f, {0xab, 0x7c, 0x36, 0x50, 0xbb, 0x5b, 0x85, 0x7e}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocStackGuid = { 0x4ED4BF27, 0x4092, 0x42E9, { 0x80, 0x7D, 0x52, 0x7B, 0x1D, 0x00, 0xC9, 0xBD }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocBspStoreGuid = { 0x564B33CD, 0xC92A, 0x4593, { 0x90, 0xBF, 0x24, 0x73, 0xE4, 0x3C, 0x63, 0x22 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocModuleGuid = { 0xF8E21975, 0x0899, 0x4F58, { 0xA4, 0xBE, 0x55, 0x25, 0xA9, 0xC6, 0xD7, 0x7A }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiGlobalVariableGuid = { 0x1368881, 0xc4ad, 0x4b1d, { 0xb6, 0x31, 0xd5, 0x7a, 0x8e, 0xc8, 0xdb, 0x6b } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFirmwareBootMediaHobGuid = { 0x8c7340ea, 0xde8b, 0x4e06, {0xa4, 0x78, 0xec, 0x8b, 0x62, 0xd7, 0xa, 0x8b } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPlatformInitFvLocationGuid = {0xa564010a, 0x1d90, 0x4b1c, {0x8d, 0x10, 0xcb, 0xba, 0xff, 0xb2, 0x55, 0x42}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBootStateAfterCapsuleGuid = { 0xe3600c53, 0x3f83, 0x4a0f, { 0xb0, 0xb2, 0x39, 0x77, 0xf,  0xe2, 0xc0, 0x5 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLenovoGlobalVariableGuid = {0xe102c8aa, 0xf10, 0x4a0e, { 0x90, 0xa7, 0xa6, 0xf8, 0x16, 0x8, 0x9b, 0xb7 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gDTbtInfoHobGuid = {0xc2d628a1, 0xdd7a, 0x4865, {0xa8, 0xec, 0x89, 0x61, 0xf3, 0x57, 0xf8, 0x63}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiSetupVariableGuid = {0xAAF8E719, 0x48F8, 0x4099, {0xA6, 0xF7, 0x64, 0x5F, 0xBD, 0x69, 0x4C, 0x3D}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeBiosExtensionSetupGuid = {0xaf013532, 0xc828, 0x4fbd, {0x20, 0xae, 0xfe, 0xe6, 0xaf, 0xbe, 0xdd, 0x4e}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmtForcePushPetPolicyGuid = {0xacc8e1e4, 0x9f9f, 0x4e40, {0xa5, 0x7e, 0xf9, 0x9e, 0x52, 0xf3, 0x4c, 0xa5}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMemoryConfigVariableGuid = {0xc94f8c4d, 0x9b9a, 0x45fe, {0x8a, 0x55, 0x23, 0x8b, 0x67, 0x30, 0x26, 0x43}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gS3MemoryVariableGuid = {0x973218b9, 0x1697, 0x432a, {0x8b, 0x34, 0x48, 0x84, 0xb5, 0xdf, 0xb3, 0x59}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiCapsuleVendorGuid = { 0x711C703F, 0xC285, 0x4B10, { 0xA3, 0xB0, 0x36, 0xEC, 0xBD, 0x3C, 0x8B, 0xE2 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBiosGuardModuleGuid = {0x7934156d, 0xcfce, 0x460e, {0x92, 0xf5, 0xa0, 0x79, 0x09, 0xa5, 0x9e, 0xca}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBiosGuardModuleGuidRKLS = {0xcb2c2ff6, 0x3027, 0x49b0, {0x8e, 0x45, 0xb3, 0xc2, 0x55, 0x77, 0x43, 0x09}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBiosGuardHobGuid = {0x66f0c42d, 0x0d0e, 0x4c23, {0x93, 0xc0, 0x2d, 0x52, 0x95, 0xdc, 0x5e, 0x21}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMemoryTypeInformationGuid = { 0x4C19049F, 0x4137, 0x4DD3, { 0x9C, 0x10, 0x8B, 0x97, 0xA8, 0x3F, 0xFD, 0xFA }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMemoryOverwriteControlDataGuid = { 0xe20939be, 0x32d4, 0x41be, {0xa1, 0x50, 0x89, 0x7f, 0x85, 0xd4, 0x98, 0x29 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTianoLogoGuid = {0x7BB28B99, 0x61BB, 0x11D5, {0x9A, 0x5D, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTxtApStartupPeiFileGuid = {0xD1E59F50, 0xE8C3, 0x4545, {0xBF, 0x61, 0x11, 0xF0, 0x02, 0x23, 0x3C, 0x97}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTxtBiosAcmPeiFileGuid = {0x2D27C618, 0x7DCD, 0x41F5, {0xBB, 0x10, 0x21, 0x16, 0x6B, 0xE7, 0xE1, 0x43}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeSetupVariableGuid = {0x5432122d, 0xd034, 0x49d2, {0xa6, 0xde, 0x65, 0xa8, 0x29, 0xeb, 0x4c, 0x74}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gVmdPeiConfigGuid = { 0x79b52c74, 0xb9ba, 0x4f36, {0xa2, 0x40, 0xf2, 0x41, 0x0d, 0x20, 0x84, 0x8a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFmpCapsuleGuid = { 0x6dcbd5ed, 0xe82d, 0x4c44, {0xbd, 0xa1, 0x71, 0x94, 0x19, 0x9a, 0xd9, 0x2a }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSkipBiosLockForSysFwUpdateGuid = {0x922b911b, 0x4dbb, 0x4b02, {0xbf, 0xfa, 0x46, 0xe7, 0x97, 0xb0, 0x45, 0x07}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gVmdInfoHobGuid = { 0xccd0306e, 0x7fa1, 0x4df5, {0x99, 0x99, 0xc1, 0xf8, 0x9a, 0x1d, 0x1b, 0xa9}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gScsEmmcSoftwareTuningVariableGuid = {0x565d7cc8, 0xadcb, 0x4ca3, {0x85, 0x74, 0x81, 0x6e, 0x01, 0x99, 0xd1, 0xef}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFmpDevicePlatformMonolithicGuid = {0x7FEB1D5D, 0x33F4, 0x48D3, {0xBD, 0x11, 0xC4, 0xB3, 0x6B, 0x6D, 0x0E, 0x57}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFmpDevicePlatformBiosGuid = {0x6C8E136F, 0xD3E6, 0x4131, {0xAC, 0x32, 0x46, 0x87, 0xCB, 0x4A, 0xBD, 0x27}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFmpDevicePlatformMeGuid = {0x0EAB05C1, 0x766A, 0x4805, {0xA0, 0x39, 0x30, 0x81, 0xDE, 0x02, 0x10, 0xC7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFmpDevicePlatformBtGAcmGuid = {0x4E88068B, 0x41B2, 0x4E05, {0x89, 0x3C, 0xDB, 0x0B, 0x43, 0xF7, 0xD3, 0x48}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFmpDevicePlatformuCodeGuid = {0x69585D92, 0xB50A, 0x4AD7, {0xB2, 0x65, 0x2E, 0xB1, 0xAE, 0x06, 0x65, 0x74}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSaDataHobGuid = {0xe07d0bda, 0xbf90, 0x46a9, { 0xb0, 0x0e, 0xb2, 0xc4, 0x4a, 0x0e, 0xd6, 0xd0}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTelemetryPeiConfigGuid = { 0x8ebf9fee, 0x7496, 0x42b4, { 0xa6, 0xf6, 0xcf, 0x2b, 0x33, 0x99, 0x30, 0xd6}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTsnConfigGuid = {0x9E9A93CB, 0x0F4E, 0x4E56, {0x90, 0x2D, 0x6C, 0x76, 0xDE, 0x90, 0xF7, 0x71}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFusaConfigGuid = {0xF9225896, 0xA9C8, 0x4543, {0xBA, 0x9E, 0x53, 0x32, 0xD7, 0xBF, 0x8C, 0x2B}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTraceHubConfigVariableGuid = {0x23b1d397, 0x1ebd, 0x40e1, {0x8c, 0x2d, 0x65, 0x87, 0x7a, 0x57, 0x0b, 0x99}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMinPlatformPkgTokenSpaceGuid = {0x69d13bf0, 0xaf91, 0x4d96, {0xaa, 0x9f, 0x21, 0x84, 0xc5, 0xce, 0x3b, 0xc0}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gStartupAcmPeiFileGuid = {0x26fdaa3d, 0xb7ed, 0x4714, {0x85, 0x09, 0xee, 0xcf, 0x15, 0x93, 0x80, 0x0d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gElixirSpringsPatchGuid = {0x6bf7a32b, 0xefd9, 0x44b0, { 0xb1, 0x1c, 0xa7, 0x4f, 0x4, 0x47, 0xdf, 0x82}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gLzmaCustomDecompressGuid = { 0xEE4E5898, 0x3914, 0x4259, { 0x9D, 0x6E, 0xDC, 0x7B, 0xD7, 0x94, 0x03, 0xCF }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gWdtPersistentDataGuid = {0x78ce2354, 0xcfbc, 0x4643, {0xae, 0xba, 0x07, 0xa2, 0x7f, 0xa8, 0x92, 0xbf}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBiosIdGuid = { 0xC3E36D09, 0x8294, 0x4b97, { 0xA8, 0x57, 0xD5, 0x28, 0x8F, 0xE3, 0x3E, 0x28 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiChipsetVariableGuid = {0x40312829, 0x7891, 0x4abd, {0xb2, 0x00, 0x0c, 0x54, 0x1b, 0x06, 0x19, 0x39}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiCpuInternalInfoHobGuid = { 0xe255aa36, 0x3374, 0x4774, { 0x81, 0x97, 0xc7, 0x4e, 0x2b, 0x06, 0x26, 0x5b }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchConfigHobGuid = { 0x524ed3ca, 0xb250, 0x49f5, { 0x94, 0xd9, 0xa2, 0xba, 0xff, 0xc7, 0x0e, 0x14 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFspHobGuid = { 0x6d86fb36, 0xba90, 0x472c, { 0xb5, 0x83, 0x3f, 0xbe, 0xd3, 0xfb, 0x20, 0x9a } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiTcgPkgTokenSpaceGuid = { 0xEB98A90A, 0x42EE, 0x4A36, { 0x8D, 0xCC, 0xAF, 0xA7, 0x22, 0xC9, 0xCA, 0xB3 } };

// PPIs
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid = { 0x2ab86ef5, 0xecb5, 0x4134, { 0xb5, 0x56, 0x38, 0x54, 0xca, 0x1f, 0xe1, 0xb4 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiMemoryDiscoveredPpiGuid = {0xf894643d, 0xc449, 0x42d1, {0x8e, 0xa8, 0x85, 0xbd, 0xd8, 0xc6, 0x5b, 0xde } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPreMemPolicyReadyPpiGuid = {0x85270bef, 0x6984, 0x4375, {0xa6, 0xea, 0xb5, 0xaa, 0x90, 0x6e, 0xdd, 0x4a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchSpiPpiGuid = {0xdade7ce3, 0x6971, 0x4b75, {0x82, 0x5e, 0xe, 0xe0, 0xeb, 0x17, 0x72, 0x2d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiResetPpiGuid = { 0xef398d58, 0x9dfd, 0x4103, {0xbf, 0x94, 0x78, 0xc6, 0xf4, 0xfe, 0x71, 0x2f } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiMasterBootModePpiGuid = { 0x7408d748, 0xfc8c, 0x4ee6, {0x92, 0x88, 0xc4, 0xbe, 0xc0, 0x92, 0xa4, 0x10 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiVirtualBlockIoPpiGuid = { 0x695d8aa1, 0x42ee, 0x4c46, { 0x80, 0x5c, 0x6e, 0xa6, 0xbc, 0xe7, 0x99, 0xe3 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiDeviceRecoveryModulePpiGuid = { 0x0DE2CE25, 0x446A, 0x45a7, { 0xBF, 0xC9, 0x37, 0xDA, 0x26, 0x34, 0x4B, 0x37 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiRecoveryModulePpiGuid = { 0xFB6D9542, 0x612D, 0x4f45, { 0x87, 0x2f, 0x5c, 0xff, 0x52, 0xe9, 0x3d, 0xcf }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiBootInRecoveryModePpiGuid = { 0x17ee496a, 0xd8e4, 0x4b9a, {0x94, 0xd1, 0xce, 0x82, 0x72, 0x30, 0x8, 0x50 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiVirtualBlockIo2PpiGuid = { 0x26cc0fad, 0xbeb3, 0x478a, { 0x91, 0xb2, 0xc, 0x18, 0x8f, 0x72, 0x61, 0x98 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPreMemDefaultPolicyInitPpiGuid = {0xfec36242, 0xf8d8, 0x4b43, {0x87, 0x94, 0x4f, 0x1f, 0x9f, 0x63, 0x8d, 0xdc}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiFvCnvDispatchFlagPpiGuid = {0x2ea45093, 0xa4e6, 0x42ac, {0x86, 0xcf, 0x5e, 0xc6, 0xbf, 0xfb, 0x88, 0x85}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gWdtPpiGuid = {0xf38d1338, 0xaf7a, 0x4fb6, {0x91, 0xdb, 0x1a, 0x9c, 0x21, 0x83, 0x57, 0x0d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeBeforeDidSentPpiGuid = {0xd497b143, 0xf3ef, 0x4192, {0xa8, 0xc5, 0x5e, 0xf6, 0xcd, 0x6e, 0x4c, 0x87}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiSbGpioConfigDonePpiGuid = {0x6a8bf33a, 0x3cfd, 0x4ba2, {0x81, 0xd3, 0xda, 0xd8, 0x83, 0x6c, 0xbb, 0xc8}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPatchConfigurationDataPreMemPpiGuid = {0xa09b1a0c, 0x690c, 0x4d48, {0xa8, 0x98, 0xa1, 0x2c, 0x94, 0x26, 0xd7, 0x06}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiPeiShadowMicrocodePpiGuid = { 0x430f6965, 0x9a69, 0x41c5, { 0x93, 0xed, 0x8b, 0xf0, 0x64, 0x35, 0xc1, 0xc6 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPolicyPpiGuid = {0xaebffa01, 0x7edc, 0x49ff, {0x8d, 0x88, 0xcb, 0x84, 0x8c, 0x5e, 0x86, 0x70}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPreMemPolicyPpiGuid = {0xc133fe57, 0x17c7, 0x4b09, {0x8b, 0x3c, 0x97, 0xc1, 0x89, 0xd0, 0xab, 0x8d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciPpiGuid = {0xd14319e2, 0x407a, 0x9580, {0x8d, 0xe5, 0x51, 0xa8, 0xff, 0xc6, 0xd7, 0xd7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMbpSensitivePpiGuid = {0xed7c9ce9, 0x5912, 0x4807, {0xec, 0x90, 0x22, 0x18, 0xbc, 0x7b, 0xfc, 0x6c}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiEndOfPeiSignalPpiGuid = {0x605EA650, 0xC65C, 0x42e1, {0xBA, 0x80, 0x91, 0xA5, 0x2A, 0xB6, 0x18, 0xC6 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiMpServicesPpiGuid = { 0xee16160a, 0xe8be, 0x47a6, { 0x82, 0xa, 0xc6, 0x90, 0xd, 0xb0, 0x25, 0xa } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiTxtMemoryUnlockedPpiGuid = {0x38cdd10b, 0x767d, 0x4f6e, {0xa7, 0x44, 0x67, 0xee, 0x1d, 0xfe, 0x2f, 0xa5}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiTxtReadyToRunMemoryInitPpiGuid = {0x9ecafd30, 0x29e2, 0x42f6, {0xba, 0xf3, 0x8b, 0x7d, 0xb8, 0xfe, 0x1f, 0x22}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiTpmInitializedPpiGuid = {0xe9db0d58, 0xd48d, 0x47f6, {0x9c, 0x6e, 0x6f, 0x40, 0xe8, 0x6c, 0x7b, 0x41}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiTpmInitializationDonePpiGuid = {0xa030d115, 0x54dd, 0x447b, { 0x90, 0x64, 0xf2, 0x6, 0x88, 0x3d, 0x7c, 0xcc}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSecPlatformInformationPpiGuid = { 0x6f8c2b35, 0xfef4, 0x448d, {0x82, 0x56, 0xe1, 0x1b, 0x19, 0xd6, 0x10, 0x77 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCompatibleMemoryInitPpiGuid = {0xca311f82, 0xf490, 0x4b12, {0x9e, 0xe1, 0x2b, 0x66, 0xa3, 0x6c, 0x3e, 0xa}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPolicyReadyPpiGuid = {0xd570de8c, 0xb9c4, 0x4ffa, {0xad, 0xee, 0xa5, 0x82, 0x7c, 0xe3, 0x17, 0x79}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid = { 0x49edb1c1, 0xbf21, 0x4761, { 0xbb, 0x12, 0xeb, 0x0, 0x31, 0xaa, 0xbb, 0x39 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid = { 0xea7ca24b, 0xded5, 0x4dad, { 0xa3, 0x89, 0xbf, 0x82, 0x7e, 0x8f, 0x9b, 0x38 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciControlPpiGuid = {0xd86381d8, 0xff7e, 0x462e, {0x9b, 0x55, 0x02, 0x0a, 0x64, 0x1b, 0xe3, 0x4f}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiPlatformSpecificResetHandlerPpiGuid = { 0x75cf14ae, 0x3441, 0x49dc, { 0xaa, 0x10, 0xbb, 0x35, 0xa7, 0xba, 0x8b, 0xab } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcdPpiGuid = { 0x6e81c58, 0x4ad7, 0x44bc, { 0x83, 0x90, 0xf1, 0x2, 0x65, 0xf7, 0x24, 0x80 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiPcdPpiGuid = { 0x1f34d25, 0x4de2, 0x23ad, { 0x3f, 0xf3, 0x36, 0x35, 0x3f, 0xf3, 0x23, 0xf1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGetPcdInfoPpiGuid = { 0x4d8b155b, 0xc059, 0x4c8f, { 0x89, 0x26,  0x6, 0xfd, 0x43, 0x31, 0xdb, 0x8a } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGetPcdInfoPpiGuid = { 0xa60c6b59, 0xe459, 0x425d, { 0x9c, 0x69,  0xb, 0xcc, 0x9c, 0xb2, 0x7d, 0x81 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDebugServicePpiGuid = {0x36232936, 0xe76, 0x31c8, { 0xa1, 0x3a, 0x3a, 0xf2, 0xfc, 0x1c, 0x39, 0x32} };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiDTbtPolicyPpiGuid = {0xbec8b921, 0xb70b, 0x4041, {0x92, 0xc1, 0x37, 0x24, 0xdb, 0xad, 0x72, 0x64}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFspmArchConfigPpiGuid = {0x824d5a3a, 0xaf92, 0x4c0c, {0x9f, 0x19, 0x19, 0x52, 0x6d, 0xca, 0x4a, 0xbb}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gReadyForGopConfigPpiGuid = {0x5f252c18, 0x1781, 0x4290, {0xa7, 0xb6, 0xfd, 0x99, 0x63, 0x4c, 0x6a, 0x8a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPeiSbCustomPpiGuid = {0x38965bb5,0x8097,0x40f5,{0xb7,0x42,0x8c,0xc1,0x4a,0x64,0x9b,0x64}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPeiNbCustomPpiGuid = {0x584cc99f,0x4be8,0x43d1,{0xa4,0x5a,0x93,0x3d,0xc3,0x94,0x79,0xfc}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiDefaultPolicyInitPpiGuid = {0xf69abf86, 0x4048, 0x44ef, { 0xa8, 0xef, 0x6c, 0x7f, 0x20, 0x4a, 0xc8, 0xda}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiStallPpiGuid = { 0x1f4c6f90, 0xb06b, 0x48d8, {0xa2, 0x01, 0xba, 0xe5, 0xf1, 0xcd, 0x7d, 0x56 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPeiEndOfMemDetectGuid = {0x633194be, 0x1697, 0x11e1, {0xb5, 0xf0, 0x2c, 0xb2, 0x48, 0x24, 0x01, 0x9b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPeiBeforeMrcGuid = {0x71a8917b, 0x891, 0x4e27, {0x8a, 0x73, 0xa9, 0xb3, 0x34, 0x84, 0x3, 0x93}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPeiAfterMrcGuid = {0x64c96700, 0x6b4c, 0x480c, {0xa3, 0xe1, 0xb8, 0xbd, 0xe8, 0xf6, 0x2, 0xb2}};

// Definition of SkuId Array
GLOBAL_REMOVE_IF_UNREFERENCED UINT64 _gPcd_SkuId_Array[] = {0x0,0x1,0x0,0x2,0x0,0x3,0x0};

// Definition of PCDs used in this module
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress = _PCD_VALUE_PcdPciExpressBaseAddress;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdFspModeSelection = _PCD_VALUE_PcdFspModeSelection;
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdNct677FPresent = _PCD_VALUE_PcdNct677FPresent;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdEcExtraIoBase = _PCD_VALUE_PcdEcExtraIoBase;
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdDTbtEnable = _PCD_VALUE_PcdDTbtEnable;
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdRamDebugEnable = _PCD_VALUE_PcdRamDebugEnable;
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdSerialPortEnable = _PCD_VALUE_PcdSerialPortEnable;
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdUsb3SerialStatusCodeEnable = _PCD_VALUE_PcdUsb3SerialStatusCodeEnable;
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdSerialIoUartEnable = _PCD_VALUE_PcdSerialIoUartEnable;
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdStatusCodeUseTraceHub = _PCD_VALUE_PcdStatusCodeUseTraceHub;
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdResiliencyEnable = _PCD_VALUE_PcdResiliencyEnable;

// Definition of PCDs used in libraries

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

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber  2U
#define _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber
#define _PCD_GET_MODE_32_PcdCpuMaxLogicalProcessorNumber  LibPcdGetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_GET_MODE_SIZE_PcdCpuMaxLogicalProcessorNumber LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_SET_MODE_32_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))
#define _PCD_SET_MODE_32_S_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))

#define _PCD_TOKEN_PcdCpuBootLogicalProcessorNumber  1026U
#define _PCD_SIZE_PcdCpuBootLogicalProcessorNumber 4
#define _PCD_GET_MODE_SIZE_PcdCpuBootLogicalProcessorNumber  _PCD_SIZE_PcdCpuBootLogicalProcessorNumber 
#define _PCD_VALUE_PcdCpuBootLogicalProcessorNumber  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuBootLogicalProcessorNumber = _PCD_VALUE_PcdCpuBootLogicalProcessorNumber;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuBootLogicalProcessorNumber;
#define _PCD_GET_MODE_32_PcdCpuBootLogicalProcessorNumber  _gPcd_FixedAtBuild_PcdCpuBootLogicalProcessorNumber
//#define _PCD_SET_MODE_32_PcdCpuBootLogicalProcessorNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuApInitTimeOutInMicroSeconds  1023U
#define _PCD_SIZE_PcdCpuApInitTimeOutInMicroSeconds 4
#define _PCD_GET_MODE_SIZE_PcdCpuApInitTimeOutInMicroSeconds  _PCD_SIZE_PcdCpuApInitTimeOutInMicroSeconds 
#define _PCD_VALUE_PcdCpuApInitTimeOutInMicroSeconds  50000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuApInitTimeOutInMicroSeconds = _PCD_VALUE_PcdCpuApInitTimeOutInMicroSeconds;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuApInitTimeOutInMicroSeconds;
#define _PCD_GET_MODE_32_PcdCpuApInitTimeOutInMicroSeconds  _gPcd_FixedAtBuild_PcdCpuApInitTimeOutInMicroSeconds
//#define _PCD_SET_MODE_32_PcdCpuApInitTimeOutInMicroSeconds  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuApStackSize  1024U
#define _PCD_SIZE_PcdCpuApStackSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuApStackSize  _PCD_SIZE_PcdCpuApStackSize 
#define _PCD_VALUE_PcdCpuApStackSize  0x8000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuApStackSize = _PCD_VALUE_PcdCpuApStackSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuApStackSize;
#define _PCD_GET_MODE_32_PcdCpuApStackSize  _gPcd_FixedAtBuild_PcdCpuApStackSize
//#define _PCD_SET_MODE_32_PcdCpuApStackSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress  5U
#define _PCD_TOKEN_PcdCpuMicrocodePatchAddress  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchAddress
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchAddress  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress)
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchAddress LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress)
#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchAddress(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuMicrocodePatchAddress(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchAddress, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize  6U
#define _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMicrocodePatchRegionSize
#define _PCD_GET_MODE_64_PcdCpuMicrocodePatchRegionSize  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize)
#define _PCD_GET_MODE_SIZE_PcdCpuMicrocodePatchRegionSize LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize)
#define _PCD_SET_MODE_64_PcdCpuMicrocodePatchRegionSize(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuMicrocodePatchRegionSize(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMicrocodePatchRegionSize, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode  1610645510U
#define _PCD_TOKEN_PcdCpuApLoopMode  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode
#define _PCD_GET_MODE_8_PcdCpuApLoopMode  LibPcdGetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode)
#define _PCD_GET_MODE_SIZE_PcdCpuApLoopMode LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode)
#define _PCD_SET_MODE_8_PcdCpuApLoopMode(Value)  LibPcdSetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuApLoopMode(Value)  LibPcdSetEx8S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApTargetCstate  7U
#define _PCD_TOKEN_PcdCpuApTargetCstate  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApTargetCstate
#define _PCD_GET_MODE_8_PcdCpuApTargetCstate  LibPcdGetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate)
#define _PCD_GET_MODE_SIZE_PcdCpuApTargetCstate LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate)
#define _PCD_SET_MODE_8_PcdCpuApTargetCstate(Value)  LibPcdSetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuApTargetCstate(Value)  LibPcdSetEx8S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdSevEsIsEnabled  1610612758U
#define _PCD_TOKEN_PcdSevEsIsEnabled  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdSevEsIsEnabled
#define _PCD_GET_MODE_BOOL_PcdSevEsIsEnabled  LibPcdGetExBool(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdSevEsIsEnabled)
#define _PCD_GET_MODE_SIZE_PcdSevEsIsEnabled LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdSevEsIsEnabled)
#define _PCD_SET_MODE_BOOL_PcdSevEsIsEnabled(Value)  LibPcdSetExBool(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdSevEsIsEnabled, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSevEsIsEnabled(Value)  LibPcdSetExBoolS(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdSevEsIsEnabled, (Value))

#define _PCD_TOKEN_PcdSevEsWorkAreaBase  1053U
#define _PCD_SIZE_PcdSevEsWorkAreaBase 4
#define _PCD_GET_MODE_SIZE_PcdSevEsWorkAreaBase  _PCD_SIZE_PcdSevEsWorkAreaBase 
#define _PCD_VALUE_PcdSevEsWorkAreaBase  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSevEsWorkAreaBase = _PCD_VALUE_PcdSevEsWorkAreaBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSevEsWorkAreaBase;
#define _PCD_GET_MODE_32_PcdSevEsWorkAreaBase  _gPcd_FixedAtBuild_PcdSevEsWorkAreaBase
//#define _PCD_SET_MODE_32_PcdSevEsWorkAreaBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdGhcbBase  196615U
#define _PCD_TOKEN_PcdGhcbBase  _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdGhcbBase
#define _PCD_GET_MODE_64_PcdGhcbBase  LibPcdGetEx64(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdGhcbBase)
#define _PCD_GET_MODE_SIZE_PcdGhcbBase LibPcdGetExSize(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdGhcbBase)
#define _PCD_SET_MODE_64_PcdGhcbBase(Value)  LibPcdSetEx64(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdGhcbBase, (Value))
#define _PCD_SET_MODE_64_S_PcdGhcbBase(Value)  LibPcdSetEx64S(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdGhcbBase, (Value))

#define _PCD_TOKEN_PcdMaxPeiPerformanceLogEntries  664U
#define _PCD_SIZE_PcdMaxPeiPerformanceLogEntries 1
#define _PCD_GET_MODE_SIZE_PcdMaxPeiPerformanceLogEntries  _PCD_SIZE_PcdMaxPeiPerformanceLogEntries 
#define _PCD_VALUE_PcdMaxPeiPerformanceLogEntries  255U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdMaxPeiPerformanceLogEntries = _PCD_VALUE_PcdMaxPeiPerformanceLogEntries;
extern const  UINT8  _gPcd_FixedAtBuild_PcdMaxPeiPerformanceLogEntries;
#define _PCD_GET_MODE_8_PcdMaxPeiPerformanceLogEntries  _gPcd_FixedAtBuild_PcdMaxPeiPerformanceLogEntries
//#define _PCD_SET_MODE_8_PcdMaxPeiPerformanceLogEntries  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMaxPeiPerformanceLogEntries16  665U
#define _PCD_SIZE_PcdMaxPeiPerformanceLogEntries16 2
#define _PCD_GET_MODE_SIZE_PcdMaxPeiPerformanceLogEntries16  _PCD_SIZE_PcdMaxPeiPerformanceLogEntries16 
#define _PCD_VALUE_PcdMaxPeiPerformanceLogEntries16  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdMaxPeiPerformanceLogEntries16 = _PCD_VALUE_PcdMaxPeiPerformanceLogEntries16;
extern const  UINT16  _gPcd_FixedAtBuild_PcdMaxPeiPerformanceLogEntries16;
#define _PCD_GET_MODE_16_PcdMaxPeiPerformanceLogEntries16  _gPcd_FixedAtBuild_PcdMaxPeiPerformanceLogEntries16
//#define _PCD_SET_MODE_16_PcdMaxPeiPerformanceLogEntries16  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPerformanceLibraryPropertyMask  728U
#define _PCD_SIZE_PcdPerformanceLibraryPropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdPerformanceLibraryPropertyMask  _PCD_SIZE_PcdPerformanceLibraryPropertyMask 
#define _PCD_VALUE_PcdPerformanceLibraryPropertyMask  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdPerformanceLibraryPropertyMask = _PCD_VALUE_PcdPerformanceLibraryPropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdPerformanceLibraryPropertyMask;
#define _PCD_GET_MODE_8_PcdPerformanceLibraryPropertyMask  _gPcd_FixedAtBuild_PcdPerformanceLibraryPropertyMask
//#define _PCD_SET_MODE_8_PcdPerformanceLibraryPropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEdkiiFpdtStringRecordEnableOnly  641U
#define _PCD_SIZE_PcdEdkiiFpdtStringRecordEnableOnly 1
#define _PCD_GET_MODE_SIZE_PcdEdkiiFpdtStringRecordEnableOnly  _PCD_SIZE_PcdEdkiiFpdtStringRecordEnableOnly 
#define _PCD_VALUE_PcdEdkiiFpdtStringRecordEnableOnly  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdEdkiiFpdtStringRecordEnableOnly = _PCD_VALUE_PcdEdkiiFpdtStringRecordEnableOnly;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdEdkiiFpdtStringRecordEnableOnly;
#define _PCD_GET_MODE_BOOL_PcdEdkiiFpdtStringRecordEnableOnly  _gPcd_FixedAtBuild_PcdEdkiiFpdtStringRecordEnableOnly
//#define _PCD_SET_MODE_BOOL_PcdEdkiiFpdtStringRecordEnableOnly  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress  2097154U
#define _PCD_TOKEN_PcdSiPciExpressBaseAddress  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdSiPciExpressBaseAddress
#define _PCD_GET_MODE_64_PcdSiPciExpressBaseAddress  LibPcdGetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdSiPciExpressBaseAddress LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress)
#define _PCD_SET_MODE_64_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdSiPciExpressBaseAddress(Value)  LibPcdSetEx64S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdSiPciExpressBaseAddress, (Value))

#define _PCD_TOKEN_PcdFwStsSmbiosType  939U
#define _PCD_PATCHABLE_VALUE_PcdFwStsSmbiosType  ((UINT8)0xDBU)
volatile  UINT8 _gPcd_BinaryPatch_PcdFwStsSmbiosType = _PCD_PATCHABLE_VALUE_PcdFwStsSmbiosType;
extern volatile   UINT8  _gPcd_BinaryPatch_PcdFwStsSmbiosType;
#define _PCD_GET_MODE_8_PcdFwStsSmbiosType  _gPcd_BinaryPatch_PcdFwStsSmbiosType
#define _PCD_PATCHABLE_PcdFwStsSmbiosType_SIZE 1
#define _PCD_GET_MODE_SIZE_PcdFwStsSmbiosType  _gPcd_BinaryPatch_Size_PcdFwStsSmbiosType 
extern UINTN _gPcd_BinaryPatch_Size_PcdFwStsSmbiosType; 
GLOBAL_REMOVE_IF_UNREFERENCED UINTN _gPcd_BinaryPatch_Size_PcdFwStsSmbiosType = 1;
#define _PCD_SET_MODE_8_PcdFwStsSmbiosType(Value)  (_gPcd_BinaryPatch_PcdFwStsSmbiosType = (Value))
#define _PCD_SET_MODE_8_S_PcdFwStsSmbiosType(Value)  ((_gPcd_BinaryPatch_PcdFwStsSmbiosType = (Value)), RETURN_SUCCESS) 

#define _PCD_TOKEN_PcdSiliconInitTempMemBaseAddr  980U
#define _PCD_SIZE_PcdSiliconInitTempMemBaseAddr 4
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempMemBaseAddr  _PCD_SIZE_PcdSiliconInitTempMemBaseAddr 
#define _PCD_VALUE_PcdSiliconInitTempMemBaseAddr  0xFE600000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr = _PCD_VALUE_PcdSiliconInitTempMemBaseAddr;
extern const  UINT32  _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr;
#define _PCD_GET_MODE_32_PcdSiliconInitTempMemBaseAddr  _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr
//#define _PCD_SET_MODE_32_PcdSiliconInitTempMemBaseAddr  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAmtEnable  911U
#define _PCD_SIZE_PcdAmtEnable 1
#define _PCD_GET_MODE_SIZE_PcdAmtEnable  _PCD_SIZE_PcdAmtEnable 
#define _PCD_VALUE_PcdAmtEnable  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdAmtEnable = _PCD_VALUE_PcdAmtEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdAmtEnable;
#define _PCD_GET_MODE_BOOL_PcdAmtEnable  _gPcd_FixedAtBuild_PcdAmtEnable
//#define _PCD_SET_MODE_BOOL_PcdAmtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspBinaryEnable  936U
#define _PCD_SIZE_PcdFspBinaryEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspBinaryEnable  _PCD_SIZE_PcdFspBinaryEnable 
#define _PCD_VALUE_PcdFspBinaryEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdFspBinaryEnable = _PCD_VALUE_PcdFspBinaryEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFspBinaryEnable;
#define _PCD_GET_MODE_BOOL_PcdFspBinaryEnable  _gPcd_FixedAtBuild_PcdFspBinaryEnable
//#define _PCD_SET_MODE_BOOL_PcdFspBinaryEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSoftwareGuardEnable  996U
#define _PCD_SIZE_PcdSoftwareGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdSoftwareGuardEnable  _PCD_SIZE_PcdSoftwareGuardEnable 
#define _PCD_VALUE_PcdSoftwareGuardEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdSoftwareGuardEnable = _PCD_VALUE_PcdSoftwareGuardEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdSoftwareGuardEnable  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdSoftwareGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdITbtEnable  942U
#define _PCD_SIZE_PcdITbtEnable 1
#define _PCD_GET_MODE_SIZE_PcdITbtEnable  _PCD_SIZE_PcdITbtEnable 
#define _PCD_VALUE_PcdITbtEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdITbtEnable = _PCD_VALUE_PcdITbtEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdITbtEnable;
#define _PCD_GET_MODE_BOOL_PcdITbtEnable  _gPcd_FixedAtBuild_PcdITbtEnable
//#define _PCD_SET_MODE_BOOL_PcdITbtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdItbmSmi  946U
#define _PCD_SIZE_PcdItbmSmi 1
#define _PCD_GET_MODE_SIZE_PcdItbmSmi  _PCD_SIZE_PcdItbmSmi 
#define _PCD_VALUE_PcdItbmSmi  0x28U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdItbmSmi = _PCD_VALUE_PcdItbmSmi;
extern const  UINT8  _gPcd_FixedAtBuild_PcdItbmSmi;
#define _PCD_GET_MODE_8_PcdItbmSmi  _gPcd_FixedAtBuild_PcdItbmSmi
//#define _PCD_SET_MODE_8_PcdItbmSmi  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFviSmbiosType  938U
#define _PCD_SIZE_PcdFviSmbiosType 1
#define _PCD_GET_MODE_SIZE_PcdFviSmbiosType  _PCD_SIZE_PcdFviSmbiosType 
#define _PCD_VALUE_PcdFviSmbiosType  0xDDU
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdFviSmbiosType = _PCD_VALUE_PcdFviSmbiosType;
extern const  UINT8  _gPcd_FixedAtBuild_PcdFviSmbiosType;
#define _PCD_GET_MODE_8_PcdFviSmbiosType  _gPcd_FixedAtBuild_PcdFviSmbiosType
//#define _PCD_SET_MODE_8_PcdFviSmbiosType  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTmeLibSupported  1007U
#define _PCD_SIZE_PcdTmeLibSupported 1
#define _PCD_GET_MODE_SIZE_PcdTmeLibSupported  _PCD_SIZE_PcdTmeLibSupported 
#define _PCD_VALUE_PcdTmeLibSupported  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdTmeLibSupported = _PCD_VALUE_PcdTmeLibSupported;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdTmeLibSupported;
#define _PCD_GET_MODE_BOOL_PcdTmeLibSupported  _gPcd_FixedAtBuild_PcdTmeLibSupported
//#define _PCD_SET_MODE_BOOL_PcdTmeLibSupported  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdOverclockEnable  950U
#define _PCD_SIZE_PcdOverclockEnable 1
#define _PCD_GET_MODE_SIZE_PcdOverclockEnable  _PCD_SIZE_PcdOverclockEnable 
#define _PCD_VALUE_PcdOverclockEnable  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdOverclockEnable = _PCD_VALUE_PcdOverclockEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdOverclockEnable;
#define _PCD_GET_MODE_BOOL_PcdOverclockEnable  _gPcd_FixedAtBuild_PcdOverclockEnable
//#define _PCD_SET_MODE_BOOL_PcdOverclockEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEmbeddedEnable  932U
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable  _PCD_SIZE_PcdEmbeddedEnable 
#define _PCD_VALUE_PcdEmbeddedEnable  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable = _PCD_VALUE_PcdEmbeddedEnable;
extern const  UINT8  _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesSetting  25U
#define _PCD_TOKEN_PcdCpuFeaturesSetting  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesSetting
#define _PCD_GET_MODE_PTR_PcdCpuFeaturesSetting  LibPcdGetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting)
#define _PCD_GET_MODE_SIZE_PcdCpuFeaturesSetting LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting)
#define _PCD_SET_MODE_PTR_PcdCpuFeaturesSetting(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdCpuFeaturesSetting(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesSetting, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceMemSize  1610612754U
#define _PCD_TOKEN_PcdCpuProcTraceMemSize  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceMemSize
#define _PCD_GET_MODE_32_PcdCpuProcTraceMemSize  LibPcdGetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceMemSize)
#define _PCD_GET_MODE_SIZE_PcdCpuProcTraceMemSize LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceMemSize)
#define _PCD_SET_MODE_32_PcdCpuProcTraceMemSize(Value)  LibPcdSetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceMemSize, (Value))
#define _PCD_SET_MODE_32_S_PcdCpuProcTraceMemSize(Value)  LibPcdSetEx32S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceMemSize, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceOutputScheme  1610612757U
#define _PCD_TOKEN_PcdCpuProcTraceOutputScheme  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuProcTraceOutputScheme
#define _PCD_GET_MODE_8_PcdCpuProcTraceOutputScheme  LibPcdGetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceOutputScheme)
#define _PCD_GET_MODE_SIZE_PcdCpuProcTraceOutputScheme LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceOutputScheme)
#define _PCD_SET_MODE_8_PcdCpuProcTraceOutputScheme(Value)  LibPcdSetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceOutputScheme, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuProcTraceOutputScheme(Value)  LibPcdSetEx8S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuProcTraceOutputScheme, (Value))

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

#define _PCD_TOKEN_PcdSiliconInitTempPciBusMax  982U
#define _PCD_SIZE_PcdSiliconInitTempPciBusMax 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempPciBusMax  _PCD_SIZE_PcdSiliconInitTempPciBusMax 
#define _PCD_VALUE_PcdSiliconInitTempPciBusMax  18U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMax = _PCD_VALUE_PcdSiliconInitTempPciBusMax;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMax;
#define _PCD_GET_MODE_8_PcdSiliconInitTempPciBusMax  _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMax
//#define _PCD_SET_MODE_8_PcdSiliconInitTempPciBusMax  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSiliconInitTempPciBusMin  983U
#define _PCD_SIZE_PcdSiliconInitTempPciBusMin 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempPciBusMin  _PCD_SIZE_PcdSiliconInitTempPciBusMin 
#define _PCD_VALUE_PcdSiliconInitTempPciBusMin  10U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMin = _PCD_VALUE_PcdSiliconInitTempPciBusMin;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMin;
#define _PCD_GET_MODE_8_PcdSiliconInitTempPciBusMin  _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMin
//#define _PCD_SET_MODE_8_PcdSiliconInitTempPciBusMin  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdHybridStorageSupport  941U
#define _PCD_SIZE_PcdHybridStorageSupport 1
#define _PCD_GET_MODE_SIZE_PcdHybridStorageSupport  _PCD_SIZE_PcdHybridStorageSupport 
#define _PCD_VALUE_PcdHybridStorageSupport  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdHybridStorageSupport = _PCD_VALUE_PcdHybridStorageSupport;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdHybridStorageSupport;
#define _PCD_GET_MODE_BOOL_PcdHybridStorageSupport  _gPcd_FixedAtBuild_PcdHybridStorageSupport
//#define _PCD_SET_MODE_BOOL_PcdHybridStorageSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdCpuNumberOfReservedVariableMtrrs  1035U
#define _PCD_SIZE_PcdCpuNumberOfReservedVariableMtrrs 4
#define _PCD_GET_MODE_SIZE_PcdCpuNumberOfReservedVariableMtrrs  _PCD_SIZE_PcdCpuNumberOfReservedVariableMtrrs 
#define _PCD_VALUE_PcdCpuNumberOfReservedVariableMtrrs  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuNumberOfReservedVariableMtrrs = _PCD_VALUE_PcdCpuNumberOfReservedVariableMtrrs;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuNumberOfReservedVariableMtrrs;
#define _PCD_GET_MODE_32_PcdCpuNumberOfReservedVariableMtrrs  _gPcd_FixedAtBuild_PcdCpuNumberOfReservedVariableMtrrs
//#define _PCD_SET_MODE_32_PcdCpuNumberOfReservedVariableMtrrs  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuTraceHubMtbBarBase  923U
#define _PCD_SIZE_PcdCpuTraceHubMtbBarBase 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubMtbBarBase  _PCD_SIZE_PcdCpuTraceHubMtbBarBase 
#define _PCD_VALUE_PcdCpuTraceHubMtbBarBase  0xfad00000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarBase = _PCD_VALUE_PcdCpuTraceHubMtbBarBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarBase;
#define _PCD_GET_MODE_32_PcdCpuTraceHubMtbBarBase  _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarBase
//#define _PCD_SET_MODE_32_PcdCpuTraceHubMtbBarBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuTraceHubMtbBarSize  924U
#define _PCD_SIZE_PcdCpuTraceHubMtbBarSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubMtbBarSize  _PCD_SIZE_PcdCpuTraceHubMtbBarSize 
#define _PCD_VALUE_PcdCpuTraceHubMtbBarSize  0x100000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarSize = _PCD_VALUE_PcdCpuTraceHubMtbBarSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarSize;
#define _PCD_GET_MODE_32_PcdCpuTraceHubMtbBarSize  _gPcd_FixedAtBuild_PcdCpuTraceHubMtbBarSize
//#define _PCD_SET_MODE_32_PcdCpuTraceHubMtbBarSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuTraceHubSwBarBase  927U
#define _PCD_SIZE_PcdCpuTraceHubSwBarBase 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubSwBarBase  _PCD_SIZE_PcdCpuTraceHubSwBarBase 
#define _PCD_VALUE_PcdCpuTraceHubSwBarBase  0xfc000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarBase = _PCD_VALUE_PcdCpuTraceHubSwBarBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarBase;
#define _PCD_GET_MODE_32_PcdCpuTraceHubSwBarBase  _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarBase
//#define _PCD_SET_MODE_32_PcdCpuTraceHubSwBarBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuTraceHubSwBarSize  928U
#define _PCD_SIZE_PcdCpuTraceHubSwBarSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubSwBarSize  _PCD_SIZE_PcdCpuTraceHubSwBarSize 
#define _PCD_VALUE_PcdCpuTraceHubSwBarSize  0x800000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarSize = _PCD_VALUE_PcdCpuTraceHubSwBarSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarSize;
#define _PCD_GET_MODE_32_PcdCpuTraceHubSwBarSize  _gPcd_FixedAtBuild_PcdCpuTraceHubSwBarSize
//#define _PCD_SET_MODE_32_PcdCpuTraceHubSwBarSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuTraceHubRtitBarBase  925U
#define _PCD_SIZE_PcdCpuTraceHubRtitBarBase 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubRtitBarBase  _PCD_SIZE_PcdCpuTraceHubRtitBarBase 
#define _PCD_VALUE_PcdCpuTraceHubRtitBarBase  0xfacfc000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubRtitBarBase = _PCD_VALUE_PcdCpuTraceHubRtitBarBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubRtitBarBase;
#define _PCD_GET_MODE_32_PcdCpuTraceHubRtitBarBase  _gPcd_FixedAtBuild_PcdCpuTraceHubRtitBarBase
//#define _PCD_SET_MODE_32_PcdCpuTraceHubRtitBarBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuTraceHubRtitBarSize  926U
#define _PCD_SIZE_PcdCpuTraceHubRtitBarSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubRtitBarSize  _PCD_SIZE_PcdCpuTraceHubRtitBarSize 
#define _PCD_VALUE_PcdCpuTraceHubRtitBarSize  0x4000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubRtitBarSize = _PCD_VALUE_PcdCpuTraceHubRtitBarSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubRtitBarSize;
#define _PCD_GET_MODE_32_PcdCpuTraceHubRtitBarSize  _gPcd_FixedAtBuild_PcdCpuTraceHubRtitBarSize
//#define _PCD_SET_MODE_32_PcdCpuTraceHubRtitBarSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuTraceHubFwBarBase  921U
#define _PCD_SIZE_PcdCpuTraceHubFwBarBase 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubFwBarBase  _PCD_SIZE_PcdCpuTraceHubFwBarBase 
#define _PCD_VALUE_PcdCpuTraceHubFwBarBase  0xfae00000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubFwBarBase = _PCD_VALUE_PcdCpuTraceHubFwBarBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubFwBarBase;
#define _PCD_GET_MODE_32_PcdCpuTraceHubFwBarBase  _gPcd_FixedAtBuild_PcdCpuTraceHubFwBarBase
//#define _PCD_SET_MODE_32_PcdCpuTraceHubFwBarBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCpuTraceHubFwBarSize  922U
#define _PCD_SIZE_PcdCpuTraceHubFwBarSize 4
#define _PCD_GET_MODE_SIZE_PcdCpuTraceHubFwBarSize  _PCD_SIZE_PcdCpuTraceHubFwBarSize 
#define _PCD_VALUE_PcdCpuTraceHubFwBarSize  0x200000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdCpuTraceHubFwBarSize = _PCD_VALUE_PcdCpuTraceHubFwBarSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdCpuTraceHubFwBarSize;
#define _PCD_GET_MODE_32_PcdCpuTraceHubFwBarSize  _gPcd_FixedAtBuild_PcdCpuTraceHubFwBarSize
//#define _PCD_SET_MODE_32_PcdCpuTraceHubFwBarSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdIpuEnable  944U
#define _PCD_SIZE_PcdIpuEnable 1
#define _PCD_GET_MODE_SIZE_PcdIpuEnable  _PCD_SIZE_PcdIpuEnable 
#define _PCD_VALUE_PcdIpuEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdIpuEnable = _PCD_VALUE_PcdIpuEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdIpuEnable;
#define _PCD_GET_MODE_BOOL_PcdIpuEnable  _gPcd_FixedAtBuild_PcdIpuEnable
//#define _PCD_SET_MODE_BOOL_PcdIpuEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_VtdEngine1BaseAddeess  1014U
#define _PCD_SIZE_VtdEngine1BaseAddeess 4
#define _PCD_GET_MODE_SIZE_VtdEngine1BaseAddeess  _PCD_SIZE_VtdEngine1BaseAddeess 
#define _PCD_VALUE_VtdEngine1BaseAddeess  0xFED90000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_VtdEngine1BaseAddeess = _PCD_VALUE_VtdEngine1BaseAddeess;
extern const  UINT32  _gPcd_FixedAtBuild_VtdEngine1BaseAddeess;
#define _PCD_GET_MODE_32_VtdEngine1BaseAddeess  _gPcd_FixedAtBuild_VtdEngine1BaseAddeess
//#define _PCD_SET_MODE_32_VtdEngine1BaseAddeess  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_VtdEngine2BaseAddeess  1015U
#define _PCD_SIZE_VtdEngine2BaseAddeess 4
#define _PCD_GET_MODE_SIZE_VtdEngine2BaseAddeess  _PCD_SIZE_VtdEngine2BaseAddeess 
#define _PCD_VALUE_VtdEngine2BaseAddeess  0xFED92000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_VtdEngine2BaseAddeess = _PCD_VALUE_VtdEngine2BaseAddeess;
extern const  UINT32  _gPcd_FixedAtBuild_VtdEngine2BaseAddeess;
#define _PCD_GET_MODE_32_VtdEngine2BaseAddeess  _gPcd_FixedAtBuild_VtdEngine2BaseAddeess
//#define _PCD_SET_MODE_32_VtdEngine2BaseAddeess  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_VtdEngine3BaseAddeess  1016U
#define _PCD_SIZE_VtdEngine3BaseAddeess 4
#define _PCD_GET_MODE_SIZE_VtdEngine3BaseAddeess  _PCD_SIZE_VtdEngine3BaseAddeess 
#define _PCD_VALUE_VtdEngine3BaseAddeess  0xFED91000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_VtdEngine3BaseAddeess = _PCD_VALUE_VtdEngine3BaseAddeess;
extern const  UINT32  _gPcd_FixedAtBuild_VtdEngine3BaseAddeess;
#define _PCD_GET_MODE_32_VtdEngine3BaseAddeess  _gPcd_FixedAtBuild_VtdEngine3BaseAddeess
//#define _PCD_SET_MODE_32_VtdEngine3BaseAddeess  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_VtdEngine4BaseAddeess  1017U
#define _PCD_SIZE_VtdEngine4BaseAddeess 4
#define _PCD_GET_MODE_SIZE_VtdEngine4BaseAddeess  _PCD_SIZE_VtdEngine4BaseAddeess 
#define _PCD_VALUE_VtdEngine4BaseAddeess  0xFED84000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_VtdEngine4BaseAddeess = _PCD_VALUE_VtdEngine4BaseAddeess;
extern const  UINT32  _gPcd_FixedAtBuild_VtdEngine4BaseAddeess;
#define _PCD_GET_MODE_32_VtdEngine4BaseAddeess  _gPcd_FixedAtBuild_VtdEngine4BaseAddeess
//#define _PCD_SET_MODE_32_VtdEngine4BaseAddeess  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_VtdEngine5BaseAddeess  1018U
#define _PCD_SIZE_VtdEngine5BaseAddeess 4
#define _PCD_GET_MODE_SIZE_VtdEngine5BaseAddeess  _PCD_SIZE_VtdEngine5BaseAddeess 
#define _PCD_VALUE_VtdEngine5BaseAddeess  0xFED85000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_VtdEngine5BaseAddeess = _PCD_VALUE_VtdEngine5BaseAddeess;
extern const  UINT32  _gPcd_FixedAtBuild_VtdEngine5BaseAddeess;
#define _PCD_GET_MODE_32_VtdEngine5BaseAddeess  _gPcd_FixedAtBuild_VtdEngine5BaseAddeess
//#define _PCD_SET_MODE_32_VtdEngine5BaseAddeess  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_VtdEngine6BaseAddeess  1019U
#define _PCD_SIZE_VtdEngine6BaseAddeess 4
#define _PCD_GET_MODE_SIZE_VtdEngine6BaseAddeess  _PCD_SIZE_VtdEngine6BaseAddeess 
#define _PCD_VALUE_VtdEngine6BaseAddeess  0xFED86000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_VtdEngine6BaseAddeess = _PCD_VALUE_VtdEngine6BaseAddeess;
extern const  UINT32  _gPcd_FixedAtBuild_VtdEngine6BaseAddeess;
#define _PCD_GET_MODE_32_VtdEngine6BaseAddeess  _gPcd_FixedAtBuild_VtdEngine6BaseAddeess
//#define _PCD_SET_MODE_32_VtdEngine6BaseAddeess  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_VtdEngine7BaseAddeess  1020U
#define _PCD_SIZE_VtdEngine7BaseAddeess 4
#define _PCD_GET_MODE_SIZE_VtdEngine7BaseAddeess  _PCD_SIZE_VtdEngine7BaseAddeess 
#define _PCD_VALUE_VtdEngine7BaseAddeess  0xFED87000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_VtdEngine7BaseAddeess = _PCD_VALUE_VtdEngine7BaseAddeess;
extern const  UINT32  _gPcd_FixedAtBuild_VtdEngine7BaseAddeess;
#define _PCD_GET_MODE_32_VtdEngine7BaseAddeess  _gPcd_FixedAtBuild_VtdEngine7BaseAddeess
//#define _PCD_SET_MODE_32_VtdEngine7BaseAddeess  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartDebugEnable  965U
#define _PCD_SIZE_PcdSerialIoUartDebugEnable 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartDebugEnable  _PCD_SIZE_PcdSerialIoUartDebugEnable 
#define _PCD_VALUE_PcdSerialIoUartDebugEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartDebugEnable = _PCD_VALUE_PcdSerialIoUartDebugEnable;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialIoUartDebugEnable;
#define _PCD_GET_MODE_8_PcdSerialIoUartDebugEnable  _gPcd_FixedAtBuild_PcdSerialIoUartDebugEnable
//#define _PCD_SET_MODE_8_PcdSerialIoUartDebugEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSerialIoUartNumber  971U
#define _PCD_SIZE_PcdSerialIoUartNumber 1
#define _PCD_GET_MODE_SIZE_PcdSerialIoUartNumber  _PCD_SIZE_PcdSerialIoUartNumber 
#define _PCD_VALUE_PcdSerialIoUartNumber  2U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSerialIoUartNumber = _PCD_VALUE_PcdSerialIoUartNumber;
extern const  UINT8  _gPcd_FixedAtBuild_PcdSerialIoUartNumber;
#define _PCD_GET_MODE_8_PcdSerialIoUartNumber  _gPcd_FixedAtBuild_PcdSerialIoUartNumber
//#define _PCD_SET_MODE_8_PcdSerialIoUartNumber  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdMchBaseAddress  948U
#define _PCD_SIZE_PcdMchBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdMchBaseAddress  _PCD_SIZE_PcdMchBaseAddress 
#define _PCD_VALUE_PcdMchBaseAddress  0xFED10000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdMchBaseAddress = _PCD_VALUE_PcdMchBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdMchBaseAddress;
#define _PCD_GET_MODE_64_PcdMchBaseAddress  _gPcd_FixedAtBuild_PcdMchBaseAddress
//#define _PCD_SET_MODE_64_PcdMchBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdRegBarBaseAddress  956U
#define _PCD_SIZE_PcdRegBarBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdRegBarBaseAddress  _PCD_SIZE_PcdRegBarBaseAddress 
#define _PCD_VALUE_PcdRegBarBaseAddress  0xFB000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdRegBarBaseAddress = _PCD_VALUE_PcdRegBarBaseAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdRegBarBaseAddress;
#define _PCD_GET_MODE_32_PcdRegBarBaseAddress  _gPcd_FixedAtBuild_PcdRegBarBaseAddress
//#define _PCD_SET_MODE_32_PcdRegBarBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdVTdPolicyPropertyMask  307U
#define _PCD_GET_MODE_8_PcdVTdPolicyPropertyMask  LibPcdGet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_GET_MODE_SIZE_PcdVTdPolicyPropertyMask  LibPcdGetSize(_PCD_TOKEN_PcdVTdPolicyPropertyMask)
#define _PCD_SET_MODE_8_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))
#define _PCD_SET_MODE_8_S_PcdVTdPolicyPropertyMask(Value)  LibPcdSet8S(_PCD_TOKEN_PcdVTdPolicyPropertyMask, (Value))

#define _PCD_TOKEN_PcdVTdPeiDmaBufferSize  789U
#define _PCD_SIZE_PcdVTdPeiDmaBufferSize 4
#define _PCD_GET_MODE_SIZE_PcdVTdPeiDmaBufferSize  _PCD_SIZE_PcdVTdPeiDmaBufferSize 
#define _PCD_VALUE_PcdVTdPeiDmaBufferSize  0x04100000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSize = _PCD_VALUE_PcdVTdPeiDmaBufferSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSize;
#define _PCD_GET_MODE_32_PcdVTdPeiDmaBufferSize  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSize
//#define _PCD_SET_MODE_32_PcdVTdPeiDmaBufferSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdVTdPeiDmaBufferSizeS3  790U
#define _PCD_SIZE_PcdVTdPeiDmaBufferSizeS3 4
#define _PCD_GET_MODE_SIZE_PcdVTdPeiDmaBufferSizeS3  _PCD_SIZE_PcdVTdPeiDmaBufferSizeS3 
#define _PCD_VALUE_PcdVTdPeiDmaBufferSizeS3  0x00200000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSizeS3 = _PCD_VALUE_PcdVTdPeiDmaBufferSizeS3;
extern const  UINT32  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSizeS3;
#define _PCD_GET_MODE_32_PcdVTdPeiDmaBufferSizeS3  _gPcd_FixedAtBuild_PcdVTdPeiDmaBufferSizeS3
//#define _PCD_SET_MODE_32_PcdVTdPeiDmaBufferSizeS3  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSmbusBaseAddress  993U
#define _PCD_SIZE_PcdSmbusBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdSmbusBaseAddress  _PCD_SIZE_PcdSmbusBaseAddress 
#define _PCD_VALUE_PcdSmbusBaseAddress  0xEFA0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdSmbusBaseAddress = _PCD_VALUE_PcdSmbusBaseAddress;
extern const  UINT16  _gPcd_FixedAtBuild_PcdSmbusBaseAddress;
#define _PCD_GET_MODE_16_PcdSmbusBaseAddress  _gPcd_FixedAtBuild_PcdSmbusBaseAddress
//#define _PCD_SET_MODE_16_PcdSmbusBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTsegSize  1011U
#define _PCD_SIZE_PcdTsegSize 4
#define _PCD_GET_MODE_SIZE_PcdTsegSize  _PCD_SIZE_PcdTsegSize 
#define _PCD_VALUE_PcdTsegSize  0x1000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdTsegSize = _PCD_VALUE_PcdTsegSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdTsegSize;
#define _PCD_GET_MODE_32_PcdTsegSize  _gPcd_FixedAtBuild_PcdTsegSize
//#define _PCD_SET_MODE_32_PcdTsegSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTxtEnable  1012U
#define _PCD_SIZE_PcdTxtEnable 1
#define _PCD_GET_MODE_SIZE_PcdTxtEnable  _PCD_SIZE_PcdTxtEnable 
#define _PCD_VALUE_PcdTxtEnable  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdTxtEnable = _PCD_VALUE_PcdTxtEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdTxtEnable;
#define _PCD_GET_MODE_BOOL_PcdTxtEnable  _gPcd_FixedAtBuild_PcdTxtEnable
//#define _PCD_SET_MODE_BOOL_PcdTxtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength  2097153U
#define _PCD_TOKEN_PcdPciExpressRegionLength  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength
#define _PCD_GET_MODE_32_PcdPciExpressRegionLength  LibPcdGetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_GET_MODE_SIZE_PcdPciExpressRegionLength LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_SET_MODE_32_PcdPciExpressRegionLength(Value)  LibPcdSetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_SET_MODE_32_S_PcdPciExpressRegionLength(Value)  LibPcdSetEx32S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))

#define _PCD_TOKEN_PcdDebugPrintErrorLevel  717U
#define _PCD_SIZE_PcdDebugPrintErrorLevel 4
#define _PCD_GET_MODE_SIZE_PcdDebugPrintErrorLevel  _PCD_SIZE_PcdDebugPrintErrorLevel 
#define _PCD_VALUE_PcdDebugPrintErrorLevel  0x80000044U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel = _PCD_VALUE_PcdDebugPrintErrorLevel;
extern const  UINT32  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel;
#define _PCD_GET_MODE_32_PcdDebugPrintErrorLevel  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel
//#define _PCD_SET_MODE_32_PcdDebugPrintErrorLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdTcoBaseAddress  1004U
#define _PCD_SIZE_PcdTcoBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdTcoBaseAddress  _PCD_SIZE_PcdTcoBaseAddress 
#define _PCD_VALUE_PcdTcoBaseAddress  0x400U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT16 _gPcd_FixedAtBuild_PcdTcoBaseAddress = _PCD_VALUE_PcdTcoBaseAddress;
extern const  UINT16  _gPcd_FixedAtBuild_PcdTcoBaseAddress;
#define _PCD_GET_MODE_16_PcdTcoBaseAddress  _gPcd_FixedAtBuild_PcdTcoBaseAddress
//#define _PCD_SET_MODE_16_PcdTcoBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPostCodePropertyMask  729U
#define _PCD_SIZE_PcdPostCodePropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdPostCodePropertyMask  _PCD_SIZE_PcdPostCodePropertyMask 
#define _PCD_VALUE_PcdPostCodePropertyMask  0x08U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdPostCodePropertyMask = _PCD_VALUE_PcdPostCodePropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdPostCodePropertyMask;
#define _PCD_GET_MODE_8_PcdPostCodePropertyMask  _gPcd_FixedAtBuild_PcdPostCodePropertyMask
//#define _PCD_SET_MODE_8_PcdPostCodePropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdBoardId  29U
#define _PCD_GET_MODE_16_PcdBoardId  LibPcdGet16(_PCD_TOKEN_PcdBoardId)
#define _PCD_GET_MODE_SIZE_PcdBoardId  LibPcdGetSize(_PCD_TOKEN_PcdBoardId)
#define _PCD_SET_MODE_16_PcdBoardId(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardId, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardId(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardId, (Value))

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

#define _PCD_TOKEN_PcdMaximumGuidedExtractHandler  724U
#define _PCD_SIZE_PcdMaximumGuidedExtractHandler 4
#define _PCD_GET_MODE_SIZE_PcdMaximumGuidedExtractHandler  _PCD_SIZE_PcdMaximumGuidedExtractHandler 
#define _PCD_VALUE_PcdMaximumGuidedExtractHandler  0x10U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMaximumGuidedExtractHandler = _PCD_VALUE_PcdMaximumGuidedExtractHandler;
extern const  UINT32  _gPcd_FixedAtBuild_PcdMaximumGuidedExtractHandler;
#define _PCD_GET_MODE_32_PcdMaximumGuidedExtractHandler  _gPcd_FixedAtBuild_PcdMaximumGuidedExtractHandler
//#define _PCD_SET_MODE_32_PcdMaximumGuidedExtractHandler  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMrcRcompTarget  104U
#define _PCD_GET_MODE_32_PcdMrcRcompTarget  LibPcdGet32(_PCD_TOKEN_PcdMrcRcompTarget)
#define _PCD_GET_MODE_SIZE_PcdMrcRcompTarget  LibPcdGetSize(_PCD_TOKEN_PcdMrcRcompTarget)
#define _PCD_SET_MODE_32_PcdMrcRcompTarget(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcRcompTarget, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcRcompTarget(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcRcompTarget, (Value))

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

#define _PCD_TOKEN_PcdMrcDqsMapCpu2Dram  101U
#define _PCD_GET_MODE_32_PcdMrcDqsMapCpu2Dram  LibPcdGet32(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram)
#define _PCD_GET_MODE_SIZE_PcdMrcDqsMapCpu2Dram  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram)
#define _PCD_SET_MODE_32_PcdMrcDqsMapCpu2Dram(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqsMapCpu2Dram(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqsMapCpu2Dram, (Value))

#define _PCD_TOKEN_PcdMrcDqsMapCpu2DramSize  102U
#define _PCD_GET_MODE_16_PcdMrcDqsMapCpu2DramSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqsMapCpu2DramSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize)
#define _PCD_SET_MODE_16_PcdMrcDqsMapCpu2DramSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqsMapCpu2DramSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqsMapCpu2DramSize, (Value))

#define _PCD_TOKEN_PcdMrcSpdData  121U
#define _PCD_GET_MODE_32_PcdMrcSpdData  LibPcdGet32(_PCD_TOKEN_PcdMrcSpdData)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdData  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdData)
#define _PCD_SET_MODE_32_PcdMrcSpdData(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcSpdData, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcSpdData(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcSpdData, (Value))

#define _PCD_TOKEN_PcdMrcSpdDataSize  126U
#define _PCD_GET_MODE_16_PcdMrcSpdDataSize  LibPcdGet16(_PCD_TOKEN_PcdMrcSpdDataSize)
#define _PCD_GET_MODE_SIZE_PcdMrcSpdDataSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcSpdDataSize)
#define _PCD_SET_MODE_16_PcdMrcSpdDataSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcSpdDataSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcSpdDataSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcSpdDataSize, (Value))

#define _PCD_TOKEN_PcdFspWrapperEnable  937U
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable  _PCD_SIZE_PcdFspWrapperEnable 
#define _PCD_VALUE_PcdFspWrapperEnable  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdFspWrapperEnable = _PCD_VALUE_PcdFspWrapperEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashNvStorageSize  812U
#define _PCD_SIZE_PcdFlashNvStorageSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashNvStorageSize  _PCD_SIZE_PcdFlashNvStorageSize 
#define _PCD_VALUE_PcdFlashNvStorageSize  0x00000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashNvStorageSize = _PCD_VALUE_PcdFlashNvStorageSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashNvStorageSize;
#define _PCD_GET_MODE_32_PcdFlashNvStorageSize  _gPcd_FixedAtBuild_PcdFlashNvStorageSize
//#define _PCD_SET_MODE_32_PcdFlashNvStorageSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashFvFirmwareBinariesBase  599U
#define _PCD_SIZE_PcdFlashFvFirmwareBinariesBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFirmwareBinariesBase  _PCD_SIZE_PcdFlashFvFirmwareBinariesBase 
#define _PCD_VALUE_PcdFlashFvFirmwareBinariesBase  0xfff40000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase = _PCD_VALUE_PcdFlashFvFirmwareBinariesBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase;
#define _PCD_GET_MODE_32_PcdFlashFvFirmwareBinariesBase  _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase
//#define _PCD_SET_MODE_32_PcdFlashFvFirmwareBinariesBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashMicrocodeFvBase  933U
#define _PCD_SIZE_PcdFlashMicrocodeFvBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashMicrocodeFvBase  _PCD_SIZE_PcdFlashMicrocodeFvBase 
#define _PCD_VALUE_PcdFlashMicrocodeFvBase  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashMicrocodeFvBase = _PCD_VALUE_PcdFlashMicrocodeFvBase;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashMicrocodeFvBase;
#define _PCD_GET_MODE_32_PcdFlashMicrocodeFvBase  _gPcd_FixedAtBuild_PcdFlashMicrocodeFvBase
//#define _PCD_SET_MODE_32_PcdFlashMicrocodeFvBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashMicrocodeFvSize  934U
#define _PCD_SIZE_PcdFlashMicrocodeFvSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashMicrocodeFvSize  _PCD_SIZE_PcdFlashMicrocodeFvSize 
#define _PCD_VALUE_PcdFlashMicrocodeFvSize  0x000A0000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashMicrocodeFvSize = _PCD_VALUE_PcdFlashMicrocodeFvSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashMicrocodeFvSize;
#define _PCD_GET_MODE_32_PcdFlashMicrocodeFvSize  _gPcd_FixedAtBuild_PcdFlashMicrocodeFvSize
//#define _PCD_SET_MODE_32_PcdFlashMicrocodeFvSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFlashMicrocodeOffset  935U
#define _PCD_SIZE_PcdFlashMicrocodeOffset 4
#define _PCD_GET_MODE_SIZE_PcdFlashMicrocodeOffset  _PCD_SIZE_PcdFlashMicrocodeOffset 
#define _PCD_VALUE_PcdFlashMicrocodeOffset  0x00000060U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFlashMicrocodeOffset = _PCD_VALUE_PcdFlashMicrocodeOffset;
extern const  UINT32  _gPcd_FixedAtBuild_PcdFlashMicrocodeOffset;
#define _PCD_GET_MODE_32_PcdFlashMicrocodeOffset  _gPcd_FixedAtBuild_PcdFlashMicrocodeOffset
//#define _PCD_SET_MODE_32_PcdFlashMicrocodeOffset  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdBiosSize  915U
#define _PCD_SIZE_PcdBiosSize 4
#define _PCD_GET_MODE_SIZE_PcdBiosSize  _PCD_SIZE_PcdBiosSize 
#define _PCD_VALUE_PcdBiosSize  0x1000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdBiosSize = _PCD_VALUE_PcdBiosSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdBiosSize;
#define _PCD_GET_MODE_32_PcdBiosSize  _gPcd_FixedAtBuild_PcdBiosSize
//#define _PCD_SET_MODE_32_PcdBiosSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdVmdEnable  1013U
#define _PCD_SIZE_PcdVmdEnable 1
#define _PCD_GET_MODE_SIZE_PcdVmdEnable  _PCD_SIZE_PcdVmdEnable 
#define _PCD_VALUE_PcdVmdEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdVmdEnable = _PCD_VALUE_PcdVmdEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdVmdEnable;
#define _PCD_GET_MODE_BOOL_PcdVmdEnable  _gPcd_FixedAtBuild_PcdVmdEnable
//#define _PCD_SET_MODE_BOOL_PcdVmdEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformEfiAcpiReclaimMemorySize  823U
#define _PCD_SIZE_PcdPlatformEfiAcpiReclaimMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiAcpiReclaimMemorySize  _PCD_SIZE_PcdPlatformEfiAcpiReclaimMemorySize 
#define _PCD_VALUE_PcdPlatformEfiAcpiReclaimMemorySize  0x280U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiAcpiReclaimMemorySize = _PCD_VALUE_PcdPlatformEfiAcpiReclaimMemorySize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdPlatformEfiAcpiReclaimMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiAcpiReclaimMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiAcpiReclaimMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiAcpiReclaimMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformEfiAcpiNvsMemorySize  822U
#define _PCD_SIZE_PcdPlatformEfiAcpiNvsMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiAcpiNvsMemorySize  _PCD_SIZE_PcdPlatformEfiAcpiNvsMemorySize 
#define _PCD_VALUE_PcdPlatformEfiAcpiNvsMemorySize  0x100U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiAcpiNvsMemorySize = _PCD_VALUE_PcdPlatformEfiAcpiNvsMemorySize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdPlatformEfiAcpiNvsMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiAcpiNvsMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiAcpiNvsMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiAcpiNvsMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformEfiReservedMemorySize  824U
#define _PCD_SIZE_PcdPlatformEfiReservedMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiReservedMemorySize  _PCD_SIZE_PcdPlatformEfiReservedMemorySize 
#define _PCD_VALUE_PcdPlatformEfiReservedMemorySize  0x2500U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiReservedMemorySize = _PCD_VALUE_PcdPlatformEfiReservedMemorySize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdPlatformEfiReservedMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiReservedMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiReservedMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiReservedMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformEfiRtDataMemorySize  826U
#define _PCD_SIZE_PcdPlatformEfiRtDataMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiRtDataMemorySize  _PCD_SIZE_PcdPlatformEfiRtDataMemorySize 
#define _PCD_VALUE_PcdPlatformEfiRtDataMemorySize  0x78U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiRtDataMemorySize = _PCD_VALUE_PcdPlatformEfiRtDataMemorySize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdPlatformEfiRtDataMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiRtDataMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiRtDataMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiRtDataMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformEfiRtCodeMemorySize  825U
#define _PCD_SIZE_PcdPlatformEfiRtCodeMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdPlatformEfiRtCodeMemorySize  _PCD_SIZE_PcdPlatformEfiRtCodeMemorySize 
#define _PCD_VALUE_PcdPlatformEfiRtCodeMemorySize  0x100U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPlatformEfiRtCodeMemorySize = _PCD_VALUE_PcdPlatformEfiRtCodeMemorySize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdPlatformEfiRtCodeMemorySize;
#define _PCD_GET_MODE_32_PcdPlatformEfiRtCodeMemorySize  _gPcd_FixedAtBuild_PcdPlatformEfiRtCodeMemorySize
//#define _PCD_SET_MODE_32_PcdPlatformEfiRtCodeMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMrcIceLake  615U
#define _PCD_SIZE_PcdMrcIceLake 1
#define _PCD_GET_MODE_SIZE_PcdMrcIceLake  _PCD_SIZE_PcdMrcIceLake 
#define _PCD_VALUE_PcdMrcIceLake  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdMrcIceLake = _PCD_VALUE_PcdMrcIceLake;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdMrcIceLake;
#define _PCD_GET_MODE_BOOL_PcdMrcIceLake  _gPcd_FixedAtBuild_PcdMrcIceLake
//#define _PCD_SET_MODE_BOOL_PcdMrcIceLake  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMrcTigerLake  617U
#define _PCD_SIZE_PcdMrcTigerLake 1
#define _PCD_GET_MODE_SIZE_PcdMrcTigerLake  _PCD_SIZE_PcdMrcTigerLake 
#define _PCD_VALUE_PcdMrcTigerLake  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdMrcTigerLake = _PCD_VALUE_PcdMrcTigerLake;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdMrcTigerLake;
#define _PCD_GET_MODE_BOOL_PcdMrcTigerLake  _gPcd_FixedAtBuild_PcdMrcTigerLake
//#define _PCD_SET_MODE_BOOL_PcdMrcTigerLake  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMrcCometLake1  614U
#define _PCD_SIZE_PcdMrcCometLake1 1
#define _PCD_GET_MODE_SIZE_PcdMrcCometLake1  _PCD_SIZE_PcdMrcCometLake1 
#define _PCD_VALUE_PcdMrcCometLake1  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdMrcCometLake1 = _PCD_VALUE_PcdMrcCometLake1;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdMrcCometLake1;
#define _PCD_GET_MODE_BOOL_PcdMrcCometLake1  _gPcd_FixedAtBuild_PcdMrcCometLake1
//#define _PCD_SET_MODE_BOOL_PcdMrcCometLake1  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdMrcRocketLake  616U
#define _PCD_SIZE_PcdMrcRocketLake 1
#define _PCD_GET_MODE_SIZE_PcdMrcRocketLake  _PCD_SIZE_PcdMrcRocketLake 
#define _PCD_VALUE_PcdMrcRocketLake  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdMrcRocketLake = _PCD_VALUE_PcdMrcRocketLake;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdMrcRocketLake;
#define _PCD_GET_MODE_BOOL_PcdMrcRocketLake  _gPcd_FixedAtBuild_PcdMrcRocketLake
//#define _PCD_SET_MODE_BOOL_PcdMrcRocketLake  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPlatformMeFmpCapsuleImageTypeIdGuid  875U
#define _PCD_VALUE_PcdPlatformMeFmpCapsuleImageTypeIdGuid  (VOID *)_gPcd_FixedAtBuild_PcdPlatformMeFmpCapsuleImageTypeIdGuid
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdPlatformMeFmpCapsuleImageTypeIdGuid[1] = {0x0};
extern const UINT8 _gPcd_FixedAtBuild_PcdPlatformMeFmpCapsuleImageTypeIdGuid[1];
#define _PCD_GET_MODE_PTR_PcdPlatformMeFmpCapsuleImageTypeIdGuid  (VOID *)_gPcd_FixedAtBuild_PcdPlatformMeFmpCapsuleImageTypeIdGuid
#define _PCD_SIZE_PcdPlatformMeFmpCapsuleImageTypeIdGuid 1
#define _PCD_GET_MODE_SIZE_PcdPlatformMeFmpCapsuleImageTypeIdGuid  _PCD_SIZE_PcdPlatformMeFmpCapsuleImageTypeIdGuid 
GLOBAL_REMOVE_IF_UNREFERENCED const UINTN _gPcd_FixedAtBuild_Size_PcdPlatformMeFmpCapsuleImageTypeIdGuid = 1;
//#define _PCD_SET_MODE_PTR_PcdPlatformMeFmpCapsuleImageTypeIdGuid  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdTpmInstanceGuid  757U
#define _PCD_VALUE_PcdTpmInstanceGuid  (VOID *)_gPcd_FixedAtBuild_PcdTpmInstanceGuid
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdTpmInstanceGuid[16] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 };
extern const UINT8 _gPcd_FixedAtBuild_PcdTpmInstanceGuid[16];
#define _PCD_GET_MODE_PTR_PcdTpmInstanceGuid  (VOID *)_gPcd_FixedAtBuild_PcdTpmInstanceGuid
#define _PCD_SIZE_PcdTpmInstanceGuid 16
#define _PCD_GET_MODE_SIZE_PcdTpmInstanceGuid  _PCD_SIZE_PcdTpmInstanceGuid 
GLOBAL_REMOVE_IF_UNREFERENCED const UINTN _gPcd_FixedAtBuild_Size_PcdTpmInstanceGuid = 16;
//#define _PCD_SET_MODE_PTR_PcdTpmInstanceGuid  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDmiBaseAddress  858U
#define _PCD_SIZE_PcdDmiBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdDmiBaseAddress  _PCD_SIZE_PcdDmiBaseAddress 
#define _PCD_VALUE_PcdDmiBaseAddress  0xFEDA0000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdDmiBaseAddress = _PCD_VALUE_PcdDmiBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdDmiBaseAddress;
#define _PCD_GET_MODE_64_PcdDmiBaseAddress  _gPcd_FixedAtBuild_PcdDmiBaseAddress
//#define _PCD_SET_MODE_64_PcdDmiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEpBaseAddress  862U
#define _PCD_SIZE_PcdEpBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdEpBaseAddress  _PCD_SIZE_PcdEpBaseAddress 
#define _PCD_VALUE_PcdEpBaseAddress  0xFEDA1000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdEpBaseAddress = _PCD_VALUE_PcdEpBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdEpBaseAddress;
#define _PCD_GET_MODE_64_PcdEpBaseAddress  _gPcd_FixedAtBuild_PcdEpBaseAddress
//#define _PCD_SET_MODE_64_PcdEpBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdGttMmAddress  868U
#define _PCD_SIZE_PcdGttMmAddress 8
#define _PCD_GET_MODE_SIZE_PcdGttMmAddress  _PCD_SIZE_PcdGttMmAddress 
#define _PCD_VALUE_PcdGttMmAddress  3472883712ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdGttMmAddress = _PCD_VALUE_PcdGttMmAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdGttMmAddress;
#define _PCD_GET_MODE_64_PcdGttMmAddress  _gPcd_FixedAtBuild_PcdGttMmAddress
//#define _PCD_SET_MODE_64_PcdGttMmAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdGmAdrAddress  867U
#define _PCD_SIZE_PcdGmAdrAddress 8
#define _PCD_GET_MODE_SIZE_PcdGmAdrAddress  _PCD_SIZE_PcdGmAdrAddress 
#define _PCD_VALUE_PcdGmAdrAddress  3489660928ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdGmAdrAddress = _PCD_VALUE_PcdGmAdrAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdGmAdrAddress;
#define _PCD_GET_MODE_64_PcdGmAdrAddress  _gPcd_FixedAtBuild_PcdGmAdrAddress
//#define _PCD_SET_MODE_64_PcdGmAdrAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdEdramBaseAddress  861U
#define _PCD_SIZE_PcdEdramBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdEdramBaseAddress  _PCD_SIZE_PcdEdramBaseAddress 
#define _PCD_VALUE_PcdEdramBaseAddress  0xFED80000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdEdramBaseAddress = _PCD_VALUE_PcdEdramBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdEdramBaseAddress;
#define _PCD_GET_MODE_64_PcdEdramBaseAddress  _gPcd_FixedAtBuild_PcdEdramBaseAddress
//#define _PCD_SET_MODE_64_PcdEdramBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdHgEnable  940U
#define _PCD_SIZE_PcdHgEnable 1
#define _PCD_GET_MODE_SIZE_PcdHgEnable  _PCD_SIZE_PcdHgEnable 
#define _PCD_VALUE_PcdHgEnable  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdHgEnable = _PCD_VALUE_PcdHgEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdHgEnable;
#define _PCD_GET_MODE_BOOL_PcdHgEnable  _gPcd_FixedAtBuild_PcdHgEnable
//#define _PCD_SET_MODE_BOOL_PcdHgEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdIoExpanderPresent  88U
#define _PCD_GET_MODE_BOOL_PcdIoExpanderPresent  LibPcdGetBool(_PCD_TOKEN_PcdIoExpanderPresent)
#define _PCD_GET_MODE_SIZE_PcdIoExpanderPresent  LibPcdGetSize(_PCD_TOKEN_PcdIoExpanderPresent)
#define _PCD_SET_MODE_BOOL_PcdIoExpanderPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdIoExpanderPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdIoExpanderPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdIoExpanderPresent, (Value))

#define _PCD_TOKEN_PcdSaDdrFreqLimit  226U
#define _PCD_GET_MODE_16_PcdSaDdrFreqLimit  LibPcdGet16(_PCD_TOKEN_PcdSaDdrFreqLimit)
#define _PCD_GET_MODE_SIZE_PcdSaDdrFreqLimit  LibPcdGetSize(_PCD_TOKEN_PcdSaDdrFreqLimit)
#define _PCD_SET_MODE_16_PcdSaDdrFreqLimit(Value)  LibPcdSet16(_PCD_TOKEN_PcdSaDdrFreqLimit, (Value))
#define _PCD_SET_MODE_16_S_PcdSaDdrFreqLimit(Value)  LibPcdSet16S(_PCD_TOKEN_PcdSaDdrFreqLimit, (Value))

#define _PCD_TOKEN_PcdBoardPmcPdEnable  31U
#define _PCD_GET_MODE_BOOL_PcdBoardPmcPdEnable  LibPcdGetBool(_PCD_TOKEN_PcdBoardPmcPdEnable)
#define _PCD_GET_MODE_SIZE_PcdBoardPmcPdEnable  LibPcdGetSize(_PCD_TOKEN_PcdBoardPmcPdEnable)
#define _PCD_SET_MODE_BOOL_PcdBoardPmcPdEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdBoardPmcPdEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdBoardPmcPdEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdBoardPmcPdEnable, (Value))

#define _PCD_TOKEN_PcdUpServerEnable  898U
#define _PCD_SIZE_PcdUpServerEnable 1
#define _PCD_GET_MODE_SIZE_PcdUpServerEnable  _PCD_SIZE_PcdUpServerEnable 
#define _PCD_VALUE_PcdUpServerEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdUpServerEnable = _PCD_VALUE_PcdUpServerEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdUpServerEnable;
#define _PCD_GET_MODE_BOOL_PcdUpServerEnable  _gPcd_FixedAtBuild_PcdUpServerEnable
//#define _PCD_SET_MODE_BOOL_PcdUpServerEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdDisplayAudioHdaVerbTable  60U
#define _PCD_GET_MODE_32_PcdDisplayAudioHdaVerbTable  LibPcdGet32(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable)
#define _PCD_GET_MODE_SIZE_PcdDisplayAudioHdaVerbTable  LibPcdGetSize(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable)
#define _PCD_SET_MODE_32_PcdDisplayAudioHdaVerbTable(Value)  LibPcdSet32(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable, (Value))
#define _PCD_SET_MODE_32_S_PcdDisplayAudioHdaVerbTable(Value)  LibPcdSet32S(_PCD_TOKEN_PcdDisplayAudioHdaVerbTable, (Value))

#define _PCD_TOKEN_PcdSaMiscUserBd  230U
#define _PCD_GET_MODE_8_PcdSaMiscUserBd  LibPcdGet8(_PCD_TOKEN_PcdSaMiscUserBd)
#define _PCD_GET_MODE_SIZE_PcdSaMiscUserBd  LibPcdGetSize(_PCD_TOKEN_PcdSaMiscUserBd)
#define _PCD_SET_MODE_8_PcdSaMiscUserBd(Value)  LibPcdSet8(_PCD_TOKEN_PcdSaMiscUserBd, (Value))
#define _PCD_SET_MODE_8_S_PcdSaMiscUserBd(Value)  LibPcdSet8S(_PCD_TOKEN_PcdSaMiscUserBd, (Value))

#define _PCD_TOKEN_PcdSaMiscMmioSizeAdjustment  229U
#define _PCD_GET_MODE_16_PcdSaMiscMmioSizeAdjustment  LibPcdGet16(_PCD_TOKEN_PcdSaMiscMmioSizeAdjustment)
#define _PCD_GET_MODE_SIZE_PcdSaMiscMmioSizeAdjustment  LibPcdGetSize(_PCD_TOKEN_PcdSaMiscMmioSizeAdjustment)
#define _PCD_SET_MODE_16_PcdSaMiscMmioSizeAdjustment(Value)  LibPcdSet16(_PCD_TOKEN_PcdSaMiscMmioSizeAdjustment, (Value))
#define _PCD_SET_MODE_16_S_PcdSaMiscMmioSizeAdjustment(Value)  LibPcdSet16S(_PCD_TOKEN_PcdSaMiscMmioSizeAdjustment, (Value))

#define _PCD_TOKEN_PcdMrcRcompResistor  103U
#define _PCD_GET_MODE_32_PcdMrcRcompResistor  LibPcdGet32(_PCD_TOKEN_PcdMrcRcompResistor)
#define _PCD_GET_MODE_SIZE_PcdMrcRcompResistor  LibPcdGetSize(_PCD_TOKEN_PcdMrcRcompResistor)
#define _PCD_SET_MODE_32_PcdMrcRcompResistor(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcRcompResistor, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcRcompResistor(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcRcompResistor, (Value))

#define _PCD_TOKEN_PcdMrcDqMapCpu2Dram  97U
#define _PCD_GET_MODE_32_PcdMrcDqMapCpu2Dram  LibPcdGet32(_PCD_TOKEN_PcdMrcDqMapCpu2Dram)
#define _PCD_GET_MODE_SIZE_PcdMrcDqMapCpu2Dram  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqMapCpu2Dram)
#define _PCD_SET_MODE_32_PcdMrcDqMapCpu2Dram(Value)  LibPcdSet32(_PCD_TOKEN_PcdMrcDqMapCpu2Dram, (Value))
#define _PCD_SET_MODE_32_S_PcdMrcDqMapCpu2Dram(Value)  LibPcdSet32S(_PCD_TOKEN_PcdMrcDqMapCpu2Dram, (Value))

#define _PCD_TOKEN_PcdMrcDqMapCpu2DramSize  98U
#define _PCD_GET_MODE_16_PcdMrcDqMapCpu2DramSize  LibPcdGet16(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize)
#define _PCD_GET_MODE_SIZE_PcdMrcDqMapCpu2DramSize  LibPcdGetSize(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize)
#define _PCD_SET_MODE_16_PcdMrcDqMapCpu2DramSize(Value)  LibPcdSet16(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize, (Value))
#define _PCD_SET_MODE_16_S_PcdMrcDqMapCpu2DramSize(Value)  LibPcdSet16S(_PCD_TOKEN_PcdMrcDqMapCpu2DramSize, (Value))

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

#define _PCD_TOKEN_PcdIntelGraphicsVbtFileGuid  306U
#define _PCD_GET_MODE_PTR_PcdIntelGraphicsVbtFileGuid  LibPcdGetPtr(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid)
#define _PCD_GET_MODE_SIZE_PcdIntelGraphicsVbtFileGuid  LibPcdGetSize(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid)
#define _PCD_SET_MODE_PTR_PcdIntelGraphicsVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdIntelGraphicsVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdIntelGraphicsVbtFileGuid, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdRootPortDev  223U
#define _PCD_GET_MODE_8_PcdRootPortDev  LibPcdGet8(_PCD_TOKEN_PcdRootPortDev)
#define _PCD_GET_MODE_SIZE_PcdRootPortDev  LibPcdGetSize(_PCD_TOKEN_PcdRootPortDev)
#define _PCD_SET_MODE_8_PcdRootPortDev(Value)  LibPcdSet8(_PCD_TOKEN_PcdRootPortDev, (Value))
#define _PCD_SET_MODE_8_S_PcdRootPortDev(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRootPortDev, (Value))

#define _PCD_TOKEN_PcdRootPortFunc  224U
#define _PCD_GET_MODE_8_PcdRootPortFunc  LibPcdGet8(_PCD_TOKEN_PcdRootPortFunc)
#define _PCD_GET_MODE_SIZE_PcdRootPortFunc  LibPcdGetSize(_PCD_TOKEN_PcdRootPortFunc)
#define _PCD_SET_MODE_8_PcdRootPortFunc(Value)  LibPcdSet8(_PCD_TOKEN_PcdRootPortFunc, (Value))
#define _PCD_SET_MODE_8_S_PcdRootPortFunc(Value)  LibPcdSet8S(_PCD_TOKEN_PcdRootPortFunc, (Value))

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

#define _PCD_TOKEN_PcdMrcCaVrefConfig  94U
#define _PCD_GET_MODE_8_PcdMrcCaVrefConfig  LibPcdGet8(_PCD_TOKEN_PcdMrcCaVrefConfig)
#define _PCD_GET_MODE_SIZE_PcdMrcCaVrefConfig  LibPcdGetSize(_PCD_TOKEN_PcdMrcCaVrefConfig)
#define _PCD_SET_MODE_8_PcdMrcCaVrefConfig(Value)  LibPcdSet8(_PCD_TOKEN_PcdMrcCaVrefConfig, (Value))
#define _PCD_SET_MODE_8_S_PcdMrcCaVrefConfig(Value)  LibPcdSet8S(_PCD_TOKEN_PcdMrcCaVrefConfig, (Value))

#define _PCD_TOKEN_PcdMobileDramPresent  93U
#define _PCD_GET_MODE_BOOL_PcdMobileDramPresent  LibPcdGetBool(_PCD_TOKEN_PcdMobileDramPresent)
#define _PCD_GET_MODE_SIZE_PcdMobileDramPresent  LibPcdGetSize(_PCD_TOKEN_PcdMobileDramPresent)
#define _PCD_SET_MODE_BOOL_PcdMobileDramPresent(Value)  LibPcdSetBool(_PCD_TOKEN_PcdMobileDramPresent, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdMobileDramPresent(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdMobileDramPresent, (Value))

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

#define _PCD_TOKEN_PcdPchSerialIoI2c0PadInternalTerm  143U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c0PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c0PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c0PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c0PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c0PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c0PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c0PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c0PadInternalTerm, (Value))

#define _PCD_TOKEN_PcdPchSerialIoI2c1PadInternalTerm  144U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c1PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c1PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c1PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c1PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c1PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c1PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c1PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c1PadInternalTerm, (Value))

#define _PCD_TOKEN_PcdPchSerialIoI2c2PadInternalTerm  145U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c2PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c2PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c2PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c2PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c2PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c2PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c2PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c2PadInternalTerm, (Value))

#define _PCD_TOKEN_PcdPchSerialIoI2c3PadInternalTerm  146U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c3PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c3PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c3PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c3PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c3PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c3PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c3PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c3PadInternalTerm, (Value))

#define _PCD_TOKEN_PcdPchSerialIoI2c4PadInternalTerm  147U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c4PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c4PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c4PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c4PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c4PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c4PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c4PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c4PadInternalTerm, (Value))

#define _PCD_TOKEN_PcdPchSerialIoI2c5PadInternalTerm  148U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c5PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c5PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c5PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c5PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c5PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c5PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c5PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c5PadInternalTerm, (Value))

#define _PCD_TOKEN_PcdPchSerialIoI2c6PadInternalTerm  149U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c6PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c6PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c6PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c6PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c6PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c6PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c6PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c6PadInternalTerm, (Value))

#define _PCD_TOKEN_PcdPchSerialIoI2c7PadInternalTerm  150U
#define _PCD_GET_MODE_8_PcdPchSerialIoI2c7PadInternalTerm  LibPcdGet8(_PCD_TOKEN_PcdPchSerialIoI2c7PadInternalTerm)
#define _PCD_GET_MODE_SIZE_PcdPchSerialIoI2c7PadInternalTerm  LibPcdGetSize(_PCD_TOKEN_PcdPchSerialIoI2c7PadInternalTerm)
#define _PCD_SET_MODE_8_PcdPchSerialIoI2c7PadInternalTerm(Value)  LibPcdSet8(_PCD_TOKEN_PcdPchSerialIoI2c7PadInternalTerm, (Value))
#define _PCD_SET_MODE_8_S_PcdPchSerialIoI2c7PadInternalTerm(Value)  LibPcdSet8S(_PCD_TOKEN_PcdPchSerialIoI2c7PadInternalTerm, (Value))

#define _PCD_TOKEN_PcdSmbusAlertEnable  234U
#define _PCD_GET_MODE_BOOL_PcdSmbusAlertEnable  LibPcdGetBool(_PCD_TOKEN_PcdSmbusAlertEnable)
#define _PCD_GET_MODE_SIZE_PcdSmbusAlertEnable  LibPcdGetSize(_PCD_TOKEN_PcdSmbusAlertEnable)
#define _PCD_SET_MODE_BOOL_PcdSmbusAlertEnable(Value)  LibPcdSetBool(_PCD_TOKEN_PcdSmbusAlertEnable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdSmbusAlertEnable(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdSmbusAlertEnable, (Value))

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

#define _PCD_TOKEN_PcdSystemFmpCapsuleImageTypeIdGuid  703U
#define _PCD_VALUE_PcdSystemFmpCapsuleImageTypeIdGuid  (VOID *)_gPcd_FixedAtBuild_PcdSystemFmpCapsuleImageTypeIdGuid
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdSystemFmpCapsuleImageTypeIdGuid[1] = {0x0};
extern const UINT8 _gPcd_FixedAtBuild_PcdSystemFmpCapsuleImageTypeIdGuid[1];
#define _PCD_GET_MODE_PTR_PcdSystemFmpCapsuleImageTypeIdGuid  (VOID *)_gPcd_FixedAtBuild_PcdSystemFmpCapsuleImageTypeIdGuid
#define _PCD_SIZE_PcdSystemFmpCapsuleImageTypeIdGuid 1
#define _PCD_GET_MODE_SIZE_PcdSystemFmpCapsuleImageTypeIdGuid  _PCD_SIZE_PcdSystemFmpCapsuleImageTypeIdGuid 
GLOBAL_REMOVE_IF_UNREFERENCED const UINTN _gPcd_FixedAtBuild_Size_PcdSystemFmpCapsuleImageTypeIdGuid = 1;
//#define _PCD_SET_MODE_PTR_PcdSystemFmpCapsuleImageTypeIdGuid  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdCmlVbtFileGuid  318U
#define _PCD_GET_MODE_PTR_PcdCmlVbtFileGuid  LibPcdGetPtr(_PCD_TOKEN_PcdCmlVbtFileGuid)
#define _PCD_GET_MODE_SIZE_PcdCmlVbtFileGuid  LibPcdGetSize(_PCD_TOKEN_PcdCmlVbtFileGuid)
#define _PCD_SET_MODE_PTR_PcdCmlVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdCmlVbtFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdCmlVbtFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdCmlVbtFileGuid, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdPcieResizableBarSupport  296U
#define _PCD_GET_MODE_BOOL_PcdPcieResizableBarSupport  LibPcdGetBool(_PCD_TOKEN_PcdPcieResizableBarSupport)
#define _PCD_GET_MODE_SIZE_PcdPcieResizableBarSupport  LibPcdGetSize(_PCD_TOKEN_PcdPcieResizableBarSupport)
#define _PCD_SET_MODE_BOOL_PcdPcieResizableBarSupport(Value)  LibPcdSetBool(_PCD_TOKEN_PcdPcieResizableBarSupport, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdPcieResizableBarSupport(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdPcieResizableBarSupport, (Value))

#define _PCD_TOKEN_PcdElixirSpringsPatchBinEnable  598U
#define _PCD_SIZE_PcdElixirSpringsPatchBinEnable 1
#define _PCD_GET_MODE_SIZE_PcdElixirSpringsPatchBinEnable  _PCD_SIZE_PcdElixirSpringsPatchBinEnable 
#define _PCD_VALUE_PcdElixirSpringsPatchBinEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdElixirSpringsPatchBinEnable = _PCD_VALUE_PcdElixirSpringsPatchBinEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdElixirSpringsPatchBinEnable;
#define _PCD_GET_MODE_BOOL_PcdElixirSpringsPatchBinEnable  _gPcd_FixedAtBuild_PcdElixirSpringsPatchBinEnable
//#define _PCD_SET_MODE_BOOL_PcdElixirSpringsPatchBinEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdDTbtControllerNumber  57U
#define _PCD_GET_MODE_8_PcdDTbtControllerNumber  LibPcdGet8(_PCD_TOKEN_PcdDTbtControllerNumber)
#define _PCD_GET_MODE_SIZE_PcdDTbtControllerNumber  LibPcdGetSize(_PCD_TOKEN_PcdDTbtControllerNumber)
#define _PCD_SET_MODE_8_PcdDTbtControllerNumber(Value)  LibPcdSet8(_PCD_TOKEN_PcdDTbtControllerNumber, (Value))
#define _PCD_SET_MODE_8_S_PcdDTbtControllerNumber(Value)  LibPcdSet8S(_PCD_TOKEN_PcdDTbtControllerNumber, (Value))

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

#define _PCD_TOKEN_PcdWdtTimeoutBetweenPeiDxe  321U
#define _PCD_GET_MODE_8_PcdWdtTimeoutBetweenPeiDxe  LibPcdGet8(_PCD_TOKEN_PcdWdtTimeoutBetweenPeiDxe)
#define _PCD_GET_MODE_SIZE_PcdWdtTimeoutBetweenPeiDxe  LibPcdGetSize(_PCD_TOKEN_PcdWdtTimeoutBetweenPeiDxe)
#define _PCD_SET_MODE_8_PcdWdtTimeoutBetweenPeiDxe(Value)  LibPcdSet8(_PCD_TOKEN_PcdWdtTimeoutBetweenPeiDxe, (Value))
#define _PCD_SET_MODE_8_S_PcdWdtTimeoutBetweenPeiDxe(Value)  LibPcdSet8S(_PCD_TOKEN_PcdWdtTimeoutBetweenPeiDxe, (Value))

#define _PCD_TOKEN_PcdDumpDefaultSiliconPolicy  319U
#define _PCD_GET_MODE_BOOL_PcdDumpDefaultSiliconPolicy  LibPcdGetBool(_PCD_TOKEN_PcdDumpDefaultSiliconPolicy)
#define _PCD_GET_MODE_SIZE_PcdDumpDefaultSiliconPolicy  LibPcdGetSize(_PCD_TOKEN_PcdDumpDefaultSiliconPolicy)
#define _PCD_SET_MODE_BOOL_PcdDumpDefaultSiliconPolicy(Value)  LibPcdSetBool(_PCD_TOKEN_PcdDumpDefaultSiliconPolicy, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdDumpDefaultSiliconPolicy(Value)  LibPcdSetBoolS(_PCD_TOKEN_PcdDumpDefaultSiliconPolicy, (Value))

#define _PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid  5U
#define _PCD_GET_MODE_PTR_PcdIntelGraphicsVBiosFileGuid  LibPcdGetPtr(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid)
#define _PCD_GET_MODE_SIZE_PcdIntelGraphicsVBiosFileGuid  LibPcdGetSize(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid)
#define _PCD_SET_MODE_PTR_PcdIntelGraphicsVBiosFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtr(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdIntelGraphicsVBiosFileGuid(SizeOfBuffer, Buffer)  LibPcdSetPtrS(_PCD_TOKEN_PcdIntelGraphicsVBiosFileGuid, (SizeOfBuffer), (Buffer))

#define _PCD_TOKEN_PcdSmbusArpSupport  549U
#define _PCD_SIZE_PcdSmbusArpSupport 1
#define _PCD_GET_MODE_SIZE_PcdSmbusArpSupport  _PCD_SIZE_PcdSmbusArpSupport 
#define _PCD_VALUE_PcdSmbusArpSupport  0x0
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdSmbusArpSupport = _PCD_VALUE_PcdSmbusArpSupport;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSmbusArpSupport;
#define _PCD_GET_MODE_BOOL_PcdSmbusArpSupport  _gPcd_FixedAtBuild_PcdSmbusArpSupport
//#define _PCD_SET_MODE_BOOL_PcdSmbusArpSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdAmiOemUsbPerPortDisableSupport  547U
#define _PCD_SIZE_PcdAmiOemUsbPerPortDisableSupport 1
#define _PCD_GET_MODE_SIZE_PcdAmiOemUsbPerPortDisableSupport  _PCD_SIZE_PcdAmiOemUsbPerPortDisableSupport 
#define _PCD_VALUE_PcdAmiOemUsbPerPortDisableSupport  1U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdAmiOemUsbPerPortDisableSupport = _PCD_VALUE_PcdAmiOemUsbPerPortDisableSupport;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdAmiOemUsbPerPortDisableSupport;
#define _PCD_GET_MODE_BOOL_PcdAmiOemUsbPerPortDisableSupport  _gPcd_FixedAtBuild_PcdAmiOemUsbPerPortDisableSupport
//#define _PCD_SET_MODE_BOOL_PcdAmiOemUsbPerPortDisableSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdFspmUpdDataAddress  304U
#define _PCD_GET_MODE_32_PcdFspmUpdDataAddress  LibPcdGet32(_PCD_TOKEN_PcdFspmUpdDataAddress)
#define _PCD_GET_MODE_SIZE_PcdFspmUpdDataAddress  LibPcdGetSize(_PCD_TOKEN_PcdFspmUpdDataAddress)
#define _PCD_SET_MODE_32_PcdFspmUpdDataAddress(Value)  LibPcdSet32(_PCD_TOKEN_PcdFspmUpdDataAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspmUpdDataAddress(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFspmUpdDataAddress, (Value))

#define _PCD_TOKEN_PcdFspsUpdDataAddress  305U
#define _PCD_GET_MODE_32_PcdFspsUpdDataAddress  LibPcdGet32(_PCD_TOKEN_PcdFspsUpdDataAddress)
#define _PCD_GET_MODE_SIZE_PcdFspsUpdDataAddress  LibPcdGetSize(_PCD_TOKEN_PcdFspsUpdDataAddress)
#define _PCD_SET_MODE_32_PcdFspsUpdDataAddress(Value)  LibPcdSet32(_PCD_TOKEN_PcdFspsUpdDataAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspsUpdDataAddress(Value)  LibPcdSet32S(_PCD_TOKEN_PcdFspsUpdDataAddress, (Value))

#define _PCD_TOKEN_PcdAmiTpm2CurrentIrqNum  12U
#define _PCD_GET_MODE_32_PcdAmiTpm2CurrentIrqNum  LibPcdGet32(_PCD_TOKEN_PcdAmiTpm2CurrentIrqNum)
#define _PCD_GET_MODE_SIZE_PcdAmiTpm2CurrentIrqNum  LibPcdGetSize(_PCD_TOKEN_PcdAmiTpm2CurrentIrqNum)
#define _PCD_SET_MODE_32_PcdAmiTpm2CurrentIrqNum(Value)  LibPcdSet32(_PCD_TOKEN_PcdAmiTpm2CurrentIrqNum, (Value))
#define _PCD_SET_MODE_32_S_PcdAmiTpm2CurrentIrqNum(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAmiTpm2CurrentIrqNum, (Value))

#define _PCD_TOKEN_PcdTpm2CurrentIrqNum  299U
#define _PCD_GET_MODE_32_PcdTpm2CurrentIrqNum  LibPcdGet32(_PCD_TOKEN_PcdTpm2CurrentIrqNum)
#define _PCD_GET_MODE_SIZE_PcdTpm2CurrentIrqNum  LibPcdGetSize(_PCD_TOKEN_PcdTpm2CurrentIrqNum)
#define _PCD_SET_MODE_32_PcdTpm2CurrentIrqNum(Value)  LibPcdSet32(_PCD_TOKEN_PcdTpm2CurrentIrqNum, (Value))
#define _PCD_SET_MODE_32_S_PcdTpm2CurrentIrqNum(Value)  LibPcdSet32S(_PCD_TOKEN_PcdTpm2CurrentIrqNum, (Value))

#define _PCD_TOKEN_PcdAmiOrgSaDebugHook  3U
#define _PCD_GET_MODE_32_PcdAmiOrgSaDebugHook  LibPcdGet32(_PCD_TOKEN_PcdAmiOrgSaDebugHook)
#define _PCD_GET_MODE_SIZE_PcdAmiOrgSaDebugHook  LibPcdGetSize(_PCD_TOKEN_PcdAmiOrgSaDebugHook)
#define _PCD_SET_MODE_32_PcdAmiOrgSaDebugHook(Value)  LibPcdSet32(_PCD_TOKEN_PcdAmiOrgSaDebugHook, (Value))
#define _PCD_SET_MODE_32_S_PcdAmiOrgSaDebugHook(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAmiOrgSaDebugHook, (Value))

#define _PCD_TOKEN_PcdAmiOrgSaMrcReturnFromSmc  4U
#define _PCD_GET_MODE_32_PcdAmiOrgSaMrcReturnFromSmc  LibPcdGet32(_PCD_TOKEN_PcdAmiOrgSaMrcReturnFromSmc)
#define _PCD_GET_MODE_SIZE_PcdAmiOrgSaMrcReturnFromSmc  LibPcdGetSize(_PCD_TOKEN_PcdAmiOrgSaMrcReturnFromSmc)
#define _PCD_SET_MODE_32_PcdAmiOrgSaMrcReturnFromSmc(Value)  LibPcdSet32(_PCD_TOKEN_PcdAmiOrgSaMrcReturnFromSmc, (Value))
#define _PCD_SET_MODE_32_S_PcdAmiOrgSaMrcReturnFromSmc(Value)  LibPcdSet32S(_PCD_TOKEN_PcdAmiOrgSaMrcReturnFromSmc, (Value))


RETURN_STATUS
EFIAPI
AcpiTimerLibConstructor (
  VOID
  );

RETURN_STATUS
EFIAPI
BaseRngLibConstructor (
  VOID
  );

RETURN_STATUS
EFIAPI
BaseSmbusLibConstructor (
  VOID
  );

RETURN_STATUS
EFIAPI
LzmaDecompressLibConstructor (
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

  Status = BaseRngLibConstructor ();
  ASSERT_RETURN_ERROR (Status);

  Status = BaseSmbusLibConstructor ();
  ASSERT_RETURN_ERROR (Status);

  Status = LzmaDecompressLibConstructor ();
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
  return PlatformInitAdvancedPreMemEntryPoint (FileHandle, PeiServices);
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
