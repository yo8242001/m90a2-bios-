 /** @file
  This file contains Cpu Information for specific generation.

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

@par Specification Reference:
**/
#ifndef _CPU_GEN_INFO_FRU_LIB_H_
#define _CPU_GEN_INFO_FRU_LIB_H_
#include <CpuRegs.h>
#include <Register/CommonMsr.h>

///
/// CML-S types
///
#define CML_S_35_WATT_2_2       0x40
#define CML_S_58_WATT_2_2       0x41
#define CML_S_35_WATT_4_2       0x42
#define CML_S_65_WATT_4_2       0x43
#define CML_S_35_WATT_6_2       0x44
#define CML_S_65_WATT_6_2       0x45
#define CML_S_125_WATT_6_2      0x46
#define CML_S_35_WATT_10_2      0x47
#define CML_S_65_WATT_10_2      0x48
#define CML_S_125_WATT_10_2     0x49
#define CML_S_65_WATT_8_2       0x4A
#define CML_S_125_WATT_8_2      0x4B
#define CML_S_35_WATT_8_2       0x4C
#define CML_S_80_WATT_6_2       0x4D
#define CML_S_80_WATT_8_2       0x4E
#define CML_S_80_WATT_10_2      0x4F

///
/// Used to identify the CPU used for programming with the VR override table
///
typedef enum {
  EnumUnknownCpuId             = 0,
  EnumMinCpuId                 = 1,
  //
  // RKL - U
  //
  EnumRklU15Watt61CpuId        = 0x20,
  EnumRklUMaxCpuId             = EnumRklU15Watt61CpuId,
  //
  // RKL - S
  //
  EnumRklS35Watt81CpuId        = 0x21,
  EnumRklS65Watt81CpuId        = 0x22,
  EnumRklS80Watt81CpuId        = 0x23,
  EnumRklS125Watt81CpuId       = 0x24,
  EnumRklS35Watt61CpuId        = 0x25,
  EnumRklS65Watt61CpuId        = 0x26,
  EnumRklS80Watt61CpuId        = 0x27,
  EnumRklS125Watt61CpuId       = 0x28,
  EnumRklSMaxCpuId             = EnumRklS125Watt61CpuId,
  ///
  /// CML- S
  ///
  EnumCmlS35Watt22CpuId    = CML_S_35_WATT_2_2,
  EnumCmlS58Watt22CpuId    = CML_S_58_WATT_2_2,
  EnumCmlS35Watt42CpuId    = CML_S_35_WATT_4_2,
  EnumCmlS65Watt42CpuId    = CML_S_65_WATT_4_2,
  EnumCmlS35Watt62CpuId    = CML_S_35_WATT_6_2,
  EnumCmlS65Watt62CpuId    = CML_S_65_WATT_6_2,
  EnumCmlS125Watt62CpuId   = CML_S_125_WATT_6_2,
  EnumCmlS35Watt102CpuId   = CML_S_35_WATT_10_2,
  EnumCmlS65Watt102CpuId   = CML_S_65_WATT_10_2,
  EnumCmlS125Watt102CpuId  = CML_S_125_WATT_10_2,
  EnumCmlS65Watt82CpuId    = CML_S_65_WATT_8_2,
  EnumCmlS125Watt82CpuId   = CML_S_125_WATT_8_2,
  EnumCmlS35Watt82CpuId    = CML_S_35_WATT_8_2,
  EnumCmlS80Watt62CpuId    = CML_S_80_WATT_6_2,
  EnumCmlS80Watt82CpuId    = CML_S_80_WATT_8_2,
  EnumCmlS80Watt102CpuId   = CML_S_80_WATT_10_2,
  EnumCmlSMaxCpuId         = EnumCmlS80Watt102CpuId,

  EnumMaxCpuId                 = EnumCmlSMaxCpuId,
} CPU_IDENTIFIER;

/**
  Return CPU Identifier used to identify various CPU types

  @param[in]  CPU_SKU                       CpuSku
  @param[in]  CPU_STEPPING                  CpuStepping
  @param[in]  SelectedCtdpLevel             Ctdp Level Selected in BIOS

  @retval     CPU_IDENTIFIER                CPU Identifier
**/
CPU_IDENTIFIER
EFIAPI
GetCpuSkuIdentifier (
  IN  CPU_SKU         CpuSku,
  IN  CPU_STEPPING    CpuStepping,
  IN  UINT16          SelectedCtdpLevel
  );
#endif // _CPU_GEN_INFO_FRU_LIB_H_
