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


GLOBAL_REMOVE_IF_UNREFERENCED GUID gEfiCallerIdGuid = {0x80CF7257, 0x87AB, 0x47f9, {0xA3, 0xFE, 0xD5, 0x0B, 0x76, 0xD8, 0x95, 0x41}};

GLOBAL_REMOVE_IF_UNREFERENCED CHAR8 *gEfiCallerBaseName = "PcdDxe";

// Guids
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcdDataBaseHobGuid = { 0xEA296D92, 0x0B69, 0x423C, { 0x8C, 0x28, 0x33, 0xB4, 0xE0, 0xA9, 0x12, 0x68 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcdDataBaseSignatureGuid = { 0x3c7d193c, 0x682c, 0x4c14, { 0xa6, 0x8f, 0x55, 0x2d, 0xea, 0x4f, 0x43, 0x7e }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdeModulePkgTokenSpaceGuid = { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdePkgTokenSpaceGuid = { 0x914AEBE7, 0x4635, 0x459b, { 0xAA, 0x1C, 0x11, 0xE2, 0x19, 0xB0, 0x3A, 0x10 }};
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
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiEventReadyToBootGuid = { 0x7CE88FB3, 0x4BD7, 0x4679, { 0x87, 0xA8, 0xA8, 0xD8, 0xDE, 0xE5, 0x0D, 0x2B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiEventLegacyBootGuid = { 0x2A571201, 0x4966, 0x47F6, { 0x8B, 0x86, 0xF3, 0x1E, 0x41, 0xF3, 0x2F, 0x10 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGlobalVariableGuid = { 0x8BE4DF61, 0x93CA, 0x11D2, { 0xAA, 0x0D, 0x00, 0xE0, 0x98, 0x03, 0x2B, 0x8C }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiAcpi20TableGuid = { 0x8868E871, 0xE4F1, 0x11D3, { 0xBC, 0x22, 0x00, 0x80, 0xC7, 0x3C, 0x88, 0x81 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiAcpi10TableGuid = { 0xEB9D2D30, 0x2D88, 0x11D3, { 0x9A, 0x16, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobListGuid = { 0x7739F24C, 0x93D7, 0x11D4, { 0x9A, 0x3A, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFileInfoGuid = { 0x09576E92, 0x6D3F, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};

// Protocols
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcdProtocolGuid = { 0x11B34006, 0xD85B, 0x4D0A, { 0xA2, 0x90, 0xD5, 0xA5, 0x71, 0x31, 0x0E, 0xF7 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPcdProtocolGuid = { 0x13a3f0f6, 0x264a, 0x3ef0, { 0xf2, 0xe0, 0xde, 0xc5, 0x12, 0x34, 0x2f, 0x34 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGetPcdInfoProtocolGuid = { 0x5be40f57, 0xfa68, 0x4610, { 0xbb, 0xbf, 0xe9, 0xc5, 0xfc, 0xda, 0xd3, 0x65 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGetPcdInfoProtocolGuid = { 0xfd0f4478,  0xefd, 0x461d, { 0xba, 0x2d, 0xe5, 0x8c, 0x45, 0xfd, 0x5f, 0x5e } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEdkiiVariableLockProtocolGuid = { 0xcd3d0a05, 0x9e24, 0x437c, { 0xa8, 0x91, 0x1e, 0xe0, 0x53, 0xdb, 0x76, 0x38 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDebugServiceProtocolGuid = { 0x36232936, 0xe76, 0x31c8, { 0xa1, 0x3a, 0x3a, 0xf2, 0xfc, 0x1c, 0x39, 0x32 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDevicePathProtocolGuid = { 0x09576E91, 0x6D3F, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDebugPortProtocolGuid = { 0xEBA4E8D2, 0x3858, 0x41EC, { 0xA2, 0x81, 0x26, 0x47, 0xBA, 0x96, 0x60, 0xD0 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDriverBindingProtocolGuid = { 0x18A031AB, 0xB443, 0x4D1A, { 0xA5, 0xC0, 0x0C, 0x09, 0x26, 0x1E, 0x9F, 0x71 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSimpleTextOutProtocolGuid = { 0x387477C2, 0x69C7, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGraphicsOutputProtocolGuid = { 0x9042A9DE, 0x23DC, 0x4A38, { 0x96, 0xFB, 0x7A, 0xDE, 0xD0, 0x80, 0x51, 0x6A }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHiiFontProtocolGuid = {0xe9ca4775, 0x8657, 0x47fc, {0x97, 0xe7, 0x7e, 0xd6, 0x5a, 0x08, 0x43, 0x24}};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiSimpleFileSystemProtocolGuid = { 0x964E5B22, 0x6459, 0x11D2, { 0x8E, 0x39, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiUgaDrawProtocolGuid = { 0x982C298B, 0xF4FA, 0x41CB, { 0xB8, 0x38, 0x77, 0xAA, 0x68, 0x8F, 0xB8, 0x39 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiComponentNameProtocolGuid = { 0x107A772C, 0xD5E1, 0x11D4, { 0x9A, 0x46, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiComponentName2ProtocolGuid = { 0x6A7A5CFF, 0xE8D9, 0x4F70, { 0xBA, 0xDA, 0x75, 0xAB, 0x30, 0x25, 0xCE, 0x14 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDriverConfigurationProtocolGuid = { 0x107A772B, 0xD5E1, 0x11D4, { 0x9A, 0x46, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDriverConfiguration2ProtocolGuid = { 0xBFD7DC1D, 0x24F1, 0x40D9, { 0x82, 0xE7, 0x2E, 0x09, 0xBB, 0x6B, 0x4E, 0xBE }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDriverDiagnosticsProtocolGuid = { 0x0784924F, 0xE296, 0x11D4, { 0x9A, 0x49, 0x00, 0x90, 0x27, 0x3F, 0xC1, 0x4D }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiDriverDiagnostics2ProtocolGuid = { 0x4D330321, 0x025F, 0x4AAC, { 0x90, 0xD8, 0x5E, 0xD9, 0x00, 0x17, 0x3B, 0x63 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLoadedImageProtocolGuid = { 0x5B1B31A1, 0x9562, 0x11D2, { 0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFirmwareVolume2ProtocolGuid = { 0x220e73b6, 0x6bdb, 0x4413, { 0x84, 0x5, 0xb9, 0x74, 0xb1, 0x8, 0x61, 0x9a } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLoadFileProtocolGuid = { 0x56EC3091, 0x954C, 0x11D2, { 0x8E, 0x3F, 0x00, 0xA0, 0xC9, 0x69, 0x72, 0x3B }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiLoadFile2ProtocolGuid = { 0x4006c0c1, 0xfcb3, 0x403e, {0x99, 0x6d, 0x4a, 0x6c, 0x87, 0x24, 0xe0, 0x6d }};

// Definition of SkuId Array
GLOBAL_REMOVE_IF_UNREFERENCED UINT64 _gPcd_SkuId_Array[] = {0x0,0x1,0x0,0x2,0x0,0x3,0x0};

// Definition of PCDs used in this module
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdVpdBaseAddress = _PCD_VALUE_PcdVpdBaseAddress;

// Definition of PCDs used in libraries

#define _PCD_TOKEN_PcdDebugPrintErrorLevel  675U
#define _PCD_SIZE_PcdDebugPrintErrorLevel 4
#define _PCD_GET_MODE_SIZE_PcdDebugPrintErrorLevel  _PCD_SIZE_PcdDebugPrintErrorLevel 
#define _PCD_VALUE_PcdDebugPrintErrorLevel  0x80000044U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel = _PCD_VALUE_PcdDebugPrintErrorLevel;
extern const  UINT32  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel;
#define _PCD_GET_MODE_32_PcdDebugPrintErrorLevel  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel
//#define _PCD_SET_MODE_32_PcdDebugPrintErrorLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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

#define _PCD_TOKEN_PcdMaximumDevicePathNodeCount  681U
#define _PCD_SIZE_PcdMaximumDevicePathNodeCount 4
#define _PCD_GET_MODE_SIZE_PcdMaximumDevicePathNodeCount  _PCD_SIZE_PcdMaximumDevicePathNodeCount 
#define _PCD_VALUE_PcdMaximumDevicePathNodeCount  0U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMaximumDevicePathNodeCount = _PCD_VALUE_PcdMaximumDevicePathNodeCount;
extern const  UINT32  _gPcd_FixedAtBuild_PcdMaximumDevicePathNodeCount;
#define _PCD_GET_MODE_32_PcdMaximumDevicePathNodeCount  _gPcd_FixedAtBuild_PcdMaximumDevicePathNodeCount
//#define _PCD_SET_MODE_32_PcdMaximumDevicePathNodeCount  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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
//SKUID: DEFAULT
//
// External PCD database debug information
//
#if 0
DXE_PCD_DATABASE_INIT gDXEPcdDbInit = {
  /* SkuIdTable */
  { 4, 0U, 1U, 2U, 3U,  },
  { 530ULL }, /*  AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 80000ULL }, /*  AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 5ULL }, /*  PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1] */


  { 1U }, /*  AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 0x20494D41U }, /*  PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 0x01072009U }, /*  PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 20000000U }, /*  PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xff900000U }, /*  PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0x370000U }, /*  PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */


  /* VPD */

  /* ExMapTable */
  {
    { 0x0000003EU, 455U, 1U },
    { 0x00000035U, 456U, 1U },
    { 0x0000003FU, 457U, 1U },
    { 0x0000001EU, 458U, 1U },
    { 0x00000015U, 459U, 1U },
    { 0x0000002DU, 460U, 1U },
    { 0x00000003U, 461U, 1U },
    { 0x0000001CU, 462U, 1U },
    { 0x0000001AU, 463U, 1U },
    { 0x0000003CU, 464U, 1U },
    { 0x0000003BU, 465U, 1U },
    { 0x0000000EU, 466U, 1U },
    { 0x0000003DU, 467U, 1U },
    { 0x00000017U, 468U, 1U },
    { 0x0000003AU, 469U, 1U },
    { 0x00000012U, 470U, 1U },
    { 0x00000013U, 471U, 1U },
    { 0x00000014U, 472U, 1U },
    { 0x00000041U, 473U, 1U },
    { 0x00000016U, 474U, 1U },
    { 0x00000031U, 475U, 1U },
    { 0x0000002EU, 476U, 1U },
    { 0x0000002FU, 477U, 1U },
    { 0x00000030U, 478U, 1U },
    { 0x0000000CU, 479U, 1U },
    { 0x00000032U, 480U, 1U },
    { 0x00000002U, 481U, 1U },
    { 0x0000001DU, 482U, 1U },
    { 0x00000043U, 483U, 1U },
    { 0x00000039U, 484U, 1U },
    { 0x0000000BU, 485U, 1U },
    { 0x0000001BU, 486U, 1U },
    { 0x00000040U, 487U, 1U },
    { 0x00000036U, 488U, 1U },
    { 0x00000020U, 489U, 1U },
    { 0x00000001U, 490U, 1U },
    { 0x00000024U, 491U, 1U },
    { 0x00000038U, 492U, 1U },
    { 0x00000033U, 493U, 1U },
    { 0x00000048U, 494U, 1U },
    { 0x00000068U, 495U, 1U },
    { 0x00000069U, 496U, 1U },
    { 0x00000067U, 497U, 1U },
    { 0x00000049U, 498U, 1U },
    { 0x0000000AU, 499U, 1U },
    { 0x0000004BU, 500U, 1U },
    { 0x00000044U, 501U, 1U },
    { 0x00000023U, 502U, 1U },
    { 0x00000011U, 503U, 1U },
    { 0x0000000FU, 504U, 1U },
    { 0x00000010U, 505U, 1U },
    { 0x00000027U, 506U, 1U },
    { 0x00000045U, 507U, 1U },
    { 0x00000019U, 508U, 1U },
    { 0x00000021U, 509U, 1U },
    { 0x00000046U, 510U, 1U },
    { 0x00000047U, 511U, 1U },
    { 0x00000025U, 512U, 1U },
    { 0x00000028U, 513U, 1U },
    { 0x00000006U, 514U, 1U },
    { 0x00000007U, 515U, 1U },
    { 0x00000005U, 516U, 1U },
    { 0x00000009U, 517U, 1U },
    { 0x00000008U, 518U, 1U },
    { 0x0000002AU, 519U, 1U },
    { 0x00000026U, 520U, 1U },
    { 0x0000002CU, 521U, 1U },
    { 0x00000029U, 522U, 1U },
    { 0x0000001FU, 523U, 1U },
    { 0x00000022U, 524U, 1U },
    { 0x00000018U, 525U, 1U },
    { 0x0000002BU, 526U, 1U },
    { 0x00000037U, 527U, 1U },
    { 0x00000034U, 528U, 1U },
    { 0x00000042U, 529U, 1U },
    { 0x0000000DU, 530U, 1U },
    { 0x00000004U, 531U, 1U },
    { 0x5000001AU, 532U, 2U },
    { 0x1000002U, 533U, 3U },
    { 0x1000001U, 534U, 3U },
    { 0x1000003U, 535U, 3U },
    { 0x1000004U, 536U, 3U },
    { 0x00030000U, 537U, 4U },
    { 0x00030001U, 538U, 4U },
    { 0x00010001U, 539U, 5U },
    { 0x00010003U, 540U, 5U },
    { 0x00010002U, 541U, 5U },
    { 0x00010004U, 542U, 5U },
    { 0x00010021U, 543U, 6U },
    { 0x20000026U, 544U, 7U },

  },
  /* LocalTokenNumberTable */
  {
    offsetof(DXE_PCD_DATABASE, Uninit.PcdAcpiDebugAddress_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdPciOutOfResourcesStatus_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqActiveLevel_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigFirmware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigOem_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosOemDefined_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDDISelection_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDepthCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDimmPopulationError_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdEnableVoltageMargining_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFuncBoardHookPlatformSetupOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetectGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGpioTier2WakeEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdHidI2cIntPad_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort1Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort2Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort3Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPlnDelayEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPlnDelaySelectionGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdRGBCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfoEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosFabBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosMainSlotEntry_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosPlatformInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSpecificIoExpanderBus_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTsOnDimmTemperature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbCPort5Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbCPort6Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbcEcPdNegotiation_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdConInConnectOnDemand_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTestKeyUsed_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipOpalPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.IsLnvPostDisplayInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.IsLnvTdsInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.LnvRequirePswAtReadyToBootEnterMebx_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Init.PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header) | PCD_TYPE_HII | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdEmmcManufacturerId_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdProductSerialNumber_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdRuntimeOverclockEnable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuHotPlugDataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdBootProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdClearKbBufferAtReadyToBoot_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdDifferentiateMassDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdExtraCheckDeviceReady_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdGpiDispatchByBitmap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdHidKeyRepeatUseSetIdle_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdKeyrepeatInterval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdLegacyUsbDisableForUsbMass_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdMassStorageDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSetupVariableRuntimeAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdShowSkipPortInformation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSkipCardReaderConnectBeep_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSpecificEhciOwnershipChange_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdStartUnitBeforeMsdEnumeration_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbBeepEnable_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbCcidDevice_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessages_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessagesBitMap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDisconnectExitBootService_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbEfiMsDirectAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbGetBosDescSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugCdromSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugFddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugHddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbIadProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbIrqSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbMassSizeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbRegisterPeriodicTimerInDxe_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdXhciEventServiceMode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFvNetworkPublishFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFvNetworkbePublishedFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateSmmDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipHttpsCertValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipMediaDetection_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipHddPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdBtgCheckMeSvnFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,

  },
  /* GuidTable */
  {
    {0x60b5e939, 0x0fcf, 0x4227, {0xba, 0x83, 0x6b, 0xbe, 0xd4, 0x5b, 0xc0, 0xe3}},
    { 0xA13D1E82, 0x21B8, 0x4204, { 0x92, 0xBB, 0x37, 0x3A, 0xFB, 0x01, 0xC6, 0xAC } },
    {0x72d1fff7, 0xa42a, 0x4219, {0xb9, 0x95, 0x5a, 0x67, 0x53, 0x6e, 0xa4, 0x2a}},
    {0x1341bb5d, 0xb76b, 0x4ce2, {0xbf, 0xa1, 0x40, 0x3c, 0x5c, 0x58, 0xd7, 0x72}},
    { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }},
    { 0x40e064b2, 0x0ae0, 0x48b1, { 0xa0, 0x7d, 0xf8, 0xcf, 0x1e, 0x1a, 0x23, 0x10}},
    { 0xd3fb176, 0x9569, 0x4d51, { 0xa3, 0xef, 0x7d, 0x61, 0xc6, 0x4f, 0xea, 0xba }},
    {0x81ee6f8b,0x0e8d,0x4110,{0xbb,0xa4,0x0a,0xb3,0x38,0xdf,0x54,0x36}},

  },
  { 0U }, /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 8U }, /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 24U }, /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 52U }, /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 84U }, /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 100U }, /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 116U }, /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 180U }, /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */

  /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header[1] */
  {
    { 32U, offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2), 0U, 0U },
    { 0U, 32U, 0U, offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2) }

  },

/* SkuHead */
  {
   offsetof (DXE_PCD_DATABASE, Uninit.PcdAcpiDebugAddress_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdPciOutOfResourcesStatus_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqActiveLevel_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigFirmware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigOem_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosOemDefined_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDDISelection_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDepthCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDimmPopulationError_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdEnableVoltageMargining_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFuncBoardHookPlatformSetupOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetectGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGpioTier2WakeEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdHidI2cIntPad_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort1Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort2Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort3Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPlnDelayEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPlnDelaySelectionGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdRGBCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfoEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosFabBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosMainSlotEntry_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosPlatformInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSpecificIoExpanderBus_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTsOnDimmTemperature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbCPort5Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbCPort6Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbcEcPdNegotiation_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdConInConnectOnDemand_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTestKeyUsed_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipOpalPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.IsLnvPostDisplayInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.IsLnvTdsInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.LnvRequirePswAtReadyToBootEnterMebx_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header) | PCD_TYPE_HII | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdEmmcManufacturerId_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdProductSerialNumber_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdRuntimeOverclockEnable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuHotPlugDataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdBootProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdClearKbBufferAtReadyToBoot_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdDifferentiateMassDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdExtraCheckDeviceReady_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdGpiDispatchByBitmap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdHidKeyRepeatUseSetIdle_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdKeyrepeatInterval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdLegacyUsbDisableForUsbMass_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdMassStorageDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSetupVariableRuntimeAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdShowSkipPortInformation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSkipCardReaderConnectBeep_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSpecificEhciOwnershipChange_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdStartUnitBeforeMsdEnumeration_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbBeepEnable_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbCcidDevice_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessages_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessagesBitMap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDisconnectExitBootService_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbEfiMsDirectAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbGetBosDescSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugCdromSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugFddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugHddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbIadProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbIrqSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbMassSizeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbRegisterPeriodicTimerInDxe_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdXhciEventServiceMode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFvNetworkPublishFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFvNetworkbePublishedFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateSmmDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipHttpsCertValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipMediaDetection_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipHddPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdBtgCheckMeSvnFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
  
  },
 /* StringTable */
  {0x0,0x0,0x0,0xE0,0x0,0x0,0x0,0x0}, /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785 */
  {0x22,0x61,0xd4,0x4a,0xeb,0xff,0x52,0x4a,0xbf,0xb0,0x51,0x8c,0xfc,0xa0,0x2d,0xb0}, /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x4c,0x45,0x4e,0x4f,0x56,0x4f,0x00,0x00}, /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
  {0x42,0x00,0x6f,0x00,0x6f,0x00,0x74,0x00,0x53,0x00,0x74,0x00,0x61,0x00,0x74,0x00,0x65,0x00,0x00,0x00}, /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
  {0x00}, /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x1,0xFF,0xFF,0xFF,0xFF}, /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x02,0xA0,0x0E,0x72,0x22,0x00,0x00,0x00,0x04,0x00,0x11,0x04,0x3A,0x02,0x00,0x00,0x00,0x04,0x00}, /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a */

  /* SizeTable */
  {
    0x8U, ['8U'], /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785 */
    16U, ['16U'], /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a */
    7U, ['7U'], /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
    0x20U, ['1U'], /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['5U'], /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['1U'], /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x40U, ['19U'], /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a */

  },
  { 896U }, /*  AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x4000U }, /*  AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */


  { 1U }, /*  LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483[1] */
  { 3U }, /*  PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 8U }, /*  PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 2U }, /*  AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 6U }, /*  AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 6U }, /*  AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 15U }, /*  AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 12U }, /*  AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 16U }, /*  AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 50U }, /*  AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 16U }, /*  AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 8U }, /*  AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 2U }, /*  AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x60U }, /*  AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x31U }, /*  AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1] */


  { 1U }, /*  PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7[1] */
  { 1U }, /*  AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1[1] */
  { 1U }, /*  PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 1U }, /*  PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94[1] */
  { 1U }, /*  AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */

  1U, /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2 */

  0
};
#endif
//SKUID: SKUIDRKLU
//
// External PCD database debug information
//
#if 0
DXE_PCD_DATABASE_INIT gDXEPcdDbInit = {
  /* SkuIdTable */
  { 4, 0U, 1U, 2U, 3U,  },
  { 530ULL }, /*  AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 80000ULL }, /*  AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 5ULL }, /*  PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1] */


  { 1U }, /*  AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 0x20494D41U }, /*  PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 0x01072009U }, /*  PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 20000000U }, /*  PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xff900000U }, /*  PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0x370000U }, /*  PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */


  /* VPD */

  /* ExMapTable */
  {
    { 0x0000003EU, 455U, 1U },
    { 0x00000035U, 456U, 1U },
    { 0x0000003FU, 457U, 1U },
    { 0x0000001EU, 458U, 1U },
    { 0x00000015U, 459U, 1U },
    { 0x0000002DU, 460U, 1U },
    { 0x00000003U, 461U, 1U },
    { 0x0000001CU, 462U, 1U },
    { 0x0000001AU, 463U, 1U },
    { 0x0000003CU, 464U, 1U },
    { 0x0000003BU, 465U, 1U },
    { 0x0000000EU, 466U, 1U },
    { 0x0000003DU, 467U, 1U },
    { 0x00000017U, 468U, 1U },
    { 0x0000003AU, 469U, 1U },
    { 0x00000012U, 470U, 1U },
    { 0x00000013U, 471U, 1U },
    { 0x00000014U, 472U, 1U },
    { 0x00000041U, 473U, 1U },
    { 0x00000016U, 474U, 1U },
    { 0x00000031U, 475U, 1U },
    { 0x0000002EU, 476U, 1U },
    { 0x0000002FU, 477U, 1U },
    { 0x00000030U, 478U, 1U },
    { 0x0000000CU, 479U, 1U },
    { 0x00000032U, 480U, 1U },
    { 0x00000002U, 481U, 1U },
    { 0x0000001DU, 482U, 1U },
    { 0x00000043U, 483U, 1U },
    { 0x00000039U, 484U, 1U },
    { 0x0000000BU, 485U, 1U },
    { 0x0000001BU, 486U, 1U },
    { 0x00000040U, 487U, 1U },
    { 0x00000036U, 488U, 1U },
    { 0x00000020U, 489U, 1U },
    { 0x00000001U, 490U, 1U },
    { 0x00000024U, 491U, 1U },
    { 0x00000038U, 492U, 1U },
    { 0x00000033U, 493U, 1U },
    { 0x00000048U, 494U, 1U },
    { 0x00000068U, 495U, 1U },
    { 0x00000069U, 496U, 1U },
    { 0x00000067U, 497U, 1U },
    { 0x00000049U, 498U, 1U },
    { 0x0000000AU, 499U, 1U },
    { 0x0000004BU, 500U, 1U },
    { 0x00000044U, 501U, 1U },
    { 0x00000023U, 502U, 1U },
    { 0x00000011U, 503U, 1U },
    { 0x0000000FU, 504U, 1U },
    { 0x00000010U, 505U, 1U },
    { 0x00000027U, 506U, 1U },
    { 0x00000045U, 507U, 1U },
    { 0x00000019U, 508U, 1U },
    { 0x00000021U, 509U, 1U },
    { 0x00000046U, 510U, 1U },
    { 0x00000047U, 511U, 1U },
    { 0x00000025U, 512U, 1U },
    { 0x00000028U, 513U, 1U },
    { 0x00000006U, 514U, 1U },
    { 0x00000007U, 515U, 1U },
    { 0x00000005U, 516U, 1U },
    { 0x00000009U, 517U, 1U },
    { 0x00000008U, 518U, 1U },
    { 0x0000002AU, 519U, 1U },
    { 0x00000026U, 520U, 1U },
    { 0x0000002CU, 521U, 1U },
    { 0x00000029U, 522U, 1U },
    { 0x0000001FU, 523U, 1U },
    { 0x00000022U, 524U, 1U },
    { 0x00000018U, 525U, 1U },
    { 0x0000002BU, 526U, 1U },
    { 0x00000037U, 527U, 1U },
    { 0x00000034U, 528U, 1U },
    { 0x00000042U, 529U, 1U },
    { 0x0000000DU, 530U, 1U },
    { 0x00000004U, 531U, 1U },
    { 0x5000001AU, 532U, 2U },
    { 0x1000002U, 533U, 3U },
    { 0x1000001U, 534U, 3U },
    { 0x1000003U, 535U, 3U },
    { 0x1000004U, 536U, 3U },
    { 0x00030000U, 537U, 4U },
    { 0x00030001U, 538U, 4U },
    { 0x00010001U, 539U, 5U },
    { 0x00010003U, 540U, 5U },
    { 0x00010002U, 541U, 5U },
    { 0x00010004U, 542U, 5U },
    { 0x00010021U, 543U, 6U },
    { 0x20000026U, 544U, 7U },

  },
  /* LocalTokenNumberTable */
  {
    offsetof(DXE_PCD_DATABASE, Uninit.PcdAcpiDebugAddress_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdPciOutOfResourcesStatus_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqActiveLevel_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigFirmware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigOem_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosOemDefined_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDDISelection_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDepthCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDimmPopulationError_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdEnableVoltageMargining_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFuncBoardHookPlatformSetupOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetectGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGpioTier2WakeEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdHidI2cIntPad_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort1Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort2Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort3Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPlnDelayEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPlnDelaySelectionGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdRGBCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfoEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosFabBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosMainSlotEntry_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosPlatformInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSpecificIoExpanderBus_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTsOnDimmTemperature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbCPort5Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbCPort6Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbcEcPdNegotiation_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdConInConnectOnDemand_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTestKeyUsed_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipOpalPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.IsLnvPostDisplayInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.IsLnvTdsInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.LnvRequirePswAtReadyToBootEnterMebx_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Init.PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header) | PCD_TYPE_HII | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdEmmcManufacturerId_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdProductSerialNumber_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdRuntimeOverclockEnable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuHotPlugDataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdBootProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdClearKbBufferAtReadyToBoot_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdDifferentiateMassDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdExtraCheckDeviceReady_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdGpiDispatchByBitmap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdHidKeyRepeatUseSetIdle_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdKeyrepeatInterval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdLegacyUsbDisableForUsbMass_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdMassStorageDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSetupVariableRuntimeAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdShowSkipPortInformation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSkipCardReaderConnectBeep_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSpecificEhciOwnershipChange_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdStartUnitBeforeMsdEnumeration_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbBeepEnable_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbCcidDevice_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessages_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessagesBitMap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDisconnectExitBootService_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbEfiMsDirectAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbGetBosDescSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugCdromSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugFddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugHddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbIadProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbIrqSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbMassSizeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbRegisterPeriodicTimerInDxe_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdXhciEventServiceMode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFvNetworkPublishFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFvNetworkbePublishedFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateSmmDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipHttpsCertValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipMediaDetection_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipHddPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdBtgCheckMeSvnFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,

  },
  /* GuidTable */
  {
    {0x60b5e939, 0x0fcf, 0x4227, {0xba, 0x83, 0x6b, 0xbe, 0xd4, 0x5b, 0xc0, 0xe3}},
    { 0xA13D1E82, 0x21B8, 0x4204, { 0x92, 0xBB, 0x37, 0x3A, 0xFB, 0x01, 0xC6, 0xAC } },
    {0x72d1fff7, 0xa42a, 0x4219, {0xb9, 0x95, 0x5a, 0x67, 0x53, 0x6e, 0xa4, 0x2a}},
    {0x1341bb5d, 0xb76b, 0x4ce2, {0xbf, 0xa1, 0x40, 0x3c, 0x5c, 0x58, 0xd7, 0x72}},
    { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }},
    { 0x40e064b2, 0x0ae0, 0x48b1, { 0xa0, 0x7d, 0xf8, 0xcf, 0x1e, 0x1a, 0x23, 0x10}},
    { 0xd3fb176, 0x9569, 0x4d51, { 0xa3, 0xef, 0x7d, 0x61, 0xc6, 0x4f, 0xea, 0xba }},
    {0x81ee6f8b,0x0e8d,0x4110,{0xbb,0xa4,0x0a,0xb3,0x38,0xdf,0x54,0x36}},

  },
  { 0U }, /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 8U }, /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 24U }, /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 52U }, /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 84U }, /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 100U }, /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 116U }, /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 180U }, /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */

  /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header[1] */
  {
    { 32U, offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2), 0U, 0U },
    { 0U, 32U, 0U, offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2) }

  },

/* SkuHead */
  {
   offsetof (DXE_PCD_DATABASE, Uninit.PcdAcpiDebugAddress_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdPciOutOfResourcesStatus_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqActiveLevel_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigFirmware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigOem_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosOemDefined_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDDISelection_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDepthCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDimmPopulationError_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdEnableVoltageMargining_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFuncBoardHookPlatformSetupOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetectGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGpioTier2WakeEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdHidI2cIntPad_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort1Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort2Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort3Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPlnDelayEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPlnDelaySelectionGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdRGBCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfoEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosFabBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosMainSlotEntry_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosPlatformInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSpecificIoExpanderBus_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTsOnDimmTemperature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbCPort5Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbCPort6Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbcEcPdNegotiation_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdConInConnectOnDemand_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTestKeyUsed_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipOpalPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.IsLnvPostDisplayInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.IsLnvTdsInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.LnvRequirePswAtReadyToBootEnterMebx_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header) | PCD_TYPE_HII | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdEmmcManufacturerId_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdProductSerialNumber_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdRuntimeOverclockEnable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuHotPlugDataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdBootProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdClearKbBufferAtReadyToBoot_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdDifferentiateMassDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdExtraCheckDeviceReady_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdGpiDispatchByBitmap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdHidKeyRepeatUseSetIdle_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdKeyrepeatInterval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdLegacyUsbDisableForUsbMass_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdMassStorageDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSetupVariableRuntimeAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdShowSkipPortInformation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSkipCardReaderConnectBeep_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSpecificEhciOwnershipChange_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdStartUnitBeforeMsdEnumeration_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbBeepEnable_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbCcidDevice_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessages_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessagesBitMap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDisconnectExitBootService_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbEfiMsDirectAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbGetBosDescSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugCdromSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugFddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugHddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbIadProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbIrqSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbMassSizeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbRegisterPeriodicTimerInDxe_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdXhciEventServiceMode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFvNetworkPublishFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFvNetworkbePublishedFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateSmmDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipHttpsCertValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipMediaDetection_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipHddPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdBtgCheckMeSvnFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
  
  },
 /* StringTable */
  {0x0,0x0,0x0,0xE0,0x0,0x0,0x0,0x0}, /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785 */
  {0x22,0x61,0xd4,0x4a,0xeb,0xff,0x52,0x4a,0xbf,0xb0,0x51,0x8c,0xfc,0xa0,0x2d,0xb0}, /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x4c,0x45,0x4e,0x4f,0x56,0x4f,0x00,0x00}, /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
  {0x42,0x00,0x6f,0x00,0x6f,0x00,0x74,0x00,0x53,0x00,0x74,0x00,0x61,0x00,0x74,0x00,0x65,0x00,0x00,0x00}, /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
  {0x00}, /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x1,0xFF,0xFF,0xFF,0xFF}, /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x02,0xA0,0x0E,0x72,0x22,0x00,0x00,0x00,0x04,0x00,0x11,0x04,0x3A,0x02,0x00,0x00,0x00,0x04,0x00}, /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a */

  /* SizeTable */
  {
    0x8U, ['8U'], /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785 */
    16U, ['16U'], /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a */
    7U, ['7U'], /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
    0x20U, ['1U'], /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['5U'], /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['1U'], /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x40U, ['19U'], /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a */

  },
  { 896U }, /*  AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x4000U }, /*  AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */


  { 1U }, /*  LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483[1] */
  { 3U }, /*  PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 8U }, /*  PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 2U }, /*  AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 6U }, /*  AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 6U }, /*  AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 15U }, /*  AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 12U }, /*  AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 16U }, /*  AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 50U }, /*  AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 16U }, /*  AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 8U }, /*  AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 2U }, /*  AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x60U }, /*  AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x31U }, /*  AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1] */


  { 1U }, /*  PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7[1] */
  { 1U }, /*  AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1[1] */
  { 1U }, /*  PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 1U }, /*  PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94[1] */
  { 1U }, /*  AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */

  1U, /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2 */

  0
};
#endif
//SKUID: SKUIDRKLS
//
// External PCD database debug information
//
#if 0
DXE_PCD_DATABASE_INIT gDXEPcdDbInit = {
  /* SkuIdTable */
  { 4, 0U, 1U, 2U, 3U,  },
  { 530ULL }, /*  AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 80000ULL }, /*  AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 5ULL }, /*  PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1] */


  { 1U }, /*  AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 0x20494D41U }, /*  PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 0x01072009U }, /*  PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 20000000U }, /*  PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xff900000U }, /*  PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0x370000U }, /*  PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */


  /* VPD */

  /* ExMapTable */
  {
    { 0x0000003EU, 455U, 1U },
    { 0x00000035U, 456U, 1U },
    { 0x0000003FU, 457U, 1U },
    { 0x0000001EU, 458U, 1U },
    { 0x00000015U, 459U, 1U },
    { 0x0000002DU, 460U, 1U },
    { 0x00000003U, 461U, 1U },
    { 0x0000001CU, 462U, 1U },
    { 0x0000001AU, 463U, 1U },
    { 0x0000003CU, 464U, 1U },
    { 0x0000003BU, 465U, 1U },
    { 0x0000000EU, 466U, 1U },
    { 0x0000003DU, 467U, 1U },
    { 0x00000017U, 468U, 1U },
    { 0x0000003AU, 469U, 1U },
    { 0x00000012U, 470U, 1U },
    { 0x00000013U, 471U, 1U },
    { 0x00000014U, 472U, 1U },
    { 0x00000041U, 473U, 1U },
    { 0x00000016U, 474U, 1U },
    { 0x00000031U, 475U, 1U },
    { 0x0000002EU, 476U, 1U },
    { 0x0000002FU, 477U, 1U },
    { 0x00000030U, 478U, 1U },
    { 0x0000000CU, 479U, 1U },
    { 0x00000032U, 480U, 1U },
    { 0x00000002U, 481U, 1U },
    { 0x0000001DU, 482U, 1U },
    { 0x00000043U, 483U, 1U },
    { 0x00000039U, 484U, 1U },
    { 0x0000000BU, 485U, 1U },
    { 0x0000001BU, 486U, 1U },
    { 0x00000040U, 487U, 1U },
    { 0x00000036U, 488U, 1U },
    { 0x00000020U, 489U, 1U },
    { 0x00000001U, 490U, 1U },
    { 0x00000024U, 491U, 1U },
    { 0x00000038U, 492U, 1U },
    { 0x00000033U, 493U, 1U },
    { 0x00000048U, 494U, 1U },
    { 0x00000068U, 495U, 1U },
    { 0x00000069U, 496U, 1U },
    { 0x00000067U, 497U, 1U },
    { 0x00000049U, 498U, 1U },
    { 0x0000000AU, 499U, 1U },
    { 0x0000004BU, 500U, 1U },
    { 0x00000044U, 501U, 1U },
    { 0x00000023U, 502U, 1U },
    { 0x00000011U, 503U, 1U },
    { 0x0000000FU, 504U, 1U },
    { 0x00000010U, 505U, 1U },
    { 0x00000027U, 506U, 1U },
    { 0x00000045U, 507U, 1U },
    { 0x00000019U, 508U, 1U },
    { 0x00000021U, 509U, 1U },
    { 0x00000046U, 510U, 1U },
    { 0x00000047U, 511U, 1U },
    { 0x00000025U, 512U, 1U },
    { 0x00000028U, 513U, 1U },
    { 0x00000006U, 514U, 1U },
    { 0x00000007U, 515U, 1U },
    { 0x00000005U, 516U, 1U },
    { 0x00000009U, 517U, 1U },
    { 0x00000008U, 518U, 1U },
    { 0x0000002AU, 519U, 1U },
    { 0x00000026U, 520U, 1U },
    { 0x0000002CU, 521U, 1U },
    { 0x00000029U, 522U, 1U },
    { 0x0000001FU, 523U, 1U },
    { 0x00000022U, 524U, 1U },
    { 0x00000018U, 525U, 1U },
    { 0x0000002BU, 526U, 1U },
    { 0x00000037U, 527U, 1U },
    { 0x00000034U, 528U, 1U },
    { 0x00000042U, 529U, 1U },
    { 0x0000000DU, 530U, 1U },
    { 0x00000004U, 531U, 1U },
    { 0x5000001AU, 532U, 2U },
    { 0x1000002U, 533U, 3U },
    { 0x1000001U, 534U, 3U },
    { 0x1000003U, 535U, 3U },
    { 0x1000004U, 536U, 3U },
    { 0x00030000U, 537U, 4U },
    { 0x00030001U, 538U, 4U },
    { 0x00010001U, 539U, 5U },
    { 0x00010003U, 540U, 5U },
    { 0x00010002U, 541U, 5U },
    { 0x00010004U, 542U, 5U },
    { 0x00010021U, 543U, 6U },
    { 0x20000026U, 544U, 7U },

  },
  /* LocalTokenNumberTable */
  {
    offsetof(DXE_PCD_DATABASE, Uninit.PcdAcpiDebugAddress_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdPciOutOfResourcesStatus_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqActiveLevel_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigFirmware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigOem_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosOemDefined_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDDISelection_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDepthCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDimmPopulationError_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdEnableVoltageMargining_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFuncBoardHookPlatformSetupOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetectGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGpioTier2WakeEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdHidI2cIntPad_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort1Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort2Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort3Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPlnDelayEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPlnDelaySelectionGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdRGBCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfoEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosFabBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosMainSlotEntry_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosPlatformInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSpecificIoExpanderBus_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTsOnDimmTemperature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbCPort5Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbCPort6Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbcEcPdNegotiation_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdConInConnectOnDemand_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTestKeyUsed_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipOpalPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.IsLnvPostDisplayInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.IsLnvTdsInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.LnvRequirePswAtReadyToBootEnterMebx_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Init.PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header) | PCD_TYPE_HII | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdEmmcManufacturerId_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdProductSerialNumber_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdRuntimeOverclockEnable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuHotPlugDataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdBootProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdClearKbBufferAtReadyToBoot_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdDifferentiateMassDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdExtraCheckDeviceReady_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdGpiDispatchByBitmap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdHidKeyRepeatUseSetIdle_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdKeyrepeatInterval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdLegacyUsbDisableForUsbMass_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdMassStorageDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSetupVariableRuntimeAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdShowSkipPortInformation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSkipCardReaderConnectBeep_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSpecificEhciOwnershipChange_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdStartUnitBeforeMsdEnumeration_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbBeepEnable_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbCcidDevice_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessages_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessagesBitMap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDisconnectExitBootService_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbEfiMsDirectAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbGetBosDescSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugCdromSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugFddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugHddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbIadProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbIrqSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbMassSizeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbRegisterPeriodicTimerInDxe_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdXhciEventServiceMode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFvNetworkPublishFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFvNetworkbePublishedFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateSmmDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipHttpsCertValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipMediaDetection_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipHddPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdBtgCheckMeSvnFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,

  },
  /* GuidTable */
  {
    {0x60b5e939, 0x0fcf, 0x4227, {0xba, 0x83, 0x6b, 0xbe, 0xd4, 0x5b, 0xc0, 0xe3}},
    { 0xA13D1E82, 0x21B8, 0x4204, { 0x92, 0xBB, 0x37, 0x3A, 0xFB, 0x01, 0xC6, 0xAC } },
    {0x72d1fff7, 0xa42a, 0x4219, {0xb9, 0x95, 0x5a, 0x67, 0x53, 0x6e, 0xa4, 0x2a}},
    {0x1341bb5d, 0xb76b, 0x4ce2, {0xbf, 0xa1, 0x40, 0x3c, 0x5c, 0x58, 0xd7, 0x72}},
    { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }},
    { 0x40e064b2, 0x0ae0, 0x48b1, { 0xa0, 0x7d, 0xf8, 0xcf, 0x1e, 0x1a, 0x23, 0x10}},
    { 0xd3fb176, 0x9569, 0x4d51, { 0xa3, 0xef, 0x7d, 0x61, 0xc6, 0x4f, 0xea, 0xba }},
    {0x81ee6f8b,0x0e8d,0x4110,{0xbb,0xa4,0x0a,0xb3,0x38,0xdf,0x54,0x36}},

  },
  { 0U }, /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 8U }, /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 24U }, /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 52U }, /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 84U }, /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 100U }, /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 116U }, /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 180U }, /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */

  /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header[1] */
  {
    { 32U, offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2), 0U, 0U },
    { 0U, 32U, 0U, offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2) }

  },

/* SkuHead */
  {
   offsetof (DXE_PCD_DATABASE, Uninit.PcdAcpiDebugAddress_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdPciOutOfResourcesStatus_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqActiveLevel_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigFirmware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigOem_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosOemDefined_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDDISelection_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDepthCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDimmPopulationError_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdEnableVoltageMargining_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFuncBoardHookPlatformSetupOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetectGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGpioTier2WakeEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdHidI2cIntPad_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort1Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort2Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort3Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPlnDelayEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPlnDelaySelectionGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdRGBCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfoEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosFabBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosMainSlotEntry_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosPlatformInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSpecificIoExpanderBus_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTsOnDimmTemperature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbCPort5Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbCPort6Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbcEcPdNegotiation_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdConInConnectOnDemand_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTestKeyUsed_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipOpalPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.IsLnvPostDisplayInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.IsLnvTdsInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.LnvRequirePswAtReadyToBootEnterMebx_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header) | PCD_TYPE_HII | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdEmmcManufacturerId_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdProductSerialNumber_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdRuntimeOverclockEnable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuHotPlugDataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdBootProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdClearKbBufferAtReadyToBoot_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdDifferentiateMassDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdExtraCheckDeviceReady_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdGpiDispatchByBitmap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdHidKeyRepeatUseSetIdle_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdKeyrepeatInterval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdLegacyUsbDisableForUsbMass_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdMassStorageDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSetupVariableRuntimeAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdShowSkipPortInformation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSkipCardReaderConnectBeep_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSpecificEhciOwnershipChange_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdStartUnitBeforeMsdEnumeration_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbBeepEnable_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbCcidDevice_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessages_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessagesBitMap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDisconnectExitBootService_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbEfiMsDirectAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbGetBosDescSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugCdromSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugFddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugHddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbIadProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbIrqSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbMassSizeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbRegisterPeriodicTimerInDxe_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdXhciEventServiceMode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFvNetworkPublishFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFvNetworkbePublishedFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateSmmDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipHttpsCertValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipMediaDetection_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipHddPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdBtgCheckMeSvnFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
  
  },
 /* StringTable */
  {0x0,0x0,0x0,0xE0,0x0,0x0,0x0,0x0}, /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785 */
  {0x22,0x61,0xd4,0x4a,0xeb,0xff,0x52,0x4a,0xbf,0xb0,0x51,0x8c,0xfc,0xa0,0x2d,0xb0}, /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x4c,0x45,0x4e,0x4f,0x56,0x4f,0x00,0x00}, /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
  {0x42,0x00,0x6f,0x00,0x6f,0x00,0x74,0x00,0x53,0x00,0x74,0x00,0x61,0x00,0x74,0x00,0x65,0x00,0x00,0x00}, /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
  {0x00}, /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x1,0xFF,0xFF,0xFF,0xFF}, /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x02,0xA0,0x0E,0x72,0x22,0x00,0x00,0x00,0x04,0x00,0x11,0x04,0x3A,0x02,0x00,0x00,0x00,0x04,0x00}, /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a */

  /* SizeTable */
  {
    0x8U, ['8U'], /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785 */
    16U, ['16U'], /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a */
    7U, ['7U'], /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
    0x20U, ['1U'], /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['5U'], /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['1U'], /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x40U, ['19U'], /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a */

  },
  { 896U }, /*  AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x4000U }, /*  AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */


  { 1U }, /*  LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483[1] */
  { 3U }, /*  PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 8U }, /*  PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 2U }, /*  AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 6U }, /*  AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 6U }, /*  AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 15U }, /*  AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 12U }, /*  AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 16U }, /*  AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 50U }, /*  AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 16U }, /*  AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 8U }, /*  AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 2U }, /*  AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x60U }, /*  AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x31U }, /*  AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1] */


  { 1U }, /*  PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7[1] */
  { 1U }, /*  AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1[1] */
  { 1U }, /*  PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 1U }, /*  PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94[1] */
  { 1U }, /*  AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */

  1U, /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2 */

  0
};
#endif
//SKUID: SKUIDTGLU
//
// External PCD database debug information
//
#if 0
DXE_PCD_DATABASE_INIT gDXEPcdDbInit = {
  /* SkuIdTable */
  { 4, 0U, 1U, 2U, 3U,  },
  { 530ULL }, /*  AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 80000ULL }, /*  AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 5ULL }, /*  PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1] */


  { 1U }, /*  AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 0x20494D41U }, /*  PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 0x01072009U }, /*  PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 20000000U }, /*  PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xff900000U }, /*  PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0x370000U }, /*  PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */


  /* VPD */

  /* ExMapTable */
  {
    { 0x0000003EU, 455U, 1U },
    { 0x00000035U, 456U, 1U },
    { 0x0000003FU, 457U, 1U },
    { 0x0000001EU, 458U, 1U },
    { 0x00000015U, 459U, 1U },
    { 0x0000002DU, 460U, 1U },
    { 0x00000003U, 461U, 1U },
    { 0x0000001CU, 462U, 1U },
    { 0x0000001AU, 463U, 1U },
    { 0x0000003CU, 464U, 1U },
    { 0x0000003BU, 465U, 1U },
    { 0x0000000EU, 466U, 1U },
    { 0x0000003DU, 467U, 1U },
    { 0x00000017U, 468U, 1U },
    { 0x0000003AU, 469U, 1U },
    { 0x00000012U, 470U, 1U },
    { 0x00000013U, 471U, 1U },
    { 0x00000014U, 472U, 1U },
    { 0x00000041U, 473U, 1U },
    { 0x00000016U, 474U, 1U },
    { 0x00000031U, 475U, 1U },
    { 0x0000002EU, 476U, 1U },
    { 0x0000002FU, 477U, 1U },
    { 0x00000030U, 478U, 1U },
    { 0x0000000CU, 479U, 1U },
    { 0x00000032U, 480U, 1U },
    { 0x00000002U, 481U, 1U },
    { 0x0000001DU, 482U, 1U },
    { 0x00000043U, 483U, 1U },
    { 0x00000039U, 484U, 1U },
    { 0x0000000BU, 485U, 1U },
    { 0x0000001BU, 486U, 1U },
    { 0x00000040U, 487U, 1U },
    { 0x00000036U, 488U, 1U },
    { 0x00000020U, 489U, 1U },
    { 0x00000001U, 490U, 1U },
    { 0x00000024U, 491U, 1U },
    { 0x00000038U, 492U, 1U },
    { 0x00000033U, 493U, 1U },
    { 0x00000048U, 494U, 1U },
    { 0x00000068U, 495U, 1U },
    { 0x00000069U, 496U, 1U },
    { 0x00000067U, 497U, 1U },
    { 0x00000049U, 498U, 1U },
    { 0x0000000AU, 499U, 1U },
    { 0x0000004BU, 500U, 1U },
    { 0x00000044U, 501U, 1U },
    { 0x00000023U, 502U, 1U },
    { 0x00000011U, 503U, 1U },
    { 0x0000000FU, 504U, 1U },
    { 0x00000010U, 505U, 1U },
    { 0x00000027U, 506U, 1U },
    { 0x00000045U, 507U, 1U },
    { 0x00000019U, 508U, 1U },
    { 0x00000021U, 509U, 1U },
    { 0x00000046U, 510U, 1U },
    { 0x00000047U, 511U, 1U },
    { 0x00000025U, 512U, 1U },
    { 0x00000028U, 513U, 1U },
    { 0x00000006U, 514U, 1U },
    { 0x00000007U, 515U, 1U },
    { 0x00000005U, 516U, 1U },
    { 0x00000009U, 517U, 1U },
    { 0x00000008U, 518U, 1U },
    { 0x0000002AU, 519U, 1U },
    { 0x00000026U, 520U, 1U },
    { 0x0000002CU, 521U, 1U },
    { 0x00000029U, 522U, 1U },
    { 0x0000001FU, 523U, 1U },
    { 0x00000022U, 524U, 1U },
    { 0x00000018U, 525U, 1U },
    { 0x0000002BU, 526U, 1U },
    { 0x00000037U, 527U, 1U },
    { 0x00000034U, 528U, 1U },
    { 0x00000042U, 529U, 1U },
    { 0x0000000DU, 530U, 1U },
    { 0x00000004U, 531U, 1U },
    { 0x5000001AU, 532U, 2U },
    { 0x1000002U, 533U, 3U },
    { 0x1000001U, 534U, 3U },
    { 0x1000003U, 535U, 3U },
    { 0x1000004U, 536U, 3U },
    { 0x00030000U, 537U, 4U },
    { 0x00030001U, 538U, 4U },
    { 0x00010001U, 539U, 5U },
    { 0x00010003U, 540U, 5U },
    { 0x00010002U, 541U, 5U },
    { 0x00010004U, 542U, 5U },
    { 0x00010021U, 543U, 6U },
    { 0x20000026U, 544U, 7U },

  },
  /* LocalTokenNumberTable */
  {
    offsetof(DXE_PCD_DATABASE, Uninit.PcdAcpiDebugAddress_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdPciOutOfResourcesStatus_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqActiveLevel_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigFirmware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigOem_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosOemDefined_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDDISelection_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDepthCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdDimmPopulationError_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdEnableVoltageMargining_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFuncBoardHookPlatformSetupOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetectGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdGpioTier2WakeEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdHidI2cIntPad_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort1Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort2Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort3Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPlnDelayEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPlnDelaySelectionGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdRGBCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfoEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosFabBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosMainSlotEntry_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSmbiosPlatformInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSpecificIoExpanderBus_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTsOnDimmTemperature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbCPort5Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbCPort6Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdUsbcEcPdNegotiation_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdConInConnectOnDemand_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdTestKeyUsed_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipOpalPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.IsLnvPostDisplayInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.IsLnvTdsInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.LnvRequirePswAtReadyToBootEnterMebx_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Init.PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header) | PCD_TYPE_HII | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdEmmcManufacturerId_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdProductSerialNumber_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdRuntimeOverclockEnable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Init.PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdCpuHotPlugDataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdBootProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdClearKbBufferAtReadyToBoot_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdDifferentiateMassDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdExtraCheckDeviceReady_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdGpiDispatchByBitmap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdHidKeyRepeatUseSetIdle_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdKeyrepeatInterval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdLegacyUsbDisableForUsbMass_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdMassStorageDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSetupVariableRuntimeAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdShowSkipPortInformation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSkipCardReaderConnectBeep_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdSpecificEhciOwnershipChange_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdStartUnitBeforeMsdEnumeration_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbBeepEnable_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbCcidDevice_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessages_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessagesBitMap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbDisconnectExitBootService_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbEfiMsDirectAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbGetBosDescSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugCdromSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugFddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugHddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbIadProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbIrqSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbMassSizeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdUsbRegisterPeriodicTimerInDxe_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.AmiPcdXhciEventServiceMode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Init.PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(DXE_PCD_DATABASE, Init.PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFvNetworkPublishFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Init.PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdFvNetworkbePublishedFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateSmmDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(DXE_PCD_DATABASE, Init.PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipHttpsCertValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipMediaDetection_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdSkipHddPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(DXE_PCD_DATABASE, Uninit.PcdBtgCheckMeSvnFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,

  },
  /* GuidTable */
  {
    {0x60b5e939, 0x0fcf, 0x4227, {0xba, 0x83, 0x6b, 0xbe, 0xd4, 0x5b, 0xc0, 0xe3}},
    { 0xA13D1E82, 0x21B8, 0x4204, { 0x92, 0xBB, 0x37, 0x3A, 0xFB, 0x01, 0xC6, 0xAC } },
    {0x72d1fff7, 0xa42a, 0x4219, {0xb9, 0x95, 0x5a, 0x67, 0x53, 0x6e, 0xa4, 0x2a}},
    {0x1341bb5d, 0xb76b, 0x4ce2, {0xbf, 0xa1, 0x40, 0x3c, 0x5c, 0x58, 0xd7, 0x72}},
    { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }},
    { 0x40e064b2, 0x0ae0, 0x48b1, { 0xa0, 0x7d, 0xf8, 0xcf, 0x1e, 0x1a, 0x23, 0x10}},
    { 0xd3fb176, 0x9569, 0x4d51, { 0xa3, 0xef, 0x7d, 0x61, 0xc6, 0x4f, 0xea, 0xba }},
    {0x81ee6f8b,0x0e8d,0x4110,{0xbb,0xa4,0x0a,0xb3,0x38,0xdf,0x54,0x36}},

  },
  { 0U }, /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 8U }, /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 24U }, /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 52U }, /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 84U }, /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 100U }, /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 116U }, /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 180U }, /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */

  /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header[1] */
  {
    { 32U, offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2), 0U, 0U },
    { 0U, 32U, 0U, offsetof(DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2) }

  },

/* SkuHead */
  {
   offsetof (DXE_PCD_DATABASE, Uninit.PcdAcpiDebugAddress_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdPciOutOfResourcesStatus_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqActiveLevel_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigFirmware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosConfigOem_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTpmSmbiosOemDefined_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDDISelection_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDepthCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdDimmPopulationError_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdEnableVoltageMargining_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFuncBoardHookPlatformSetupOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGfxCrbDetectGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdGpioTier2WakeEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdHidI2cIntPad_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort1Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort2Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdM2SsdRootPort3Number_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPlnDelayEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPlnDelaySelectionGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdRGBCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosBoardInfoEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosFabBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosMainSlotEntry_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSmbiosPlatformInfo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSpecificIoExpanderBus_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTsOnDimmTemperature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbCPort5Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbCPort6Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort5Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbTypeCPort6Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdUsbcEcPdNegotiation_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdConInConnectOnDemand_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdTestKeyUsed_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipOpalPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.IsLnvPostDisplayInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.IsLnvTdsInterface_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.LnvRequirePswAtReadyToBootEnterMebx_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header) | PCD_TYPE_HII | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdEmmcManufacturerId_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdMeSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdPchSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdProductSerialNumber_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdRuntimeOverclockEnable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSaSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdCpuHotPlugDataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdBootProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdClearKbBufferAtReadyToBoot_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdDifferentiateMassDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdExtraCheckDeviceReady_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdGpiDispatchByBitmap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdHidKeyRepeatUseSetIdle_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdKeyrepeatInterval_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdLegacyUsbDisableForUsbMass_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdMassStorageDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSetupVariableRuntimeAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdShowSkipPortInformation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSkipCardReaderConnectBeep_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdSpecificEhciOwnershipChange_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdStartUnitBeforeMsdEnumeration_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbBeepEnable_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbCcidDevice_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessages_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDebugMessagesBitMap_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbDisconnectExitBootService_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbEfiMsDirectAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbGetBosDescSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugCdromSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugFddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbHotplugHddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbIadProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbIrqSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbMassSizeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdUsbRegisterPeriodicTimerInDxe_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.AmiPcdXhciEventServiceMode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFvNetworkPublishFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdFvNetworkbePublishedFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdS3BootScriptTablePrivateSmmDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Init.PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipHttpsCertValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipMediaDetection_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdSkipHddPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (DXE_PCD_DATABASE, Uninit.PcdBtgCheckMeSvnFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (DXE_PCD_DATABASE, Uninit.SkuHead)  /* */
  
  },
 /* StringTable */
  {0x0,0x0,0x0,0xE0,0x0,0x0,0x0,0x0}, /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785 */
  {0x22,0x61,0xd4,0x4a,0xeb,0xff,0x52,0x4a,0xbf,0xb0,0x51,0x8c,0xfc,0xa0,0x2d,0xb0}, /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x4c,0x45,0x4e,0x4f,0x56,0x4f,0x00,0x00}, /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
  {0x42,0x00,0x6f,0x00,0x6f,0x00,0x74,0x00,0x53,0x00,0x74,0x00,0x61,0x00,0x74,0x00,0x65,0x00,0x00,0x00}, /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
  {0x00}, /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x1,0xFF,0xFF,0xFF,0xFF}, /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x02,0xA0,0x0E,0x72,0x22,0x00,0x00,0x00,0x04,0x00,0x11,0x04,0x3A,0x02,0x00,0x00,0x00,0x04,0x00}, /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a */

  /* SizeTable */
  {
    0x8U, ['8U'], /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785 */
    16U, ['16U'], /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a */
    7U, ['7U'], /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
    0x20U, ['1U'], /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['5U'], /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['1U'], /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x40U, ['19U'], /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a */

  },
  { 896U }, /*  AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x4000U }, /*  AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */


  { 1U }, /*  LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483[1] */
  { 3U }, /*  PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 8U }, /*  PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 2U }, /*  AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 6U }, /*  AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 6U }, /*  AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 15U }, /*  AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 12U }, /*  AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 16U }, /*  AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 50U }, /*  AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 16U }, /*  AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 8U }, /*  AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 2U }, /*  AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x60U }, /*  AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x31U }, /*  AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1] */


  { 1U }, /*  PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7[1] */
  { 1U }, /*  AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1[1] */
  { 1U }, /*  PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1] */
  { 1U }, /*  PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 1U }, /*  PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94[1] */
  { 1U }, /*  AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */

  1U, /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2 */

  0
};
#endif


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

  Status = UefiLibConstructor (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

  Status = HobLibConstructor (ImageHandle, SystemTable);
  ASSERT_EFI_ERROR (Status);

}



VOID
EFIAPI
ProcessLibraryDestructorList (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  )
{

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
  return PcdDxeInit (ImageHandle, SystemTable);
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
