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


GLOBAL_REMOVE_IF_UNREFERENCED GUID gEfiCallerIdGuid = {0x9FAAD0FF, 0x0E0C, 0x4885, {0xA7, 0x38, 0xBA, 0xB4, 0xE4, 0xFA, 0x1E, 0x66}};

GLOBAL_REMOVE_IF_UNREFERENCED CHAR8 *gEfiCallerBaseName = "FspmWrapperPeim";

// Guids
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFspHobGuid = { 0x6d86fb36, 0xba90, 0x472c, { 0xb5, 0x83, 0x3f, 0xbe, 0xd3, 0xfb, 0x20, 0x9a } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFspApiPerformanceGuid = { 0xc9122295, 0x56ed, 0x4d4e, { 0x06, 0xa6, 0x50, 0x8d, 0x89, 0x4d, 0x3e, 0x40 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIntelFsp2WrapperTokenSpaceGuid = { 0xa34cf082, 0xf50, 0x4f0d,  { 0x89, 0x8a, 0x3d, 0x39, 0x30, 0x2b, 0xc5, 0x1e } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdePkgTokenSpaceGuid = { 0x914AEBE7, 0x4635, 0x459b, { 0xAA, 0x1C, 0x11, 0xE2, 0x19, 0xB0, 0x3A, 0x10 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPkgTokenSpaceGuid = {0x977c97c1, 0x47e1, 0x4b6b, {0x96, 0x69, 0x43, 0x66, 0x99, 0xcb, 0xe4, 0x5b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMePeiPreMemConfigGuid = {0x67ed113b, 0xd4ab, 0x43f5, {0x9c, 0x3c, 0x35, 0x44, 0x15, 0xaa, 0x47, 0x5c}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMePeiConfigGuid = {0x9bad5628, 0x657b, 0x48e3, {0xb1, 0x11, 0xc3, 0xb9, 0xeb, 0xea, 0xee, 0x17}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeEopDoneHobGuid = {0x247323af, 0xc8f1, 0x4b8c, {0x90, 0x87, 0xaa, 0x4b, 0xa7, 0xb7, 0x6d, 0x6a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchGlobalResetGuid = { 0x9db31b4c, 0xf5ef, 0x48bb, { 0x94, 0x2b, 0x18, 0x1f, 0x7e, 0x3a, 0x3e, 0x40 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeDidSentHobGuid = {0x4c3d3af1, 0x1720, 0x4c3f, {0xab, 0x7c, 0x36, 0x50, 0xbb, 0x5b, 0x85, 0x7e}};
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
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMeFwHobGuid = {0x52885e62, 0x4c4d, 0x9546, {0x2d, 0xba, 0x2a, 0x84, 0x89, 0xee, 0xa8, 0xa3 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gUefiCpuPkgTokenSpaceGuid = { 0xac05bf33, 0x995a, 0x4ed4, { 0xaa, 0xb8, 0xef, 0x7a, 0xe8, 0xf, 0x5c, 0xb0 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTraceHubDataHobGuid = { 0xf1187e54, 0x995f, 0x49d9, { 0xac, 0xee, 0xc5, 0x34, 0xf4, 0x5a, 0x18, 0xc7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIshPreMemConfigGuid = {0x7C24E649, 0xC1F0, 0x4CF9, {0x87, 0x96, 0xE7, 0xA0, 0xEE, 0x34, 0x43, 0xF8}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gOverclockingPreMemConfigGuid = {0xad151bbc, 0xd5a0, 0x481e, {0x9d, 0x19, 0xf6, 0x7b, 0x79, 0xe9, 0x8f, 0x68}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPowerMgmtVrConfigGuid = {0x254766c9, 0x929d, 0x4eac, {0x9e, 0xec, 0xdf, 0xa2, 0x2, 0x44, 0xb5, 0xea}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuTestConfigGuid = {0xd4dba957, 0xd9c, 0x4af2, {0x9d, 0x40, 0x35, 0xa8, 0x44, 0xe4, 0x93, 0xad}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPowerMgmtPsysConfigGuid = {0x4e7f850, 0x19b5, 0x47ba, {0x9d, 0x28, 0xb1, 0xe7, 0x5e, 0x1f, 0x48, 0x53}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGpioCheckConflictHobGuid = {0x5603f872, 0xefac, 0x40ae, {0xb9, 0x7e, 0x13, 0xb2, 0xf8, 0x07, 0x80, 0x21}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGpioLibUnlockHobGuid = { 0xA7892E49, 0x0F9F, 0x4166, { 0xB8, 0xD6, 0x8A, 0x9B, 0xD9, 0x8B, 0x17, 0x38 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiScheduleResetHobGuid = { 0xEA0597FF, 0x8858, 0x41CA, { 0xBB, 0xC1, 0xFE, 0x18, 0xFC, 0xD2, 0x8E, 0x22 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchDmiConfigGuid = {0xB3A61210, 0x1CD3, 0x4797, {0x8E, 0xE6, 0xD3, 0x42, 0x9C, 0x4F, 0x17, 0xBD}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gTwoLmInfoHobGuid = { 0x7b348c7a, 0x6eae, 0x454e, { 0x9f, 0x06, 0xee, 0x71, 0x9b, 0x33, 0xaf, 0xf2}};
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
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmtPeiConfigGuid = {0x7254546a, 0xace3, 0x4a32, {0x9a, 0xc2, 0xf0, 0xcc, 0x28, 0x4e, 0x1e, 0x4d}};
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
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuConfigGuid = {0x48c3aac9, 0xd66c, 0x42e4, {0x9b, 0x1d, 0x39, 0x4, 0x5f, 0x46, 0x53, 0x41}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gBiosGuardConfigGuid = {0x762f9ddb, 0x1c89, 0x4612, {0x84, 0x6b, 0xee, 0xdc, 0x8f, 0x62, 0x25, 0x45}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuSgxConfigGuid = {0xc30bc5ac, 0x828a, 0x45ae, {0x83, 0x1b, 0x8e, 0xb, 0x73, 0x9a, 0xb2, 0xf2}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPowerMgmtBasicConfigGuid = {0xa021e31d, 0x7c14, 0x47da, {0xb5, 0xec, 0xca, 0xbb, 0x4d, 0x76, 0xed, 0xc8}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPowerMgmtCustomConfigGuid = {0x562fa1c8, 0x55ee, 0x4e2f, {0x91, 0xca, 0x8d, 0x84, 0x50, 0x3, 0x2f, 0xe}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuPowerMgmtTestConfigGuid = {0x5161ed3d, 0x90bf, 0x436f, {0xb8, 0x33, 0xd7, 0x17, 0x89, 0xb3, 0x48, 0xc1}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuConfigLibPreMemConfigGuid = {0xfc1c0ec2, 0xc6b4, 0x4f05, {0xbb, 0x85, 0xc8, 0x0, 0x8d, 0x5b, 0x4a, 0xb7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuSecurityPreMemConfigGuid = {0xfd5c346, 0x8260, 0x4067, {0x94, 0x69, 0xcf, 0x91, 0x68, 0xa3, 0x42, 0x90}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuTxtPreMemConfigGuid = {0x20b4db03, 0xd160, 0x4f83, {0xa4, 0x1, 0x9a, 0x8a, 0xa8, 0x88, 0x68, 0x14}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeSpecificDataGuid = { 0x335984BD, 0xE805, 0x409A, { 0xB8, 0xF8, 0xD2, 0x7E, 0xCE, 0x5F, 0xF7, 0xA6 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiStatusCodeDataTypeDebugGuid = { 0x9A4E9246, 0xD553, 0x11D5, { 0x87, 0xE2, 0x00, 0x06, 0x29, 0x45, 0xC3, 0xB9 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocStackGuid = { 0x4ED4BF27, 0x4092, 0x42E9, { 0x80, 0x7D, 0x52, 0x7B, 0x1D, 0x00, 0xC9, 0xBD }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocBspStoreGuid = { 0x564B33CD, 0xC92A, 0x4593, { 0x90, 0xBF, 0x24, 0x73, 0xE4, 0x3C, 0x63, 0x22 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocModuleGuid = { 0xF8E21975, 0x0899, 0x4F58, { 0xA4, 0xBE, 0x55, 0x25, 0xA9, 0xC6, 0xD7, 0x7A }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFirmwareFileSystem2Guid = { 0x8c8ce578, 0x8a3d, 0x4f1c, { 0x99, 0x35, 0x89, 0x61, 0x85, 0xc3, 0x2d, 0xd3 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcAtChipsetPkgTokenSpaceGuid = { 0x326ae723, 0xae32, 0x4589, { 0x98, 0xb8, 0xca, 0xc2, 0x3c, 0xdc, 0xc1, 0xb1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFspHeaderFileGuid = { 0x912740BE, 0x2284, 0x4734, { 0xB9, 0x71, 0x84, 0xB0, 0x27, 0x35, 0x3F, 0x0C } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFspErrorInfoHobGuid = {0x611e6a88, 0xadb7, 0x4301, {0x93, 0xff, 0xe4, 0x73, 0x04, 0xb4, 0x3d, 0xa6}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gStatusCodeDataTypeFspErrorGuid = {0x611e6a88, 0xadb7, 0x4301, {0x93, 0xff, 0xe4, 0x73, 0x04, 0xb4, 0x3d, 0xa6}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gIntelFsp2PkgTokenSpaceGuid = { 0xed6e0531, 0xf715, 0x4a3d, { 0x9b, 0x12, 0xc1, 0xca, 0x5e, 0xf6, 0x98, 0xa2 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gMemoryConfigVariableGuid = {0xc94f8c4d, 0x9b9a, 0x45fe, {0x8a, 0x55, 0x23, 0x8b, 0x67, 0x30, 0x26, 0x43}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gS3MemoryVariableGuid = {0x973218b9, 0x1697, 0x432a, {0x8b, 0x34, 0x48, 0x84, 0xb5, 0xdf, 0xb3, 0x59}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiAcpiVariableCompatiblityGuid = { 0xc020489e, 0x6db2, 0x4ef2, { 0x9a, 0xa5, 0xca, 0x6,  0xfc, 0x11, 0xd3, 0x6a }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdeModulePkgTokenSpaceGuid = { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFspReservedMemoryResourceHobGuid = { 0x69a79759, 0x1373, 0x4367, { 0xa6, 0xc4, 0xc7, 0xf5, 0x9e, 0xfd, 0x98, 0x6e } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMemoryTypeInformationGuid = { 0x4C19049F, 0x4137, 0x4DD3, { 0x9C, 0x10, 0x8B, 0x97, 0xA8, 0x3F, 0xFD, 0xFA }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcdDataBaseHobGuid = { 0xEA296D92, 0x0B69, 0x423C, { 0x8C, 0x28, 0x33, 0xB4, 0xE0, 0xA9, 0x12, 0x68 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gZeroGuid = { 0x0, 0x0, 0x0, {0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0, 0x0}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSaSetupVariableGuid = {0x72c5e28c, 0x7783, 0x43a1, {0x87, 0x67, 0xfa, 0xd7, 0x3f, 0xcc, 0xaf, 0xa4}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchSetupVariableGuid = {0x4570b7f1, 0xade8, 0x4943, {0x8d, 0xc3, 0x40, 0x64, 0x72, 0x84, 0x23, 0x84}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiSetupVariableGuid = {0xAAF8E719, 0x48F8, 0x4099, {0xA6, 0xF7, 0x64, 0x5F, 0xBD, 0x69, 0x4C, 0x3D}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGraphicsInfoHobGuid = { 0x39f62cce, 0x6825, 0x4669, { 0xbb, 0x56, 0x54, 0x1a, 0xba, 0x75, 0x3a, 0x07 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiMemoryInfoDataGuid = { 0x9b2071d4, 0xb054, 0x4e0c, { 0x8d, 0x09, 0x11, 0xcf, 0x8b, 0x9f, 0x03, 0x23 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSmbiosCacheInfoHobGuid = {0xd805b74e, 0x1460, 0x4755, {0xbb, 0x36, 0x1e, 0x8c, 0x8a, 0xd6, 0x78, 0xd7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSmbiosProcessorInfoHobGuid = {0xe6d73d92, 0xff56, 0x4146, {0xaf, 0xac, 0x1c, 0x18, 0x81, 0x7d, 0x68, 0x71}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiConfigHobGuid = {0xb3903068, 0x7482, 0x4424, {0xba, 0x4b, 0x40, 0x5f, 0x8f, 0xd7, 0x65, 0x4e}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPeiFirmwarePerformanceGuid = {0x55765e8f, 0x021a, 0x41f9, { 0x93, 0x2d, 0x4c, 0x49, 0xc5, 0xb7, 0xef, 0x5d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCpuSetupVariableGuid = {0xb08f97ff, 0xe6e8, 0x4193, {0xa9, 0x97, 0x5e, 0x9e, 0x9b, 0xa,  0xdb, 0x32}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGraphicsDeviceInfoHobGuid = { 0xe5cb2ac9, 0xd35d, 0x4430, { 0x93, 0x6e, 0x1d, 0xe3, 0x32, 0x47, 0x8d, 0xe7 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiFpdtExtendedFirmwarePerformanceGuid = { 0x3b387bfd, 0x7abc, 0x4cf2, { 0xa0, 0xca, 0xb6, 0xa1, 0x6c, 0x1b, 0x1b, 0x25 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gFspBootLoaderTolumHobGuid = { 0x73ff4f56, 0xaa8e, 0x4451, { 0xb3, 0x16, 0x36, 0x35, 0x36, 0x67, 0xad, 0x44 } };

// PPIs
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPeiBeforeMrcGuid = {0x71a8917b, 0x891, 0x4e27, {0x8a, 0x73, 0xa9, 0xb3, 0x34, 0x84, 0x3, 0x93}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPeiAfterMrcGuid = {0x64c96700, 0x6b4c, 0x480c, {0xa3, 0xe1, 0xb8, 0xbd, 0xe8, 0xf6, 0x2, 0xb2}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiPeiEndOfMemDetectGuid = {0x633194be, 0x1697, 0x11e1, {0xb5, 0xf0, 0x2c, 0xb2, 0x48, 0x24, 0x01, 0x9b}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiTcgPpiGuid = {0x57a13b87, 0x133d, 0x4bf3, { 0xbf, 0xf1, 0x1b, 0xca, 0xc7, 0x17, 0x6c, 0xf1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiFirmwareVolumeInfoMeasurementExcludedPpiGuid = { 0x6e056ff9, 0xc695, 0x4364, { 0x9e, 0x2c, 0x61, 0x26, 0xf5, 0xce, 0xea, 0xae } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gCompatibleMemoryInitPpiGuid = {0xca311f82, 0xf490, 0x4b12, {0x9e, 0xe1, 0x2b, 0x66, 0xa3, 0x6c, 0x3e, 0xa}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPolicyPpiGuid = {0xaebffa01, 0x7edc, 0x49ff, {0x8d, 0x88, 0xcb, 0x84, 0x8c, 0x5e, 0x86, 0x70}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPreMemPolicyPpiGuid = {0xc133fe57, 0x17c7, 0x4b09, {0x8b, 0x3c, 0x97, 0xc1, 0x89, 0xd0, 0xab, 0x8d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciControlPpiGuid = {0xd86381d8, 0xff7e, 0x462e, {0x9b, 0x55, 0x02, 0x0a, 0x64, 0x1b, 0xe3, 0x4f}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gHeciPpiGuid = {0xd14319e2, 0x407a, 0x9580, {0x8d, 0xe5, 0x51, 0xa8, 0xff, 0xc6, 0xd7, 0xd7}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiPlatformSpecificResetHandlerPpiGuid = { 0x75cf14ae, 0x3441, 0x49dc, { 0xaa, 0x10, 0xbb, 0x35, 0xa7, 0xba, 0x8b, 0xab } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPchSpiPpiGuid = {0xdade7ce3, 0x6971, 0x4b75, {0x82, 0x5e, 0xe, 0xe0, 0xeb, 0x17, 0x72, 0x2d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPolicyReadyPpiGuid = {0xd570de8c, 0xb9c4, 0x4ffa, {0xad, 0xee, 0xa5, 0x82, 0x7c, 0xe3, 0x17, 0x79}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gSiPreMemPolicyReadyPpiGuid = {0x85270bef, 0x6984, 0x4375, {0xa6, 0xea, 0xb5, 0xaa, 0x90, 0x6e, 0xdd, 0x4a}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcdPpiGuid = { 0x6e81c58, 0x4ad7, 0x44bc, { 0x83, 0x90, 0xf1, 0x2, 0x65, 0xf7, 0x24, 0x80 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiPcdPpiGuid = { 0x1f34d25, 0x4de2, 0x23ad, { 0x3f, 0xf3, 0x36, 0x35, 0x3f, 0xf3, 0x23, 0xf1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGetPcdInfoPpiGuid = { 0x4d8b155b, 0xc059, 0x4c8f, { 0x89, 0x26,  0x6, 0xfd, 0x43, 0x31, 0xdb, 0x8a } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGetPcdInfoPpiGuid = { 0xa60c6b59, 0xe459, 0x425d, { 0x9c, 0x69,  0xb, 0xcc, 0x9c, 0xb2, 0x7d, 0x81 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDebugServicePpiGuid = {0x36232936, 0xe76, 0x31c8, { 0xa1, 0x3a, 0x3a, 0xf2, 0xfc, 0x1c, 0x39, 0x32} };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid = { 0x49edb1c1, 0xbf21, 0x4761, { 0xbb, 0x12, 0xeb, 0x0, 0x31, 0xaa, 0xbb, 0x39 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid = { 0xea7ca24b, 0xded5, 0x4dad, { 0xa3, 0x89, 0xbf, 0x82, 0x7e, 0x8f, 0x9b, 0x38 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gWdtPpiGuid = {0xf38d1338, 0xaf7a, 0x4fb6, {0x91, 0xdb, 0x1a, 0x9c, 0x21, 0x83, 0x57, 0x0d}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid = { 0x2ab86ef5, 0xecb5, 0x4134, { 0xb5, 0x56, 0x38, 0x54, 0xca, 0x1f, 0xe1, 0xb4 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiCapsulePpiGuid = { 0x3acf33ee, 0xd892, 0x40f4, { 0xa2, 0xfc, 0x38, 0x54, 0xd2, 0xe1, 0x32, 0x3d }};

// Definition of SkuId Array
GLOBAL_REMOVE_IF_UNREFERENCED UINT64 _gPcd_SkuId_Array[] = {0x0,0x1,0x0,0x2,0x0,0x3,0x0};

// Definition of PCDs used in this module
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFspmBaseAddress = _PCD_VALUE_PcdFspmBaseAddress;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdFspModeSelection = _PCD_VALUE_PcdFspModeSelection;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFsptBaseAddress = _PCD_VALUE_PcdFsptBaseAddress;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdFspMeasurementConfig = _PCD_VALUE_PcdFspMeasurementConfig;

// Definition of PCDs used in libraries

#define _PCD_TOKEN_PcdDebugPrintErrorLevel  717U
#define _PCD_SIZE_PcdDebugPrintErrorLevel 4
#define _PCD_GET_MODE_SIZE_PcdDebugPrintErrorLevel  _PCD_SIZE_PcdDebugPrintErrorLevel 
#define _PCD_VALUE_PcdDebugPrintErrorLevel  0x80000044U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel = _PCD_VALUE_PcdDebugPrintErrorLevel;
extern const  UINT32  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel;
#define _PCD_GET_MODE_32_PcdDebugPrintErrorLevel  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel
//#define _PCD_SET_MODE_32_PcdDebugPrintErrorLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdResiliencyEnable  957U
#define _PCD_SIZE_PcdResiliencyEnable 1
#define _PCD_GET_MODE_SIZE_PcdResiliencyEnable  _PCD_SIZE_PcdResiliencyEnable 
#define _PCD_VALUE_PcdResiliencyEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdResiliencyEnable = _PCD_VALUE_PcdResiliencyEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdResiliencyEnable;
#define _PCD_GET_MODE_BOOL_PcdResiliencyEnable  _gPcd_FixedAtBuild_PcdResiliencyEnable
//#define _PCD_SET_MODE_BOOL_PcdResiliencyEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdEmbeddedEnable  932U
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable  _PCD_SIZE_PcdEmbeddedEnable 
#define _PCD_VALUE_PcdEmbeddedEnable  0x0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable = _PCD_VALUE_PcdEmbeddedEnable;
extern const  UINT8  _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdSoftwareGuardEnable  996U
#define _PCD_SIZE_PcdSoftwareGuardEnable 1
#define _PCD_GET_MODE_SIZE_PcdSoftwareGuardEnable  _PCD_SIZE_PcdSoftwareGuardEnable 
#define _PCD_VALUE_PcdSoftwareGuardEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdSoftwareGuardEnable = _PCD_VALUE_PcdSoftwareGuardEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable;
#define _PCD_GET_MODE_BOOL_PcdSoftwareGuardEnable  _gPcd_FixedAtBuild_PcdSoftwareGuardEnable
//#define _PCD_SET_MODE_BOOL_PcdSoftwareGuardEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdPostCodePropertyMask  729U
#define _PCD_SIZE_PcdPostCodePropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdPostCodePropertyMask  _PCD_SIZE_PcdPostCodePropertyMask 
#define _PCD_VALUE_PcdPostCodePropertyMask  0x08U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdPostCodePropertyMask = _PCD_VALUE_PcdPostCodePropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdPostCodePropertyMask;
#define _PCD_GET_MODE_8_PcdPostCodePropertyMask  _gPcd_FixedAtBuild_PcdPostCodePropertyMask
//#define _PCD_SET_MODE_8_PcdPostCodePropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdPciExpressBaseAddress  727U
#define _PCD_SIZE_PcdPciExpressBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdPciExpressBaseAddress  _PCD_SIZE_PcdPciExpressBaseAddress 
#define _PCD_VALUE_PcdPciExpressBaseAddress  0xE0000000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdPciExpressBaseAddress = _PCD_VALUE_PcdPciExpressBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress;
#define _PCD_GET_MODE_64_PcdPciExpressBaseAddress  _gPcd_FixedAtBuild_PcdPciExpressBaseAddress
//#define _PCD_SET_MODE_64_PcdPciExpressBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdMchBaseAddress  948U
#define _PCD_SIZE_PcdMchBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdMchBaseAddress  _PCD_SIZE_PcdMchBaseAddress 
#define _PCD_VALUE_PcdMchBaseAddress  0xFED10000ULL
GLOBAL_REMOVE_IF_UNREFERENCED const UINT64 _gPcd_FixedAtBuild_PcdMchBaseAddress = _PCD_VALUE_PcdMchBaseAddress;
extern const  UINT64  _gPcd_FixedAtBuild_PcdMchBaseAddress;
#define _PCD_GET_MODE_64_PcdMchBaseAddress  _gPcd_FixedAtBuild_PcdMchBaseAddress
//#define _PCD_SET_MODE_64_PcdMchBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode  1610645510U
#define _PCD_TOKEN_PcdCpuApLoopMode  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApLoopMode
#define _PCD_GET_MODE_8_PcdCpuApLoopMode  LibPcdGetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode)
#define _PCD_GET_MODE_SIZE_PcdCpuApLoopMode LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode)
#define _PCD_SET_MODE_8_PcdCpuApLoopMode(Value)  LibPcdSetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuApLoopMode(Value)  LibPcdSetEx8S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApLoopMode, (Value))

#define _PCD_TOKEN_PcdFspBinaryEnable  936U
#define _PCD_SIZE_PcdFspBinaryEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspBinaryEnable  _PCD_SIZE_PcdFspBinaryEnable 
#define _PCD_VALUE_PcdFspBinaryEnable  0U
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdFspBinaryEnable = _PCD_VALUE_PcdFspBinaryEnable;
extern const  BOOLEAN  _gPcd_FixedAtBuild_PcdFspBinaryEnable;
#define _PCD_GET_MODE_BOOL_PcdFspBinaryEnable  _gPcd_FixedAtBuild_PcdFspBinaryEnable
//#define _PCD_SET_MODE_BOOL_PcdFspBinaryEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdReportStatusCodePropertyMask  730U
#define _PCD_SIZE_PcdReportStatusCodePropertyMask 1
#define _PCD_GET_MODE_SIZE_PcdReportStatusCodePropertyMask  _PCD_SIZE_PcdReportStatusCodePropertyMask 
#define _PCD_VALUE_PcdReportStatusCodePropertyMask  0x07U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT8 _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask = _PCD_VALUE_PcdReportStatusCodePropertyMask;
extern const  UINT8  _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask;
#define _PCD_GET_MODE_8_PcdReportStatusCodePropertyMask  _gPcd_FixedAtBuild_PcdReportStatusCodePropertyMask
//#define _PCD_SET_MODE_8_PcdReportStatusCodePropertyMask  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress  4097U
#define _PCD_TOKEN_PcdFspsBaseAddress  _PCD_TOKEN_gIntelFsp2WrapperTokenSpaceGuid_PcdFspsBaseAddress
#define _PCD_GET_MODE_32_PcdFspsBaseAddress  LibPcdGetEx32(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress)
#define _PCD_GET_MODE_SIZE_PcdFspsBaseAddress LibPcdGetExSize(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress)
#define _PCD_SET_MODE_32_PcdFspsBaseAddress(Value)  LibPcdSetEx32(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress, (Value))
#define _PCD_SET_MODE_32_S_PcdFspsBaseAddress(Value)  LibPcdSetEx32S(&gIntelFsp2WrapperTokenSpaceGuid, _PCD_TOKEN_PcdFspsBaseAddress, (Value))

#define _PCD_TOKEN_PcdGlobalDataPointerAddress  774U
#define _PCD_SIZE_PcdGlobalDataPointerAddress 4
#define _PCD_GET_MODE_SIZE_PcdGlobalDataPointerAddress  _PCD_SIZE_PcdGlobalDataPointerAddress 
#define _PCD_VALUE_PcdGlobalDataPointerAddress  0xFED00148U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdGlobalDataPointerAddress = _PCD_VALUE_PcdGlobalDataPointerAddress;
extern const  UINT32  _gPcd_FixedAtBuild_PcdGlobalDataPointerAddress;
#define _PCD_GET_MODE_32_PcdGlobalDataPointerAddress  _gPcd_FixedAtBuild_PcdGlobalDataPointerAddress
//#define _PCD_SET_MODE_32_PcdGlobalDataPointerAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdPeiMinMemSize  786U
#define _PCD_SIZE_PcdPeiMinMemSize 4
#define _PCD_GET_MODE_SIZE_PcdPeiMinMemSize  _PCD_SIZE_PcdPeiMinMemSize 
#define _PCD_VALUE_PcdPeiMinMemSize  0x10000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPeiMinMemSize = _PCD_VALUE_PcdPeiMinMemSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdPeiMinMemSize;
#define _PCD_GET_MODE_32_PcdPeiMinMemSize  _gPcd_FixedAtBuild_PcdPeiMinMemSize
//#define _PCD_SET_MODE_32_PcdPeiMinMemSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_PcdPeiRecoveryMinMemSize  787U
#define _PCD_SIZE_PcdPeiRecoveryMinMemSize 4
#define _PCD_GET_MODE_SIZE_PcdPeiRecoveryMinMemSize  _PCD_SIZE_PcdPeiRecoveryMinMemSize 
#define _PCD_VALUE_PcdPeiRecoveryMinMemSize  0x3000000U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdPeiRecoveryMinMemSize = _PCD_VALUE_PcdPeiRecoveryMinMemSize;
extern const  UINT32  _gPcd_FixedAtBuild_PcdPeiRecoveryMinMemSize;
#define _PCD_GET_MODE_32_PcdPeiRecoveryMinMemSize  _gPcd_FixedAtBuild_PcdPeiRecoveryMinMemSize
//#define _PCD_SET_MODE_32_PcdPeiRecoveryMinMemSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength  2097153U
#define _PCD_TOKEN_PcdPciExpressRegionLength  _PCD_TOKEN_gSiPkgTokenSpaceGuid_PcdPciExpressRegionLength
#define _PCD_GET_MODE_32_PcdPciExpressRegionLength  LibPcdGetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_GET_MODE_SIZE_PcdPciExpressRegionLength LibPcdGetExSize(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength)
#define _PCD_SET_MODE_32_PcdPciExpressRegionLength(Value)  LibPcdSetEx32(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))
#define _PCD_SET_MODE_32_S_PcdPciExpressRegionLength(Value)  LibPcdSetEx32S(&gSiPkgTokenSpaceGuid, _PCD_TOKEN_PcdPciExpressRegionLength, (Value))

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

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber  2U
#define _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuMaxLogicalProcessorNumber
#define _PCD_GET_MODE_32_PcdCpuMaxLogicalProcessorNumber  LibPcdGetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_GET_MODE_SIZE_PcdCpuMaxLogicalProcessorNumber LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber)
#define _PCD_SET_MODE_32_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))
#define _PCD_SET_MODE_32_S_PcdCpuMaxLogicalProcessorNumber(Value)  LibPcdSetEx32S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuMaxLogicalProcessorNumber, (Value))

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

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApTargetCstate  7U
#define _PCD_TOKEN_PcdCpuApTargetCstate  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuApTargetCstate
#define _PCD_GET_MODE_8_PcdCpuApTargetCstate  LibPcdGetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate)
#define _PCD_GET_MODE_SIZE_PcdCpuApTargetCstate LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate)
#define _PCD_SET_MODE_8_PcdCpuApTargetCstate(Value)  LibPcdSetEx8(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate, (Value))
#define _PCD_SET_MODE_8_S_PcdCpuApTargetCstate(Value)  LibPcdSetEx8S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuApTargetCstate, (Value))

#define _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdAcpiS3Enable  17825792U
#define _PCD_TOKEN_PcdAcpiS3Enable  _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdAcpiS3Enable
#define _PCD_GET_MODE_BOOL_PcdAcpiS3Enable  LibPcdGetExBool(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable)
#define _PCD_GET_MODE_SIZE_PcdAcpiS3Enable LibPcdGetExSize(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable)
#define _PCD_SET_MODE_BOOL_PcdAcpiS3Enable(Value)  LibPcdSetExBool(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable, (Value))
#define _PCD_SET_MODE_BOOL_S_PcdAcpiS3Enable(Value)  LibPcdSetExBoolS(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdAcpiS3Enable, (Value))

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress  1610612752U
#define _PCD_TOKEN_PcdCpuS3DataAddress  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuS3DataAddress
#define _PCD_GET_MODE_64_PcdCpuS3DataAddress  LibPcdGetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress)
#define _PCD_GET_MODE_SIZE_PcdCpuS3DataAddress LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress)
#define _PCD_SET_MODE_64_PcdCpuS3DataAddress(Value)  LibPcdSetEx64(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress, (Value))
#define _PCD_SET_MODE_64_S_PcdCpuS3DataAddress(Value)  LibPcdSetEx64S(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuS3DataAddress, (Value))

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

#define _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesCapability  24U
#define _PCD_TOKEN_PcdCpuFeaturesCapability  _PCD_TOKEN_gUefiCpuPkgTokenSpaceGuid_PcdCpuFeaturesCapability
#define _PCD_GET_MODE_PTR_PcdCpuFeaturesCapability  LibPcdGetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability)
#define _PCD_GET_MODE_SIZE_PcdCpuFeaturesCapability LibPcdGetExSize(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability)
#define _PCD_SET_MODE_PTR_PcdCpuFeaturesCapability(SizeOfBuffer, Buffer)  LibPcdSetExPtr(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability, (SizeOfBuffer), (Buffer))
#define _PCD_SET_MODE_PTR_S_PcdCpuFeaturesCapability(SizeOfBuffer, Buffer)  LibPcdSetExPtrS(&gUefiCpuPkgTokenSpaceGuid, _PCD_TOKEN_PcdCpuFeaturesCapability, (SizeOfBuffer), (Buffer))


RETURN_STATUS
EFIAPI
AcpiTimerLibConstructor (
  VOID
  );

RETURN_STATUS
EFIAPI
BaseSmbusLibConstructor (
  VOID
  );

RETURN_STATUS
EFIAPI
BaseRngLibConstructor (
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

  Status = BaseSmbusLibConstructor ();
  ASSERT_RETURN_ERROR (Status);

  Status = BaseRngLibConstructor ();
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
  return FspmWrapperPeimEntryPoint (FileHandle, PeiServices);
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
