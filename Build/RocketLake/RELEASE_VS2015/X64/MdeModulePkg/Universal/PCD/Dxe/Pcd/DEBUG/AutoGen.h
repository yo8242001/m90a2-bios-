/**
  DO NOT EDIT
  FILE auto-generated
  Module name:
    AutoGen.h
  Abstract:       Auto-generated AutoGen.h for building module or library.
**/

#ifndef _AUTOGENH_80CF7257_87AB_47f9_A3FE_D50B76D89541
#define _AUTOGENH_80CF7257_87AB_47f9_A3FE_D50B76D89541

#ifdef __cplusplus
extern "C" {
#endif

#include <PiDxe.h>
#include <Library/PcdLib.h>

extern GUID  gEfiCallerIdGuid;
extern CHAR8 *gEfiCallerBaseName;

#define EFI_CALLER_ID_GUID \
  {0x80CF7257, 0x87AB, 0x47f9, {0xA3, 0xFE, 0xD5, 0x0B, 0x76, 0xD8, 0x95, 0x41}}

// Guids
extern EFI_GUID gPcdDataBaseHobGuid;
extern EFI_GUID gPcdDataBaseSignatureGuid;
extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;
extern EFI_GUID gEfiMdePkgTokenSpaceGuid;
extern EFI_GUID gEfiVTUTF8Guid;
extern EFI_GUID gEfiVT100Guid;
extern EFI_GUID gEfiVT100PlusGuid;
extern EFI_GUID gEfiPcAnsiGuid;
extern EFI_GUID gEfiUartDevicePathGuid;
extern EFI_GUID gEfiSasDevicePathGuid;
extern EFI_GUID gEfiVirtualDiskGuid;
extern EFI_GUID gEfiVirtualCdGuid;
extern EFI_GUID gEfiPersistentVirtualDiskGuid;
extern EFI_GUID gEfiPersistentVirtualCdGuid;
extern EFI_GUID gEfiEventReadyToBootGuid;
extern EFI_GUID gEfiEventLegacyBootGuid;
extern EFI_GUID gEfiGlobalVariableGuid;
extern EFI_GUID gEfiAcpi20TableGuid;
extern EFI_GUID gEfiAcpi10TableGuid;
extern EFI_GUID gEfiHobListGuid;
extern EFI_GUID gEfiFileInfoGuid;

// Protocols
extern EFI_GUID gPcdProtocolGuid;
extern EFI_GUID gEfiPcdProtocolGuid;
extern EFI_GUID gGetPcdInfoProtocolGuid;
extern EFI_GUID gEfiGetPcdInfoProtocolGuid;
extern EFI_GUID gEdkiiVariableLockProtocolGuid;
extern EFI_GUID gAmiDebugServiceProtocolGuid;
extern EFI_GUID gEfiDevicePathProtocolGuid;
extern EFI_GUID gEfiDebugPortProtocolGuid;
extern EFI_GUID gEfiDriverBindingProtocolGuid;
extern EFI_GUID gEfiSimpleTextOutProtocolGuid;
extern EFI_GUID gEfiGraphicsOutputProtocolGuid;
extern EFI_GUID gEfiHiiFontProtocolGuid;
extern EFI_GUID gEfiSimpleFileSystemProtocolGuid;
extern EFI_GUID gEfiUgaDrawProtocolGuid;
extern EFI_GUID gEfiComponentNameProtocolGuid;
extern EFI_GUID gEfiComponentName2ProtocolGuid;
extern EFI_GUID gEfiDriverConfigurationProtocolGuid;
extern EFI_GUID gEfiDriverConfiguration2ProtocolGuid;
extern EFI_GUID gEfiDriverDiagnosticsProtocolGuid;
extern EFI_GUID gEfiDriverDiagnostics2ProtocolGuid;
extern EFI_GUID gEfiLoadedImageProtocolGuid;
extern EFI_GUID gEfiFirmwareVolume2ProtocolGuid;
extern EFI_GUID gEfiLoadFileProtocolGuid;
extern EFI_GUID gEfiLoadFile2ProtocolGuid;

// Definition of SkuId Array
extern UINT64 _gPcd_SkuId_Array[];

// Definition of PCD Token Space GUIDs used in this module

extern EFI_GUID gEfiMdeModulePkgTokenSpaceGuid;

// Definition of PCDs used in this module

#define _PCD_TOKEN_PcdVpdBaseAddress  670U
#define _PCD_SIZE_PcdVpdBaseAddress 4
#define _PCD_GET_MODE_SIZE_PcdVpdBaseAddress  _PCD_SIZE_PcdVpdBaseAddress 
#define _PCD_VALUE_PcdVpdBaseAddress  0U
extern const  UINT32  _gPcd_FixedAtBuild_PcdVpdBaseAddress;
#define _PCD_GET_MODE_32_PcdVpdBaseAddress  _gPcd_FixedAtBuild_PcdVpdBaseAddress
//#define _PCD_SET_MODE_32_PcdVpdBaseAddress  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

#define _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdVpdBaseAddress64  196614U
#define _PCD_TOKEN_PcdVpdBaseAddress64  _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdVpdBaseAddress64
#define _PCD_GET_MODE_64_PcdVpdBaseAddress64  LibPcdGetEx64(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdVpdBaseAddress64)
#define _PCD_GET_MODE_SIZE_PcdVpdBaseAddress64 LibPcdGetExSize(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdVpdBaseAddress64)
#define _PCD_SET_MODE_64_PcdVpdBaseAddress64(Value)  LibPcdSetEx64(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdVpdBaseAddress64, (Value))
#define _PCD_SET_MODE_64_S_PcdVpdBaseAddress64(Value)  LibPcdSetEx64S(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdVpdBaseAddress64, (Value))

#define _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdSetNvStoreDefaultId  196612U
#define _PCD_TOKEN_PcdSetNvStoreDefaultId  _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdSetNvStoreDefaultId
#define _PCD_GET_MODE_16_PcdSetNvStoreDefaultId  LibPcdGetEx16(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdSetNvStoreDefaultId)
#define _PCD_GET_MODE_SIZE_PcdSetNvStoreDefaultId LibPcdGetExSize(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdSetNvStoreDefaultId)
#define _PCD_SET_MODE_16_PcdSetNvStoreDefaultId(Value)  LibPcdSetEx16(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdSetNvStoreDefaultId, (Value))
#define _PCD_SET_MODE_16_S_PcdSetNvStoreDefaultId(Value)  LibPcdSetEx16S(&gEfiMdeModulePkgTokenSpaceGuid, _PCD_TOKEN_PcdSetNvStoreDefaultId, (Value))

#define COMPAREGUID(Guid1, Guid2) (BOOLEAN)(*(CONST UINT64*)Guid1 == *(CONST UINT64*)Guid2 && *((CONST UINT64*)Guid1 + 1) == *((CONST UINT64*)Guid2 + 1))

#define __PCD_PcdVpdBaseAddress64_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gEfiMdeModulePkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdVpdBaseAddress64:0 \
  )

