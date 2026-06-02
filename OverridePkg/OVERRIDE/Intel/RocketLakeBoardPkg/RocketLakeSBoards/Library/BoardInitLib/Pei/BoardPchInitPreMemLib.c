/** @file
 Source code for the board PCH configuration Pcd init functions for Pre-Mmeory Init phase.

@copyright
  INTEL CONFIDENTIAL
  Copyright 2015 - 2020 Intel Corporation.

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

@par Specification Reference:
**/

#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/PcdLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>

#include <Library/PreSiliconEnvDetectLib.h>
#include <Include/PlatformBoardId.h>
//#include <PlatformBoardConfig.h>        // for USB 20 AFE & Root Port Clk Info.
#include <GpioTableRklSPostMem.h>
#include <GpioTableRklSPreMem.h>

#include <Library/BoardConfigLib.h>
//#include "PchUsb2PhyTuningTable.h"
#include "PchUsbOcMappingTable.h"
#include <Library/CpuPlatformLib.h>
//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu >>++
#include <Ppi/ReadOnlyVariable2.h>
#include <SetupVariable.h>
#include <Library/BaseMemoryLib.h>
#include <Library/PeiServicesLib.h>
//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu <<++
/**
  Board Root Port Clock Info configuration init function for PEI pre-memory phase.

  @retval EFI_SUCCESS   The function completed successfully.
**/
EFI_STATUS
RklSRootPortClkInfoInit (
  VOID
  )
{
  PCD64_BLOB Clock[PCH_MAX_PCIE_CLOCKS];
  UINT32     Index;
  UINT16     BoardId;
  UINT16     BomId;
  BoardId =  PcdGet16 (PcdBoardId);
  BomId =  PcdGet16 (PcdBoardBomId);
//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu >>++
  EFI_PEI_READ_ONLY_VARIABLE2_PPI   *VariableServices;
  UINTN                             VarSize;
  SETUP_DATA                        SetupData;
  EFI_STATUS                        Status = EFI_SUCCESS;
//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu <<++

//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu >>++
  ZeroMem(&SetupData, sizeof(SETUP_DATA));
  Status = PeiServicesLocatePpi(
             &gEfiPeiReadOnlyVariable2PpiGuid,
             0,
             NULL,
             (VOID **)&VariableServices
             );
  ASSERT_EFI_ERROR(Status);

  if (EFI_ERROR(Status)) {
    DEBUG((DEBUG_INFO, "Variable2 Services fail%r\n", Status));
    return Status;
  }
//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu <<++
  //
  // The default clock assignment will be FREE_RUNNING, which corresponds to PchClockUsageUnspecified
  // This is safe but power-consuming setting. If Platform code doesn't contain port-clock map for a given board,
  // the clocks will keep on running anyway, allowing PCIe devices to operate. Downside is that clocks will
  // continue to draw power. To prevent this, remember to provide port-clock map for every board.
  //
  for (Index = 0; Index < PCH_MAX_PCIE_CLOCKS; Index++) {
    Clock[Index].PcieClock.ClkReqSupported = TRUE;
    Clock[Index].PcieClock.ClockUsage = FREE_RUNNING;
  }

  //
  // Assign ClkReq signal to root port. (Base 0)
  // For LP, Set 0 - 6
  // For H,  Set 0 - 15
  // Note that if GbE is enabled, ClkReq assigned to GbE will not be available for Root Port.
  //
  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu >>--
//remove CRB06 porting
      Clock[ 0].PcieClock.ClockUsage = PCIE_PEG + 2;  // CPU PEG11
      Clock[ 1].PcieClock.ClockUsage = LAN_CLOCK;     // Jacksonville
      Clock[ 2].PcieClock.ClockUsage = PCIE_PCH + 16; // M.2 SSD
      Clock[ 3].PcieClock.ClockUsage = PCIE_PEG + 0;  // CPU Pcie 1x4 for M.2 SSD
      Clock[ 4].PcieClock.ClockUsage = PCIE_PCH + 8;  // Pcie 1x4
      Clock[ 5].PcieClock.ClockUsage = PCIE_PCH + 20; // Pcie 1x4
      Clock[ 6].PcieClock.ClockUsage = PCIE_PCH + 4;  // 1x4 to U2
      Clock[ 7].PcieClock.ClockUsage = PCIE_PEG + 1;  // CPU PEG10
      Clock[ 8].PcieClock.ClockUsage = PCIE_PCH + 2;  // Gbe LAN Foxville
      Clock[ 9].PcieClock.ClockUsage = PCIE_PEG + 3;  // CPU PEG12
      Clock[10].PcieClock.ClockUsage = PCIE_PCH + 3;  // M.2 WLAN
      Clock[11].PcieClock.ClockUsage = NOT_USED;
      Clock[12].PcieClock.ClockUsage = NOT_USED;
      Clock[13].PcieClock.ClockUsage = NOT_USED;
      Clock[14].PcieClock.ClockUsage = NOT_USED;
      Clock[15].PcieClock.ClockUsage = NOT_USED;
      if (IsCmlCpu ()) {
        Clock[ 0].PcieClock.ClockUsage = PCIE_PEG + 1;
        Clock[ 3].PcieClock.ClockUsage = NOT_USED;
        Clock[ 7].PcieClock.ClockUsage = PCIE_PEG + 0;
        Clock[ 9].PcieClock.ClockUsage = PCIE_PEG + 2;
      }
//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu <<--
      break;

    case BoardIdRklSPciex8x4x4Rvp:
      Clock[ 0].PcieClock.ClockUsage = PCIE_PEG + 3;  // CPU PEG12
      Clock[ 1].PcieClock.ClockUsage = LAN_CLOCK;     // Jacksonville
      Clock[ 2].PcieClock.ClockUsage = PCIE_PCH + 16; // M.2 SSD
      Clock[ 3].PcieClock.ClockUsage = PCIE_PEG + 0;  // CPU Pcie 1x4 for M.2 SSD
      Clock[ 4].PcieClock.ClockUsage = PCIE_PCH + 8;  // Pcie 1x4
      Clock[ 5].PcieClock.ClockUsage = PCIE_PCH + 20; // Pcie 1x4
      Clock[ 6].PcieClock.ClockUsage = PCIE_PCH + 4;  // 1x4 to U2
      Clock[ 7].PcieClock.ClockUsage = PCIE_PEG + 1;  // CPU PEG10
      Clock[ 8].PcieClock.ClockUsage = PCIE_PCH + 2;  // Gbe LAN Foxville
      Clock[ 9].PcieClock.ClockUsage = PCIE_PEG + 2;  // CPU PEG11
      Clock[10].PcieClock.ClockUsage = PCIE_PCH + 3;  // M.2 WLAN
      Clock[11].PcieClock.ClockUsage = NOT_USED;
      Clock[12].PcieClock.ClockUsage = NOT_USED;
      Clock[13].PcieClock.ClockUsage = NOT_USED;
      Clock[14].PcieClock.ClockUsage = NOT_USED;
      Clock[15].PcieClock.ClockUsage = NOT_USED;
      if (IsCmlCpu ()) {
        Clock[ 0].PcieClock.ClockUsage = PCIE_PEG + 2;
        Clock[ 3].PcieClock.ClockUsage = NOT_USED;
        Clock[ 7].PcieClock.ClockUsage = PCIE_PEG + 0;
        Clock[ 9].PcieClock.ClockUsage = PCIE_PEG + 1;
      }
      break;

    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu >>++
//EIP581349 [USI][Lenovo-AIO][M90a-2] 0CA NO SEE AMD DRIVER >>*
//      Clock[ 0].PcieClock.ClockUsage = FREE_RUNNING;  // dGPU       //EIP577839 [USI][Lenovo-AIO][M90a2] M90a-2 NVMe M.2 SSD performance is too low --
//        Clock[ 0].PcieClock.ClockUsage = PCIE_PEG + 1;  // CPU PEG10  //EIP577839 [USI][Lenovo-AIO][M90a2] M90a-2 NVMe M.2 SSD performance is too low ++
        Clock[ 0].PcieClock.ClockUsage = FREE_RUNNING;
//EIP581349 [USI][Lenovo-AIO][M90a-2] 0CA NO SEE AMD DRIVER <<*   
        Clock[ 1].PcieClock.ClockUsage = NOT_USED;
        Clock[ 2].PcieClock.ClockUsage = NOT_USED;
        Clock[ 3].PcieClock.ClockUsage = NOT_USED;
//      Clock[ 4].PcieClock.ClockUsage = FREE_RUNNING;  // CPU Pcie 1x4 for M.2 SSD  //EIP577839 [USI][Lenovo-AIO][M90a2] M90a-2 NVMe M.2 SSD performance is too low --
        Clock[ 4].PcieClock.ClockUsage = PCIE_PEG + 2;  // CPU PEG11                 //EIP577839 [USI][Lenovo-AIO][M90a2] M90a-2 NVMe M.2 SSD performance is too low ++
        Clock[ 5].PcieClock.ClockUsage = NOT_USED;  
        Clock[ 6].PcieClock.ClockUsage = LAN_CLOCK;  // Jacksonville
        Clock[ 7].PcieClock.ClockUsage = PCIE_PCH + 6;  // M.2 WLAN
        Clock[ 8].PcieClock.ClockUsage = NOT_USED;  
        Clock[ 9].PcieClock.ClockUsage = NOT_USED;  
        Clock[10].PcieClock.ClockUsage = NOT_USED;  
        Clock[11].PcieClock.ClockUsage = NOT_USED;
        Clock[12].PcieClock.ClockUsage = NOT_USED;
        Clock[13].PcieClock.ClockUsage = NOT_USED;
        Clock[14].PcieClock.ClockUsage = NOT_USED;
        Clock[15].PcieClock.ClockUsage = NOT_USED;
        if (IsCmlCpu ()) {
            //Clock[ 4].PcieClock.ClockUsage = PCIE_PCH + 20; // Pcie 1x4 for M.2 SSD
        }
        VarSize = sizeof(SETUP_DATA);
        Status = VariableServices->GetVariable(
                VariableServices,
                L"Setup",
                &gSetupVariableGuid,
                NULL,
                &VarSize,
                &SetupData
        );
        if (!EFI_ERROR(Status)) {
            if((SetupData.OemBoardID == 2)||(SetupData.OemBoardID == 4)){
                Clock[ 4].PcieClock.ClockUsage = PCIE_PCH + 20; // Pcie 1x4 for M.2 SSD
                Clock[ 6].PcieClock.ClockUsage = PCIE_PCH + 4;  // RTK LAN
            }
            if(SetupData.GpuDetect == 0){ //dGpu not exist, disable clock assignment
                Clock[ 0].PcieClock.ClockUsage = PCIE_PEG + 1;  // CPU PEG10  //EIP583413 [Lenovo][USI][M90A-2][Workshop] Prework for Modern Standby*
            }
        }
        break;
      /*
      Clock[ 0].PcieClock.ClockUsage = PCIE_PEG + 3;  // CPU PEG12
      Clock[ 1].PcieClock.ClockUsage = LAN_CLOCK;     // Jacksonville
      Clock[ 2].PcieClock.ClockUsage = PCIE_PCH + 16; // M.2 SSD
      Clock[ 3].PcieClock.ClockUsage = PCIE_PEG + 0;  // CPU Pcie 1x4 for M.2 SSD
      Clock[ 4].PcieClock.ClockUsage = PCIE_PCH + 8;  // Pcie 1x4
      Clock[ 5].PcieClock.ClockUsage = PCIE_PCH + 20; // Pcie 1x4
      Clock[ 6].PcieClock.ClockUsage = NOT_USED;
      Clock[ 7].PcieClock.ClockUsage = PCIE_PEG + 1;  // CPU PEG10
      Clock[ 8].PcieClock.ClockUsage = PCIE_PCH + 4;  // Gbe LAN Foxville
      Clock[ 9].PcieClock.ClockUsage = PCIE_PEG + 2;  // CPU PEG11
      Clock[10].PcieClock.ClockUsage = PCIE_PCH + 5;  // M.2 WLAN
      Clock[11].PcieClock.ClockUsage = NOT_USED;
      Clock[12].PcieClock.ClockUsage = NOT_USED;
      Clock[13].PcieClock.ClockUsage = NOT_USED;
      Clock[14].PcieClock.ClockUsage = NOT_USED;
      Clock[15].PcieClock.ClockUsage = NOT_USED;
      if (IsCmlCpu ()) {
        Clock[ 0].PcieClock.ClockUsage = PCIE_PEG + 2;
        Clock[ 3].PcieClock.ClockUsage = NOT_USED;
        Clock[ 7].PcieClock.ClockUsage = PCIE_PEG + 1;
        Clock[ 9].PcieClock.ClockUsage = PCIE_PEG + 0;
      }       
      break;*/ 
//EIP562310 [USI][Lenovo-AIO][M90a-2] RKL CPU no PEG Port page in BIOS setup menu <<++
    case BoardIdRklSUdimmAep:
      Clock[ 0].PcieClock.ClockUsage = PCIE_PCH + 3;
      Clock[ 1].PcieClock.ClockUsage = NOT_USED;
      Clock[ 2].PcieClock.ClockUsage = PCIE_PCH + 12; // M.2 SSD1
      Clock[ 3].PcieClock.ClockUsage = PCIE_PEG + 0;  // CPU Pcie 1x4 for M.2 SSD
      Clock[ 4].PcieClock.ClockUsage = PCIE_PCH + 16; // M.2 SSD2
      Clock[ 5].PcieClock.ClockUsage = PCIE_PCH + 20; // Tbt fp
      Clock[ 6].PcieClock.ClockUsage = PCIE_PCH + 4;  // Tbt bp
      Clock[ 7].PcieClock.ClockUsage = PCIE_PEG + 1;  // 1x16 or 1x8 or 1x4 Pcie
      Clock[ 8].PcieClock.ClockUsage = PCIE_PCH + 9;  // Gbe LAN Foxville
      Clock[ 9].PcieClock.ClockUsage = NOT_USED;
      Clock[10].PcieClock.ClockUsage = NOT_USED;
      Clock[11].PcieClock.ClockUsage = NOT_USED;
      Clock[12].PcieClock.ClockUsage = NOT_USED;
      Clock[13].PcieClock.ClockUsage = NOT_USED;
      Clock[14].PcieClock.ClockUsage = NOT_USED;
      Clock[15].PcieClock.ClockUsage = NOT_USED;
      break;
    case BoardIdRklSOcUdimmRvp:
      Clock[ 0].PcieClock.ClockUsage = PCIE_PEG + 1;   // 1x16
      Clock[ 1].PcieClock.ClockUsage = PCIE_PCH + 0;   // x1 PCIe Slot
      Clock[ 2].PcieClock.ClockUsage = NOT_USED;
      Clock[ 3].PcieClock.ClockUsage = PCIE_PCH + 20;  // PCI x4 Slot
      Clock[ 4].PcieClock.ClockUsage = PCIE_PEG + 0;   // CPU M.2 as default
      Clock[ 5].PcieClock.ClockUsage = LAN_CLOCK;      // Jacksonville
      Clock[ 6].PcieClock.ClockUsage = PCIE_PCH + 4;   // U.2
      Clock[ 7].PcieClock.ClockUsage = PCIE_PEG + 2;   // 2x8
      Clock[ 8].PcieClock.ClockUsage = NOT_USED;
      Clock[ 9].PcieClock.ClockUsage = NOT_USED;
      Clock[10].PcieClock.ClockUsage = NOT_USED;
      Clock[11].PcieClock.ClockUsage = NOT_USED;
      Clock[12].PcieClock.ClockUsage = NOT_USED;
      Clock[13].PcieClock.ClockUsage = NOT_USED;
      Clock[14].PcieClock.ClockUsage = NOT_USED;
      Clock[15].PcieClock.ClockUsage = NOT_USED;
      //
      //OC board Bom Id 1 use external clock for PEG slots
      //
      if (BomId == BomIdRklSOcUdimmRvpDcc) {
        Clock[ 0].PcieClock.ClockUsage = NOT_USED;
        Clock[ 4].PcieClock.ClockUsage = NOT_USED;
        Clock[ 7].PcieClock.ClockUsage = NOT_USED;
      }
      break;
    default:
      Clock[ 0].PcieClock.ClockUsage = NOT_USED;
      Clock[ 1].PcieClock.ClockUsage = NOT_USED;
      Clock[ 2].PcieClock.ClockUsage = NOT_USED;
      Clock[ 3].PcieClock.ClockUsage = NOT_USED;
      Clock[ 4].PcieClock.ClockUsage = NOT_USED;
      Clock[ 5].PcieClock.ClockUsage = NOT_USED;
      Clock[ 6].PcieClock.ClockUsage = NOT_USED;
      Clock[ 7].PcieClock.ClockUsage = NOT_USED;
      Clock[ 8].PcieClock.ClockUsage = NOT_USED;
      Clock[ 9].PcieClock.ClockUsage = NOT_USED;
      Clock[10].PcieClock.ClockUsage = NOT_USED;
      Clock[11].PcieClock.ClockUsage = NOT_USED;
      Clock[12].PcieClock.ClockUsage = NOT_USED;
      Clock[13].PcieClock.ClockUsage = NOT_USED;
      Clock[14].PcieClock.ClockUsage = NOT_USED;
      Clock[15].PcieClock.ClockUsage = NOT_USED;
      break;
  }

  PcdSet64S (PcdPcieClock0,  Clock[ 0].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock1,  Clock[ 1].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock2,  Clock[ 2].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock3,  Clock[ 3].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock4,  Clock[ 4].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock5,  Clock[ 5].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock6,  Clock[ 6].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock7,  Clock[ 7].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock8,  Clock[ 8].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock9,  Clock[ 9].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock10, Clock[10].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock11, Clock[11].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock12, Clock[12].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock13, Clock[13].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock14, Clock[14].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over
  PcdSet64S (PcdPcieClock15, Clock[15].Blob); // @todo Those individual PCDs should probably be replaced with something like a VOID* that can be iterated over

  return EFI_SUCCESS;
}

