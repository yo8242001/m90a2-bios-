/** @file
  This file contains the Cpu Information for specific generation.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2019 - 2020 Intel Corporation.

  The source code contained or described herein and all documents related to the
  source code ("Material") are owned by Intel Corporation or its suppliers or
  licensors. Title to the Material remains with Intel Corporation or its suppliers
  and licensors. The Material may contain trade secrets and proprietary and
  confidential information of Intel Corporation and its suppliers and licensors,
  and is protected by worldwide copyright and trade secret laws and treaty
  provisions. No part of the Material may be used, copied, reproduced, modified,
  published, uploaded, posted, transmitted, distributed, or disclosed in any way
  without Intel's prior express written permission.

  No license under any patent, copyright, trade secret or other intellectual
  property right is granted to or conferred upon you by disclosure or delivery
  of the Materials, either expressly, by implication, inducement, estoppel or
  otherwise. Any license under such intellectual property rights must be
  express and approved by Intel in writing.

  Unless otherwise agreed by Intel in writing, you may not remove or alter
  this notice or any other notice embedded in Materials by Intel or
  Intel's suppliers or licensors in any way.

  This file contains an 'Intel Peripheral Driver' and is uniquely identified as
  "Intel Reference Module" and is licensed for Intel CPUs and chipsets under
  the terms of your license agreement with Intel or your vendor. This file may
  be modified by the user, subject to additional terms of the license agreement.

@par Specification
**/
#include <CpuGenInfoFruLib.h>
#include <Library/DebugLib.h>
#include <Library/CpuInfoFruLib.h>
#include <Library/CpuPlatformLib.h>
#include <Library/PmcPrivateLib.h>
#include <Library/CpuCommonLib.h>
#include <Register/ArchitecturalMsr.h>
#include <Register/ArchMsr.h>
#include <Register/RklMsr.h>
#include <Library/MemoryAllocationLib.h>
#include <Register/CommonMsr.h>
#include <Register/SaRegsHostBridge.h>
#include <ConfigBlock.h>
#include <ConfigBlock/CpuConfigLibPreMemConfig.h>
#include <Library/CpuMailboxLib.h>
#include <IndustryStandard/SmBios.h>
#include <Library/BaseLib.h>
#include <Register/Cpuid.h>
#include <CpuRegs.h>

#define CTDP_NOMINAL_LEVEL 0x00

STATIC CONST CHAR8 mCpuFamilyStringRkl[] = "RocketLake";
STATIC CONST CHAR8 mCpuFamilyStringCml[] = "CometLake";

typedef struct {
  UINT32  CPUID;
  CHAR8   String[16];
} CPU_REV;

GLOBAL_REMOVE_IF_UNREFERENCED CONST CPU_REV  mProcessorRevisionTable[] = {
  {EnumCpuRklUltUlx    + EnumRklA0,    "A0"},
  {EnumCpuRklDtHalo    + EnumRklP0,    "A0"},
  {EnumCpuRklDtHalo    + EnumRklQ0,    "B0"},
  {EnumCpuCmlDtHalo    + EnumCmlG0,    "G0"},
  {EnumCpuCmlDtHalo    + EnumCmlP0,    "P0"},
  {EnumCpuCmlDtHalo    + EnumCmlG1,    "G1"},
  {EnumCpuCmlDtHalo    + EnumCmlP1,    "P1"},
  {EnumCpuCmlDtHalo    + EnumCmlQ0,    "Q0"}
};