#define __PCD_PcdSetNvStoreDefaultId_ADDR_CMP(GuidPtr)  (\
  (GuidPtr == &gEfiMdeModulePkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdSetNvStoreDefaultId:0 \
  )

#define __PCD_PcdVpdBaseAddress64_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gEfiMdeModulePkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdVpdBaseAddress64:0 \
  )
#define _PCD_TOKEN_EX_PcdVpdBaseAddress64(GuidPtr)   __PCD_PcdVpdBaseAddress64_ADDR_CMP(GuidPtr) ? __PCD_PcdVpdBaseAddress64_ADDR_CMP(GuidPtr) : __PCD_PcdVpdBaseAddress64_VAL_CMP(GuidPtr)  

#define __PCD_PcdSetNvStoreDefaultId_VAL_CMP(GuidPtr)  (\
  (GuidPtr == NULL) ? 0:\
  COMPAREGUID (GuidPtr, &gEfiMdeModulePkgTokenSpaceGuid) ? _PCD_TOKEN_gEfiMdeModulePkgTokenSpaceGuid_PcdSetNvStoreDefaultId:0 \
  )
#define _PCD_TOKEN_EX_PcdSetNvStoreDefaultId(GuidPtr)   __PCD_PcdSetNvStoreDefaultId_ADDR_CMP(GuidPtr) ? __PCD_PcdSetNvStoreDefaultId_ADDR_CMP(GuidPtr) : __PCD_PcdSetNvStoreDefaultId_VAL_CMP(GuidPtr)  

// Definition of PCDs used in libraries is in AutoGen.c

#define PCD_PEI_SERVICE_DRIVER_VERSION         7

