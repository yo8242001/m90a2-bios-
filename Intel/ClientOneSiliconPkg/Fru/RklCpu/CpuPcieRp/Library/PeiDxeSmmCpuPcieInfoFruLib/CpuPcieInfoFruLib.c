/** @file
  CPU PCIe information library.

  All function in this library is available for PEI, DXE, and SMM,
  But do not support UEFI RUNTIME environment call.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2018 - 2020 Intel Corporation.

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
#include <Uefi/UefiBaseType.h>
#include <Library/CpuPlatformLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/PciSegmentLib.h>
#include <Register/CpuPcieRegs.h>
#include <Library/CpuPcieInfoFruLib.h>
#include <Library/CpuPcieInitCommon.h>
#include <CpuPcieInfo.h>
#include <CpuSbInfo.h>
#include <Library/CpuPcieExpressHelpersLib.h>
#include <PcieRegs.h>
#include <MrcTypes.h>
#include <Library/IoLib.h>

/**
  PCIe controller VWM Mapping.
**/
GLOBAL_REMOVE_IF_UNREFERENCED VWM_MAPPING RklHVwmMapping[] = {
    {0xBB, 0x2B, 0x27, 0x26},
    {0xBB, 0x2A, 0x25, 0x24},
    {0xBB, 0x29, 0x23, 0x22},
    {0xBB, 0x28, 0x21, 0x20}
};

GLOBAL_REMOVE_IF_UNREFERENCED VWM_MAPPING RklUVwmMapping[] = {
    {0xBB, 0x2B, 0x27, 0x26}, // PEG060
};

/**
  Get VWM Mapping for the Platform

  @retval Pointer to VWM mapping structure
**/
VWM_MAPPING
*GetVwmMapping (
    IN     UINT32        RpIndex
  )
{
  switch (GetCpuFamily()) {
    case EnumCpuRklUltUlx:
      return &RklUVwmMapping[RpIndex];
    case EnumCpuRklDtHalo:
      return &RklHVwmMapping[RpIndex];
    default:
      return &RklUVwmMapping[RpIndex];
  }
}

/**
  Get Maximum CPU Pcie Root Port Number

  @retval Maximum CPU Pcie Root Port Number
**/
UINT8
GetMaxCpuPciePortNum (
  VOID
  )
{
  switch (GetCpuFamily()) {
    case EnumCpuRklUltUlx:
      return CPU_PCIE_ULT_ULX_MAX_ROOT_PORT;
    case EnumCpuRklDtHalo:
      return CPU_PCIE_DT_HALO_MAX_ROOT_PORT;
    default:
      return CPU_PCIE_ULT_ULX_MAX_ROOT_PORT;
  }
}

/**
  Get max link width.

  @param[in] RpBase    Root Port base address
  @retval Max link width
**/
UINT8
CpuPcieGetMaxLinkWidth (
  UINT64  RpBase
  )
{
  UINT8  LinkWidth;
  DEBUG ((DEBUG_INFO, "CpuPcieGetMaxLinkWidth Start!\n"));
  if (PciSegmentRead16 (RpBase + PCI_VENDOR_ID_OFFSET) == 0xFFFF) {
    LinkWidth = 0;
    DEBUG((DEBUG_INFO, "VendorId = %x so assign LinkWidth = %d\n", PciSegmentRead16 (RpBase + PCI_VENDOR_ID_OFFSET), LinkWidth));
    return LinkWidth;
  }
  LinkWidth = (UINT8) ((PciSegmentRead32 (RpBase + R_PCIE_LCAP) & B_PCIE_LCAP_MLW) >> B_PCIE_LCAP_MLW_OFFSET);
  if (GetCpuFamily() == CPUID_FULL_FAMILY_MODEL_ROCKETLAKE_ULT_ULX) { // For TGL - U/Y only one CPU PCIE Root port is present
    ASSERT (LinkWidth <= 4);
    if (LinkWidth > 4) {
      LinkWidth = 4;
    }
  } else { // For any SKU, CPU PCIe can only have a Maxlink width of 16.
      ASSERT (LinkWidth <= 16);
      if (LinkWidth > 16) {
        LinkWidth = 16;
      }
  }
  DEBUG ((DEBUG_INFO, "LinkWidth = %x\n", LinkWidth));
  DEBUG ((DEBUG_INFO, "CpuPcieGetMaxLinkWidth End!\n"));
  return LinkWidth;
}

/**
  Get Maximum CPU Pcie Controller Number

  @retval Maximum CPU Pcie Controller Number
**/
UINT8
GetMaxCpuPcieControllerNum (
  VOID
  )
{
  switch (GetCpuFamily()) {
    case EnumCpuRklUltUlx:
      return CPU_PCIE_ULT_ULX_MAX_CONTROLLER;
    case EnumCpuRklDtHalo:
      return CPU_PCIE_DT_HALO_MAX_CONTROLLER;
    default:
      return CPU_PCIE_ULT_ULX_MAX_CONTROLLER;
  }
}