///
/// PowerLimits Override table for all SKUs. Non-cTDP parts would have '0' data for TDP level information.
///
GLOBAL_REMOVE_IF_UNREFERENCED PPM_OVERRIDE_TABLE mPowerLimitsOverrideTable[] = {
///
/// CpuIdentifier                      TDP      MSR PL1   MSR PL2   TdpUp   TdpUp    TdpNominal   TdpNominal  TdpDown   TdpDown    MSR
///                                              PL1      PL2       PL1     PL2      PL1          PL2         PL1       PL2        PL4
  {EnumCmlS35Watt22CpuId,              3500,    3500,     4200,     0,      4200,    0,           4200,       0,        4200,      6000}, ///  35W CML-S 2+2
  {EnumCmlS58Watt22CpuId,              5800,    5800,     4700,     0,      4700,    0,           4700,       0,        4700,      6700}, ///  58W CML-S 2+2
  {EnumCmlS35Watt42CpuId,              3500,    3500,     5500,     0,      5500,    0,           5500,       0,        5500,      7500}, ///  35W CML-S 4+2
  {EnumCmlS65Watt42CpuId,              6500,    6500,     9000,     0,      9000,    0,           9000,       0,        9000,     12500}, ///  65W CML-S 4+2
  {EnumCmlS35Watt62CpuId,              3500,    3500,     9200,     0,      9200,    0,           9200,       0,        9200,     12000}, ///  35W CML-S 6+2
  {EnumCmlS65Watt62CpuId,              6500,    6500,    13400,     0,     13400,    0,          13400,       0,       13400,     15300}, ///  65W CML-S 6+2
  {EnumCmlS80Watt62CpuId,              8000,    8000,    13400,     0,     13400,    0,          13400,       0,       13400,     15300}, ///  80W CML-S Xeon 6+2
  {EnumCmlS125Watt62CpuId,            12500,   12500,    18200,     0,     18200,    0,          18200,       0,       18200,     19800}, ///  125W CML-S 6+2
  {EnumCmlS35Watt82CpuId,              3500,    6300,    12300,     0,     12300,    0,          12300,       0,       12300,     14500}, ///  35W CML-S 8+2
  {EnumCmlS65Watt82CpuId,              6500,    6500,    22400,     0,     22400,    0,          22400,       0,       22400,     27400}, ///  65W CML-S 8+2
  {EnumCmlS80Watt82CpuId,              8000,    8000,    22400,     0,     22400,    0,          22400,       0,       22400,     27400}, ///  80W CML-S Xeon 8+2
  {EnumCmlS125Watt82CpuId,            12500,   12500,    22900,     0,     22900,    0,          22900,       0,       22900,     31100}, ///  125W CML-S 8+2
  {EnumCmlS35Watt102CpuId,             3500,    3500,    12300,     0,     12300,    0,          12300,       0,       12300,     14500}, ///  35W CML-S 10+2
  {EnumCmlS65Watt102CpuId,             6500,    6500,    22400,     0,     22400,    0,          22400,       0,       22400,     27400}, ///  65W CML-S 10+2
  {EnumCmlS80Watt102CpuId,             8000,    8000,    22400,     0,     22400,    0,          22400,       0,       22400,     27400}, ///  80W CML-S Xeon 10+2
  {EnumCmlS125Watt102CpuId,           12500,   12500,    22900,     0,     22900,    0,          22900,       0,       22900,     31100}, ///  125W CML-S 10+2
  {EnumRklU15Watt61CpuId,              1500,    1500,     6400,     0,      6400,    0,           6400,       0,        6400,      9000}, ///  15W RKL-U 6+1
  {EnumRklS35Watt81CpuId,              3500,    3500,    11500,     0,     11500,    0,          11500,       0,       11500,     15000}, ///  35W RKL-S 8+1
  {EnumRklS65Watt81CpuId,              6500,    6500,    22400,     0,     22400,    0,          22400,       0,       22400,     28500}, ///  65W RKL-S 8+1
  {EnumRklS80Watt81CpuId,              8000,    8000,    22400,     0,     22400,    0,          22400,       0,       22400,     28500}, ///  80W RKL-S 8+1
  {EnumRklS125Watt81CpuId,            12500,   12500,    25000,     0,     25000,    0,          25000,       0,       25000,     31000}, /// 125W RKL-S 8+1
  {EnumRklS35Watt61CpuId,              3500,    3500,     8400,     0,      8400,    0,           8400,       0,        8400,     11100}, ///  35W RKL-S 6+1
  {EnumRklS65Watt61CpuId,              6500,    6500,    15400,     0,     15400,    0,          15400,       0,       15400,     21000}, ///  65W RKL-S 6+1
  {EnumRklS80Watt61CpuId,              8000,    8000,    15400,     0,     15400,    0,          15400,       0,       15400,     21000}, ///  80W RKL-S 6+1
  {EnumRklS125Watt61CpuId,            12500,   12500,    25100,     0,     25100,    0,          25100,       0,       25100,     31400}  /// 125W RKL-S 6+1
};