//
// External PCD database debug information
//
#if 0
#define PEI_GUID_TABLE_SIZE                9U
#define PEI_STRING_TABLE_SIZE              6454U
#define PEI_SKUID_TABLE_SIZE               1U
#define PEI_LOCAL_TOKEN_NUMBER_TABLE_SIZE  380
#define PEI_LOCAL_TOKEN_NUMBER             380
#define PEI_EXMAPPING_TABLE_SIZE           59U
#define PEI_EX_TOKEN_NUMBER                59U
#define PEI_SIZE_TABLE_SIZE                40U
#define PEI_GUID_TABLE_EMPTY               FALSE
#define PEI_STRING_TABLE_EMPTY             FALSE
#define PEI_SKUID_TABLE_EMPTY              TRUE
#define PEI_DATABASE_EMPTY                 FALSE
#define PEI_EXMAP_TABLE_EMPTY              FALSE

typedef struct {
  UINT64             SkuIdTable[PEI_SKUID_TABLE_SIZE];
  UINT64             PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  UINT64             PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64             PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64             PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b[1];
  UINT64             PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];
  UINT64             PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];


  UINT32             PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785[1];
  UINT32             PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436[1];
  UINT32             PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT32             PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT32             PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT32             AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT32             AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT32             AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT32             PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1];
  UINT32             PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1];
  UINT32             PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e[1];
  UINT32             PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b[1];
  UINT32             PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];



  DYNAMICEX_MAPPING  ExMapTable[PEI_EXMAPPING_TABLE_SIZE];
  UINT32             LocalTokenNumberTable[PEI_LOCAL_TOKEN_NUMBER_TABLE_SIZE];
  GUID               GuidTable[PEI_GUID_TABLE_SIZE];
  STRING_HEAD        PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1];
  STRING_HEAD        PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  STRING_HEAD        PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  STRING_HEAD        PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  STRING_HEAD        PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  STRING_HEAD        PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735[1];
  STRING_HEAD        PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  STRING_HEAD        AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  STRING_HEAD        PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  STRING_HEAD        PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  STRING_HEAD        PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];
  STRING_HEAD        PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];

  UINT8              StringTable[16]; /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009 */
  UINT8              StringTable_1[82]; /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a */
  UINT8              StringTable_2[66]; /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a */
  UINT8              StringTable_3[42]; /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a */
  UINT8              StringTable_4[42]; /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a */
  UINT8              StringTable_5[16]; /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735 */
  UINT8              StringTable_6[16]; /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
  UINT8              StringTable_7[2]; /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_8[2]; /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_9[2]; /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_10[2]; /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_11[2]; /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_12[2]; /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_13[16]; /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_14[128]; /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_15[3000]; /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a */
  UINT8              StringTable_16[3000]; /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a */
  UINT8              StringTable_17[2]; /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
  UINT8              StringTable_18[8]; /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */
  UINT8              StringTable_19[8]; /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */

  SIZE_INFO          SizeTable[PEI_SIZE_TABLE_SIZE];
  UINT16             PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16             AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];


  UINT8              AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1];
  UINT8              PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba[1];
  UINT8              PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735[1];
  UINT8              PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT8              PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT8              AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8              PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];


  BOOLEAN            PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN            AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];


  SKU_ID             SystemSkuId;
} PEI_PCD_DATABASE_INIT;

