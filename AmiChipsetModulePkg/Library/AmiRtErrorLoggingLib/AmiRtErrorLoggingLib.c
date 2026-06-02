//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiRtErrorLoggingLib.c
    Runtime Error Logging Miscellaneous functions Library implementation

*/

#include <Token.h>
#include <Pci.h>
#include <Nb.h>
#include <AmiPchRegsLpc.h>
#include <Library/PciLib.h>
#include <Library/DebugLib.h>
#include <Library/SbCspLib.h>
#include <Library/AmiChipsetIoLib.h>
#include <Library/AmiCmosLib.h>
#include <AmiPchRegsPmc.h>
#include <Register/CpuPcieRegs.h>
#include <Library/CpuPlatformLib.h>

typedef struct {
    UINT8  Bus;
    UINT8  Dev;
    UINT8  Fun;
    UINT8  Reg;
} DEVICES_PCI_LIST;

DEVICES_PCI_LIST NBPciBridge[] = {
    { PCIEBRN_BUS, PCIEBRN_DEV,      PCIEBRN_FUN,      PCI_VID },
    { PCIEBRN_BUS, PCIEBRN_DEV,      PCIEBRN_FUN1,     PCI_VID },
    { PCIEBRN_BUS, PCIEBRN_DEV,      PCIEBRN_FUN2,     PCI_VID },
    { PCIEBRN_BUS, SA_PEG6_DEV_NUM,  SA_PEG6_FUN_NUM,  PCI_VID },
    { 0xFF,        0xFF,             0xFF,             0 }
};

UINTN NBPciBridgeCount = sizeof(NBPciBridge) / sizeof(DEVICES_PCI_LIST);


/**
    The function will check PCIE error event.

    @param ErrorSourceId Pointer to ErrorSourceId data

    @retval Address where the error event generated.
    @retval Other No ECC error event

**/

UINT32
GetNbPcieContext(
    UINT32  *ErrorSourceId
)
{
    UINT8      Index;
    UINT8      PegBus;
    UINT8      PegDev;
    UINT8      PegFun;
    UINT32     DevBaseAddr = 0;
    UINT32     RootErrorStatus;
    UINT32     CurrentErrorSourceId;

    for (Index = 0; Index < NBPciBridgeCount; Index++) {
        PegBus = NBPciBridge[Index].Bus;
        PegDev = NBPciBridge[Index].Dev;
        PegFun = NBPciBridge[Index].Fun;

        if (READ_PCI32(PegBus, PegDev, PegFun, 0) == 0xFFFFFFFF) {
            continue;
        }

        if(IsCmlCpu () && (PegDev == SA_PEG6_DEV_NUM)) {
            continue;
        }

        if(((READ_PCI16(PegBus, PegDev, PegFun, PCI_CMD) & (BIT6 | BIT8)) == (BIT6 | BIT8)) &&
          (((READ_PCI16(PegBus, PegDev, PegFun, PCI_STS) & (BIT8 | BIT14 | BIT15)) != 0) ||
           ((READ_PCI16(PegBus, PegDev, PegFun, PCI_SECSTATUS) & (BIT8 | BIT14 | BIT15)) != 0))) {
            DevBaseAddr = (UINT32)NB_PCIE_CFG_ADDRESS(PegBus, PegDev, PegFun, PCI_VID);
        }
        // Check PEG Root Error Status
        // BIT6 FEMR: Fatal Error Messages Received:
        // BIT5 NFEMR: Non-Fatal Error Messages Received:
        // BIT4 FUF: First Uncorrectable Fatal:
        // BIT3 MEFNR: Multiple ERR_FATAL/NONFATAL Received:
        // BIT2 EFNFR: ERR_FATAL/NONFATAL Received: Set when either a fatal or a non-fatal 
        // error message is received and this bit is not already set.
        // BIT1 MECR: Multiple ERR_COR Received:
        // BIT0 ECR: ERR_COR Received: Set when a correctable error message is received and 
        // this bit is not already set.
        if (IsCmlCpu ()){
            RootErrorStatus = READ_PCI32(PegBus, PegDev, PegFun, 0x1F0);
        } else{
            RootErrorStatus = READ_PCI32(PegBus, PegDev, PegFun, R_PCIE_RES);
        }

        if (RootErrorStatus & 0x7F) {
            DevBaseAddr = (UINT32)NB_PCIE_CFG_ADDRESS(PegBus, PegDev, PegFun, PCI_VID);
        }
        if (ErrorSourceId != NULL) {
            // PEG Error Source Identification Offset 1F4h
            if (IsCmlCpu ()){
                CurrentErrorSourceId = READ_PCI32(PegBus, PegDev, PegFun, 0x1F4);
            } else{
                // PEG Error Source Identification Offset 134h
                CurrentErrorSourceId = READ_PCI32(PegBus, PegDev, PegFun, R_PCIE_ESID);
            }

            if (CurrentErrorSourceId != *ErrorSourceId) {
                DevBaseAddr = (UINT32)NB_PCIE_CFG_ADDRESS(PegBus, PegDev, PegFun, PCI_VID);
                *ErrorSourceId = CurrentErrorSourceId;
            }
        }
        
  }
  return DevBaseAddr;
}

/**
    Generate NmiNow.
    
    @param VOID

    @retval VOID

**/

EFI_STATUS
ElogGenerateNmiNow(
    VOID
)
{
    UINT16          SaveNmi2SmiEn;
    UINT8           SavePort70;

    // Read the NMI2SMI_EN bit, save it for future restore
    SaveNmi2SmiEn = READ_IO16_TCO (R_TCO_IO_TCO1_CNT);

    // Set the NMI2SMI_EN bit to 0
    RESET_IO16_TCO (R_TCO_IO_TCO1_CNT, B_TCO_IO_TCO1_CNT_NMI2SMI_EN);

    SavePort70 = ReadPort70h();

    // Enable NMI_EN
    WRITE_IO8(CMOS_ADDR_PORT, (SavePort70 & ~B_PCH_IO_NMI_EN_NMI_EN));

    // Set NMI_NOW = 1
    SET_IO16_TCO(R_TCO_IO_TCO1_CNT, B_TCO_IO_TCO1_CNT_NMI_NOW);

    // Clear NMI_NOW = 0 by writing 1 to NMI_NOW bit
    SET_IO16_TCO(R_TCO_IO_TCO1_CNT, B_TCO_IO_TCO1_CNT_NMI_NOW);

    // Restore NMI2SMI_EN
    WRITE_IO16_TCO(R_TCO_IO_TCO1_CNT, SaveNmi2SmiEn);

    // Clear the DMISERR_STS bit, bit 12
    WRITE_IO16_TCO(R_TCO_IO_TCO1_STS, B_TCO_IO_TCO1_STS_DMISERR);

    // Clear the NMI2SMI_STS bit if set
    if ((READ_IO16_TCO(R_TCO_IO_TCO1_STS)) & B_TCO_IO_TCO1_STS_NMI2SMI) {
      // check port 0x61
      if (READ_IO8(R_PCH_IO_NMI_SC) & B_PCH_IO_NMI_SC_SERR_NMI_STS) {
          SET_IO8(R_PCH_IO_NMI_SC, B_PCH_IO_NMI_SC_PCI_SERR_EN);
          RESET_IO8(R_PCH_IO_NMI_SC, B_PCH_IO_NMI_SC_PCI_SERR_EN);
      }
    }

    // Restore NMI_EN
    WRITE_IO8(CMOS_ADDR_PORT, SavePort70);

    return EFI_SUCCESS;
}
