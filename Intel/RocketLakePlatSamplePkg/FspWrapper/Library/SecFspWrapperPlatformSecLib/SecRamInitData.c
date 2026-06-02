/** @file
  Provide TempRamInitParams data.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2014 - 2020 Intel Corporation.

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

  This file contains a 'Sample Driver' and is licensed as such under the terms
  of your license agreement with Intel or your vendor. This file may be modified
  by the user, subject to the additional terms of the license agreement.

@par Specification
**/

#include <Library/PcdLib.h>
#include <FsptUpd.h>
#include <FspUpd.h>
// AMI_OVERRIDE_START >>> Use Token
#include <Token.h>
// AMI_OVERRIDE_END <<< Use Token

#pragma pack(1)

GLOBAL_REMOVE_IF_UNREFERENCED CONST FSPT_UPD FsptUpdDataPtr = {
  {
    FSPT_UPD_SIGNATURE,
    0x02,
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00
    }
  },
  {
    0x01,
    {
      0x00, 0x00, 0x00
    },
    0x00000020,
    0x00000000,
    {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    }
  },
  {
#ifdef __GNUC__
    //
    // @todo to remove hard code values
    //
    0xFF800006,
    0x0009FFA0,
    0,
    0x00200000,
#else
// AMI_OVERRIDE_START >>> Use Token
#if 0
    ((UINT32)FixedPcdGet64 (PcdCpuMicrocodePatchAddress) + FixedPcdGet32 (PcdFlashMicrocodeOffset)),
    ((UINT32)FixedPcdGet64 (PcdCpuMicrocodePatchRegionSize) - FixedPcdGet32 (PcdFlashMicrocodeOffset)),
#else
    // Since Microcode isn't belong to the specific Fv, so we use token to get Microcode address.
    FV_MICROCODE_BINARY_BASE,
    FV_MICROCODE_SIZE,
#endif
#ifndef FT_FLASH_CODE_CACHE_BASE
    0,          // Set CodeRegionBase as 0, so that caching will be 4GB-(CodeRegionSize > LLCSize ? LLCSize : CodeRegionSize) will be used.
#else
    FT_FLASH_CODE_CACHE_BASE,
#endif
// AMI_OVERRIDE_END <<< Use Token
    FixedPcdGet32 (PcdFlashCodeCacheSize),
#endif
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    }
  },
  {
    FixedPcdGet8 (PcdSerialIoUartDebugEnable),
    FixedPcdGet8 (PcdSerialIoUartNumber),
    FixedPcdGet8 (PcdSerialIoUartMode),
    0,
    FixedPcdGet32 (PcdSerialIoUartBaudRate),
    FixedPcdGet64 (PcdPciExpressBaseAddress),
    FixedPcdGet32 (PcdTemporaryPciExpressRegionLength),
    FixedPcdGet8 (PcdSerialIoUartParity),
    FixedPcdGet8 (PcdSerialIoUartDataBits),
    FixedPcdGet8 (PcdSerialIoUartStopBits),
    FixedPcdGet8 (PcdSerialIoUartAutoFlow),
    FixedPcdGet32 (PcdSerialIoUartRxPinMux),
    FixedPcdGet32 (PcdSerialIoUartTxPinMux),
    FixedPcdGet32 (PcdSerialIoUartRtsPinMux),
    FixedPcdGet32 (PcdSerialIoUartCtsPinMux),
    FixedPcdGet32 (PcdSerialIoUartDebugMmioBase),
    FixedPcdGet8 (PcdLpcUartDebugEnable),
    FixedPcdGet8 (PcdDebugInterfaceFlags),
    FixedPcdGet8 (PcdSerialDebugLevel),
    FixedPcdGet8 (PcdIsaSerialUartBase),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartEnable),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartNumber),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartMode),
    0, //Needed for UnusedUpdSpace alignment
    0, //FixedPcdGet32 (PcdSerialIo2ndUartBaudRate),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartParity),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartDataBits),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartStopBits),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartAutoFlow),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartRxPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartTxPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartRtsPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartCtsPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartMmioBase),
    FixedPcdGet32 (PcdTopMemoryCacheSize),
    {
      0x00
    }
  },


  { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  0x55AA
};