/**
  Get CPU Pcie Controller Number from Root Port Number

  @retval CPU Pcie Controller Number
**/
UINT8
GetCpuPcieControllerNum (
  IN     UINT32        RpIndex
  )
{
  switch (RpIndex) {
    case 0:
      return CPU_PCIE_CONTROLLER0;
    case 1:
      return CPU_PCIE_CONTROLLER1;
    case 2:
    case 3:
      return CPU_PCIE_CONTROLLER2;
    default:
      return CPU_PCIE_CONTROLLER0;
  }
}

/**
Read PCD register and return true based on port configuration and disable bits

@param[in] RpIndex (0-based)

@return  TRUE if root port is enabled
**/
BOOLEAN
CpuPcieReadPcdReg (
  IN UINT32  RpIndex
)
{
  UINT32       SpxPcd;
  UINT32       MaxPciePortNum;
  MaxPciePortNum = GetMaxCpuPciePortNum ();
  for (RpIndex = 0; RpIndex < MaxPciePortNum; RpIndex++) {
    CpuPcieRpSbiRead32 (RpIndex, R_SA_SPX_PCR_PCD, &SpxPcd);
    if ((SpxPcd & (B_SA_SPX_PCR_PCD_P0D << RpIndex)) != 0) {
      return TRUE;
    }
  }
  return FALSE;
}


/**
  Check if a given Root Port is Multi VC

  @param[in] RpIndex (0-based)

  @return  TRUE if it is Multi VC
**/
BOOLEAN
IsRpMultiVc (
  IN  UINT32                   RpIndex
  )
{
  //
  // Note : PEG060 will be treated as controller 0 for all SKUs to maintain uniform coding and avoid CpuFamily check in all functions
  //
  if (RpIndex == 0) {
    return TRUE;
  }
  return FALSE;
}

/**
  Checks if PEG port is present

  @retval TRUE     PEG is presented
  @retval FALSE    PEG is not presented
**/
BOOLEAN
IsPegPresent (
  VOID
  )
{
  UINT64  PegBaseAddress;

  PegBaseAddress  = PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_PEG_BUS_NUM, SA_PEG_DEV_NUM, 0, 0);
  if (PciSegmentRead16 (PegBaseAddress) != 0xFFFF) {
    return TRUE;
  }
  return FALSE;
}

/**
  Get CPU Pcie Root Port Device and Function Number by Root Port physical Number

  @param[in]  RpNumber              Root port physical number. (0-based)
  @param[out] RpDev                 Return corresponding root port device number.
  @param[out] RpFun                 Return corresponding root port function number.

  @retval     EFI_SUCCESS           Root port device and function is retrieved
  @retval     EFI_INVALID_PARAMETER RpNumber is invalid
**/
EFI_STATUS
EFIAPI
GetCpuPcieRpDevFun (
  IN  UINTN   RpNumber,
  OUT UINTN   *RpDev,
  OUT UINTN   *RpFun
  )
{
  if (RpNumber > GetMaxCpuPciePortNum ()) {
    DEBUG ((DEBUG_ERROR, "GetCpuPcieRpDevFun invalid RpNumber %x", RpNumber));
    ASSERT (FALSE);
    return EFI_INVALID_PARAMETER;
  }

  switch (RpNumber) {
    case 0:
      *RpDev = 6;
      *RpFun = 0;
      break;
    case 1:
      *RpDev = 1;
      *RpFun = 0;
      break;
    case 2:
      *RpDev = 1;
      *RpFun = 1;
      break;
    case 3:
      *RpDev = 1;
      *RpFun = 2;
      break;
    default:
      *RpDev = 6;
      *RpFun = 0;
      break;
  }
  return EFI_SUCCESS;
}

/**
  Get Root Port physical Number by CPU Pcie Root Port base address

  @param[in]  RpBase                Root Port pci segment base address.

  @return     Corresponding physical Root Port index (0-based)
**/
UINT32
EFIAPI
GetCpuPcieRpNumber (
  IN  UINT64  RpBase
  )
{
  return (PciSegmentRead32 (RpBase + R_PCIE_LCAP) >> B_PCIE_LCAP_PN_OFFSET) -1;
}

/**
  Gets pci segment base address of PCIe root port.

  @param RpIndex    Root Port Index (0 based)

  @return PCIe port base address.
**/
UINT64
CpuPcieBase (
  IN  UINT32   RpIndex
  )
{
  UINTN   RpDevice;
  UINTN   RpFunction;
  GetCpuPcieRpDevFun (RpIndex, &RpDevice, &RpFunction);
  return PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_MC_BUS, (UINT32) RpDevice, (UINT32) RpFunction, 0);
}

/**
  Determines whether CPU is supported Pciex16.

  @return TRUE if CPU is supported, FALSE otherwise
**/
BOOLEAN
IsCpuPciex16Supported (
  VOID
  )
{
  if (GetCpuFamily() == CPUID_FULL_FAMILY_MODEL_ROCKETLAKE_DT_HALO) {
    return TRUE;
  } else {
    return FALSE;
  }
}