/**
  Return CPU Sku

  @param[in]  UINT32             CpuFamilyModel
  @param[in]  UINT16             CpuDid

  @retval     UINT8              CPU Sku
**/
UINT8
GetCpuSkuInfo (
  IN UINT32 CpuFamilyModel,
  IN UINT16 CpuDid
  )
{
  UINT8              CpuType;
  BOOLEAN            SkuFound;

  SkuFound  = TRUE;
  CpuType   = EnumCpuUnknown;

  switch (CpuFamilyModel) {
    case CPUID_FULL_FAMILY_MODEL_ROCKETLAKE_ULT_ULX:
      switch (CpuDid) {
        case V_SA_DEVICE_ID_MB_ULT_1:    // ULT
        case V_SA_DEVICE_ID_MB_ULT_2:    // ULT
          CpuType = EnumCpuUlt;
          break;
        default:
          SkuFound = FALSE;
          break;
      }
      break;

    case CPUID_FULL_FAMILY_MODEL_ROCKETLAKE_DT_HALO:
      switch (CpuDid) {
        case V_SA_DEVICE_ID_DT_1:        // DT
        case V_SA_DEVICE_ID_DT_2:        // DT
        case V_SA_DEVICE_ID_DT_3:        // DT
        case V_SA_DEVICE_ID_DT_4:        // DT
          CpuType = EnumCpuTrad;
          break;
        case V_SA_DEVICE_ID_HALO_1:      // Halo
          CpuType = EnumCpuHalo;
          break;
        default:
          SkuFound = FALSE;
          break;
      }
      break;

    case CPUID_FULL_FAMILY_MODEL_COMETLAKE_DT_HALO:
      switch (CpuDid) {
        case V_SA_DEVICE_ID_CML_DT_1:  // CML DT
        case V_SA_DEVICE_ID_CML_DT_2:  // CML DT
        case V_SA_DEVICE_ID_CML_DT_3:  // CML DT
        case V_SA_DEVICE_ID_CML_DT_4:  // CML DT
        case V_SA_DEVICE_ID_CML_DT_5:  // CML DT
        case V_SA_DEVICE_ID_CML_DT_6:  // CML DT
          CpuType = EnumCpuTrad;
          break;

        default:
          SkuFound = FALSE;
          break;
      }
      break;
  }

  if (!SkuFound) {
    DEBUG ((DEBUG_ERROR, "Unsupported CPU SKU, Device ID: 0x%02X, CPUID: 0x%08X!\n", CpuDid, CpuFamilyModel));
    ASSERT (FALSE);
  }

  return CpuType;
}

/**
  Get processor generation

  @param[in]  CPU_FAMILY         CpuFamilyModel

  @retval     CPU_GENERATION     Returns the executing thread's processor generation.
**/
CPU_GENERATION
GetCpuSkuGeneration (
  CPU_FAMILY         CpuFamilyModel
  )
{
  CPU_GENERATION     CpuGeneration;

  switch (CpuFamilyModel) {
    case EnumCpuRklUltUlx:
    case EnumCpuRklDtHalo:
      CpuGeneration = EnumRklCpu;
      break;

    case EnumCpuCmlDtHalo:
      CpuGeneration = EnumCmlCpu;
      break;

    default:
      CpuGeneration = EnumCpuUnknownGeneration;
      ASSERT (FALSE);
      break;
  }

  return CpuGeneration;
}

/**
  This function returns the supported cores count info.

  @param[out] *NumberOfSupportedCores              - variable that will store Maximum supported cores.
  @param[out] *NumberOfSupportedAtomCores          - variable that will store Maximum supported Atom cores.

  @retval     EFI_SUCCESS     Get the supported core count info successfully.
  @retval     EFI_UNSUPPORTED Doesn't support to get the supported core count info.
**/
EFI_STATUS
GetCpuSupportedCoreCountInfo (
  OUT UINT8                     *NumberOfSupportedCores,            OPTIONAL
  OUT UINT8                     *NumberOfSupportedAtomCores         OPTIONAL
  )
{
  if (NumberOfSupportedCores != NULL) {
    *NumberOfSupportedCores = GetCpuNumberofCores ();
  }

  if (NumberOfSupportedAtomCores != NULL) {
    *NumberOfSupportedAtomCores = 0;
  }

  return EFI_SUCCESS;
}

/**
  This function checks for HWP advanced features like EnableFastMsrHwpReq, EnableHwpAutoEppGrouping, EnableHwpAutoPerCorePstate, EnablePerCorePState.

  @retval TRUE  - Enable Per Core P State OS control mode.
  @retval FALSE - Disable Per Core P State OS control mode.
**/
BOOLEAN
IsHwpAdvancedFeatureSupport (
  VOID
  )
{
  if (IsCmlCpu ()) {
    return FALSE;
  } else {
    return TRUE;
  }
}

/**
  Returns Generation string of the respective CPU

  @param[in]   CpuFamilyId

  @retval      Character pointer of Generation string
**/
CONST CHAR8*
GetFruGenerationString (
  IN   UINT32   CpuFamilyId
  )
{
  switch (CpuFamilyId) {
    case EnumCpuRklUltUlx:
    case EnumCpuRklDtHalo:
      return mCpuFamilyStringRkl;
    case EnumCpuCmlDtHalo:
      return mCpuFamilyStringCml;

    default:
      return NULL;
  }
}

/**
  Returns Revision Table string

  @param[in]   CpuId

  @retval      Character pointer of Revision Table string
**/
CONST CHAR8*
GetRevisionTableString (
  UINT32                CpuId
  )
{
  UINTN                 Index = 0;
  UINTN                 Count;

  Count = ARRAY_SIZE (mProcessorRevisionTable);

  for (Index = 0; Index < Count; Index++) {
    if (CpuId == mProcessorRevisionTable[Index].CPUID) {
      return mProcessorRevisionTable[Index].String;
    }
  }
  return NULL;
}

/**
  Determine if CPU supports Telemetry.

  @retval TRUE   if CPU Supports Telemetry.
  @retval FALSE  if CPU doesn't supports Telemetry.
**/
BOOLEAN
IsFruSupportedTelemetry (
  VOID
  )
{
  return FALSE;
}

