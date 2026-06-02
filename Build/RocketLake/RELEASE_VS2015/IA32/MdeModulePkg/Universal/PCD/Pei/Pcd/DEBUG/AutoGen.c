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


GLOBAL_REMOVE_IF_UNREFERENCED GUID gEfiCallerIdGuid = {0x9B3ADA4F, 0xAE56, 0x4c24, {0x8D, 0xEA, 0xF0, 0x3B, 0x75, 0x58, 0xAE, 0x50}};

GLOBAL_REMOVE_IF_UNREFERENCED CHAR8 *gEfiCallerBaseName = "PcdPeim";

// Guids
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcdDataBaseHobGuid = { 0xEA296D92, 0x0B69, 0x423C, { 0x8C, 0x28, 0x33, 0xB4, 0xE0, 0xA9, 0x12, 0x68 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcdDataBaseSignatureGuid = { 0x3c7d193c, 0x682c, 0x4c14, { 0xa6, 0x8f, 0x55, 0x2d, 0xea, 0x4f, 0x43, 0x7e }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdeModulePkgTokenSpaceGuid = { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiMdePkgTokenSpaceGuid = { 0x914AEBE7, 0x4635, 0x459b, { 0xAA, 0x1C, 0x11, 0xE2, 0x19, 0xB0, 0x3A, 0x10 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocStackGuid = { 0x4ED4BF27, 0x4092, 0x42E9, { 0x80, 0x7D, 0x52, 0x7B, 0x1D, 0x00, 0xC9, 0xBD }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocBspStoreGuid = { 0x564B33CD, 0xC92A, 0x4593, { 0x90, 0xBF, 0x24, 0x73, 0xE4, 0x3C, 0x63, 0x22 }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiHobMemoryAllocModuleGuid = { 0xF8E21975, 0x0899, 0x4F58, { 0xA4, 0xBE, 0x55, 0x25, 0xA9, 0xC6, 0xD7, 0x7A }};
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiFirmwareFileSystem2Guid = { 0x8c8ce578, 0x8a3d, 0x4f1c, { 0x99, 0x35, 0x89, 0x61, 0x85, 0xc3, 0x2d, 0xd3 }};

// PPIs
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiReadOnlyVariable2PpiGuid = { 0x2ab86ef5, 0xecb5, 0x4134, { 0xb5, 0x56, 0x38, 0x54, 0xca, 0x1f, 0xe1, 0xb4 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gPcdPpiGuid = { 0x6e81c58, 0x4ad7, 0x44bc, { 0x83, 0x90, 0xf1, 0x2, 0x65, 0xf7, 0x24, 0x80 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiPcdPpiGuid = { 0x1f34d25, 0x4de2, 0x23ad, { 0x3f, 0xf3, 0x36, 0x35, 0x3f, 0xf3, 0x23, 0xf1 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gGetPcdInfoPpiGuid = { 0x4d8b155b, 0xc059, 0x4c8f, { 0x89, 0x26,  0x6, 0xfd, 0x43, 0x31, 0xdb, 0x8a } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiGetPcdInfoPpiGuid = { 0xa60c6b59, 0xe459, 0x425d, { 0x9c, 0x69,  0xb, 0xcc, 0x9c, 0xb2, 0x7d, 0x81 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiEndOfPeiSignalPpiGuid = {0x605EA650, 0xC65C, 0x42e1, {0xBA, 0x80, 0x91, 0xA5, 0x2A, 0xB6, 0x18, 0xC6 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gAmiDebugServicePpiGuid = {0x36232936, 0xe76, 0x31c8, { 0xa1, 0x3a, 0x3a, 0xf2, 0xfc, 0x1c, 0x39, 0x32} };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiFirmwareVolumeInfoPpiGuid = { 0x49edb1c1, 0xbf21, 0x4761, { 0xbb, 0x12, 0xeb, 0x0, 0x31, 0xaa, 0xbb, 0x39 } };
GLOBAL_REMOVE_IF_UNREFERENCED EFI_GUID gEfiPeiFirmwareVolumeInfo2PpiGuid = { 0xea7ca24b, 0xded5, 0x4dad, { 0xa3, 0x89, 0xbf, 0x82, 0x7e, 0x8f, 0x9b, 0x38 } };

// Definition of SkuId Array
GLOBAL_REMOVE_IF_UNREFERENCED UINT64 _gPcd_SkuId_Array[] = {0x0,0x1,0x0,0x2,0x0,0x3,0x0};

// Definition of PCDs used in this module
GLOBAL_REMOVE_IF_UNREFERENCED const BOOLEAN _gPcd_FixedAtBuild_PcdPeiFullPcdDatabaseEnable = _PCD_VALUE_PcdPeiFullPcdDatabaseEnable;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdVpdBaseAddress = _PCD_VALUE_PcdVpdBaseAddress;
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdMaxPeiPcdCallBackNumberPerPcdEntry = _PCD_VALUE_PcdMaxPeiPcdCallBackNumberPerPcdEntry;

// Definition of PCDs used in libraries

#define _PCD_TOKEN_PcdDebugPrintErrorLevel  717U
#define _PCD_SIZE_PcdDebugPrintErrorLevel 4
#define _PCD_GET_MODE_SIZE_PcdDebugPrintErrorLevel  _PCD_SIZE_PcdDebugPrintErrorLevel 
#define _PCD_VALUE_PcdDebugPrintErrorLevel  0x80000044U
GLOBAL_REMOVE_IF_UNREFERENCED const UINT32 _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel = _PCD_VALUE_PcdDebugPrintErrorLevel;
extern const  UINT32  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel;
#define _PCD_GET_MODE_32_PcdDebugPrintErrorLevel  _gPcd_FixedAtBuild_PcdDebugPrintErrorLevel
//#define _PCD_SET_MODE_32_PcdDebugPrintErrorLevel  ASSERT(FALSE)  // It is not allowed to set value for a FIXED_AT_BUILD PCD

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
//SKUID: DEFAULT
//
// External PCD database debug information
//
#if 0
PEI_PCD_DATABASE_INIT gPEIPcdDbInit = {
  /* SkuIdTable */
  { 4, 0U, 1U, 2U, 3U,  },
  { 0x2049204D2041ULL }, /*  PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 0xFFFFFFFFFFFFFFFFULL }, /*  PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFFFFFFFFFFFFFFFFULL }, /*  PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 3758096384ULL }, /*  PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b[1] */
  { 0xffc80400ULL }, /*  PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */
  { 0xbfc00ULL }, /*  PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  { 0x1000000U }, /*  PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 0x4000U }, /*  PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436[1] */
  { 0x80000000U }, /*  PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xC0000000U }, /*  PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFFFFFFFFU }, /*  PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFC087000U }, /*  AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0xFE800000U }, /*  AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x10000U }, /*  AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0xffd40000U }, /*  PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0xc0000U }, /*  PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0xffe00070U }, /*  PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e[1] */
  { 0x10000000U }, /*  PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b[1] */
  { 64U }, /*  PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  /* VPD */

  /* ExMapTable */
  {
    { 0x00000063U, 322U, 0U },
    { 0x0000004AU, 323U, 0U },
    { 0x00000054U, 324U, 0U },
    { 0x00000053U, 325U, 0U },
    { 0x0000004FU, 326U, 0U },
    { 0x00000066U, 327U, 0U },
    { 0x0000005FU, 328U, 0U },
    { 0x00000064U, 329U, 0U },
    { 0x0000005CU, 330U, 0U },
    { 0x0000005EU, 331U, 0U },
    { 0x00000062U, 332U, 0U },
    { 0x00000065U, 333U, 0U },
    { 0x00000055U, 334U, 0U },
    { 0x00000060U, 335U, 0U },
    { 0x00000061U, 336U, 0U },
    { 0x0000004DU, 337U, 0U },
    { 0x0000005DU, 338U, 0U },
    { 0x0000005AU, 339U, 0U },
    { 0x0000005BU, 340U, 0U },
    { 0x00000051U, 341U, 0U },
    { 0x00000052U, 342U, 0U },
    { 0x0000004CU, 343U, 0U },
    { 0x00000056U, 344U, 0U },
    { 0x00000057U, 345U, 0U },
    { 0x00000058U, 346U, 0U },
    { 0x00000059U, 347U, 0U },
    { 0x00000050U, 348U, 0U },
    { 0x50000019U, 349U, 1U },
    { 0x50000017U, 350U, 1U },
    { 0x000000117U, 351U, 1U },
    { 0x000000118U, 352U, 1U },
    { 0x000000115U, 353U, 1U },
    { 0x000000116U, 354U, 1U },
    { 0x50000015U, 355U, 1U },
    { 0x000000119U, 356U, 1U },
    { 0x00000011AU, 357U, 1U },
    { 0x1000005U, 358U, 2U },
    { 0x1000006U, 359U, 2U },
    { 0x01100000U, 360U, 3U },
    { 0x00030007U, 361U, 3U },
    { 0x00030005U, 362U, 3U },
    { 0x00030004U, 363U, 3U },
    { 0x00030006U, 364U, 3U },
    { 0x00010009U, 365U, 4U },
    { 0x20000025U, 366U, 5U },
    { 0x00001001U, 367U, 6U },
    { 0x00200001U, 368U, 7U },
    { 0x00200002U, 369U, 7U },
    { 0x60008006U, 370U, 8U },
    { 0x00000007U, 371U, 8U },
    { 0x00000018U, 372U, 8U },
    { 0x00000019U, 373U, 8U },
    { 0x00000002U, 374U, 8U },
    { 0x00000005U, 375U, 8U },
    { 0x00000006U, 376U, 8U },
    { 0x60000012U, 377U, 8U },
    { 0x60000015U, 378U, 8U },
    { 0x60000010U, 379U, 8U },
    { 0x60000016U, 380U, 8U },

  },
  /* LocalTokenNumberTable */
  {
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiBiosGuard_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaDebugHook_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaMrcReturnFromSmc_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSbPwrLossData_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSbWakeType_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdCpHeapAddr_7abec993_53d6_464f_8371_ffafd97f3928) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciEnumerationLastBusNumber_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciMmioTopAddress_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqNum_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcDcAutoSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcpiEnableAllButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcpiHidDriverButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBatteryPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBiosGuard_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBleUsbPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardBomId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvdSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDevice_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDeviceSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardRev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardRtd3TableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtRfKillGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCleanMemory_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCnviEnGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCnviEnGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdConvertableDockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuRatio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30PortEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDTbtControllerNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDetectPs2KbOnCmdAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDiscreteBtModule_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDisplayAudioHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDockAttached_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcEspiFlashSharingMode_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF3Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF4Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF5Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF6Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF7Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF8Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcLowPowerExitGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcMajorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcMinorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcSmiGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFingerPrintIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFingerPrintSleepGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFoxLanEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFoxLanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFuncPeiBoardSpecificInitPostMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdH8S2113SIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdITbtRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdIoExpanderPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioCPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioDPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMipiCamGpioEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMipiCamSensor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMobileDramPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcCaVrefConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMap_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMapSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleaved_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleavedControl_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcRcompResistor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcRcompTarget_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData00_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData01_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdDataSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FCOM_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FHWMON_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FSIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNvsBufferPtr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdOddPowerInitEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPc8374SioKbcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchThermalHotEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1GpioSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieWwanEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformFlavor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformGeneration_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPmPowerButtonGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPreferredPmProfile_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPssReadSN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRealBattery1Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRealBattery2Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRecoveryModeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDdrFreqLimit_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTableSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaMiscMmioSizeAdjustment_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaMiscUserBd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSataLedEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSataPortsEnable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSlateModeSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSmbusAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSmcRuntimeSciPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSpdAddressOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSpdPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStackBase_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStackSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTypeCPortsSupported_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb2OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb2PhyTuningTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb3OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort1Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort2Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort3Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort4Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonOverrideN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryReq_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCEcLess_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonHomeButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonRotationLockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeDownSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeUpSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualGpioButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVrAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWakeupType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWlanRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWlanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanModemBaseBandResetGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanResetWorkaround_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdXhciAcpiTableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdZPoddConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieResizableBarSupport_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStatusCodeUseSerial_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTpm2CurrentIrqNum_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgCurDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgFirstDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgHeap_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFspmUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFspsUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdForceTseMode_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDumpDefaultSiliconPolicy_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformInitPreMem_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiInS3Support_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKbConnectDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKeyboardSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiMassSupportPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDisableVpdGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGhcbBase_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSetNvStoreDefaultId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVpdBaseAddress64_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFirmwareDebuggerInitialized_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFaultTolerancePublishOriFvFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuApTargetCstate_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceMemSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceOutputScheme_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuS3DataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSevEsIsEnabled_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,

  },
  /* GuidTable */
  {
    { 0xA13D1E82, 0x21B8, 0x4204, { 0x92, 0xBB, 0x37, 0x3A, 0xFB, 0x01, 0xC6, 0xAC } },
    {0x72d1fff7, 0xa42a, 0x4219, {0xb9, 0x95, 0x5a, 0x67, 0x53, 0x6e, 0xa4, 0x2a}},
    {0x1341bb5d, 0xb76b, 0x4ce2, {0xbf, 0xa1, 0x40, 0x3c, 0x5c, 0x58, 0xd7, 0x72}},
    { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }},
    { 0xd3fb176, 0x9569, 0x4d51, { 0xa3, 0xef, 0x7d, 0x61, 0xc6, 0x4f, 0xea, 0xba }},
    {0x81ee6f8b,0x0e8d,0x4110,{0xbb,0xa4,0x0a,0xb3,0x38,0xdf,0x54,0x36}},
    { 0xa34cf082, 0xf50, 0x4f0d,  { 0x89, 0x8a, 0x3d, 0x39, 0x30, 0x2b, 0xc5, 0x1e } },
    {0x977c97c1, 0x47e1, 0x4b6b, {0x96, 0x69, 0x43, 0x66, 0x99, 0xcb, 0xe4, 0x5b}},
    { 0xac05bf33, 0x995a, 0x4ed4, { 0xaa, 0xb8, 0xef, 0x7a, 0xe8, 0xf, 0x5c, 0xb0 }},

  },
  { 0U }, /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1] */
  { 16U }, /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 98U }, /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 164U }, /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 206U }, /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 248U }, /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735[1] */
  { 264U }, /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 280U }, /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 282U }, /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 284U }, /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 286U }, /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 288U }, /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 290U }, /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 292U }, /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 308U }, /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 436U }, /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 3436U }, /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 6436U }, /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 6438U }, /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */
  { 6446U }, /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


/* SkuHead */
  {
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiBiosGuard_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaDebugHook_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaMrcReturnFromSmc_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSbPwrLossData_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSbWakeType_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdCpHeapAddr_7abec993_53d6_464f_8371_ffafd97f3928) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciEnumerationLastBusNumber_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciMmioTopAddress_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqNum_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcDcAutoSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcpiEnableAllButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcpiHidDriverButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBatteryPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBiosGuard_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBleUsbPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardBomId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvdSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDevice_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDeviceSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardRev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardRtd3TableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtRfKillGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCleanMemory_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCnviEnGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCnviEnGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdConvertableDockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuRatio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30PortEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDTbtControllerNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDetectPs2KbOnCmdAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDiscreteBtModule_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDisplayAudioHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDockAttached_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcEspiFlashSharingMode_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF3Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF4Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF5Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF6Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF7Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF8Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcLowPowerExitGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcMajorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcMinorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcSmiGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFingerPrintIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFingerPrintSleepGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFoxLanEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFoxLanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFuncPeiBoardSpecificInitPostMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdH8S2113SIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdITbtRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdIoExpanderPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioCPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioDPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMipiCamGpioEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMipiCamSensor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMobileDramPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcCaVrefConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMap_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMapSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleaved_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleavedControl_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcRcompResistor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcRcompTarget_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData00_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData01_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdDataSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FCOM_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FHWMON_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FSIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNvsBufferPtr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdOddPowerInitEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPc8374SioKbcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchThermalHotEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1GpioSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieWwanEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformFlavor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformGeneration_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPmPowerButtonGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPreferredPmProfile_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPssReadSN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRealBattery1Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRealBattery2Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRecoveryModeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDdrFreqLimit_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTableSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaMiscMmioSizeAdjustment_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaMiscUserBd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSataLedEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSataPortsEnable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSlateModeSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSmbusAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSmcRuntimeSciPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSpdAddressOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSpdPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStackBase_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStackSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTypeCPortsSupported_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb2OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb2PhyTuningTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb3OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort1Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort2Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort3Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort4Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonOverrideN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryReq_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCEcLess_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonHomeButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonRotationLockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeDownSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeUpSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualGpioButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVrAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWakeupType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWlanRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWlanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanModemBaseBandResetGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanResetWorkaround_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdXhciAcpiTableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdZPoddConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieResizableBarSupport_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStatusCodeUseSerial_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTpm2CurrentIrqNum_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgCurDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgFirstDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgHeap_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFspmUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFspsUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdForceTseMode_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDumpDefaultSiliconPolicy_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformInitPreMem_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiInS3Support_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKbConnectDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKeyboardSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiMassSupportPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDisableVpdGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGhcbBase_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSetNvStoreDefaultId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVpdBaseAddress64_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFirmwareDebuggerInitialized_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFaultTolerancePublishOriFvFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuApTargetCstate_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceMemSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceOutputScheme_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuS3DataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSevEsIsEnabled_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
  
  },
 /* StringTable */
  {0x56,0x66,0x64,0x76,0xF0,0x48,0x14,0x48,0xB9,0x88,0x6B,0x74,0xB3,0xD8,0x14,0xA6}, /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009 */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x41,0x00,0x42,0x00,0x43,0x00,0x44,0x00,0x45,0x00,0x46,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x41,0x00,0x42,0x00,0x43,0x00,0x44,0x00,0x45,0x00,0x46,0x00,0x00,0x00}, /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0xE7,0x32,0xB1,0xDC,0xD2,0x27,0xFF,0x40,0x9C,0x3F,0x9F,0x28,0x0B,0x3D,0x10,0xF5}, /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735 */
  {0x88,0xfc,0xc0,0x94,0x78,0x5c,0x2f,0x45,0xb8,0x75,0x43,0xa8,0x71,0x22,0xc4,0x6e}, /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
  {0x0}, /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x1,0x0,0x14,0x0}, /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0,0x0,0x0,0x00,0x0,0x0,0x0}, /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x0}, /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */

  /* SizeTable */
  {
    0x10U, ['16U'], /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009 */
    82U, ['82U'], /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a */
    66U, ['66U'], /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a */
    42U, ['42U'], /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a */
    42U, ['42U'], /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a */
    0x10U, ['16U'], /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735 */
    0x10U, ['16U'], /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
    1U, ['1U'], /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['4U'], /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x80U, ['17U'], /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    3000U, ['3000U'], /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a */
    3000U, ['3000U'], /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a */
    1U, ['1U'], /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
    8U, ['8U'], /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */
    8U, ['8U'], /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */

  },
  { 0x29U }, /*  PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x4000U }, /*  AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */


  { 0x1U }, /*  AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1] */
  { 0x1U }, /*  PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x05U }, /*  PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x6EU }, /*  PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba[1] */
  { 1U }, /*  PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735[1] */
  { 0x01U }, /*  PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 60U }, /*  PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 5U }, /*  AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 5U }, /*  AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x2U }, /*  AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 30U }, /*  AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x0000055U }, /*  PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x00000041U }, /*  PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 2U }, /*  PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  { 1U }, /*  PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 1U }, /*  AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */


  0
};
#endif
//SKUID: SKUIDRKLU
//
// External PCD database debug information
//
#if 0
PEI_PCD_DATABASE_INIT gPEIPcdDbInit = {
  /* SkuIdTable */
  { 4, 0U, 1U, 2U, 3U,  },
  { 0x2049204D2041ULL }, /*  PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 0xFFFFFFFFFFFFFFFFULL }, /*  PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFFFFFFFFFFFFFFFFULL }, /*  PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 3758096384ULL }, /*  PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b[1] */
  { 0xffc80400ULL }, /*  PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */
  { 0xbfc00ULL }, /*  PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  { 0x1000000U }, /*  PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 0x4000U }, /*  PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436[1] */
  { 0x80000000U }, /*  PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xC0000000U }, /*  PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFFFFFFFFU }, /*  PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFC087000U }, /*  AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0xFE800000U }, /*  AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x10000U }, /*  AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0xffd40000U }, /*  PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0xc0000U }, /*  PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0xffe00070U }, /*  PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e[1] */
  { 0x10000000U }, /*  PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b[1] */
  { 64U }, /*  PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  /* VPD */

  /* ExMapTable */
  {
    { 0x00000063U, 322U, 0U },
    { 0x0000004AU, 323U, 0U },
    { 0x00000054U, 324U, 0U },
    { 0x00000053U, 325U, 0U },
    { 0x0000004FU, 326U, 0U },
    { 0x00000066U, 327U, 0U },
    { 0x0000005FU, 328U, 0U },
    { 0x00000064U, 329U, 0U },
    { 0x0000005CU, 330U, 0U },
    { 0x0000005EU, 331U, 0U },
    { 0x00000062U, 332U, 0U },
    { 0x00000065U, 333U, 0U },
    { 0x00000055U, 334U, 0U },
    { 0x00000060U, 335U, 0U },
    { 0x00000061U, 336U, 0U },
    { 0x0000004DU, 337U, 0U },
    { 0x0000005DU, 338U, 0U },
    { 0x0000005AU, 339U, 0U },
    { 0x0000005BU, 340U, 0U },
    { 0x00000051U, 341U, 0U },
    { 0x00000052U, 342U, 0U },
    { 0x0000004CU, 343U, 0U },
    { 0x00000056U, 344U, 0U },
    { 0x00000057U, 345U, 0U },
    { 0x00000058U, 346U, 0U },
    { 0x00000059U, 347U, 0U },
    { 0x00000050U, 348U, 0U },
    { 0x50000019U, 349U, 1U },
    { 0x50000017U, 350U, 1U },
    { 0x000000117U, 351U, 1U },
    { 0x000000118U, 352U, 1U },
    { 0x000000115U, 353U, 1U },
    { 0x000000116U, 354U, 1U },
    { 0x50000015U, 355U, 1U },
    { 0x000000119U, 356U, 1U },
    { 0x00000011AU, 357U, 1U },
    { 0x1000005U, 358U, 2U },
    { 0x1000006U, 359U, 2U },
    { 0x01100000U, 360U, 3U },
    { 0x00030007U, 361U, 3U },
    { 0x00030005U, 362U, 3U },
    { 0x00030004U, 363U, 3U },
    { 0x00030006U, 364U, 3U },
    { 0x00010009U, 365U, 4U },
    { 0x20000025U, 366U, 5U },
    { 0x00001001U, 367U, 6U },
    { 0x00200001U, 368U, 7U },
    { 0x00200002U, 369U, 7U },
    { 0x60008006U, 370U, 8U },
    { 0x00000007U, 371U, 8U },
    { 0x00000018U, 372U, 8U },
    { 0x00000019U, 373U, 8U },
    { 0x00000002U, 374U, 8U },
    { 0x00000005U, 375U, 8U },
    { 0x00000006U, 376U, 8U },
    { 0x60000012U, 377U, 8U },
    { 0x60000015U, 378U, 8U },
    { 0x60000010U, 379U, 8U },
    { 0x60000016U, 380U, 8U },

  },
  /* LocalTokenNumberTable */
  {
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiBiosGuard_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaDebugHook_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaMrcReturnFromSmc_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSbPwrLossData_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSbWakeType_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdCpHeapAddr_7abec993_53d6_464f_8371_ffafd97f3928) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciEnumerationLastBusNumber_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciMmioTopAddress_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqNum_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcDcAutoSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcpiEnableAllButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcpiHidDriverButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBatteryPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBiosGuard_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBleUsbPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardBomId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvdSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDevice_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDeviceSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardRev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardRtd3TableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtRfKillGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCleanMemory_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCnviEnGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCnviEnGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdConvertableDockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuRatio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30PortEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDTbtControllerNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDetectPs2KbOnCmdAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDiscreteBtModule_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDisplayAudioHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDockAttached_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcEspiFlashSharingMode_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF3Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF4Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF5Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF6Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF7Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF8Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcLowPowerExitGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcMajorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcMinorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcSmiGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFingerPrintIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFingerPrintSleepGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFoxLanEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFoxLanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFuncPeiBoardSpecificInitPostMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdH8S2113SIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdITbtRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdIoExpanderPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioCPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioDPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMipiCamGpioEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMipiCamSensor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMobileDramPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcCaVrefConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMap_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMapSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleaved_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleavedControl_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcRcompResistor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcRcompTarget_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData00_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData01_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdDataSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FCOM_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FHWMON_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FSIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNvsBufferPtr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdOddPowerInitEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPc8374SioKbcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchThermalHotEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1GpioSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieWwanEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformFlavor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformGeneration_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPmPowerButtonGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPreferredPmProfile_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPssReadSN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRealBattery1Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRealBattery2Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRecoveryModeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDdrFreqLimit_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTableSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaMiscMmioSizeAdjustment_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaMiscUserBd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSataLedEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSataPortsEnable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSlateModeSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSmbusAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSmcRuntimeSciPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSpdAddressOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSpdPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStackBase_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStackSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTypeCPortsSupported_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb2OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb2PhyTuningTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb3OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort1Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort2Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort3Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort4Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonOverrideN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryReq_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCEcLess_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonHomeButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonRotationLockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeDownSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeUpSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualGpioButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVrAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWakeupType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWlanRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWlanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanModemBaseBandResetGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanResetWorkaround_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdXhciAcpiTableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdZPoddConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieResizableBarSupport_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStatusCodeUseSerial_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTpm2CurrentIrqNum_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgCurDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgFirstDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgHeap_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFspmUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFspsUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdForceTseMode_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDumpDefaultSiliconPolicy_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformInitPreMem_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiInS3Support_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKbConnectDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKeyboardSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiMassSupportPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDisableVpdGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGhcbBase_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSetNvStoreDefaultId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVpdBaseAddress64_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFirmwareDebuggerInitialized_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFaultTolerancePublishOriFvFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuApTargetCstate_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceMemSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceOutputScheme_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuS3DataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSevEsIsEnabled_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,

  },
  /* GuidTable */
  {
    { 0xA13D1E82, 0x21B8, 0x4204, { 0x92, 0xBB, 0x37, 0x3A, 0xFB, 0x01, 0xC6, 0xAC } },
    {0x72d1fff7, 0xa42a, 0x4219, {0xb9, 0x95, 0x5a, 0x67, 0x53, 0x6e, 0xa4, 0x2a}},
    {0x1341bb5d, 0xb76b, 0x4ce2, {0xbf, 0xa1, 0x40, 0x3c, 0x5c, 0x58, 0xd7, 0x72}},
    { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }},
    { 0xd3fb176, 0x9569, 0x4d51, { 0xa3, 0xef, 0x7d, 0x61, 0xc6, 0x4f, 0xea, 0xba }},
    {0x81ee6f8b,0x0e8d,0x4110,{0xbb,0xa4,0x0a,0xb3,0x38,0xdf,0x54,0x36}},
    { 0xa34cf082, 0xf50, 0x4f0d,  { 0x89, 0x8a, 0x3d, 0x39, 0x30, 0x2b, 0xc5, 0x1e } },
    {0x977c97c1, 0x47e1, 0x4b6b, {0x96, 0x69, 0x43, 0x66, 0x99, 0xcb, 0xe4, 0x5b}},
    { 0xac05bf33, 0x995a, 0x4ed4, { 0xaa, 0xb8, 0xef, 0x7a, 0xe8, 0xf, 0x5c, 0xb0 }},

  },
  { 0U }, /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1] */
  { 16U }, /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 98U }, /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 164U }, /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 206U }, /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 248U }, /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735[1] */
  { 264U }, /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 280U }, /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 282U }, /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 284U }, /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 286U }, /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 288U }, /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 290U }, /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 292U }, /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 308U }, /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 436U }, /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 3436U }, /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 6436U }, /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 6438U }, /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */
  { 6446U }, /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