//
// Used in Top Swap enabled case.
//
GLOBAL_REMOVE_IF_UNREFERENCED CONST FSPT_UPD FsptUpdDataPtrFt = {
  {
    FSPT_UPD_SIGNATURE,
    0x02,
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00
    }
  },
  {
    0x01,
    {
      0x00, 0x00, 0x00
    },
    0x00000020,
    0x00000000,
    {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    }
  },
  {
#ifdef __GNUC__
    //
    // @todo to remove hard code values
    //
    0xFF800006,
    0x0009FFA0,
    0,
    0x00200000,
#else
// AMI_OVERRIDE_START >>> EIP512347:Fault Tolerance feature support through TopSwap
#if 0
    ((UINT32)FixedPcdGet64 (PcdFtCpuMicrocodePatchAddress) + FixedPcdGet32 (PcdFlashMicrocodeOffset)),
    ((UINT32)FixedPcdGet64 (PcdCpuMicrocodePatchRegionSize) - FixedPcdGet32 (PcdFlashMicrocodeOffset)),
#else
#ifdef FV_MICROCODE_BACKUP_BASE
    FV_MICROCODE_BINARY_BACKUP_BASE,
#else
    FV_MICROCODE_BINARY_BASE,
#endif
    FV_MICROCODE_SIZE,
#endif
// AMI_OVERRIDE_END <<< EIP512347:Fault Tolerance feature support through TopSwap
// @todo The set of PCDs for FlashFV has been changed in MinPlatform, the relevant code need to be redesign.
// @todo Needs to be updated with capsule feature implementation.
    //FixedPcdGet32 (PcdFtFlashFvRecovery2Base), // Set CodeRegionBase started from backup FvRecovery2
#ifndef FT_FLASH_CODE_CACHE2_BASE
    0x00,
#else
    FT_FLASH_CODE_CACHE2_BASE,
#endif
// AMI_OVERRIDE_END <<< Use Token
    FixedPcdGet32 (PcdFlashCodeCacheSize),
#endif
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    }
  },
  {
    FixedPcdGet8 (PcdSerialIoUartDebugEnable),
    FixedPcdGet8 (PcdSerialIoUartNumber),
    FixedPcdGet8 (PcdSerialIoUartMode),
    0,
    FixedPcdGet32 (PcdSerialIoUartBaudRate),
    FixedPcdGet64 (PcdPciExpressBaseAddress),
    FixedPcdGet32 (PcdTemporaryPciExpressRegionLength),
    FixedPcdGet8 (PcdSerialIoUartParity),
    FixedPcdGet8 (PcdSerialIoUartDataBits),
    FixedPcdGet8 (PcdSerialIoUartStopBits),
    FixedPcdGet8 (PcdSerialIoUartAutoFlow),
    FixedPcdGet32 (PcdSerialIoUartRxPinMux),
    FixedPcdGet32 (PcdSerialIoUartTxPinMux),
    FixedPcdGet32 (PcdSerialIoUartRtsPinMux),
    FixedPcdGet32 (PcdSerialIoUartCtsPinMux),
    FixedPcdGet32 (PcdSerialIoUartDebugMmioBase),
    FixedPcdGet8 (PcdLpcUartDebugEnable),
    FixedPcdGet8 (PcdDebugInterfaceFlags),
    FixedPcdGet8 (PcdSerialDebugLevel),
    FixedPcdGet8 (PcdIsaSerialUartBase),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartEnable),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartNumber),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartMode),
    0, //Needed for UnusedUpdSpace alignment
    0, //FixedPcdGet32 (PcdSerialIo2ndUartBaudRate),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartParity),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartDataBits),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartStopBits),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartAutoFlow),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartRxPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartTxPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartRtsPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartCtsPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartMmioBase),
    FixedPcdGet32 (PcdTopMemoryCacheSize),
    {
      0x00
    }
  },


  { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  0x55AA
};