typedef struct {

  UINT64   AmiPcdPeiPciMmioTopAddress_d34d3234_38ba_428b_9acd_84e830a80785[1];
  UINT64   PcdBoardRtd3TableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock0_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock1_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock10_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock11_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock12_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock13_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock14_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock15_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock2_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock3_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock4_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock5_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock6_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock7_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock8_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPcieClock9_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdRecoveryModeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdXhciAcpiTableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdPciReservedMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdPciReservedPMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdGhcbBase_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  UINT64   PcdVpdBaseAddress64_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  UINT64   PcdCpuS3DataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];

  UINT32   PcdAmiOrgSaDebugHook_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1];
  UINT32   PcdAmiOrgSaMrcReturnFromSmc_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1];
  UINT32   AmiPcdCpHeapAddr_7abec993_53d6_464f_8371_ffafd97f3928[1];
  UINT32   PcdAmiTpm2CurrentIrqNum_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1];
  UINT32   PcdBoardGpioTableCnvd_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdBoardGpioTableTouchPanel1_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdBoardGpioTableTouchPanel2_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdBoardGpioTableTsnDevice_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdBoardUcmcGpio1_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdBoardUcmcGpio2_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdBoardUcmcGpio3_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdBoardUcmcGpio4_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdBtIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdBtRfKillGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdCnviEnGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdCommonHdaVerbTable1_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdCommonHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdCommonHdaVerbTable3_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdDisplayAudioHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdEcLowPowerExitGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdEcSmiGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdFingerPrintIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdFingerPrintSleepGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdFoxLanEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdFoxLanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdFuncPeiBoardSpecificInitPostMem_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdGpioGroupToGpeDw0_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdGpioGroupToGpeDw1_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdGpioGroupToGpeDw2_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdHdaI2sCodecIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdMrcDqByteMap_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdMrcDqMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdMrcDqsMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdMrcRcompResistor_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdMrcRcompTarget_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdMrcSpdData_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdMrcSpdData00_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdMrcSpdData01_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdMrcSpdData10_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdMrcSpdData11_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdNvsBufferPtr_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPchPCIeSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPchPCIeSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPchPCIeSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPchPCIeSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPchSataPortPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPchSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPchSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPchSsdPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPchSsdRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPcieSlot1HoldRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPcieSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPcieSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPcieSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPcieSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPcieSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPegSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPegSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPegSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPegSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPegSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPegSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPegSlot3PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPegSlot3RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPegSlot3WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPmPowerButtonGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdSaDisplayConfigTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdSmcRuntimeSciPin_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdStackBase_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdStackSize_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdTouchpadIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdTouchpanel1IrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdTouchpanel1PwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdTouchpanel1RstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdTouchpanelIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdTouchpanelPwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdTouchpanelRstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdUsb2OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdUsb2PhyTuningTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdUsb3OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdUsbCPsonOverrideN_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdUsbCPsonS0ixEntryAck_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdUsbCPsonS0ixEntryReq_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdWlanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdWwanBbrstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdWwanFullCardPowerOffGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdWwanModemBaseBandResetGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdWwanPerstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdWwanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdTpm2CurrentIrqNum_0d3fb176_9569_4d51_a3ef_7d61c64feaba[1];
  UINT32   PcdBtgCurDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436[1];
  UINT32   PcdBtgFirstDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436[1];
  UINT32   PcdBtgHeap_81ee6f8b_0e8d_4110_bba4_0ab338df5436[1];
  UINT32   PcdFspmUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e[1];
  UINT32   PcdFspsUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e[1];
  UINT32   PcdPciReservedPMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT32   PcdBoardGpioTableWwanOffEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdBoardGpioTableWwanOnEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdCpuProcTraceMemSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];

  UINT16   PcdSbPwrLossData_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1];
  UINT16   PcdBoardBomId_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdBoardGpioTableCnvdSize_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdBoardGpioTableTouchPanel1Size_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdBoardGpioTableTouchPanel2Size_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdBoardGpioTableTsnDeviceSize_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdBoardRev_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdMrcDqByteMapSize_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdMrcDqMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdMrcDqsMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdMrcSpdDataSize_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdSaDdrFreqLimit_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdSaDisplayConfigTableSize_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdSaMiscMmioSizeAdjustment_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdBoardGpioTableWwanOffEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdBoardGpioTableWwanOnEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT16   PcdSetNvStoreDefaultId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];

  UINT8    PcdAmiBiosGuard_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1];
  UINT8    PcdSbWakeType_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1];
  UINT8    AmiPcdPeiPciEnumerationLastBusNumber_d34d3234_38ba_428b_9acd_84e830a80785[1];
  UINT8    PcdBatteryPresent_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdBiosGuard_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdBleUsbPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdBoardType_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdCleanMemory_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdCpuRatio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdCpuUsb30OverCurrentPinPort0_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdCpuUsb30OverCurrentPinPort1_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdCpuUsb30OverCurrentPinPort2_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdCpuUsb30OverCurrentPinPort3_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdCpuUsb30OverCurrentPinPort4_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdCpuUsb30OverCurrentPinPort5_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdCpuUsb30PortEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdDTbtControllerNumber_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdDiscreteBtModule_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdEcEspiFlashSharingMode_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdEcHotKeyF3Support_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdEcHotKeyF4Support_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdEcHotKeyF5Support_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdEcHotKeyF6Support_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdEcHotKeyF7Support_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdEcHotKeyF8Support_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdEcMajorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdEcMinorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdHdaI2sCodecI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdITbtRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcCaVrefConfig_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable0_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable1_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable10_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable11_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable12_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable13_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable14_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable15_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable2_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable3_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable4_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable5_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable6_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable7_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable8_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdMrcSpdAddressTable9_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPcieSlot1GpioSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPcieSlot1HoldRstExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPcieSlot1PwrEnableExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPcieSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPcieSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPegSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPegSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPegSlot3RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPlatformFlavor_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPlatformGeneration_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPlatformType_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdPreferredPmProfile_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdRealBattery1Control_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdRealBattery2Control_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdSaMiscUserBd_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdSataPortsEnable0_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdTypeCPortsSupported_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbCPort1Properties_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbCPort2Properties_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbCPort3Properties_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbCPort4Properties_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCEcLess_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort1_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort1Pch_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort2_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort2Pch_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort3_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort3Pch_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort4_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort4Pch_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdWakeupType_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdWlanRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdWwanPerstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdZPoddConfig_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    AmiPcdUsbPeiKbConnectDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8    PcdFaultTolerancePublishOriFvFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436[1];
  UINT8    PcdCpuApTargetCstate_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];
  UINT8    PcdCpuProcTraceOutputScheme_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];

  BOOLEAN  PcdAcDcAutoSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdAcpiEnableAllButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdAcpiHidDriverButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdCnviEnGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdConvertableDockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdDetectPs2KbOnCmdAck_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdDockAttached_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdEcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdH8S2113SIO_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdIoExpanderPresent_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdMemoryThermalSensorGpioCPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdMemoryThermalSensorGpioDPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdMipiCamGpioEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdMipiCamSensor_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdMobileDramPresent_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdMrcDqPinsInterleaved_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdMrcDqPinsInterleavedControl_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdNCT6776FCOM_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdNCT6776FHWMON_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdNCT6776FSIO_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdOddPowerInitEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPc8374SioKbcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPchPCIeSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPchPCIeSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPchPCIeSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPchPCIeSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPchSataPortPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPchSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPchSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPchSsdPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPchSsdRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPchThermalHotEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPcieSlot1HoldRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPcieSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPcieSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPcieSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPcieWwanEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPegSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPegSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPegSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPegSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPegSlot3PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPegSlot3RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPssReadSN_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdSataLedEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdSlateModeSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdSmbusAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdSpdAddressOverride_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdSpdPresent_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdTouchpadIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdTouchpanel1IrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdTouchpanel1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdTouchpanel1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdTouchpanelIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdTouchpanelPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdTouchpanelRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdUsbTypeCSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdVirtualButtonHomeButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdVirtualButtonRotationLockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdVirtualButtonVolumeDownSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdVirtualButtonVolumeUpSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdVirtualGpioButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdVrAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdWwanBbrstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdWwanFullCardPowerOffGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdWwanResetWorkaround_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdPcieResizableBarSupport_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  BOOLEAN  PcdStatusCodeUseSerial_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  BOOLEAN  PcdForceTseMode_4eb8362f_b3cd_4f61_8444_758736b3c483[1];
  BOOLEAN  PcdDumpDefaultSiliconPolicy_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  BOOLEAN  PcdPlatformInitPreMem_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  BOOLEAN  AmiPcdUsbPeiEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbPeiInS3Support_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbPeiKeyboardSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbPeiMassSupportPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbPeiOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbPeiUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  PcdDisableVpdGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdFirmwareDebuggerInitialized_0d3fb176_9569_4d51_a3ef_7d61c64feaba[1];
  BOOLEAN  PcdSevEsIsEnabled_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];

} PEI_PCD_DATABASE_UNINIT;