/**
  Board USB related configuration init function for PEI pre-memory phase.

  @param[in]  VOID

  @retval EFI_SUCCESS   The function completed successfully.
**/
EFI_STATUS
RklSUsbConfigInit (
  VOID
  )
{
  USB_OC_MAP_TABLE   *Usb2OcMappingTable;
  USB_OC_MAP_TABLE   *Usb3OcMappingTable;
  UINT16             BoardId;

  BoardId = PcdGet16 (PcdBoardId);

  //
  // USB2 PHY settings.
  //
  PcdSet32S (PcdUsb2PhyTuningTable, (UINT32) &mUsb2PhyTuningTable);

  //
  // USB Port Over Current Pin
  //
  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSPciex8x4x4Rvp:
      Usb2OcMappingTable = &mRklSUsb2OverCurrentMappingTable;
      Usb3OcMappingTable = &mRklSUdimmUsb3OverCurrentMappingTable;
      break;
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
      Usb2OcMappingTable = &mRklSUsb2OverCurrentMappingTable;
      Usb3OcMappingTable = &mRklSSodimmUsb3OverCurrentMappingTable;
      break;
    case BoardIdRklSUdimmAep:
      Usb2OcMappingTable = &mRklSAepUsb2OverCurrentMappingTable;
      Usb3OcMappingTable = &mRklSSodimmAepUsb3OverCurrentMappingTable;
      break;
    case BoardIdRklSOcUdimmRvp:
      Usb2OcMappingTable = &mRklSOcUsb2OverCurrentMappingTable;
      Usb3OcMappingTable = &mRklSOcUsb3OverCurrentMappingTable;
      break;
    default:
      Usb2OcMappingTable = &mUsb2OverCurrentMappingTable;
      Usb3OcMappingTable = &mUsb3OverCurrentMappingTable;
      break;
  }

  PcdSet32S (PcdUsb2OverCurrentPinTable, (UINT32) Usb2OcMappingTable);
  PcdSet32S (PcdUsb3OverCurrentPinTable, (UINT32) Usb3OcMappingTable);

  return EFI_SUCCESS;
}

