/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_B1E959E3_9DCA_4D6F_938C_420C3BF5D820
#define _AUTOGENH_B1E959E3_9DCA_4D6F_938C_420C3BF5D820

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gCpuSecurityPreMemConfigGuid;
extern EFI_GUID gMePeiPreMemConfigGuid;
extern EFI_GUID gPchGeneralPreMemConfigGuid;
extern EFI_GUID gSaMiscPeiPreMemConfigGuid;
extern EFI_GUID gAmtPeiConfigGuid;
extern EFI_GUID gCpuConfigGuid;
extern EFI_GUID gMePeiConfigGuid;
extern EFI_GUID gPchGeneralConfigGuid;
extern EFI_GUID gGraphicsPeiConfigGuid;
extern EFI_GUID gTxtApStartupPeiFileGuid;
extern EFI_GUID gTxtBiosAcmPeiFileGuid;
extern EFI_GUID gStartupAcmPeiFileGuid;
extern EFI_GUID gBiosGuardHobGuid;
extern EFI_GUID gElixirSpringsPatchGuid;
extern EFI_GUID gSetupVariableGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;
extern EFI_GUID gBoardModuleTokenSpaceGuid;
extern EFI_GUID gIntelFsp2WrapperTokenSpaceGuid;
extern EFI_GUID gPlatformModuleTokenSpaceGuid;