typedef struct {
  //GUID                  Signature;  // PcdDataBaseGuid
  //UINT32                BuildVersion;
  //UINT32                Length;
  //SKU_ID                SystemSkuId;       // Current SkuId value.
  //UINT32                LengthForAllSkus;  // Length of all SKU PCD DB
  //UINT32                UninitDataBaseSize;// Total size for PCD those default value with 0.
  //TABLE_OFFSET          LocalTokenNumberTableOffset;
  //TABLE_OFFSET          ExMapTableOffset;
  //TABLE_OFFSET          GuidTableOffset;
  //TABLE_OFFSET          StringTableOffset;
  //TABLE_OFFSET          SizeTableOffset;
  //TABLE_OFFSET          SkuIdTableOffset;
  //TABLE_OFFSET          PcdNameTableOffset;
  //UINT16                LocalTokenCount;  // LOCAL_TOKEN_NUMBER for all
  //UINT16                ExTokenCount;     // EX_TOKEN_NUMBER for DynamicEx
  //UINT16                GuidTableCount;   // The Number of Guid in GuidTable
  //UINT8                 Pad[6];
  PEI_PCD_DATABASE_INIT    Init;
  PEI_PCD_DATABASE_UNINIT  Uninit;
} PEI_PCD_DATABASE;