/* SkuHead */
  {
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiBiosGuard_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaDebugHook_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaMrcReturnFromSmc_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSbPwrLossData_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSbWakeType_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdCpHeapAddr_7abec993_53d6_464f_8371_ffafd97f3928) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciEnumerationLastBusNumber_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciMmioTopAddress_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqNum_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcDcAutoSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcpiEnableAllButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcpiHidDriverButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBatteryPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBiosGuard_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBleUsbPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardBomId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvdSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDevice_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDeviceSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardRev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardRtd3TableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtRfKillGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCleanMemory_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCnviEnGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCnviEnGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdConvertableDockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuRatio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30PortEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDTbtControllerNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDetectPs2KbOnCmdAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDiscreteBtModule_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDisplayAudioHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDockAttached_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcEspiFlashSharingMode_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF3Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF4Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF5Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF6Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF7Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF8Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcLowPowerExitGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcMajorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcMinorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcSmiGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFingerPrintIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFingerPrintSleepGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFoxLanEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFoxLanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFuncPeiBoardSpecificInitPostMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdH8S2113SIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdITbtRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdIoExpanderPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioCPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioDPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMipiCamGpioEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMipiCamSensor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMobileDramPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcCaVrefConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMap_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMapSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleaved_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleavedControl_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcRcompResistor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcRcompTarget_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData00_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData01_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdDataSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FCOM_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FHWMON_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FSIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNvsBufferPtr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdOddPowerInitEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPc8374SioKbcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchThermalHotEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1GpioSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieWwanEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformFlavor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformGeneration_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPmPowerButtonGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPreferredPmProfile_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPssReadSN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRealBattery1Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRealBattery2Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRecoveryModeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDdrFreqLimit_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTableSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaMiscMmioSizeAdjustment_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaMiscUserBd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSataLedEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSataPortsEnable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSlateModeSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSmbusAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSmcRuntimeSciPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSpdAddressOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSpdPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStackBase_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStackSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTypeCPortsSupported_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb2OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb2PhyTuningTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb3OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort1Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort2Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort3Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort4Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonOverrideN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryReq_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCEcLess_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonHomeButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonRotationLockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeDownSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeUpSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualGpioButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVrAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWakeupType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWlanRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWlanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanModemBaseBandResetGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanResetWorkaround_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdXhciAcpiTableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdZPoddConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieResizableBarSupport_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStatusCodeUseSerial_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTpm2CurrentIrqNum_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgCurDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgFirstDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgHeap_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFspmUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFspsUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdForceTseMode_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDumpDefaultSiliconPolicy_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformInitPreMem_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiInS3Support_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKbConnectDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKeyboardSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiMassSupportPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDisableVpdGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGhcbBase_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSetNvStoreDefaultId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVpdBaseAddress64_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFirmwareDebuggerInitialized_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFaultTolerancePublishOriFvFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuApTargetCstate_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceMemSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceOutputScheme_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuS3DataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSevEsIsEnabled_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
  
  },
 /* StringTable */
  {0x56,0x66,0x64,0x76,0xF0,0x48,0x14,0x48,0xB9,0x88,0x6B,0x74,0xB3,0xD8,0x14,0xA6}, /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009 */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x41,0x00,0x42,0x00,0x43,0x00,0x44,0x00,0x45,0x00,0x46,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x41,0x00,0x42,0x00,0x43,0x00,0x44,0x00,0x45,0x00,0x46,0x00,0x00,0x00}, /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0xE7,0x32,0xB1,0xDC,0xD2,0x27,0xFF,0x40,0x9C,0x3F,0x9F,0x28,0x0B,0x3D,0x10,0xF5}, /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735 */
  {0x88,0xfc,0xc0,0x94,0x78,0x5c,0x2f,0x45,0xb8,0x75,0x43,0xa8,0x71,0x22,0xc4,0x6e}, /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
  {0x0}, /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x1,0x0,0x14,0x0}, /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0,0x0,0x0,0x00,0x0,0x0,0x0}, /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x0}, /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */

  /* SizeTable */
  {
    0x10U, ['16U'], /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009 */
    82U, ['82U'], /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a */
    66U, ['66U'], /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a */
    42U, ['42U'], /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a */
    42U, ['42U'], /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a */
    0x10U, ['16U'], /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735 */
    0x10U, ['16U'], /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
    1U, ['1U'], /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['4U'], /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x80U, ['17U'], /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    3000U, ['3000U'], /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a */
    3000U, ['3000U'], /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a */
    1U, ['1U'], /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
    8U, ['8U'], /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */
    8U, ['8U'], /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */

  },
  { 0x29U }, /*  PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x4000U }, /*  AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */


  { 0x1U }, /*  AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1] */
  { 0x1U }, /*  PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x05U }, /*  PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x6EU }, /*  PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba[1] */
  { 1U }, /*  PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735[1] */
  { 0x01U }, /*  PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 60U }, /*  PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 5U }, /*  AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 5U }, /*  AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x2U }, /*  AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 30U }, /*  AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x0000055U }, /*  PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x00000041U }, /*  PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 2U }, /*  PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  { 1U }, /*  PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 1U }, /*  AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */


  0
};
#endif
//SKUID: SKUIDRKLS
//
// External PCD database debug information
//
#if 0
PEI_PCD_DATABASE_INIT gPEIPcdDbInit = {
  /* SkuIdTable */
  { 4, 0U, 1U, 2U, 3U,  },
  { 0x2049204D2041ULL }, /*  PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 0xFFFFFFFFFFFFFFFFULL }, /*  PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFFFFFFFFFFFFFFFFULL }, /*  PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 3758096384ULL }, /*  PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b[1] */
  { 0xffc80400ULL }, /*  PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */
  { 0xbfc00ULL }, /*  PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  { 0x1000000U }, /*  PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 0x4000U }, /*  PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436[1] */
  { 0x80000000U }, /*  PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xC0000000U }, /*  PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFFFFFFFFU }, /*  PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFC087000U }, /*  AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0xFE800000U }, /*  AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x10000U }, /*  AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0xffd40000U }, /*  PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0xc0000U }, /*  PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0xffe00070U }, /*  PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e[1] */
  { 0x10000000U }, /*  PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b[1] */
  { 64U }, /*  PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  /* VPD */

  /* ExMapTable */
  {
    { 0x00000063U, 322U, 0U },
    { 0x0000004AU, 323U, 0U },
    { 0x00000054U, 324U, 0U },
    { 0x00000053U, 325U, 0U },
    { 0x0000004FU, 326U, 0U },
    { 0x00000066U, 327U, 0U },
    { 0x0000005FU, 328U, 0U },
    { 0x00000064U, 329U, 0U },
    { 0x0000005CU, 330U, 0U },
    { 0x0000005EU, 331U, 0U },
    { 0x00000062U, 332U, 0U },
    { 0x00000065U, 333U, 0U },
    { 0x00000055U, 334U, 0U },
    { 0x00000060U, 335U, 0U },
    { 0x00000061U, 336U, 0U },
    { 0x0000004DU, 337U, 0U },
    { 0x0000005DU, 338U, 0U },
    { 0x0000005AU, 339U, 0U },
    { 0x0000005BU, 340U, 0U },
    { 0x00000051U, 341U, 0U },
    { 0x00000052U, 342U, 0U },
    { 0x0000004CU, 343U, 0U },
    { 0x00000056U, 344U, 0U },
    { 0x00000057U, 345U, 0U },
    { 0x00000058U, 346U, 0U },
    { 0x00000059U, 347U, 0U },
    { 0x00000050U, 348U, 0U },
    { 0x50000019U, 349U, 1U },
    { 0x50000017U, 350U, 1U },
    { 0x000000117U, 351U, 1U },
    { 0x000000118U, 352U, 1U },
    { 0x000000115U, 353U, 1U },
    { 0x000000116U, 354U, 1U },
    { 0x50000015U, 355U, 1U },
    { 0x000000119U, 356U, 1U },
    { 0x00000011AU, 357U, 1U },
    { 0x1000005U, 358U, 2U },
    { 0x1000006U, 359U, 2U },
    { 0x01100000U, 360U, 3U },
    { 0x00030007U, 361U, 3U },
    { 0x00030005U, 362U, 3U },
    { 0x00030004U, 363U, 3U },
    { 0x00030006U, 364U, 3U },
    { 0x00010009U, 365U, 4U },
    { 0x20000025U, 366U, 5U },
    { 0x00001001U, 367U, 6U },
    { 0x00200001U, 368U, 7U },
    { 0x00200002U, 369U, 7U },
    { 0x60008006U, 370U, 8U },
    { 0x00000007U, 371U, 8U },
    { 0x00000018U, 372U, 8U },
    { 0x00000019U, 373U, 8U },
    { 0x00000002U, 374U, 8U },
    { 0x00000005U, 375U, 8U },
    { 0x00000006U, 376U, 8U },
    { 0x60000012U, 377U, 8U },
    { 0x60000015U, 378U, 8U },
    { 0x60000010U, 379U, 8U },
    { 0x60000016U, 380U, 8U },

  },
  /* LocalTokenNumberTable */
  {
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiBiosGuard_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaDebugHook_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaMrcReturnFromSmc_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSbPwrLossData_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSbWakeType_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdCpHeapAddr_7abec993_53d6_464f_8371_ffafd97f3928) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciEnumerationLastBusNumber_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciMmioTopAddress_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqNum_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcDcAutoSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcpiEnableAllButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcpiHidDriverButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBatteryPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBiosGuard_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBleUsbPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardBomId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvdSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDevice_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDeviceSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardRev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardRtd3TableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtRfKillGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCleanMemory_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCnviEnGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCnviEnGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdConvertableDockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuRatio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30PortEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDTbtControllerNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDetectPs2KbOnCmdAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDiscreteBtModule_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDisplayAudioHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDockAttached_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcEspiFlashSharingMode_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF3Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF4Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF5Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF6Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF7Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF8Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcLowPowerExitGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcMajorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcMinorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcSmiGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFingerPrintIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFingerPrintSleepGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFoxLanEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFoxLanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFuncPeiBoardSpecificInitPostMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdH8S2113SIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdITbtRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdIoExpanderPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioCPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioDPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMipiCamGpioEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMipiCamSensor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMobileDramPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcCaVrefConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMap_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMapSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleaved_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleavedControl_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcRcompResistor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcRcompTarget_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData00_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData01_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdDataSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FCOM_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FHWMON_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FSIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNvsBufferPtr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdOddPowerInitEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPc8374SioKbcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchThermalHotEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1GpioSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieWwanEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformFlavor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformGeneration_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPmPowerButtonGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPreferredPmProfile_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPssReadSN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRealBattery1Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRealBattery2Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRecoveryModeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDdrFreqLimit_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTableSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaMiscMmioSizeAdjustment_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaMiscUserBd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSataLedEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSataPortsEnable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSlateModeSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSmbusAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSmcRuntimeSciPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSpdAddressOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSpdPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStackBase_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStackSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTypeCPortsSupported_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb2OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb2PhyTuningTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb3OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort1Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort2Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort3Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort4Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonOverrideN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryReq_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCEcLess_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonHomeButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonRotationLockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeDownSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeUpSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualGpioButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVrAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWakeupType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWlanRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWlanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanModemBaseBandResetGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanResetWorkaround_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdXhciAcpiTableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdZPoddConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieResizableBarSupport_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStatusCodeUseSerial_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTpm2CurrentIrqNum_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgCurDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgFirstDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgHeap_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFspmUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFspsUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdForceTseMode_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDumpDefaultSiliconPolicy_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformInitPreMem_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiInS3Support_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKbConnectDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKeyboardSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiMassSupportPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDisableVpdGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGhcbBase_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSetNvStoreDefaultId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVpdBaseAddress64_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFirmwareDebuggerInitialized_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFaultTolerancePublishOriFvFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuApTargetCstate_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceMemSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceOutputScheme_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuS3DataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSevEsIsEnabled_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,

  },
  /* GuidTable */
  {
    { 0xA13D1E82, 0x21B8, 0x4204, { 0x92, 0xBB, 0x37, 0x3A, 0xFB, 0x01, 0xC6, 0xAC } },
    {0x72d1fff7, 0xa42a, 0x4219, {0xb9, 0x95, 0x5a, 0x67, 0x53, 0x6e, 0xa4, 0x2a}},
    {0x1341bb5d, 0xb76b, 0x4ce2, {0xbf, 0xa1, 0x40, 0x3c, 0x5c, 0x58, 0xd7, 0x72}},
    { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }},
    { 0xd3fb176, 0x9569, 0x4d51, { 0xa3, 0xef, 0x7d, 0x61, 0xc6, 0x4f, 0xea, 0xba }},
    {0x81ee6f8b,0x0e8d,0x4110,{0xbb,0xa4,0x0a,0xb3,0x38,0xdf,0x54,0x36}},
    { 0xa34cf082, 0xf50, 0x4f0d,  { 0x89, 0x8a, 0x3d, 0x39, 0x30, 0x2b, 0xc5, 0x1e } },
    {0x977c97c1, 0x47e1, 0x4b6b, {0x96, 0x69, 0x43, 0x66, 0x99, 0xcb, 0xe4, 0x5b}},
    { 0xac05bf33, 0x995a, 0x4ed4, { 0xaa, 0xb8, 0xef, 0x7a, 0xe8, 0xf, 0x5c, 0xb0 }},

  },
  { 0U }, /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1] */
  { 16U }, /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 98U }, /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 164U }, /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 206U }, /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 248U }, /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735[1] */
  { 264U }, /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 280U }, /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 282U }, /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 284U }, /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 286U }, /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 288U }, /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 290U }, /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 292U }, /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 308U }, /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 436U }, /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 3436U }, /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 6436U }, /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 6438U }, /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */
  { 6446U }, /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