/**
  This function returns if CPU support SyncFeatures

  @retval TRUE             SyncFeature is supported
  @retval FALSE            SyncFeature is not Supported
**/
BOOLEAN
IsSmmSyncFeatureSupported (
  VOID
  )
{
  return TRUE;
}

/**
  This function returns Number of CBO0 Bank Index.

  @retval Number of CBO0 Bank Index.
**/
UINT8
GetCbo0BankIndex (
  VOID
  )
{
  return 7;
}

/**
  Detect if Hetero Core is supported.

  @retval TRUE - Processor Support HeteroCore
  @retval FALSE - Processor doesnt support HeteroCore
**/
BOOLEAN
IsHeteroCoreSupported (
  VOID
  )
{
  return FALSE;
}

/**
  Detect the type of core.

  @retval the core type which is running
**/
UINT8
DetectCoreType (
  VOID
  )
{
  return V_BIG_CORE_TYPE;
}

/**
  Returns power limits Table

  @param[in]      NoOfOverrides

  @retval         override table pointer of power limits Table
**/
PPM_OVERRIDE_TABLE*
GetFruPowerLimits (
  IN UINTN                   *NoOfOverrides
  )
{
  *NoOfOverrides = ARRAY_SIZE (mPowerLimitsOverrideTable);
  return mPowerLimitsOverrideTable;
}