/**
  Get CPU Pcie SIP version

  @param[in] RpIndex    Root Port Index (0 based)
  @retval CPU SIP version
**/
UINT8
EFIAPI
GetCpuPcieSipInfo (
  IN     UINT32        RpIndex
  )
{
  return PCIE_SIP16;
}

/**
  This function returns PID according to PCIe controller index

  @param[in] ControllerIndex     PCIe controller index

  @retval CPU_SB_DEVICE_PID    Returns PID for SBI Access
**/
CPU_SB_DEVICE_PID
GetCpuPcieControllerSbiPid (
  IN  UINT32  ControllerIndex
  )
{
//
// Note : PEG060 will be treated as controller 0 for all SKUs to maintain uniform coding and avoid CpuFamily check in all functions
//
  switch(ControllerIndex){
    case 0:
      return CPU_SB_PID_PEG60;
    case 1:
      return CPU_SB_PID_PEG10;
    case 2:
      return CPU_SB_PID_PEG11_12;
    default:
      ASSERT(FALSE);
      return CPU_SB_PID_PEG60;
  }
}

/**
  This function returns PID according to Root Port Number

  @param[in] RpIndex     Root Port Index (0-based)

  @retval CPU_SB_DEVICE_PID    Returns PID for SBI Access
**/
CPU_SB_DEVICE_PID
GetCpuPcieRpSbiPid (
  IN  UINTN  RpIndex
  )
{
//
// Note : PEG060 will be treated as controller 0 for all SKUs to maintain uniform coding and avoid CpuFamily check in all functions
//
  switch(RpIndex){
    case 0:
      return CPU_SB_PID_PEG60;
    case 1:
      return CPU_SB_PID_PEG10;
    case 2:
    case 3:
      return CPU_SB_PID_PEG11_12;
    default:
      ASSERT(FALSE);
      return CPU_SB_PID_PEG60;
  }
}

/**
  Get max CPU PCIE lanes.

  @retval Max lanes
**/
UINT8
CpuPcieGetMaxLanes (
  )
{
  CPU_FAMILY  CpuFamily;
  CpuFamily = GetCpuFamily ();

  if (CpuFamily == CPUID_FULL_FAMILY_MODEL_ROCKETLAKE_ULT_ULX) {
    return  MAX_CPU_PCIE_LANES_ULT_ULX;
  } else if (CpuFamily == CPUID_FULL_FAMILY_MODEL_ROCKETLAKE_DT_HALO) {
    return  MAX_CPU_PCIE_LANES_DT_HALO;
  }
  return 0;
}

/**
  This function decides if a RxFlow control change is required and returns a boolean value.

  @param[in] RpIndex     Root Port Index (0-based)

  @return TRUE if RpIndex is 0
**/
BOOLEAN
IsRxFlowControlChangeRequired (
  IN  UINT32  RpIndex
  )
{
  if (RpIndex == 0) {
    return TRUE;
  }
  return FALSE;
}

/**
  This function returns FIA PID according to Root Port Number

  @param[in] RpIndex     Root Port Index (0-based)

  @retval CPU_SB_DEVICE_PID    Returns PID for SBI Access
**/
CPU_SB_DEVICE_PID
GetCpuPcieFiaSbiPid (
  IN  UINTN  RpIndex
  )
{
  switch(RpIndex){
    case 0:
      return CPU_SB_PID_PCIE_FIAx4;
    case 1:
      return CPU_SB_PID_PCIE_FIAx16;
    case 2:
    case 3:
      return 0xFF;
    default:
      ASSERT(FALSE);
      return CPU_SB_PID_PCIE_FIAx4;
  }
}

/**
  This function sets MCHBAR 0x5DA8[3] which will allow PEG controllers to power gate
**/
VOID
SocSpecificPowerGating (
  )
{
  UINT64_STRUCT      MchBar;

  MchBar.Data32.High = PciSegmentRead32 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_MC_BUS, 0, 0, R_SA_MCHBAR + 4));
  MchBar.Data32.Low  = PciSegmentRead32 (PCI_SEGMENT_LIB_ADDRESS (SA_SEG_NUM, SA_MC_BUS, 0, 0, R_SA_MCHBAR));
  MchBar.Data       &= (UINT64) ~BIT0;

  DEBUG ((DEBUG_INFO, "Set BIOS_RESET_CPL to Power Gating PEG\n"));
  MmioOr32 ((UINTN) MchBar.Data + R_SA_MCHBAR_BIOS_RESET_CPL_OFFSET, BIT3);
}

/**
  This function keeps PEG10 enable when PEG11/PEG12 has endpoint connected
  @param[in] RpDisableMask  mask of rootprots that don't need to be considered

  @retval mask of rootprots that don't need to be considered
**/
UINT32
CpuPcieFunction0RemapEnable (
IN UINT32     RpDisableMask
  )
{
  if ((RpDisableMask & (BIT0 << 2)) && (RpDisableMask & (BIT0 << 3))) {
    return RpDisableMask;
  } else {
    RpDisableMask &= 0xFFFFFFFD;
    return RpDisableMask;
  }
}