#define PEI_NEX_TOKEN_NUMBER (PEI_LOCAL_TOKEN_NUMBER - PEI_EX_TOKEN_NUMBER)
#endif

#define PCD_DXE_SERVICE_DRIVER_VERSION         7

//
// External PCD database debug information
//
#if 0
#define DXE_GUID_TABLE_SIZE                8U
#define DXE_STRING_TABLE_SIZE              182U
#define DXE_SKUID_TABLE_SIZE               1U
#define DXE_LOCAL_TOKEN_NUMBER_TABLE_SIZE  164
#define DXE_LOCAL_TOKEN_NUMBER             164
#define DXE_EXMAPPING_TABLE_SIZE           90U
#define DXE_EX_TOKEN_NUMBER                90U
#define DXE_SIZE_TABLE_SIZE                16U
#define DXE_GUID_TABLE_EMPTY               FALSE
#define DXE_STRING_TABLE_EMPTY             FALSE
#define DXE_SKUID_TABLE_EMPTY              TRUE
#define DXE_DATABASE_EMPTY                 FALSE
#define DXE_EXMAP_TABLE_EMPTY              FALSE

typedef struct {
  UINT64             SkuIdTable[DXE_SKUID_TABLE_SIZE];
  UINT64             AmiPcdSizeForFloppyEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT64             AmiPcdUsbInterruptPollingPeriod_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT64             PcdHttpResponseTimeout_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1];


  UINT32             AmiPcdMaxSegmentSupported_d34d3234_38ba_428b_9acd_84e830a80785[1];
  UINT32             PcdAcpiDefaultCreatorId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  UINT32             PcdAcpiDefaultOemRevision_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  UINT32             PcdWdtReloadTimer_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT32             PcdFvNetworkBaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1];
  UINT32             PcdFvNetworkSize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1];



  DYNAMICEX_MAPPING  ExMapTable[DXE_EXMAPPING_TABLE_SIZE];
  UINT32             LocalTokenNumberTable[DXE_LOCAL_TOKEN_NUMBER_TABLE_SIZE];
  GUID               GuidTable[DXE_GUID_TABLE_SIZE];
  STRING_HEAD        AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785[1];
  STRING_HEAD        PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  STRING_HEAD        PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  STRING_HEAD        AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  STRING_HEAD        PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a[1];

  VARIABLE_HEAD      PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_Variable_Header[1];
  UINT8              StringTable[8]; /* AmiPcdPcieBaseAddressBuffer_d34d3234_38ba_428b_9acd_84e830a80785 */
  UINT8              StringTable_1[16]; /* PcdGraphicsVbtGuid_72d1fff7_a42a_4219_b995_5a67536ea42a */
  UINT8              StringTable_2[8]; /* PcdAcpiDefaultOemId_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
  UINT8              StringTable_3[20]; /* PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
  UINT8              StringTable_4[32]; /* AmiPcdControllersInitialDelayList_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_5[16]; /* AmiPcdExtHwSmiPin_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_6[16]; /* AmiPcdSpecificController_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_7[64]; /* AmiPcdUsbBadDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  UINT8              StringTable_8[2]; /* PcdBoardAcpiData_72d1fff7_a42a_4219_b995_5a67536ea42a */

  SIZE_INFO          SizeTable[DXE_SIZE_TABLE_SIZE];
  UINT16             AmiPcdFullSpeedMaxBulkDataSizePerFrame_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT16             AmiPcdHighSpeedMaxBulkDataSize_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];


  UINT8              LnvKeyboardLayoutSupported_4eb8362f_b3cd_4f61_8444_758736b3c483[1];
  UINT8              PcdAhciMaxPorts_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT8              PcdWdtTimeoutValue_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT8              AmiPcdKeyRepeatDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdKeyRepeatInitialDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdMaxCcidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdMaxHidDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdMaxHubDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdMaxMassDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdMaxSkipTableCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdMaxUnsupportedDevCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdUsbMemPageCount_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdUsbRuntimeDriverInSmm_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdUsbSendCommandToKbc_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdUsbSwSmi_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              AmiPcdUseT0T1Protocol_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8              PcdSkipHostNameValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1];


  BOOLEAN            PcdAcpiDebugFeatureActive_af2582c0_93fe_466d_b6a4_4d2377f782a7[1];
  BOOLEAN            AmiPcdFirmwareRollbackProtection_cb2c0d12_8e6a_4b12_94f4_1bc49ec460b1[1];
  BOOLEAN            PcdAmiGptPolicy_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1];
  BOOLEAN            PcdPostStatusCheck_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1];
  BOOLEAN            PcdTpmSmbiosCharacteristicSupport_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1];
  BOOLEAN            PcdTpmSmbiosConfigSoftware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1];
  BOOLEAN            PcdResetOnMemoryTypeInformationChange_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  BOOLEAN            PcdSignalSetupEnterGuidBeforeImport_6ca500fe_4b4c_4f27_ae96_84ecc11b7d94[1];
  BOOLEAN            AmiPcdCcidUseIntInsRemoval_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdEhci64bitDataStructure_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdExternalUsbControllerSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdHideHispeedSetupQuestion_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdStorageDeviceRmbCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbDcbaaMemAllocForAllXhci_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbDxeEdkiiIommuProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbHcInterruptOutSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbHostErrorsSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbHubDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbIsoctransferSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbItdMemAllocForAllEhci_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbKbdDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbMassDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbMassEmulationForNoMedia_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbMassMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbMassNativeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbMassSkipFddMediaCheck_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbMouseDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbMouseUpdateEbdaData_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbPointDevices_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdUsbResetPortPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdXhciComplianceMoedWorkrouund_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN            AmiPcdXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];

  BOOLEAN            PcdBootState_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0_VariableDefault_2;

  SKU_ID             SystemSkuId;
} DXE_PCD_DATABASE_INIT;