/**
  Return CPU Identifier used to identify various CPU types

  @param[in]  CPU_SKU                       CpuSku
  @param[in]  CPU_STEPPING                  CpuStepping
  @param[in]  SelectedCtdpLevel             Ctdp Level Selected in BIOS

  @retval CPU_IDENTIFIER           CPU Identifier
**/
CPU_IDENTIFIER
EFIAPI
GetCpuSkuIdentifier (
  IN  CPU_SKU         CpuSku,
  IN  CPU_STEPPING    CpuStepping,
  IN  UINT16          SelectedCtdpLevel
  )
{
  CPU_IDENTIFIER                        CpuIdentifier;
  UINT16                                PackageTdp;
  UINT16                                PackageTdpWatt;
  UINT16                                TempPackageTdp;
  UINT8                                 ProcessorPowerUnit;
  UINT16                                CtdpTempRatio1;
  UINT16                                CtdpTempRatio2;
  UINT16                                ConfigTdpWatt1;
  UINT16                                ConfigTdpWatt2;
  MSR_PACKAGE_POWER_SKU_REGISTER        PackagePowerSkuMsr;
  MSR_PACKAGE_POWER_SKU_UNIT_REGISTER   PackagePowerSkuUnitMsr;
  MSR_CONFIG_TDP_LEVEL1_REGISTER        CtdpMsr1;
  MSR_CONFIG_TDP_LEVEL2_REGISTER        CtdpMsr2;
  CPU_FAMILY                            CpuFamily;
  UINT16                                CpuDid;

  CpuIdentifier = EnumUnknownCpuId;
  CpuDid = PciSegmentRead16 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_MC_BUS, SA_MC_DEV, SA_MC_FUN, R_SA_MC_DEVICE_ID));
  CpuFamily = GetCpuFamily ();

  ///
  /// Find Package TDP value in 1/100 Watt units
  ///

  PackagePowerSkuMsr.Uint64     = AsmReadMsr64 (MSR_PACKAGE_POWER_SKU);
  PackagePowerSkuUnitMsr.Uint64 = AsmReadMsr64 (MSR_PACKAGE_POWER_SKU_UNIT);
  CtdpMsr1.Uint64               = AsmReadMsr64 (MSR_CONFIG_TDP_LEVEL1);
  CtdpMsr2.Uint64               = AsmReadMsr64 (MSR_CONFIG_TDP_LEVEL2);

  ProcessorPowerUnit           = (UINT8) (PackagePowerSkuUnitMsr.Bits.PwrUnit);
  if (ProcessorPowerUnit == 0) {
    ProcessorPowerUnit = 1;
  } else {
    ProcessorPowerUnit = (UINT8) LShiftU64 (2, (ProcessorPowerUnit - 1));
    if (IsSimicsEnvironment () && ProcessorPowerUnit == 0) {
      ProcessorPowerUnit = 1;
    }
  }
  TempPackageTdp = (UINT16) PackagePowerSkuMsr.Bits.PkgTdp;
  PackageTdpWatt = (UINT16) DivU64x32 (TempPackageTdp, ProcessorPowerUnit);

  PackageTdp = (PackageTdpWatt * 100);
  if ((TempPackageTdp % ProcessorPowerUnit) !=0) {
    PackageTdp += ((TempPackageTdp % ProcessorPowerUnit) * 100) / ProcessorPowerUnit;
  }

  DEBUG ((DEBUG_INFO, "GetCpuIdentifier () - CpuSku     = 0x%X\n", CpuSku));
  DEBUG ((DEBUG_INFO, "                   - PackageTdp  = %d\n", PackageTdp));
  DEBUG ((DEBUG_INFO, "                   - CpuStepping = %d\n", CpuStepping));

  if (SelectedCtdpLevel != CTDP_NOMINAL_LEVEL) {
    CtdpMsr1.Uint64               = AsmReadMsr64 (MSR_CONFIG_TDP_LEVEL1);
    CtdpMsr2.Uint64               = AsmReadMsr64 (MSR_CONFIG_TDP_LEVEL2);
    CtdpTempRatio1 = (UINT16) (CtdpMsr1.Bits.PkgTdp);
    ConfigTdpWatt1 = (UINT16) DivU64x32 (CtdpTempRatio1, ProcessorPowerUnit);
    ConfigTdpWatt1 = (ConfigTdpWatt1 * 100);
    CtdpTempRatio2 = (UINT16) (CtdpMsr2.Bits.PkgTdp);
    ConfigTdpWatt2 = (UINT16) DivU64x32 (CtdpTempRatio2, ProcessorPowerUnit);
    ConfigTdpWatt2 = (ConfigTdpWatt2 * 100);
    DEBUG ((DEBUG_INFO, "                 - ConfigTdpWatt_level1 = %d\n", ConfigTdpWatt1));
    DEBUG ((DEBUG_INFO, "                 - ConfigTdpWatt_level2 = %d\n", ConfigTdpWatt2));
  }

  ///
  /// Logic to determine the CPU Identifier
  ///
  switch(CpuSku) {
    case EnumCpuUlx:
      break;

    case EnumCpuUlt:
      if (CpuFamily == EnumCpuRklUltUlx) {
        if (CpuDid == V_SA_DEVICE_ID_MB_ULT_2) {
          if (PackageTdp == CPU_TDP_15_WATTS) {
            ///
            ///  RKL-U 6+1 15W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = RKL-U 6+1 15W\n"));
            CpuIdentifier = EnumRklU15Watt61CpuId;
          }
        }
      }
      break;

    case EnumCpuHalo:
      break;

    case EnumCpuTrad:
      if (CpuFamily == EnumCpuCmlDtHalo) {
        if (CpuDid == V_SA_DEVICE_ID_CML_DT_5) {
          if (PackageTdp == CPU_TDP_35_WATTS) {
            ///
            /// CML-S 2+2 35W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 2+2 35W\n"));
            CpuIdentifier = EnumCmlS35Watt22CpuId;
          } else if (PackageTdp == CPU_TDP_58_WATTS) {
            ///
            /// CML-S 2+2 58W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 2+2 58W\n"));
            CpuIdentifier = EnumCmlS58Watt22CpuId;
          }
        } else if (CpuDid == V_SA_DEVICE_ID_CML_DT_4) {
          if (PackageTdp == CPU_TDP_35_WATTS) {
            ///
            /// CML-S 4+2 35W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 4+2 35W\n"));
            CpuIdentifier = EnumCmlS35Watt42CpuId;
          } else if (PackageTdp == CPU_TDP_65_WATTS) {
            ///
            /// CML-S 4+2 65W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 4+2 65W\n"));
            CpuIdentifier = EnumCmlS65Watt42CpuId;
          }
        } else if (CpuDid == V_SA_DEVICE_ID_CML_DT_1) {
          if (PackageTdp == CPU_TDP_35_WATTS) {
            ///
            /// CML-S 6+2 35W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 6+2 35W\n"));
            CpuIdentifier = EnumCmlS35Watt62CpuId;
          } else if (PackageTdp == CPU_TDP_65_WATTS) {
            ///
            /// CML-S 6+2 65W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 6+2 65W\n"));
            CpuIdentifier = EnumCmlS65Watt62CpuId;
          } else if (PackageTdp == CPU_TDP_80_WATTS) {
            ///
            /// CML-S 6+2 80W Xeon
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 6+2 80W Xeon\n"));
            CpuIdentifier = EnumCmlS80Watt62CpuId;
          } else if (PackageTdp == CPU_TDP_125_WATTS) {
            ///
            /// CML-S 6+2 125W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 6+2 125W\n"));
            CpuIdentifier = EnumCmlS125Watt62CpuId;
          }
        } else if (CpuDid == V_SA_DEVICE_ID_CML_DT_3) {
          if (PackageTdp == CPU_TDP_35_WATTS) {
            ///
            /// CML-S 8+2 35W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 8+2 35W\n"));
            CpuIdentifier = EnumCmlS35Watt82CpuId;
          } else if (PackageTdp == CPU_TDP_65_WATTS) {
            ///
            /// CML-S 8+2 65W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 8+2 65W\n"));
            CpuIdentifier = EnumCmlS65Watt82CpuId;
          } else if (PackageTdp == CPU_TDP_80_WATTS) {
            ///
            /// CML-S 8+2 80W Xeon
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 8+2 80W Xeon\n"));
            CpuIdentifier = EnumCmlS80Watt82CpuId;
          } else if (PackageTdp == CPU_TDP_125_WATTS) {
            ///
            /// CML-S 8+2 125W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 8+2 125W\n"));
            CpuIdentifier = EnumCmlS125Watt82CpuId;
          }
        } else if (CpuDid == V_SA_DEVICE_ID_CML_DT_2) {
          if (PackageTdp == CPU_TDP_35_WATTS) {
            ///
            /// CML-S 10+2 35W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 10+2 35W\n"));
            CpuIdentifier = EnumCmlS35Watt102CpuId;
          } else if (PackageTdp == CPU_TDP_65_WATTS) {
            ///
            /// CML-S 10+2 65W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 10+2 65W\n"));
            CpuIdentifier = EnumCmlS65Watt102CpuId;
          } else if (PackageTdp == CPU_TDP_80_WATTS) {
            ///
            /// CML-S 10+2 80W Xeon
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 10+2 80W Xeon\n"));
            CpuIdentifier = EnumCmlS80Watt102CpuId;
          } else if (PackageTdp == CPU_TDP_125_WATTS) {
            ///
            /// CML-S 10+2 125W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = CML-S 10+2 125W\n"));
            CpuIdentifier = EnumCmlS125Watt102CpuId;
          }
        }
      } else if (CpuFamily == EnumCpuRklDtHalo) {
        if (CpuDid == V_SA_DEVICE_ID_DT_2) {
          if (PackageTdp == CPU_TDP_35_WATTS) {
            ///
            ///  RKL-S 8+1 35W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = RKL-S 8+1 35W\n"));
            CpuIdentifier = EnumRklS35Watt81CpuId;
          } else if (PackageTdp == CPU_TDP_65_WATTS) {
            ///
            ///  RKL-S 8+1 65W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = RKL-S 8+1 65W\n"));
            CpuIdentifier = EnumRklS65Watt81CpuId;
          } else if (PackageTdp == CPU_TDP_80_WATTS) {
            ///
            ///  RKL-S 8+1 80W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = RKL-S 8+1 80W\n"));
            CpuIdentifier = EnumRklS80Watt81CpuId;
          } else if (PackageTdp == CPU_TDP_125_WATTS) {
            ///
            ///  RKL-S 8+1 125W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = RKL-S 8+1 125W\n"));
            CpuIdentifier = EnumRklS125Watt81CpuId;
          }
        } else if (CpuDid == V_SA_DEVICE_ID_DT_3) {
          if (PackageTdp == CPU_TDP_35_WATTS) {
            ///
            ///  RKL-S 6+1 35W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = RKL-S 6+1 35W\n"));
            CpuIdentifier = EnumRklS35Watt61CpuId;
          } else if (PackageTdp == CPU_TDP_65_WATTS) {
            ///
            ///  RKL-S 6+1 65W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = RKL-S 6+1 65W\n"));
            CpuIdentifier = EnumRklS65Watt61CpuId;
          } else if (PackageTdp == CPU_TDP_80_WATTS) {
            ///
            ///  RKL-S 6+1 80W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = RKL-S 6+1 80W\n"));
            CpuIdentifier = EnumRklS80Watt61CpuId;
          } else if (PackageTdp == CPU_TDP_125_WATTS) {
            ///
            ///  RKL-S 6+1 125W
            ///
            DEBUG ((DEBUG_INFO, "CPU Identifier = RKL-S 6+1 125W\n"));
            CpuIdentifier = EnumRklS125Watt61CpuId;
          }
        }
      }
      break;

    default:
      CpuIdentifier = EnumUnknownCpuId;
      break;
    }

  return CpuIdentifier;
}