// PPIs
extern EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid;
extern EFI_GUID gPeiDTbtPolicyPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdBiosSize  915U
extern const UINT32 _gPcd_FixedAtBuild_PcdBiosSize;
#define _PCD_GET_MODE_32_PcdBiosSize  _gPcd_FixedAtBuild_PcdBiosSize
//#define _PCD_SET_MODE_32_PcdBiosSize  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdBiosSize 0x1000000
#define _PCD_SIZE_PcdBiosSize 4
#define _PCD_GET_MODE_SIZE_PcdBiosSize _PCD_SIZE_PcdBiosSize
#define _PCD_TOKEN_PcdFlashFvFirmwareBinariesBase  599U
extern const UINT32 _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase;
#define _PCD_GET_MODE_32_PcdFlashFvFirmwareBinariesBase  _gPcd_FixedAtBuild_PcdFlashFvFirmwareBinariesBase
//#define _PCD_SET_MODE_32_PcdFlashFvFirmwareBinariesBase  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFlashFvFirmwareBinariesBase 0xfff40000
#define _PCD_SIZE_PcdFlashFvFirmwareBinariesBase 4
#define _PCD_GET_MODE_SIZE_PcdFlashFvFirmwareBinariesBase _PCD_SIZE_PcdFlashFvFirmwareBinariesBase
#define _PCD_TOKEN_PcdElixirSpringsPatchBinEnable  598U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdElixirSpringsPatchBinEnable;
#define _PCD_GET_MODE_BOOL_PcdElixirSpringsPatchBinEnable  _gPcd_FixedAtBuild_PcdElixirSpringsPatchBinEnable
//#define _PCD_SET_MODE_BOOL_PcdElixirSpringsPatchBinEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdElixirSpringsPatchBinEnable 0
#define _PCD_SIZE_PcdElixirSpringsPatchBinEnable 1
#define _PCD_GET_MODE_SIZE_PcdElixirSpringsPatchBinEnable _PCD_SIZE_PcdElixirSpringsPatchBinEnable
#define _PCD_TOKEN_PcdAcpiBaseAddress  905U
extern const UINT16 _gPcd_FixedAtBuild_PcdAcpiBaseAddress;
#define _PCD_GET_MODE_16_PcdAcpiBaseAddress  _gPcd_FixedAtBuild_PcdAcpiBaseAddress
//#define _PCD_SET_MODE_16_PcdAcpiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdAcpiBaseAddress 0x1800
#define _PCD_SIZE_PcdAcpiBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdAcpiBaseAddress _PCD_SIZE_PcdAcpiBaseAddress
#define _PCD_TOKEN_PcdTxtEnable  1012U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdTxtEnable;
#define _PCD_GET_MODE_BOOL_PcdTxtEnable  _gPcd_FixedAtBuild_PcdTxtEnable
//#define _PCD_SET_MODE_BOOL_PcdTxtEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdTxtEnable 1
#define _PCD_SIZE_PcdTxtEnable 1
#define _PCD_GET_MODE_SIZE_PcdTxtEnable _PCD_SIZE_PcdTxtEnable
#define _PCD_TOKEN_PcdFspModeSelection  783U
extern const UINT8 _gPcd_FixedAtBuild_PcdFspModeSelection;
#define _PCD_GET_MODE_8_PcdFspModeSelection  _gPcd_FixedAtBuild_PcdFspModeSelection
//#define _PCD_SET_MODE_8_PcdFspModeSelection  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspModeSelection 0
#define _PCD_SIZE_PcdFspModeSelection 1
#define _PCD_GET_MODE_SIZE_PcdFspModeSelection _PCD_SIZE_PcdFspModeSelection
#define _PCD_TOKEN_PcdFspWrapperEnable  937U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdFspWrapperEnable;
#define _PCD_GET_MODE_BOOL_PcdFspWrapperEnable  _gPcd_FixedAtBuild_PcdFspWrapperEnable
//#define _PCD_SET_MODE_BOOL_PcdFspWrapperEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspWrapperEnable 1
#define _PCD_SIZE_PcdFspWrapperEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspWrapperEnable _PCD_SIZE_PcdFspWrapperEnable
#define _PCD_TOKEN_PcdSmbusBaseAddress  993U
extern const UINT16 _gPcd_FixedAtBuild_PcdSmbusBaseAddress;
#define _PCD_GET_MODE_16_PcdSmbusBaseAddress  _gPcd_FixedAtBuild_PcdSmbusBaseAddress
//#define _PCD_SET_MODE_16_PcdSmbusBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSmbusBaseAddress 0xEFA0
#define _PCD_SIZE_PcdSmbusBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdSmbusBaseAddress _PCD_SIZE_PcdSmbusBaseAddress
#define _PCD_TOKEN_PcdDmiBaseAddress  858U
extern const UINT64 _gPcd_FixedAtBuild_PcdDmiBaseAddress;
#define _PCD_GET_MODE_64_PcdDmiBaseAddress  _gPcd_FixedAtBuild_PcdDmiBaseAddress
//#define _PCD_SET_MODE_64_PcdDmiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdDmiBaseAddress 0xFEDA0000
#define _PCD_SIZE_PcdDmiBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdDmiBaseAddress _PCD_SIZE_PcdDmiBaseAddress
#define _PCD_TOKEN_PcdEpBaseAddress  862U
extern const UINT64 _gPcd_FixedAtBuild_PcdEpBaseAddress;
#define _PCD_GET_MODE_64_PcdEpBaseAddress  _gPcd_FixedAtBuild_PcdEpBaseAddress
//#define _PCD_SET_MODE_64_PcdEpBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEpBaseAddress 0xFEDA1000
#define _PCD_SIZE_PcdEpBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdEpBaseAddress _PCD_SIZE_PcdEpBaseAddress
#define _PCD_TOKEN_PcdEdramBaseAddress  861U
extern const UINT64 _gPcd_FixedAtBuild_PcdEdramBaseAddress;
#define _PCD_GET_MODE_64_PcdEdramBaseAddress  _gPcd_FixedAtBuild_PcdEdramBaseAddress
//#define _PCD_SET_MODE_64_PcdEdramBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEdramBaseAddress 0xFED80000
#define _PCD_SIZE_PcdEdramBaseAddress 8
#define _PCD_GET_MODE_SIZE_PcdEdramBaseAddress _PCD_SIZE_PcdEdramBaseAddress
#define _PCD_TOKEN_PcdBoardId  29U
#define _PCD_GET_MODE_16_PcdBoardId  LibPcdGet16(_PCD_TOKEN_PcdBoardId)
#define _PCD_GET_MODE_SIZE_PcdBoardId  LibPcdGetSize(_PCD_TOKEN_PcdBoardId)
#define _PCD_SET_MODE_16_PcdBoardId(Value)  LibPcdSet16(_PCD_TOKEN_PcdBoardId, (Value))
#define _PCD_SET_MODE_16_S_PcdBoardId(Value)  LibPcdSet16S(_PCD_TOKEN_PcdBoardId, (Value))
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


#ifdef __cplusplus
}
#endif

#endif