/**
  Board GPIO Group Tier configuration init function for PEI pre-memory phase.

  @param[in]  VOID.

  @retval EFI_SUCCESS   The function completed successfully.
**/
VOID
RklSGpioGroupTierInit (
  VOID
  )
{
  //
  // GPIO Group Tier
  //
  PcdSet32S (PcdGpioGroupToGpeDw0, 0);
  PcdSet32S (PcdGpioGroupToGpeDw1, 0);
  PcdSet32S (PcdGpioGroupToGpeDw2, 0);

  return;
}

/**
  GPIO init function for PEI pre-memory phase.

  @param[in]  VOID.

  @retval EFI_SUCCESS   The function completed successfully.
**/
EFI_STATUS
RklSGpioTablePreMemInit (
  VOID
  )
{
  EFI_STATUS         Status = EFI_SUCCESS;
  UINT16             BoardId;

  BoardId = PcdGet16 (PcdBoardId);
  //
  // GPIO Table Init, Update PreMem GPIO table to PcdBoardGpioTablePreMem
  //
  switch (BoardId) {
    case BoardIdRklSUdimm4Erb:
    case BoardIdRklSUdimm4Rvp:
    case BoardIdRklSUdimm6Erb:
    case BoardIdRklSUdimm6Rvp:
    case BoardIdRklSPciex8x4x4Rvp:
    case BoardIdRklSSodimmErb:
    case BoardIdRklSSodimmRvp:
      if (IsSimicsEnvironment()) {
        DEBUG ((DEBUG_INFO, "Simics Environment : GpioTablePreMemRklSDdr4Simics Update\n"));
        ConfigureGpioTabletoPCD (mGpioTablePreMemRklSDdr4Simics, PRE_MEM);
      } else {
        PcdSet32S (PcdBoardGpioTableWwanOnEarlyPreMem, (UINTN) mGpioTableRklSDdr4WwanOnEarlyPreMem);
        PcdSet16S (PcdBoardGpioTableWwanOnEarlyPreMemSize, sizeof (mGpioTableRklSDdr4WwanOnEarlyPreMem) / sizeof (GPIO_INIT_CONFIG));
        PcdSet32S (PcdBoardGpioTableWwanOffEarlyPreMem, (UINTN) mGpioTableRklSDdr4WwanOffEarlyPreMem);
        PcdSet16S (PcdBoardGpioTableWwanOffEarlyPreMemSize, sizeof (mGpioTableRklSDdr4WwanOffEarlyPreMem) / sizeof (GPIO_INIT_CONFIG));
        ConfigureGpioTabletoPCD (mGpioTablePreMemRklSDdr4, PRE_MEM);
      }
      break;

    case BoardIdRklSOcUdimmRvp:
    case BoardIdRklSUdimmAep:
    default:
      break;
  }
  return Status;
}