/**
  Programs Processor Upgrade for type 4 SMBIOS Processor Info HOB.

  @retval Returns Processor Upgrade value for type 4 SMBIOS Processor Info HOB.
**/
UINT8
SmbiosProcessorInfoHobType4 (
  VOID
  )
{
  CPU_SKU         CpuSku;

  if (IsCmlCpu ()) {

    CpuSku = GetCpuSku ();
    switch (CpuSku) {
      case EnumCpuTrad:
        if (EnumCpuCmlDtHalo == GetCpuFamily ()) {
          return ProcessorUpgradeOther; ///< @todo: set to value of ProcessorUpgradeSocketLGA1200, once it is assigned by DMTF
        } else {
          return ProcessorUpgradeSocketLGA1151;
        }
        break;

      case EnumCpuHalo:
        if (EnumCpuCmlDtHalo == GetCpuFamily ()) {
          return ProcessorUpgradeOther; ///< @todo: set to value of ProcessorUpgradeSocketBGA1287, once it is assigned by DMTF
        } else {
          return ProcessorUpgradeSocketBGA1440;
        }
        break;

      case EnumCpuUlx:
        return SMBIOS_TYPE4_SOCKET_BGA1392; ///< @todo: set to value of ProcessorUpgradeSocketBGA1392, once the enum is available in MdePkg
        break;

      default:
        return ProcessorUpgradeOther;
        break;
    }
  } else {

    return ProcessorUpgradeOther;
  }
}