/* SkuHead */
  {
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiBiosGuard_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaDebugHook_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaMrcReturnFromSmc_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSbPwrLossData_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSbWakeType_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdCpHeapAddr_7abec993_53d6_464f_8371_ffafd97f3928) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciEnumerationLastBusNumber_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciMmioTopAddress_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqNum_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcDcAutoSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcpiEnableAllButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcpiHidDriverButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBatteryPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBiosGuard_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBleUsbPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardBomId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvdSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDevice_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDeviceSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardRev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardRtd3TableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtRfKillGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCleanMemory_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCnviEnGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCnviEnGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdConvertableDockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuRatio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30PortEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDTbtControllerNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDetectPs2KbOnCmdAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDiscreteBtModule_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDisplayAudioHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDockAttached_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcEspiFlashSharingMode_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF3Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF4Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF5Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF6Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF7Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF8Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcLowPowerExitGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcMajorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcMinorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcSmiGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFingerPrintIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFingerPrintSleepGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFoxLanEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFoxLanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFuncPeiBoardSpecificInitPostMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdH8S2113SIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdITbtRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdIoExpanderPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioCPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioDPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMipiCamGpioEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMipiCamSensor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMobileDramPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcCaVrefConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMap_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMapSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleaved_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleavedControl_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcRcompResistor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcRcompTarget_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData00_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData01_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdDataSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FCOM_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FHWMON_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FSIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNvsBufferPtr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdOddPowerInitEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPc8374SioKbcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchThermalHotEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1GpioSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieWwanEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformFlavor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformGeneration_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPmPowerButtonGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPreferredPmProfile_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPssReadSN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRealBattery1Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRealBattery2Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRecoveryModeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDdrFreqLimit_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTableSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaMiscMmioSizeAdjustment_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaMiscUserBd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSataLedEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSataPortsEnable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSlateModeSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSmbusAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSmcRuntimeSciPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSpdAddressOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSpdPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStackBase_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStackSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTypeCPortsSupported_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb2OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb2PhyTuningTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb3OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort1Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort2Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort3Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort4Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonOverrideN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryReq_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCEcLess_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonHomeButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonRotationLockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeDownSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeUpSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualGpioButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVrAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWakeupType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWlanRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWlanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanModemBaseBandResetGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanResetWorkaround_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdXhciAcpiTableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdZPoddConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieResizableBarSupport_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStatusCodeUseSerial_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTpm2CurrentIrqNum_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgCurDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgFirstDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgHeap_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFspmUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFspsUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdForceTseMode_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDumpDefaultSiliconPolicy_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformInitPreMem_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiInS3Support_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKbConnectDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKeyboardSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiMassSupportPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDisableVpdGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGhcbBase_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSetNvStoreDefaultId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVpdBaseAddress64_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFirmwareDebuggerInitialized_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFaultTolerancePublishOriFvFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuApTargetCstate_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceMemSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceOutputScheme_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuS3DataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSevEsIsEnabled_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
  
  },
 /* StringTable */
  {0x56,0x66,0x64,0x76,0xF0,0x48,0x14,0x48,0xB9,0x88,0x6B,0x74,0xB3,0xD8,0x14,0xA6}, /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009 */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x41,0x00,0x42,0x00,0x43,0x00,0x44,0x00,0x45,0x00,0x46,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x41,0x00,0x42,0x00,0x43,0x00,0x44,0x00,0x45,0x00,0x46,0x00,0x00,0x00}, /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0xE7,0x32,0xB1,0xDC,0xD2,0x27,0xFF,0x40,0x9C,0x3F,0x9F,0x28,0x0B,0x3D,0x10,0xF5}, /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735 */
  {0x88,0xfc,0xc0,0x94,0x78,0x5c,0x2f,0x45,0xb8,0x75,0x43,0xa8,0x71,0x22,0xc4,0x6e}, /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
  {0x0}, /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x1,0x0,0x14,0x0}, /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0,0x0,0x0,0x00,0x0,0x0,0x0}, /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x0}, /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */

  /* SizeTable */
  {
    0x10U, ['16U'], /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009 */
    82U, ['82U'], /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a */
    66U, ['66U'], /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a */
    42U, ['42U'], /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a */
    42U, ['42U'], /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a */
    0x10U, ['16U'], /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735 */
    0x10U, ['16U'], /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
    1U, ['1U'], /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['4U'], /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x80U, ['17U'], /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    3000U, ['3000U'], /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a */
    3000U, ['3000U'], /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a */
    1U, ['1U'], /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
    8U, ['8U'], /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */
    8U, ['8U'], /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */

  },
  { 0x29U }, /*  PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x4000U }, /*  AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */


  { 0x1U }, /*  AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1] */
  { 0x1U }, /*  PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x05U }, /*  PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x6EU }, /*  PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba[1] */
  { 1U }, /*  PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735[1] */
  { 0x01U }, /*  PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 60U }, /*  PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 5U }, /*  AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 5U }, /*  AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x2U }, /*  AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 30U }, /*  AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x0000055U }, /*  PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x00000041U }, /*  PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 2U }, /*  PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  { 1U }, /*  PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 1U }, /*  AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */


  0
};
#endif
//SKUID: SKUIDTGLU
//
// External PCD database debug information
//
#if 0
PEI_PCD_DATABASE_INIT gPEIPcdDbInit = {
  /* SkuIdTable */
  { 4, 0U, 1U, 2U, 3U,  },
  { 0x2049204D2041ULL }, /*  PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 0xFFFFFFFFFFFFFFFFULL }, /*  PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFFFFFFFFFFFFFFFFULL }, /*  PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 3758096384ULL }, /*  PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b[1] */
  { 0xffc80400ULL }, /*  PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */
  { 0xbfc00ULL }, /*  PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  { 0x1000000U }, /*  PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785[1] */
  { 0x4000U }, /*  PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436[1] */
  { 0x80000000U }, /*  PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xC0000000U }, /*  PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFFFFFFFFU }, /*  PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 0xFC087000U }, /*  AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0xFE800000U }, /*  AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x10000U }, /*  AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0xffd40000U }, /*  PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0xc0000U }, /*  PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772[1] */
  { 0xffe00070U }, /*  PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e[1] */
  { 0x10000000U }, /*  PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b[1] */
  { 64U }, /*  PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  /* VPD */

  /* ExMapTable */
  {
    { 0x00000063U, 322U, 0U },
    { 0x0000004AU, 323U, 0U },
    { 0x00000054U, 324U, 0U },
    { 0x00000053U, 325U, 0U },
    { 0x0000004FU, 326U, 0U },
    { 0x00000066U, 327U, 0U },
    { 0x0000005FU, 328U, 0U },
    { 0x00000064U, 329U, 0U },
    { 0x0000005CU, 330U, 0U },
    { 0x0000005EU, 331U, 0U },
    { 0x00000062U, 332U, 0U },
    { 0x00000065U, 333U, 0U },
    { 0x00000055U, 334U, 0U },
    { 0x00000060U, 335U, 0U },
    { 0x00000061U, 336U, 0U },
    { 0x0000004DU, 337U, 0U },
    { 0x0000005DU, 338U, 0U },
    { 0x0000005AU, 339U, 0U },
    { 0x0000005BU, 340U, 0U },
    { 0x00000051U, 341U, 0U },
    { 0x00000052U, 342U, 0U },
    { 0x0000004CU, 343U, 0U },
    { 0x00000056U, 344U, 0U },
    { 0x00000057U, 345U, 0U },
    { 0x00000058U, 346U, 0U },
    { 0x00000059U, 347U, 0U },
    { 0x00000050U, 348U, 0U },
    { 0x50000019U, 349U, 1U },
    { 0x50000017U, 350U, 1U },
    { 0x000000117U, 351U, 1U },
    { 0x000000118U, 352U, 1U },
    { 0x000000115U, 353U, 1U },
    { 0x000000116U, 354U, 1U },
    { 0x50000015U, 355U, 1U },
    { 0x000000119U, 356U, 1U },
    { 0x00000011AU, 357U, 1U },
    { 0x1000005U, 358U, 2U },
    { 0x1000006U, 359U, 2U },
    { 0x01100000U, 360U, 3U },
    { 0x00030007U, 361U, 3U },
    { 0x00030005U, 362U, 3U },
    { 0x00030004U, 363U, 3U },
    { 0x00030006U, 364U, 3U },
    { 0x00010009U, 365U, 4U },
    { 0x20000025U, 366U, 5U },
    { 0x00001001U, 367U, 6U },
    { 0x00200001U, 368U, 7U },
    { 0x00200002U, 369U, 7U },
    { 0x60008006U, 370U, 8U },
    { 0x00000007U, 371U, 8U },
    { 0x00000018U, 372U, 8U },
    { 0x00000019U, 373U, 8U },
    { 0x00000002U, 374U, 8U },
    { 0x00000005U, 375U, 8U },
    { 0x00000006U, 376U, 8U },
    { 0x60000012U, 377U, 8U },
    { 0x60000015U, 378U, 8U },
    { 0x60000010U, 379U, 8U },
    { 0x60000016U, 380U, 8U },

  },
  /* LocalTokenNumberTable */
  {
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiBiosGuard_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaDebugHook_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaMrcReturnFromSmc_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSbPwrLossData_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSbWakeType_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdCpHeapAddr_7abec993_53d6_464f_8371_ffafd97f3928) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciEnumerationLastBusNumber_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciMmioTopAddress_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqNum_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcDcAutoSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcpiEnableAllButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdAcpiHidDriverButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBatteryPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBiosGuard_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBleUsbPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardBomId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvdSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDevice_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDeviceSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardRev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardRtd3TableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtRfKillGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCleanMemory_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCnviEnGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCnviEnGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdConvertableDockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuRatio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuUsb30PortEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDTbtControllerNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDetectPs2KbOnCmdAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDiscreteBtModule_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDisplayAudioHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDockAttached_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcEspiFlashSharingMode_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF3Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF4Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF5Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF6Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF7Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF8Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcLowPowerExitGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcMajorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcMinorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdEcSmiGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFingerPrintIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFingerPrintSleepGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFoxLanEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFoxLanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFuncPeiBoardSpecificInitPostMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdH8S2113SIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdITbtRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdIoExpanderPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioCPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioDPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMipiCamGpioEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMipiCamSensor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMobileDramPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcCaVrefConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMap_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMapSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleaved_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleavedControl_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcRcompResistor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcRcompTarget_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData00_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData01_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdData11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdMrcSpdDataSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FCOM_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FHWMON_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNCT6776FSIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdNvsBufferPtr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdOddPowerInitEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPc8374SioKbcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPchThermalHotEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieClock9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1GpioSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieWwanEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPegSlot3WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformFlavor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformGeneration_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPmPowerButtonGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPreferredPmProfile_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPssReadSN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRealBattery1Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRealBattery2Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdRecoveryModeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDdrFreqLimit_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTableSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaMiscMmioSizeAdjustment_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSaMiscUserBd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSataLedEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSataPortsEnable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSlateModeSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSmbusAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSmcRuntimeSciPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSpdAddressOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSpdPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStackBase_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStackSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTypeCPortsSupported_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb2OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb2PhyTuningTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsb3OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort1Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort2Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort3Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPort4Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonOverrideN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryReq_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCEcLess_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdUsbTypeCSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonHomeButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonRotationLockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeDownSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeUpSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVirtualGpioButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVrAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWakeupType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWlanRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWlanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanModemBaseBandResetGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanResetWorkaround_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdWwanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdXhciAcpiTableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdZPoddConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPcieResizableBarSupport_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdStatusCodeUseSerial_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdTpm2CurrentIrqNum_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgCurDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgFirstDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBtgHeap_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFspmUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFspsUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdForceTseMode_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDumpDefaultSiliconPolicy_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdPlatformInitPreMem_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiInS3Support_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKbConnectDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKeyboardSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiMassSupportPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdDisableVpdGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Init.PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdGhcbBase_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSetNvStoreDefaultId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdVpdBaseAddress64_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFirmwareDebuggerInitialized_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdFaultTolerancePublishOriFvFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuApTargetCstate_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceMemSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceOutputScheme_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdCpuS3DataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64,
    offsetof(PEI_PCD_DATABASE, Uninit.PcdSevEsIsEnabled_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN,

  },
  /* GuidTable */
  {
    { 0xA13D1E82, 0x21B8, 0x4204, { 0x92, 0xBB, 0x37, 0x3A, 0xFB, 0x01, 0xC6, 0xAC } },
    {0x72d1fff7, 0xa42a, 0x4219, {0xb9, 0x95, 0x5a, 0x67, 0x53, 0x6e, 0xa4, 0x2a}},
    {0x1341bb5d, 0xb76b, 0x4ce2, {0xbf, 0xa1, 0x40, 0x3c, 0x5c, 0x58, 0xd7, 0x72}},
    { 0xA1AFF049, 0xFDEB, 0x442a, { 0xB3, 0x20, 0x13, 0xAB, 0x4C, 0xB7, 0x2B, 0xBC }},
    { 0xd3fb176, 0x9569, 0x4d51, { 0xa3, 0xef, 0x7d, 0x61, 0xc6, 0x4f, 0xea, 0xba }},
    {0x81ee6f8b,0x0e8d,0x4110,{0xbb,0xa4,0x0a,0xb3,0x38,0xdf,0x54,0x36}},
    { 0xa34cf082, 0xf50, 0x4f0d,  { 0x89, 0x8a, 0x3d, 0x39, 0x30, 0x2b, 0xc5, 0x1e } },
    {0x977c97c1, 0x47e1, 0x4b6b, {0x96, 0x69, 0x43, 0x66, 0x99, 0xcb, 0xe4, 0x5b}},
    { 0xac05bf33, 0x995a, 0x4ed4, { 0xaa, 0xb8, 0xef, 0x7a, 0xe8, 0xf, 0x5c, 0xb0 }},

  },
  { 0U }, /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1] */
  { 16U }, /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 98U }, /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 164U }, /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 206U }, /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 248U }, /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735[1] */
  { 264U }, /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 280U }, /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 282U }, /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 284U }, /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 286U }, /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 288U }, /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 290U }, /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 292U }, /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 308U }, /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 436U }, /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 3436U }, /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 6436U }, /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */
  { 6438U }, /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */
  { 6446U }, /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


