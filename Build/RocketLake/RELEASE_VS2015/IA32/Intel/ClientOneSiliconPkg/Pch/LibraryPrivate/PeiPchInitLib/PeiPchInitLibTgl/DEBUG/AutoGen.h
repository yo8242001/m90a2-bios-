/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_DA22DA94_8A40_4B7E_BAF0_65B20A4E3591
#define _AUTOGENH_DA22DA94_8A40_4B7E_BAF0_65B20A4E3591

#ifdef __cplusplus
extern "C" {
#endif

#include <PiPei.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;


// Guids
extern EFI_GUID gPchDeviceTableHobGuid;
extern EFI_GUID gChipsetInitHobGuid;
extern EFI_GUID gPchConfigHobGuid;
extern EFI_GUID gPchGlobalResetGuid;
extern EFI_GUID gPchInfoHobGuid;
extern EFI_GUID gSaMiscPeiPreMemConfigGuid;
extern EFI_GUID gUsb2PhyConfigGuid;
extern EFI_GUID gUsb3HsioConfigGuid;
extern EFI_GUID gUsbConfigGuid;
extern EFI_GUID gSpiConfigGuid;
extern EFI_GUID gUfsConfigGuid;
extern EFI_GUID gScsInfoHobGuid;
extern EFI_GUID gSiPkgTokenSpaceGuid;

// PPIs
extern EFI_GUID gMeBeforeDidSentPpiGuid;
extern EFI_GUID gSiPreMemPolicyPpiGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// PCD definitions
#define _PCD_TOKEN_PcdThcEnable  1006U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdThcEnable;
#define _PCD_GET_MODE_BOOL_PcdThcEnable  _gPcd_FixedAtBuild_PcdThcEnable
//#define _PCD_SET_MODE_BOOL_PcdThcEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdThcEnable 1
#define _PCD_SIZE_PcdThcEnable 1
#define _PCD_GET_MODE_SIZE_PcdThcEnable _PCD_SIZE_PcdThcEnable
#define _PCD_TOKEN_PcdAcpiBaseAddress  905U
extern const UINT16 _gPcd_FixedAtBuild_PcdAcpiBaseAddress;
#define _PCD_GET_MODE_16_PcdAcpiBaseAddress  _gPcd_FixedAtBuild_PcdAcpiBaseAddress
//#define _PCD_SET_MODE_16_PcdAcpiBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdAcpiBaseAddress 0x1800
#define _PCD_SIZE_PcdAcpiBaseAddress 2
#define _PCD_GET_MODE_SIZE_PcdAcpiBaseAddress _PCD_SIZE_PcdAcpiBaseAddress
#define _PCD_TOKEN_PcdSiliconInitTempPciBusMin  983U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMin;
#define _PCD_GET_MODE_8_PcdSiliconInitTempPciBusMin  _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMin
//#define _PCD_SET_MODE_8_PcdSiliconInitTempPciBusMin  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitTempPciBusMin 10
#define _PCD_SIZE_PcdSiliconInitTempPciBusMin 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempPciBusMin _PCD_SIZE_PcdSiliconInitTempPciBusMin
#define _PCD_TOKEN_PcdSiliconInitTempPciBusMax  982U
extern const UINT8 _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMax;
#define _PCD_GET_MODE_8_PcdSiliconInitTempPciBusMax  _gPcd_FixedAtBuild_PcdSiliconInitTempPciBusMax
//#define _PCD_SET_MODE_8_PcdSiliconInitTempPciBusMax  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitTempPciBusMax 18
#define _PCD_SIZE_PcdSiliconInitTempPciBusMax 1
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempPciBusMax _PCD_SIZE_PcdSiliconInitTempPciBusMax
#define _PCD_TOKEN_PcdSiliconInitTempMemBaseAddr  980U
extern const UINT32 _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr;
#define _PCD_GET_MODE_32_PcdSiliconInitTempMemBaseAddr  _gPcd_FixedAtBuild_PcdSiliconInitTempMemBaseAddr
//#define _PCD_SET_MODE_32_PcdSiliconInitTempMemBaseAddr  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdSiliconInitTempMemBaseAddr 0xFE600000
#define _PCD_SIZE_PcdSiliconInitTempMemBaseAddr 4
#define _PCD_GET_MODE_SIZE_PcdSiliconInitTempMemBaseAddr _PCD_SIZE_PcdSiliconInitTempMemBaseAddr
#define _PCD_TOKEN_PcdFspBinaryEnable  936U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdFspBinaryEnable;
#define _PCD_GET_MODE_BOOL_PcdFspBinaryEnable  _gPcd_FixedAtBuild_PcdFspBinaryEnable
//#define _PCD_SET_MODE_BOOL_PcdFspBinaryEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdFspBinaryEnable 0
#define _PCD_SIZE_PcdFspBinaryEnable 1
#define _PCD_GET_MODE_SIZE_PcdFspBinaryEnable _PCD_SIZE_PcdFspBinaryEnable
#define _PCD_TOKEN_PcdHybridStorageSupport  941U
extern const BOOLEAN _gPcd_FixedAtBuild_PcdHybridStorageSupport;
#define _PCD_GET_MODE_BOOL_PcdHybridStorageSupport  _gPcd_FixedAtBuild_PcdHybridStorageSupport
//#define _PCD_SET_MODE_BOOL_PcdHybridStorageSupport  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdHybridStorageSupport 1
#define _PCD_SIZE_PcdHybridStorageSupport 1
#define _PCD_GET_MODE_SIZE_PcdHybridStorageSupport _PCD_SIZE_PcdHybridStorageSupport
#define _PCD_TOKEN_PcdEmbeddedEnable  932U
extern const UINT8 _gPcd_FixedAtBuild_PcdEmbeddedEnable;
#define _PCD_GET_MODE_8_PcdEmbeddedEnable  _gPcd_FixedAtBuild_PcdEmbeddedEnable
//#define _PCD_SET_MODE_8_PcdEmbeddedEnable  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD
#define _PCD_VALUE_PcdEmbeddedEnable 0x0
#define _PCD_SIZE_PcdEmbeddedEnable 1
#define _PCD_GET_MODE_SIZE_PcdEmbeddedEnable _PCD_SIZE_PcdEmbeddedEnable


#ifdef __cplusplus
}
#endif

#endif