/**
  Get CPU default C state latency value.

  @param[out] CstateLatencyControl0Irtl  Interrupt Response Time Limit of LatencyContol0
  @param[out] CstateLatencyControl1Irtl  Interrupt Response Time Limit of LatencyContol1
  @param[out] CstateLatencyControl2Irtl  Interrupt Response Time Limit of LatencyContol2
  @param[out] CstateLatencyControl3Irtl  Interrupt Response Time Limit of LatencyContol3
  @param[out] CstateLatencyControl4Irtl  Interrupt Response Time Limit of LatencyContol4
  @param[out] CstateLatencyControl5Irtl  Interrupt Response Time Limit of LatencyContol5
**/
VOID
CpuGetCstateLatencyDefault (
  OUT UINT16 *CstateLatencyControl0Irtl,
  OUT UINT16 *CstateLatencyControl1Irtl,
  OUT UINT16 *CstateLatencyControl2Irtl,
  OUT UINT16 *CstateLatencyControl3Irtl,
  OUT UINT16 *CstateLatencyControl4Irtl,
  OUT UINT16 *CstateLatencyControl5Irtl
  )
{
  if (IsCmlCpu ()) {
    *CstateLatencyControl0Irtl = 0x4E;
    *CstateLatencyControl1Irtl = 0x76;
    *CstateLatencyControl2Irtl = 0x94;
    *CstateLatencyControl3Irtl = 0xFA;
    *CstateLatencyControl4Irtl = 0x14C;
    *CstateLatencyControl5Irtl = 0x3F2;
  } else {
    // default is zero for auto IRTL support.
  }

}

/**
  Determine if the CPU is 10 Cores SKU.

  @retval TRUE    CPU sku is equal or above 10 Cores
  @retval FALSE   CPU sku is below 10 Cores
**/
BOOLEAN
Is10CoreSkuFru (
  VOID
  )
{
  CPU_STEPPING CpuStepping;
  CpuStepping = GetCpuStepping ();

  if (((GetCpuFamily () == EnumCpuCmlDtHalo) && ((CpuStepping == EnumCmlP0) || (CpuStepping == EnumCmlP1) || (CpuStepping == EnumCmlQ0)))) {
    return TRUE;
  }
  return FALSE;
}

/**
  Determine if CPU supports Intel Turbo Boost Max Technology 3.0 (ITBM).

  @retval Bit is set if ITBM is supported
**/
BOOLEAN
GetItbmSupportedStatus (
  VOID
  )
{
  CPUID_THERMAL_POWER_MANAGEMENT_EAX PowerEax;

  //
  // Check CPU part if ITBM supported
  //
  if (Is10CoreSkuFru ()) {
    return TRUE;
  } else {
    AsmCpuidEx (
      CPUID_THERMAL_POWER_MANAGEMENT,
      0,
      &PowerEax.Uint32,
      NULL,
      NULL,
      NULL
      );
    return (BOOLEAN) (PowerEax.Bits.TurboBoostMaxTechnology30 != 0);
  }
}

/**
  This function is used to Patch SmmSupovrStateLock.

  @retval This corresponds to bit 2 of MSR_SMM_SUPOVR_STATE_LOCK_REGISTER. When set, prevents WRMSR to IA32_SMM_MONITOR_CTL (aka MSEG) MSR.

**/
BOOLEAN
SmmSupovrStateLockPatch (
  VOID
  )
{
  if (IsCmlCpu ()) {
    return 0;
  } else {
    return 1;
  }
}

/**
  This function returns the supported Physical Address Size

  @retval returns the supported Physical Address Size.
**/
UINT8
GetMaxPhysicalAddressSizeFru (
  VOID
  )
{
  EFI_CPUID_REGISTER Cpuid;
  AsmCpuid (CPUID_VIR_PHY_ADDRESS_SIZE, &Cpuid.RegEax, NULL, NULL, NULL);
  return (UINT8) Cpuid.RegEax;
}

/**
  This function return the Heuristics Policy Data for C6DRAM.

  @retval Return the Heuristics Policy Data for C6DRAM.
**/
UINT8
GetC6DramHeuristicsPolicyData (
  VOID
  )
{
  //
  // Reserved bit must be 0 and BIOS should write 1 (BIT 0 only)
  //
  return 1;
}

