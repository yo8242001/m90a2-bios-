/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_44328FA5_E4DD_4A15_ABDF_C6584AC363D9
#define _AUTOGENH_44328FA5_E4DD_4A15_ABDF_C6584AC363D9

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gBiosInfoRecoveryGuid;
extern EFI_GUID gBootStateGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gBootStateAfterCapsuleGuid;
extern EFI_GUID gMinPlatformPkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gPeiFvCnvDispatchFlagPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdFspWrapperBootMode  813U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdFspWrapperBootMode;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperBootMode  _gPcd_FixedAtBuild_PcdFspWrapperBootMode
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperBootMode  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspWrapperBootMode 1
#define _PCD_SIZE_PcdFspWrapperBootMode 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperBootMode _PCD_SIZE_PcdFspWrapperBootMode
#define _PCD_TOKEN_PcdFlashAreaBaseAddress  793U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashAreaBaseAddress;
#define _PCD_GET_MODE_32_PcdFlashAreaBaseAddress  _gPcd_FixedAtBuild_PcdFlashAreaBaseAddress
//#define _PCD_SET_MODE_32_PcdFlashAreaBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashAreaBaseAddress 0xff000000
#define _PCD_SIZE_PcdFlashAreaBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdFlashAreaBaseAddress _PCD_SIZE_PcdFlashAreaBaseAddress
#define _PCD_TOKEN_PcdFlashAreaSize  794U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashAreaSize;
#define _PCD_GET_MODE_32_PcdFlashAreaSize  _gPcd_FixedAtBuild_PcdFlashAreaSize
//#define _PCD_SET_MODE_32_PcdFlashAreaSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashAreaSize 0x1000000
#define _PCD_SIZE_PcdFlashAreaSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashAreaSize _PCD_SIZE_PcdFlashAreaSize
#define _PCD_TOKEN_PcdFlashFvFspTBase  798U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFspTBase;
#define _PCD_GET_MODE_32_PcdFlashFvFspTBase  _gPcd_FixedAtBuild_PcdFlashFvFspTBase
//#define _PCD_SET_MODE_32_PcdFlashFvFspTBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvFspTBase 0xfff39000
#define _PCD_SIZE_PcdFlashFvFspTBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFspTBase _PCD_SIZE_PcdFlashFvFspTBase
#define _PCD_TOKEN_PcdFlashFvFspTSize  799U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFspTSize;
#define _PCD_GET_MODE_32_PcdFlashFvFspTSize  _gPcd_FixedAtBuild_PcdFlashFvFspTSize
//#define _PCD_SET_MODE_32_PcdFlashFvFspTSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvFspTSize 0x00000000
#define _PCD_SIZE_PcdFlashFvFspTSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFspTSize _PCD_SIZE_PcdFlashFvFspTSize
#define _PCD_TOKEN_PcdFlashFvPostMemoryBase  804U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvPostMemoryBase;
#define _PCD_GET_MODE_32_PcdFlashFvPostMemoryBase  _gPcd_FixedAtBuild_PcdFlashFvPostMemoryBase
//#define _PCD_SET_MODE_32_PcdFlashFvPostMemoryBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvPostMemoryBase 0x00000000
#define _PCD_SIZE_PcdFlashFvPostMemoryBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvPostMemoryBase _PCD_SIZE_PcdFlashFvPostMemoryBase
#define _PCD_TOKEN_PcdFlashFvPostMemorySize  805U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvPostMemorySize;
#define _PCD_GET_MODE_32_PcdFlashFvPostMemorySize  _gPcd_FixedAtBuild_PcdFlashFvPostMemorySize
//#define _PCD_SET_MODE_32_PcdFlashFvPostMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvPostMemorySize 0x00000000
#define _PCD_SIZE_PcdFlashFvPostMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvPostMemorySize _PCD_SIZE_PcdFlashFvPostMemorySize
#define _PCD_TOKEN_PcdFlashFvUefiBootBase  810U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvUefiBootBase;
#define _PCD_GET_MODE_32_PcdFlashFvUefiBootBase  _gPcd_FixedAtBuild_PcdFlashFvUefiBootBase
//#define _PCD_SET_MODE_32_PcdFlashFvUefiBootBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvUefiBootBase 0x00000000
#define _PCD_SIZE_PcdFlashFvUefiBootBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvUefiBootBase _PCD_SIZE_PcdFlashFvUefiBootBase
#define _PCD_TOKEN_PcdFlashFvUefiBootSize  811U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvUefiBootSize;
#define _PCD_GET_MODE_32_PcdFlashFvUefiBootSize  _gPcd_FixedAtBuild_PcdFlashFvUefiBootSize
//#define _PCD_SET_MODE_32_PcdFlashFvUefiBootSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvUefiBootSize 0x00000000
#define _PCD_SIZE_PcdFlashFvUefiBootSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvUefiBootSize _PCD_SIZE_PcdFlashFvUefiBootSize
#define _PCD_TOKEN_PcdFlashFvOsBootBase  802U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvOsBootBase;
#define _PCD_GET_MODE_32_PcdFlashFvOsBootBase  _gPcd_FixedAtBuild_PcdFlashFvOsBootBase
//#define _PCD_SET_MODE_32_PcdFlashFvOsBootBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvOsBootBase 0x00000000
#define _PCD_SIZE_PcdFlashFvOsBootBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvOsBootBase _PCD_SIZE_PcdFlashFvOsBootBase
#define _PCD_TOKEN_PcdFlashFvOsBootSize  803U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvOsBootSize;
#define _PCD_GET_MODE_32_PcdFlashFvOsBootSize  _gPcd_FixedAtBuild_PcdFlashFvOsBootSize
//#define _PCD_SET_MODE_32_PcdFlashFvOsBootSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvOsBootSize 0x00000000
#define _PCD_SIZE_PcdFlashFvOsBootSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvOsBootSize _PCD_SIZE_PcdFlashFvOsBootSize
#define _PCD_TOKEN_PcdFlashFvSecurityBase  808U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvSecurityBase;
#define _PCD_GET_MODE_32_PcdFlashFvSecurityBase  _gPcd_FixedAtBuild_PcdFlashFvSecurityBase
//#define _PCD_SET_MODE_32_PcdFlashFvSecurityBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvSecurityBase 0x00000000
#define _PCD_SIZE_PcdFlashFvSecurityBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvSecurityBase _PCD_SIZE_PcdFlashFvSecurityBase
#define _PCD_TOKEN_PcdFlashFvSecuritySize  809U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvSecuritySize;
#define _PCD_GET_MODE_32_PcdFlashFvSecuritySize  _gPcd_FixedAtBuild_PcdFlashFvSecuritySize
//#define _PCD_SET_MODE_32_PcdFlashFvSecuritySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvSecuritySize 0x00000000
#define _PCD_SIZE_PcdFlashFvSecuritySize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvSecuritySize _PCD_SIZE_PcdFlashFvSecuritySize
#define _PCD_TOKEN_PcdFlashFvAdvancedBase  795U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvAdvancedBase;
#define _PCD_GET_MODE_32_PcdFlashFvAdvancedBase  _gPcd_FixedAtBuild_PcdFlashFvAdvancedBase
//#define _PCD_SET_MODE_32_PcdFlashFvAdvancedBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvAdvancedBase 0x00000000
#define _PCD_SIZE_PcdFlashFvAdvancedBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvAdvancedBase _PCD_SIZE_PcdFlashFvAdvancedBase
#define _PCD_TOKEN_PcdFlashFvAdvancedSize  796U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvAdvancedSize;
#define _PCD_GET_MODE_32_PcdFlashFvAdvancedSize  _gPcd_FixedAtBuild_PcdFlashFvAdvancedSize
//#define _PCD_SET_MODE_32_PcdFlashFvAdvancedSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvAdvancedSize 0x00000000
#define _PCD_SIZE_PcdFlashFvAdvancedSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvAdvancedSize _PCD_SIZE_PcdFlashFvAdvancedSize
#define _PCD_TOKEN_PcdFlashFvMicrocodeBase  800U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvMicrocodeBase;
#define _PCD_GET_MODE_32_PcdFlashFvMicrocodeBase  _gPcd_FixedAtBuild_PcdFlashFvMicrocodeBase
//#define _PCD_SET_MODE_32_PcdFlashFvMicrocodeBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvMicrocodeBase 0xFFE60000
#define _PCD_SIZE_PcdFlashFvMicrocodeBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvMicrocodeBase _PCD_SIZE_PcdFlashFvMicrocodeBase
#define _PCD_TOKEN_PcdFlashFvMicrocodeSize  801U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvMicrocodeSize;
#define _PCD_GET_MODE_32_PcdFlashFvMicrocodeSize  _gPcd_FixedAtBuild_PcdFlashFvMicrocodeSize
//#define _PCD_SET_MODE_32_PcdFlashFvMicrocodeSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvMicrocodeSize 0x000A0000
#define _PCD_SIZE_PcdFlashFvMicrocodeSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvMicrocodeSize _PCD_SIZE_PcdFlashFvMicrocodeSize
#define _PCD_TOKEN_PcdFlashFvFirmwareBinariesBase  599U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase;
#define _PCD_GET_MODE_32_PcdFlashFvFirmwareBinariesBase  _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase
//#define _PCD_SET_MODE_32_PcdFlashFvFirmwareBinariesBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvFirmwareBinariesBase 0xfff40000
#define _PCD_SIZE_PcdFlashFvFirmwareBinariesBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFirmwareBinariesBase _PCD_SIZE_PcdFlashFvFirmwareBinariesBase
#define _PCD_TOKEN_PcdFlashFvFirmwareBinariesSize  600U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesSize;
#define _PCD_GET_MODE_32_PcdFlashFvFirmwareBinariesSize  _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesSize
//#define _PCD_SET_MODE_32_PcdFlashFvFirmwareBinariesSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvFirmwareBinariesSize 0x00000000
#define _PCD_SIZE_PcdFlashFvFirmwareBinariesSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFirmwareBinariesSize _PCD_SIZE_PcdFlashFvFirmwareBinariesSize
#define _PCD_TOKEN_PcdFlashFvOptionalBase  601U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvOptionalBase;
#define _PCD_GET_MODE_32_PcdFlashFvOptionalBase  _gPcd_FixedAtBuild_PcdFlashFvOptionalBase
//#define _PCD_SET_MODE_32_PcdFlashFvOptionalBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvOptionalBase 0x00000000
#define _PCD_SIZE_PcdFlashFvOptionalBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvOptionalBase _PCD_SIZE_PcdFlashFvOptionalBase
#define _PCD_TOKEN_PcdFlashFvOptionalSize  602U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvOptionalSize;
#define _PCD_GET_MODE_32_PcdFlashFvOptionalSize  _gPcd_FixedAtBuild_PcdFlashFvOptionalSize
//#define _PCD_SET_MODE_32_PcdFlashFvOptionalSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvOptionalSize 0x00000000
#define _PCD_SIZE_PcdFlashFvOptionalSize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvOptionalSize _PCD_SIZE_PcdFlashFvOptionalSize
#define _PCD_TOKEN_PcdResiliencyEnable  957U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdResiliencyEnable;
#define _PCD_GET_MODE_BOOL_PcdResiliencyEnable  _gPcd_FixedAtBuild_PcdResiliencyEnable
//#define _PCD_SET_MODE_BOOL_PcdResiliencyEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdResiliencyEnable 0
#define _PCD_SIZE_PcdResiliencyEnable 1
#define _PCD_GET_MODE_SIZE_PcdResiliencyEnable _PCD_SIZE_PcdResiliencyEnable
#define _PCD_TOKEN_PcdFlashFvPreMemoryBase  806U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvPreMemoryBase;
#define _PCD_GET_MODE_32_PcdFlashFvPreMemoryBase  _gPcd_FixedAtBuild_PcdFlashFvPreMemoryBase
//#define _PCD_SET_MODE_32_PcdFlashFvPreMemoryBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvPreMemoryBase 0x00000000
#define _PCD_SIZE_PcdFlashFvPreMemoryBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvPreMemoryBase _PCD_SIZE_PcdFlashFvPreMemoryBase
#define _PCD_TOKEN_PcdFlashFvPreMemorySize  807U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvPreMemorySize;
#define _PCD_GET_MODE_32_PcdFlashFvPreMemorySize  _gPcd_FixedAtBuild_PcdFlashFvPreMemorySize
//#define _PCD_SET_MODE_32_PcdFlashFvPreMemorySize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvPreMemorySize 0x00000000
#define _PCD_SIZE_PcdFlashFvPreMemorySize 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvPreMemorySize _PCD_SIZE_PcdFlashFvPreMemorySize
#define _PCD_TOKEN_PcdNetworkEnable  872U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdNetworkEnable;
#define _PCD_GET_MODE_BOOL_PcdNetworkEnable  _gPcd_FixedAtBuild_PcdNetworkEnable
//#define _PCD_SET_MODE_BOOL_PcdNetworkEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdNetworkEnable 0
#define _PCD_SIZE_PcdNetworkEnable 1
#define _PCD_GET_MODE_SIZE_PcdNetworkEnable _PCD_SIZE_PcdNetworkEnable
#define _PCD_TOKEN_PcdCapsuleEnable  852U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdCapsuleEnable;
#define _PCD_GET_MODE_BOOL_PcdCapsuleEnable  _gPcd_FixedAtBuild_PcdCapsuleEnable
//#define _PCD_SET_MODE_BOOL_PcdCapsuleEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdCapsuleEnable 0
#define _PCD_SIZE_PcdCapsuleEnable 1
#define _PCD_GET_MODE_SIZE_PcdCapsuleEnable _PCD_SIZE_PcdCapsuleEnable


#ifdef __cplusplus
}
#endif

#endif