// APTIOV_OVERRIDE_RC_START : [RKL] To support MCU capsule update
// EIP571856
//
// Used in Top Swap enabled and MCU/ACM capsule.
//
GLOBAL_REMOVE_IF_UNREFERENCED CONST FSPT_UPD FsptUpdDataPtrFtCap = {
  {
    FSPT_UPD_SIGNATURE,
    0x02,
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00
    }
  },
  {
    0x01,
    {
      0x00, 0x00, 0x00
    },
    0x00000020,
    0x00000000,
    {
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    }
  },
  {
#ifdef __GNUC__
    //
    // @todo to remove hard code values
    //
    0xFF800006,
    0x0009FFA0,
    0,
    0x00200000,
#else
// AMI_OVERRIDE_START >>> EIP512347:Fault Tolerance feature support through TopSwap
#if 0
    ((UINT32)FixedPcdGet64 (PcdFtCpuMicrocodePatchAddress) + FixedPcdGet32 (PcdFlashMicrocodeOffset)),
    ((UINT32)FixedPcdGet64 (PcdCpuMicrocodePatchRegionSize) - FixedPcdGet32 (PcdFlashMicrocodeOffset)),
#else
#ifdef FV_MICROCODE_BACKUP_BASE
    FV_MICROCODE_BINARY_BACKUP_BASE,
#else
    FV_MICROCODE_BINARY_BASE,
#endif
    FV_MICROCODE_SIZE,
#endif
// AMI_OVERRIDE_END <<< EIP512347:Fault Tolerance feature support through TopSwap
// @todo The set of PCDs for FlashFV has been changed in MinPlatform, the relevant code need to be redesign.
// @todo Needs to be updated with capsule feature implementation.
    //FixedPcdGet32 (PcdFtFlashFvRecovery2Base), // Set CodeRegionBase started from backup FvRecovery2
#ifndef FT_FLASH_CODE_CACHE_BASE
    0x00,
#else
    FT_FLASH_CODE_CACHE_BASE,
#endif
// AMI_OVERRIDE_END <<< Use Token
    FixedPcdGet32 (PcdFlashCodeCacheSize),
#endif
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
      0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    }
  },
  {
    FixedPcdGet8 (PcdSerialIoUartDebugEnable),
    FixedPcdGet8 (PcdSerialIoUartNumber),
    FixedPcdGet8 (PcdSerialIoUartMode),
    0,
    FixedPcdGet32 (PcdSerialIoUartBaudRate),
    FixedPcdGet64 (PcdPciExpressBaseAddress),
    FixedPcdGet32 (PcdTemporaryPciExpressRegionLength),
    FixedPcdGet8 (PcdSerialIoUartParity),
    FixedPcdGet8 (PcdSerialIoUartDataBits),
    FixedPcdGet8 (PcdSerialIoUartStopBits),
    FixedPcdGet8 (PcdSerialIoUartAutoFlow),
    FixedPcdGet32 (PcdSerialIoUartRxPinMux),
    FixedPcdGet32 (PcdSerialIoUartTxPinMux),
    FixedPcdGet32 (PcdSerialIoUartRtsPinMux),
    FixedPcdGet32 (PcdSerialIoUartCtsPinMux),
    FixedPcdGet32 (PcdSerialIoUartDebugMmioBase),
    FixedPcdGet8 (PcdLpcUartDebugEnable),
    FixedPcdGet8 (PcdDebugInterfaceFlags),
    FixedPcdGet8 (PcdSerialDebugLevel),
    FixedPcdGet8 (PcdIsaSerialUartBase),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartEnable),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartNumber),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartMode),
    0, //Needed for UnusedUpdSpace alignment
    0, //FixedPcdGet32 (PcdSerialIo2ndUartBaudRate),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartParity),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartDataBits),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartStopBits),
    0, //FixedPcdGet8 (PcdSerialIo2ndUartAutoFlow),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartRxPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartTxPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartRtsPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartCtsPinMux),
    0, //FixedPcdGet32 (PcdSerialIo2ndUartMmioBase),
    FixedPcdGet32 (PcdTopMemoryCacheSize),
    {
      0x00
    }
  },


  { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
  },
  0x55AA
};
// APTIOV_OVERRIDE_RC_END
#pragma pack()