/**
  Initialize SGX PRMRR core MSRs, PRMRR base and mask will be
  read from the UNCORE PRMRR MSRs that were already set in MRC.

  @param[in]  IsBspInt  Check to see if the executing thread is BSP.
**/
VOID
InitializeCorePrmrr (
  IN  BOOLEAN IsBspInt
  )
{
  STATIC EFI_PHYSICAL_ADDRESS PrmrrBase = 0;
  STATIC EFI_PHYSICAL_ADDRESS PrmrrMask = 0;

  if (!IsPrmrrSupported (IsBspInt)) {
    return;
  }

  if (!IsSecondaryThread ()) {
    ///
    /// Reading UNCORE PRMRR values that were set during MRC, they are identical except the lock bit on MSR 0x2F5
    /// The valid bit on MSR 0x1F5 will be set later by the microcode
    ///
    if (PrmrrBase == 0) {
      PrmrrBase = AsmReadMsr64 (MSR_UNCORE_PRMRR_PHYS_BASE);
      PrmrrMask = (~B_MSR_PRMRR_VALID_BIT) & AsmReadMsr64 (MSR_UNCORE_PRMRR_PHYS_MASK);
    }

    if (IsBspInt) {
      DEBUG ((DEBUG_INFO, "PRMRR BASE - 0x%016llX PRMRR MASK - 0x%016llX\n" ,PrmrrBase ,PrmrrMask));
    }

    ///
    /// Set the PRMRR base and mask MSRs and set PRMRR mask lock bit
    ///
    if (!(AsmReadMsr64 (MSR_PRMRR_PHYS_MASK_ALT) & B_MSR_PRMRR_PHYS_MASK_LOCK) && PrmrrBase != 0) {
      AsmWriteMsr64 (MSR_PRMRR_PHYS_BASE_ALT, PrmrrBase | CACHE_WRITEBACK);
      AsmWriteMsr64 (MSR_PRMRR_PHYS_MASK_ALT, PrmrrMask | B_MSR_PRMRR_PHYS_MASK_LOCK);
    }

    if (IsBspInt) {
      DEBUG ((DEBUG_INFO, "InitializeCorePrmrr: successfully ended \n"));
    }
  }
}

/**
  This function is used to return 32 bit PRMRR physical base MSR.

  @retval 32 bit PRMRR physical base MSR value
**/
UINT32
GetPrmrrBaseMsrAddress (
  VOID
  )
{
  if (IsCmlCpu ()) {
    return MSR_PRMRR_PHYS_BASE_ALT;
  } else {
    return MSR_PRMRR_BASE_0;
  }
}

/**
  This function check if CPU support BiosDone MSR

  @retval TRUE    CPU support BiosDone MSR
  @retval FALSE   CPU does not support BiosDone MSR
**/
BOOLEAN
IsMsrSetBiosDoneSupport (
  VOID
  )
{
  if (IsCmlCpu ()) {
    return TRUE;
  } else {
    return FALSE;
  }
}

/**
  Returns USB2 PHY Reference Clock frequency value
  This defines what electrical tuning parameters shall be used
  during USB2 PHY initialization programming

  @retval Frequency reference clock for USB2 PHY
**/
USB2_PHY_REF_FREQ
GetCpuUsb2PhyRefFreq (
  VOID
  )
{
  return FREQ_24_0;
}

/**
  This function check if CPU support VCCIO VR

  @retval TRUE    CPU support VCCIO VR
  @retval FALSE   CPU does not support VCCIO VR
**/
BOOLEAN
IsCpuVccIoVrSupported (
  VOID
  )
{
  return FALSE;
}

/**
  This function is to check whether Avx enable/disable is supported or not.

  @param[in]      ActiveSmallCoreCount
  @param[in]      IsSimics

  @retval TRUE    Avx enable/disable feature is supported.
  @retval FALSE   Avx enable/disable feature is unsupported.
**/
BOOLEAN
IsAvxSetSupported (
  UINT8   ActiveSmallCoreCount,
  BOOLEAN IsSimics
  )
{
  //
  // This is W/A added for RKL SIMICS BIOS boot. Change return value as TRUE once AVX support added at SIMICS model.
  //
  if (IsSimics) {
    return FALSE;
  }

  if (IsRklCpu ()) {
    return TRUE;
  } else {
    return FALSE;
  }
}
//EIP602767 [USI][Lenovo-AIO][M90a-2] CML-S Refresh MCU patch code >>++
/**
  This function checks if CPU MCU support BIOS MBX for PkgC VCCIO Power OK

  @retval TRUE    CPU MCU support PkgC VCCIO PWR OK
  @retval FALSE   CPU MCU does not support PkgC VCCIO PWR OK
**/
BOOLEAN
IsBiosMcuPatchPkgcVccioPwrOkSupported (
  VOID
  )
{
  if (IsCmlCpu ()) {
    return TRUE;
  } else {
    return FALSE;
  }
}
//EIP602767 [USI][Lenovo-AIO][M90a-2] CML-S Refresh MCU patch code <<++