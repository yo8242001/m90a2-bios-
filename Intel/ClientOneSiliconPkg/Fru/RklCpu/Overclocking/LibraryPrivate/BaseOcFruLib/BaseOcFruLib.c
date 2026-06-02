/** @file
  This file contains Overclocking tolopolgy for specific generation.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2020 Intel Corporation.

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

#include <Library/DebugLib.h>
#include <Library/CpuPlatformLib.h>
#include <Library/CpuMailboxLib.h>

/**
  This function return whether AVX2 and AVX512 voltage Guard Band supported.

  @retval TRUE  - AVX voltage Guard Band supported.
  @retval FALSE - AVX voltage Guard Band unsupported.
**/
BOOLEAN
IsAvxVoltageGuardBandSupport (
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
  This function return whether Per Core HyperThread Disable supported.

  @retval TRUE  - Per Core HyperThread Disable supported.
  @retval FALSE - Per Core HyperThread Disable unsupported.
**/
BOOLEAN
IsPerCoreHtDisableSupport (
  VOID
  )
{
  return TRUE;
}

/**
  This function return whether ATOM Core OC supported.

  @retval TRUE  - ATOM Core OC supported.
  @retval FALSE - ATOM Core OC unsupported.
**/
BOOLEAN
IsAtomCoreOcSupport (
  VOID
  )
{
  return FALSE;
}

/**
  This function return PerCore HT Disable Command.

  @param[out]  ReadCommand   PerCore HT Disable Read Command
  @param[out]  WriteCommand  PerCore HT Disable Write Command
**/
VOID
OcGetPerCoreHtDisableCmd (
  OUT UINT32 *ReadCommand,
  OUT UINT32 *WriteCommand
  )
{
  if (IsCmlCpu ()) {
    ///
    /// CML PCODE mailbox 0x0D
    ///
    *ReadCommand  = (UINT32) 0x0000000D;
    *WriteCommand = (UINT32) 0x0000010D;
  } else {
    ///
    /// RKL PCODE mailbox 0x37
    ///
    *ReadCommand  = (UINT32) 0x00000C37;
    *WriteCommand = (UINT32) 0x00000D37;
  }
}

/**
  This function return TjMax Offset Command.

  @param[out]  ReadCommand   TjMax Offset Read Command
  @param[out]  WriteCommand  TjMax Offset Write Command
**/
VOID
OcGetTjMaxOffsetCmd (
  OUT UINT32 *ReadCommand,
  OUT UINT32 *WriteCommand
  )
{
  if (IsCmlCpu ()) {
    ///
    /// CML PCODE mailbox SubCommand 0x0/0x1
    ///
    *ReadCommand  = (UINT32) 0x00000037;
    *WriteCommand = (UINT32) 0x00000137;
  } else {
    ///
    /// RKL PCODE mailbox SubCommand 0x4/0x5
    ///
    *ReadCommand  = (UINT32) 0x00000437;
    *WriteCommand = (UINT32) 0x00000537;
  }
}

/**
  This function return Realtime Memory Timing Enable/Disable Command.

  @param[out]  MailboxType   Return mailbox type
  @param[out]  ReadCommand   Realtime Memory Timing Read Command
  @param[out]  WriteCommand  Realtime Memory Timing Write Command
**/
VOID
OcGetRealtimeMemoryTimingCmd (
  OUT UINT32 *MailboxType,
  OUT UINT32 *ReadCommand,
  OUT UINT32 *WriteCommand
  )
{
  if (IsCmlCpu ()) {
    ///
    /// CML PCODE mailbox 0xA/0xB
    ///
    *MailboxType  = MAILBOX_TYPE_OC;
    *ReadCommand  = (UINT32) 0x0000000B;
    *WriteCommand = (UINT32) 0x0000000A;
  } else {
    ///
    /// RKL PCODE mailbox SubCommand 0x0/0x1
    ///
    *MailboxType  = MAILBOX_TYPE_PCODE;
    *ReadCommand  = (UINT32) 0x00000037;
    *WriteCommand = (UINT32) 0x00000137;
  }
}

/**
  This function return Voltage PLL Offset Command

  @param[out]  ParamOffset   PARAM Offset for Domain
  @param[out]  ReadCommand   Voltage PLL Offset Read Command
  @param[out]  WriteCommand  Voltage PLL Offset Write Command
**/
VOID
OcGetVoltagePllOffsetCmd (
  OUT UINT8  *ParamOffset,
  OUT UINT32 *ReadCommand,
  OUT UINT32 *WriteCommand
  )
{
  if (IsCmlCpu ()) {
    ///
    /// CML PCODE mailbox 0x2C/0x2D
    ///
    *ParamOffset  = (UINT8) MAILBOX_PARAM_1_OFFSET;
    *ReadCommand  = (UINT32) 0x0000002C;
    *WriteCommand = (UINT32) 0x0000002D;
  } else {
    ///
    /// RKL PCODE mailbox 0x37 SubCommand 0x6/0x7
    ///
    *ParamOffset  = (UINT8) MAILBOX_PARAM_2_OFFSET;
    *ReadCommand  = (UINT32) 0x00000637;
    *WriteCommand = (UINT32) 0x00000737;
  }
}

/**
  This function return whether Core Ratio Extension mode is supported.

  @retval TRUE  - Core Ratio Extension mode supported.
  @retval FALSE - Core Ratio Extension mode unsupported.
**/
BOOLEAN
IsCoreRatioExtModeSupported (
  VOID
  )
{
  if (IsRklCpu ()) {
    return TRUE;
  } else {
    return FALSE;
  }
}

/**
  This function return whether PVD Ratio Threshold Override is supported.

  @retval TRUE  - PVD Ratio Threshold Override supported.
  @retval FALSE - PVD Ratio Threshold Override unsupported.
**/
BOOLEAN
IsPvdRatioThresholdSupported (
  VOID
  )
{
  if (IsRklCpu ()) {
    return TRUE;
  } else {
    return FALSE;
  }
}

/**
  This function return whether PLL Max Banding Ratio Override is supported.

  @retval TRUE  - PLL Max Banding Ratio Override supported.
  @retval FALSE - PLL Max Banding Ratio Override unsupported.
**/
BOOLEAN
IsPllMaxBandingRatioSupported (
  VOID
  )
{
  if (IsRklCpu ()) {
    return TRUE;
  } else {
    return FALSE;
  }
}