typedef struct {

  UINT64   PcdFuncBoardHookPlatformSetupOverride_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdGfxCrbDetectGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdSmbiosBoardInfo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdSmbiosFabBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdSmbiosMainSlotEntry_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdSmbiosPlatformInfo_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT64   PcdCpuSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdCpuSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdMeSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdMeSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdPchSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdPchSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdSaSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdSaSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdSetupConfigPatchTable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdSetupConfigPatchTableSize_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT64   PcdCpuHotPlugDataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1];
  UINT64   AmiPcdUsbDebugMessagesBitMap_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT64   PcdS3BootScriptTablePrivateDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  UINT64   PcdS3BootScriptTablePrivateSmmDataPtr_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];

  UINT32   PcdAcpiDebugAddress_af2582c0_93fe_466d_b6a4_4d2377f782a7[1];
  UINT32   PcdAmiTpm2CurrentIrqActiveLevel_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1];
  UINT32   PcdTpmSmbiosOemDefined_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1];
  UINT32   PcdHidI2cIntPad_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPlnDelayEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdPlnDelaySelectionGpio_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT32   PcdProductSerialNumber_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];

  UINT16   LnvRequirePswAtReadyToBootEnterMebx_4eb8362f_b3cd_4f61_8444_758736b3c483[1];

  UINT8    PcdDDISelection_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdDepthCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdM2SsdRootPort1Number_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdM2SsdRootPort2Number_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdM2SsdRootPort3Number_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdRGBCameraAdr_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdSpecificIoExpanderBus_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbCPort5Properties_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbCPort6Properties_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort5_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort5Pch_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort6_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    PcdUsbTypeCPort6Pch_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  UINT8    IsLnvPostDisplayInterface_4eb8362f_b3cd_4f61_8444_758736b3c483[1];
  UINT8    PcdEmmcManufacturerId_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  UINT8    AmiPcdKeyrepeatInterval_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8    AmiPcdMassStorageDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8    AmiPcdXhciEventServiceMode_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  UINT8    PcdFvNetworkPublishFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1];
  UINT8    PcdFvNetworkbePublishedFlag_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1];
  UINT8    PcdSkipHttpsCertValidation_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1];
  UINT8    PcdSkipMediaDetection_40e064b2_0ae0_48b1_a07d_f8cf1e1a2310[1];
  UINT8    PcdBtgCheckMeSvnFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436[1];

  BOOLEAN  AmiPcdPciOutOfResourcesStatus_d34d3234_38ba_428b_9acd_84e830a80785[1];
  BOOLEAN  PcdTpmSmbiosConfigFirmware_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1];
  BOOLEAN  PcdTpmSmbiosConfigOem_eb98a90a_42ee_4a36_8dcc_afa722c9cab3[1];
  BOOLEAN  PcdDimmPopulationError_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdEnableVoltageMargining_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdGfxCrbDetect_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdGpioTier2WakeEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdSmbiosBoardInfoEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdTsOnDimmTemperature_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdUsbcEcPdNegotiation_72d1fff7_a42a_4219_b995_5a67536ea42a[1];
  BOOLEAN  PcdConInConnectOnDemand_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  BOOLEAN  PcdTestKeyUsed_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1];
  BOOLEAN  PcdSkipOpalPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba[1];
  BOOLEAN  IsLnvTdsInterface_4eb8362f_b3cd_4f61_8444_758736b3c483[1];
  BOOLEAN  PcdRuntimeOverclockEnable_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1];
  BOOLEAN  AmiPcdBootProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdClearKbBufferAtReadyToBoot_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdDifferentiateMassDeviceName_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdExtraCheckDeviceReady_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdGpiDispatchByBitmap_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdHidKeyRepeatUseSetIdle_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdLegacyUsbDisableForUsbMass_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdSetupVariableRuntimeAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdShowSkipPortInformation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdSkipCardReaderConnectBeep_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdSpecificEhciOwnershipChange_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdStartUnitBeforeMsdEnumeration_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbBeepEnable_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbCcidDevice_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbDebugMessages_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbDisconnectExitBootService_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbEfiMsDirectAccess_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbGetBosDescSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbHotplugCdromSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbHotplugFddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbHotplugHddSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbIadProtocolSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbIrqSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbMassSizeEmulation_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  AmiPcdUsbRegisterPeriodicTimerInDxe_a13d1e82_21b8_4204_92bb_373afb01c6ac[1];
  BOOLEAN  PcdSkipHddPasswordPrompt_0d3fb176_9569_4d51_a3ef_7d61c64feaba[1];

} DXE_PCD_DATABASE_UNINIT;