/* SkuHead */
  {
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiBiosGuard_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaDebugHook_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiOrgSaMrcReturnFromSmc_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSbPwrLossData_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSbWakeType_e938c9be_cfc2_4a9d_a3cd_9653d8133009) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdCpHeapAddr_7abec993_53d6_464f_8371_ffafd97f3928) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciEnumerationLastBusNumber_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdPeiPciMmioTopAddress_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRecoveryImageSize_d34d3234_38ba_428b_9acd_84e830a80785) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAmiTpm2CurrentIrqNum_eb98a90a_42ee_4a36_8dcc_afa722c9cab3) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcDcAutoSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcpiEnableAllButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdAcpiHidDriverButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBatteryPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBiosGuard_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBleUsbPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardBomId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableCnvdSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel1Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTouchPanel2Size_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDevice_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableTsnDeviceSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardRev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardRtd3TableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardUcmcGpio4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtRfKillGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCleanMemory_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCnviEnGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCnviEnGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCommonHdaVerbTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdConvertableDockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuRatio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30OverCurrentPinPort5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuUsb30PortEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDTbtControllerNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDetectPs2KbOnCmdAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDiscreteBtModule_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDisplayAudioHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDockAttached_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcEspiFlashSharingMode_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF3Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF4Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF5Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF6Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF7Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcHotKeyF8Support_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcLowPowerExitGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcMajorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcMinorRevision_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdEcSmiGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFingerPrintIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFingerPrintSleepGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFoxLanEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFoxLanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFuncPeiBoardSpecificInitPostMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGpioGroupToGpeDw2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdH8S2113SIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaI2sCodecIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdHdaVerbTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdITbtRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdIoExpanderPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioCPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMemoryThermalSensorGpioDPmsyncEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMipiCamGpioEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMipiCamSensor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMobileDramPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcCaVrefConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMap_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqByteMapSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleaved_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqPinsInterleavedControl_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2Dram_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcDqsMapCpu2DramSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcRcompResistor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcRcompTarget_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdAddressTable9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData00_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData01_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdData11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdMrcSpdDataSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FCOM_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FHWMON_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNCT6776FSIO_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdNvsBufferPtr_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdOddPowerInitEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPc8374SioKbcPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchPCIeSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSataPortPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchSsdRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPchThermalHotEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock10_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock11_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock12_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock13_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock14_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock15_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock5_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock6_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock7_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock8_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieClock9_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1GpioSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1HoldRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableExpanderNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieSsd2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieWwanEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot1WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot2WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RootPort_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioNo_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPegSlot3WakeGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformFlavor_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformGeneration_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPmPowerButtonGpioPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPreferredPmProfile_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPssReadSN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRealBattery1Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRealBattery2Control_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdRecoveryModeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDdrFreqLimit_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaDisplayConfigTableSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaMiscMmioSizeAdjustment_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSaMiscUserBd_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSataLedEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSataPortsEnable0_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSlateModeSwitchSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSmbusAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSmcRuntimeSciPin_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSpdAddressOverride_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSpdPresent_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStackBase_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStackSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpadIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1IrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1PwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanel1RstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelIrqGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelPwrEnableGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTouchpanelRstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTypeCPortsSupported_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb2OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb2PhyTuningTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsb3OverCurrentPinTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort1Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort2Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort3Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPort4Properties_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonOverrideN_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryAck_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbCPsonS0ixEntryReq_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCEcLess_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort1Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort2Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort3Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCPort4Pch_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdUsbTypeCSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonHomeButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonRotationLockSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeDownSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualButtonVolumeUpSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVirtualGpioButtonSupport_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVrAlertEnable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWakeupType_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWlanRootPortNumber_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWlanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanBbrstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanFullCardPowerOffGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanModemBaseBandResetGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanPerstGpioPolarity_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanResetWorkaround_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdWwanWakeGpio_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdXhciAcpiTableSignature_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdZPoddConfig_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdAcpiDefaultOemTableId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPcieResizableBarSupport_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdStatusCodeUseSerial_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdTpm2CurrentIrqNum_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgCurDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgFirstDesc_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBtgHeap_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBtgHeapSize_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFspmUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFspsUpdDataAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdForceTseMode_4eb8362f_b3cd_4f61_8444_758736b3c483) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedPMemAbove4GBBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemAbove4GBLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciReservedPMemBase_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPciReservedPMemLimit_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDumpDefaultSiliconPolicy_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdPlatformInitPreMem_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiEhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiInS3Support_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKbConnectDelay_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiKeyboardSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiMassSupportPolicy_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiOhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.AmiPcdUsbPeiUhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciMmioSize_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOffEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMem_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdBoardGpioTableWwanOnEarlyPreMemSize_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdDisableVpdGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFvAfterMemorybaseAddress_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFvAfterMemorysize_1341bb5d_b76b_4ce2_bfa1_403c5c58d772) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdGhcbBase_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSetNvStoreDefaultId_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT16, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdVpdBaseAddress64_a1aff049_fdeb_442a_b320_13ab4cb72bbc) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFirmwareDebuggerInitialized_0d3fb176_9569_4d51_a3ef_7d61c64feaba) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdFaultTolerancePublishOriFvFlag_81ee6f8b_0e8d_4110_bba4_0ab338df5436) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdFspsBaseAddress_a34cf082_0f50_4f0d_898a_3d39302bc51e) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdPciExpressRegionLength_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdSiPciExpressBaseAddress_977c97c1_47e1_4b6b_9669_436699cbe45b) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuApTargetCstate_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_STRING, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMaxLogicalProcessorNumber_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Init.PcdCpuMicrocodePatchRegionSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Init.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceMemSize_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT32, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuProcTraceOutputScheme_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdCpuS3DataAddress_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT64, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
   offsetof (PEI_PCD_DATABASE, Uninit.PcdSevEsIsEnabled_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0) | PCD_TYPE_DATA | PCD_DATUM_TYPE_UINT8_BOOLEAN, /* */
           offsetof (PEI_PCD_DATABASE, Uninit.SkuHead)  /* */
  
  },
 /* StringTable */
  {0x56,0x66,0x64,0x76,0xF0,0x48,0x14,0x48,0xB9,0x88,0x6B,0x74,0xB3,0xD8,0x14,0xA6}, /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009 */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x41,0x00,0x42,0x00,0x43,0x00,0x44,0x00,0x45,0x00,0x46,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x41,0x00,0x42,0x00,0x43,0x00,0x44,0x00,0x45,0x00,0x46,0x00,0x00,0x00}, /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x30,0x00,0x31,0x00,0x32,0x00,0x33,0x00,0x34,0x00,0x35,0x00,0x36,0x00,0x37,0x00,0x38,0x00,0x39,0x00,0x00,0x00}, /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0xE7,0x32,0xB1,0xDC,0xD2,0x27,0xFF,0x40,0x9C,0x3F,0x9F,0x28,0x0B,0x3D,0x10,0xF5}, /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735 */
  {0x88,0xfc,0xc0,0x94,0x78,0x5c,0x2f,0x45,0xb8,0x75,0x43,0xa8,0x71,0x22,0xc4,0x6e}, /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
  {0x0}, /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x0}, /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x1,0x0,0x14,0x0}, /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x0,0x0,0x0,0x00,0x0,0x0,0x0}, /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a */
  {0x0}, /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */
  {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00}, /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */

  /* SizeTable */
  {
    0x10U, ['16U'], /* PcdIntelGraphicsVBiosFileGuid_e938c9be_cfc2_4a9d_a3cd_9653d8133009 */
    82U, ['82U'], /* PcdBiosVersion_72d1fff7_a42a_4219_b995_5a67536ea42a */
    66U, ['66U'], /* PcdBoardName_72d1fff7_a42a_4219_b995_5a67536ea42a */
    42U, ['42U'], /* PcdReleaseDate_72d1fff7_a42a_4219_b995_5a67536ea42a */
    42U, ['42U'], /* PcdReleaseTime_72d1fff7_a42a_4219_b995_5a67536ea42a */
    0x10U, ['16U'], /* PcdIntelGraphicsVbtFileGuid_a9f8d54e_1107_4f0a_add0_4587e7a4a735 */
    0x10U, ['16U'], /* PcdCmlVbtFileGuid_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0 */
    1U, ['1U'], /* AmiPcdUsbPeiEhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiEhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiKeyModifierValue_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiOhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiOhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    1U, ['1U'], /* AmiPcdUsbPeiUhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x10U, ['4U'], /* AmiPcdUsbPeiXhciPciDev_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    0x80U, ['17U'], /* AmiPcdUsbPeiXhciPciRegVal_a13d1e82_21b8_4204_92bb_373afb01c6ac */
    3000U, ['3000U'], /* PcdBoardGpioTable_72d1fff7_a42a_4219_b995_5a67536ea42a */
    3000U, ['3000U'], /* PcdBoardGpioTablePreMem_72d1fff7_a42a_4219_b995_5a67536ea42a */
    1U, ['1U'], /* PcdNvStoreDefaultValueBuffer_a1aff049_fdeb_442a_b320_13ab4cb72bbc */
    8U, ['8U'], /* PcdCpuFeaturesCapability_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */
    8U, ['8U'], /* PcdCpuFeaturesSetting_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0 */

  },
  { 0x29U }, /*  PcdBoardId_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x4000U }, /*  AmiPcdUsbPeiUhciIoBase_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */


  { 0x1U }, /*  AmiPcdCspNvsNtpb_e938c9be_cfc2_4a9d_a3cd_9653d8133009[1] */
  { 0x1U }, /*  PcdCpuFanPwmPortSelect_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c0PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c1PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c2PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c3PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c4PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c5PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c6PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x1U }, /*  PcdPchSerialIoI2c7PadInternalTerm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x05U }, /*  PcdPssI2cBusNumber_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x6EU }, /*  PcdPssI2cSlaveAddress_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortDev_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortFunc_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdRootPortIndex_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0xFFU }, /*  PcdCRBIdleByPass_0d3fb176_9569_4d51_a3ef_7d61c64feaba[1] */
  { 1U }, /*  PcdVTdPolicyPropertyMask_a9f8d54e_1107_4f0a_add0_4587e7a4a735[1] */
  { 0x01U }, /*  PcdPciSegmentCount_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 60U }, /*  PcdWdtTimeoutBetweenPeiDxe_69d13bf0_af91_4d96_aa9f_2184c5ce3bc0[1] */
  { 5U }, /*  AmiPcdUsbPeiDevConnectTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 5U }, /*  AmiPcdUsbPeiRecScanCode_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x2U }, /*  AmiPcdUsbPeiRecoveryReqRet_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 30U }, /*  AmiPcdUsbPeiRecoveryReqTimeout_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 0x0000055U }, /*  PcdEcFailSafeActionCpuTemp_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 0x00000041U }, /*  PcdEcFailSafeActionFanPwm_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 2U }, /*  PcdCpuApLoopMode_ac05bf33_995a_4ed4_aab8_ef7ae80f5cb0[1] */


  { 1U }, /*  PcdBoardPmcPdEnable_72d1fff7_a42a_4219_b995_5a67536ea42a[1] */
  { 1U }, /*  AmiPcdUsbPeiEdkiiIommuPpiSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiHostErrorSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiKeyboardNumlock_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  AmiPcdUsbPeiXhciSupport_a13d1e82_21b8_4204_92bb_373afb01c6ac[1] */
  { 1U }, /*  PcdAcpiS3Enable_a1aff049_fdeb_442a_b320_13ab4cb72bbc[1] */


  0
};
#endif



VOID
EFIAPI
ProcessLibraryConstructorList (
  IN       EFI_PEI_FILE_HANDLE       FileHandle,
  IN CONST EFI_PEI_SERVICES          **PeiServices
  )
{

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
  return PcdPeimInit (FileHandle, PeiServices);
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