typedef struct {
  //GUID                  Signature;  // PcdDataBaseGuid
  //UINT32                BuildVersion;
  //UINT32                Length;
  //SKU_ID                SystemSkuId;       // Current SkuId value.
  //UINT32                LengthForAllSkus;  // Length of all SKU PCD DB
  //UINT32                UninitDataBaseSize;// Total size for PCD those default value with 0.
  //TABLE_OFFSET          LocalTokenNumberTableOffset;
  //TABLE_OFFSET          ExMapTableOffset;
  //TABLE_OFFSET          GuidTableOffset;
  //TABLE_OFFSET          StringTableOffset;
  //TABLE_OFFSET          SizeTableOffset;
  //TABLE_OFFSET          SkuIdTableOffset;
  //TABLE_OFFSET          PcdNameTableOffset;
  //UINT16                LocalTokenCount;  // LOCAL_TOKEN_NUMBER for all
  //UINT16                ExTokenCount;     // EX_TOKEN_NUMBER for DynamicEx
  //UINT16                GuidTableCount;   // The Number of Guid in GuidTable
  //UINT8                 Pad[6];
  DXE_PCD_DATABASE_INIT    Init;
  DXE_PCD_DATABASE_UNINIT  Uninit;
} DXE_PCD_DATABASE;

#define DXE_NEX_TOKEN_NUMBER (DXE_LOCAL_TOKEN_NUMBER - DXE_EX_TOKEN_NUMBER)
#endif


EFI_STATUS
EFIAPI
PcdDxeInit (
  IN EFI_HANDLE        ImageHandle,
  IN EFI_SYSTEM_TABLE  *SystemTable
  );





#ifdef __cplusplus
}
#endif

#endif
