//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbPei.c
    This file contains code for Template Southbridge initialization
    in the PEI stage

**/

// Module specific Includes
#include <Token.h>
#include <AmiPeiLib.h>
#include <Setup.h>
#include <Sb.h>
#include <Library/SbCspLib.h>
#include <Guid/Rtc.h>
#include <Guid/AmiCspGlobalNvs.h>
// Produced/used PPI interfaces
#include <Ppi/PciCfg2.h>
#include <Ppi/CpuIo.h>
#include <Ppi/Stall.h>
#include <Ppi/NbPpi.h>
#include <Ppi/SbPpi.h>
#include <Ppi/EndOfPeiPhase.h>
#include <Ppi/AmiUsbChipInitPpi.h>
#include <IndustryStandard/Pci30.h>
#include <Library/PchInfoLib.h>
#include <Library/DebugLib.h>
#include <Library/PmcLib.h>
#include <Library/BaseLib.h>
#include <Library/ResetSystemLib.h>
#include <Library/SiPolicyLib.h>
#include <Library/PchPciBdfLib.h>
#include <Library/PcdLib.h>
#include <Register/UsbRegs.h>
#include <Register/RtcRegs.h>
#include <PolicyUpdateMacro.h>
#include <SetupVariable.h>
#include <Library/PciSegmentLib.h>

#if FixedPcdGetBool(PcdFspModeSelection) == 1
#include <FspmUpd.h>
#endif

#if SB_RESET_PPI_SUPPORT
#include <Ppi/Reset.h>
#endif

#if WdtPei_SUPPORT
#include "Ppi/Wdt.h"
#endif

#include <Ppi/Capsule.h>    //CAPSULE20
#include <Guid/CapsuleVendor.h>

#if defined AhciRecovery_SUPPORT && AhciRecovery_SUPPORT
#include <Ppi/AhciControllerRecovery.h>
#endif

#if defined(POST_TIME_TUNING_SUPPORT) && POST_TIME_TUNING_SUPPORT && SUPPORT_RAID_DRIVER
#include <Pci.h>
#include <FastBoot2.h>
#endif
#include <Library/SataSocLib.h>
#include <PcieRegs.h>
#include <Register/GbeRegs.h>

#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT == 1
#include <Pci.h>
#include <Library/PeiServicesLib.h>
#endif

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)
#define SATA1_BDF (0x1f << 3 | 0x02)
#define SATA2_BDF (0x1f << 3 | 0x05)
#define TIMER_RESOLUTION  1
#define S3_SLP_TYP        0x05

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

#if SB_RESET_PPI_SUPPORT
EFI_STATUS
EFIAPI
SbPeiResetSystem(
    IN CONST EFI_PEI_SERVICES         **PeiServices
);
#endif

#if SB_STALL_PPI_SUPPORT
EFI_STATUS
EFIAPI
SbPeiStall(
    IN CONST EFI_PEI_SERVICES         **PeiServices,
    IN CONST EFI_PEI_STALL_PPI        *This,
    IN UINTN                    Microseconds
);
#endif

#if defined AhciRecovery_SUPPORT && AhciRecovery_SUPPORT
EFI_STATUS
EFIAPI
GetSbSataLocation (
  IN  EFI_PEI_SERVICES             **PeiServices,
  IN  PEI_AHCI_CONTROLLER_2_PPI    *This,
  IN OUT UINT8                     *Bus,
  IN OUT UINT8                     *Device,
  IN OUT UINT8                     *Function
);

EFI_STATUS
EFIAPI
RecInitSbSataController (
  IN  EFI_PEI_SERVICES             **PeiServices,
  IN  PEI_AHCI_CONTROLLER_2_PPI    *This,
  IN  UINT32                       AhciMmioBaseAddress
);
#endif

EFI_STATUS
EFIAPI
ProgramSBRegBeforeEndofPei(
  IN EFI_PEI_SERVICES           **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *InvokePpi
);

EFI_STATUS
EFIAPI
ProgramSBRegBeforeMrc(
  IN EFI_PEI_SERVICES           **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *InvokePpi
);

EFI_STATUS
EFIAPI
ProgramSBRegAfterMrc(
  IN EFI_PEI_SERVICES           **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *InvokePpi
);

VOID InitPMRegs(
    IN CONST EFI_PEI_SERVICES    **PeiServices,
    IN EFI_PEI_CPU_IO_PPI        *CpuIo
);

VOID PeiInitRtc(
    IN CONST EFI_PEI_SERVICES    **PeiServices,
    IN EFI_PEI_CPU_IO_PPI        *CpuIo
);

#if defined EMUL6064_SUPPORT && EMUL6064_SUPPORT == 1
EFI_STATUS
ProgramSBIoDecodeRegs (
    IN CONST EFI_PEI_SERVICES    **PeiServices,
    IN EFI_PEI_PCI_CFG2_PPI      *PciCfg
);
#endif

EFI_STATUS
GeneralPowerFailureHandler (
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN EFI_PEI_CPU_IO_PPI       *CpuIo,
    IN EFI_PEI_PCI_CFG2_PPI     *PciCfg
);

#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT ==1
EFI_STATUS
EFIAPI
LSIDevOnEndOfPei(
  IN CONST EFI_PEI_SERVICES             **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR          *NotifyDesc,
  IN VOID                               *Ppi
);
#endif

VOID
SbWakeupTypeLib (
    VOID
);

VOID
SbCheckPowerLoss (
    VOID
);

VOID
AmiOemUsbPerPortDisableWorkaround(
    IN EFI_PEI_SERVICES	**PeiServices
);

EFI_STATUS
EFIAPI
AmiPeiUsbChipInit(
    IN EFI_PEI_SERVICES	**PeiServices
);
//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)

// GUID Definition(s)

#if defined AhciRecovery_SUPPORT && AhciRecovery_SUPPORT
EFI_GUID gPeiAhciController2PpiGuid   = PEI_AHCI_CONTROLLER_2_PPI_GUID;
#endif

#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT == 1
EFI_GUID gAmiLSIPathGuid = {0xC206DDF8, 0xB4D6, 0x4A5D, 0xB1, 0xE3, 0x74, 0x56, 0xEF, 0xB0, 0xB1, 0xF8};
#endif

// PPI Definition(s)

static AMI_PEI_SBINIT_POLICY_PPI mAmiPeiSbInitPolicyPpi = {
  TRUE
};

#if SB_STALL_PPI_SUPPORT
static EFI_PEI_STALL_PPI mStallPpi = {
  TIMER_RESOLUTION,
  SbPeiStall
};
#endif

#if SB_RESET_PPI_SUPPORT
static EFI_PEI_RESET_PPI mResetPpi = {
  SbPeiResetSystem
};
#endif

#if defined AhciRecovery_SUPPORT && AhciRecovery_SUPPORT
static PEI_AHCI_CONTROLLER_2_PPI mAhciController2Ppi = {
  GetSbSataLocation,
  RecInitSbSataController
};
#endif

// PPI that are installed
#if SB_STALL_PPI_SUPPORT
static EFI_PEI_PPI_DESCRIPTOR mBeforeBootModePpiList[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, \
      &gEfiPeiStallPpiGuid, &mStallPpi },
};
#endif

static EFI_PEI_PPI_DESCRIPTOR mPpiList[] = {
#if defined AhciRecovery_SUPPORT && AhciRecovery_SUPPORT
    { EFI_PEI_PPI_DESCRIPTOR_PPI, \
      &gPeiAhciController2PpiGuid, &mAhciController2Ppi },
#endif
#if SB_RESET_PPI_SUPPORT
    { EFI_PEI_PPI_DESCRIPTOR_PPI, &gEfiPeiResetPpiGuid, &mResetPpi },
#endif
    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, \
      &gAmiPeiSbInitPolicyGuid, &mAmiPeiSbInitPolicyPpi }
};

// PPI that are notified
static EFI_PEI_NOTIFY_DESCRIPTOR gNotifyList[] = {
    { EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK,
      &gAmiPeiBeforeMrcGuid, ProgramSBRegBeforeMrc},
    { EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK,
      &gEfiPeiMemoryDiscoveredPpiGuid, ProgramSBRegAfterMrc},
    { EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK |
      EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
      &gEfiEndOfPeiSignalPpiGuid, ProgramSBRegBeforeEndofPei},
};

#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT == 1
GLOBAL_REMOVE_IF_UNREFERENCED EFI_PEI_NOTIFY_DESCRIPTOR  mLSIDevNotifyList[] = {
  {
    EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
    &gEfiEndOfPeiSignalPpiGuid,
    LSIDevOnEndOfPei
  }
};
#endif

static AMI_USB_CHIP_INIT_PPI gAmiUsbChipInitPpi = {
    AmiPeiUsbChipInit
};

static EFI_PEI_PPI_DESCRIPTOR gAmiUsbChipInitPpiList = {
    (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
    &gAmiUsbChipInitPpiGuid,
    &gAmiUsbChipInitPpi
};

/**
  This function initiates usb controllers before UsbPei module does USB enumeration.

  @param  PeiServices               Pointer to the PEI Services Table.

  @retval EFI_SUCCESS               It's done to initiate usb controllers.

**/

EFI_STATUS
EFIAPI
AmiPeiUsbChipInit(
    IN EFI_PEI_SERVICES    **PeiServices
)
{
    UINT16  PmCs = 0x8000;

    // Turn off the PME assertion and set D0 PM State
    (*PeiServices)->PciCfg->Write(
                        (CONST EFI_PEI_SERVICES **)PeiServices,
                        (*PeiServices)->PciCfg,
                        EfiPeiPciCfgWidthUint16,
                        EFI_PEI_PCI_CFG_ADDRESS(SB_XHCI_BUS, SB_XHCI_DEV, SB_XHCI_FUN, R_XHCI_CFG_PWR_CNTL_STS),
                        &PmCs);

    return EFI_SUCCESS;
}

#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT == 1
EFI_STATUS
EFIAPI
LSIDevOnEndOfPei(
    IN CONST EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR          *NotifyDesc,
    IN VOID                               *Ppi
)
{
  EFI_PEI_READ_ONLY_VARIABLE2_PPI *ReadOnlyVariable;
  UINT32                          LSIDevPath;
  UINT32                          LSIDataSize = sizeof(UINT32);
  UINT32                          *LSIPointer;
  EFI_STATUS                      Status;
  UINT32                          Count;
  UINT32                          BusNum;
  UINT32                          DevNum;
  UINT32                          FunNum;
  UINT32                          Length;
  UINT32                          index;

  LSIPointer = NULL;
  Length     = 0;

  DEBUG ((DEBUG_INFO, "LSIDevOnEndOfPei - Start\n"));

  Status = (*PeiServices)->LocatePpi( PeiServices, \
        		&gEfiPeiReadOnlyVariable2PpiGuid, \
        		0, \
        		NULL, \
        		(VOID **) &ReadOnlyVariable );
  if (!EFI_ERROR(Status)) {
    Status = ReadOnlyVariable->GetVariable( ReadOnlyVariable, \
        			L"LSIDevice", \
        			&gAmiLSIPathGuid, \
        			NULL, \
        			&LSIDataSize, \
        			&LSIDevPath );
    if (!EFI_ERROR(Status)) {
			// PciPcieAddr Structure for one LSI Device :  (_1_) (_2_) ... (_N_)
			// (1) Device Path Length
			// (2) LSI Device (Bus/Dev/Fun)
			//   :
			// (N) Parent Bridge (Bus/Dev/Fun)
      LSIPointer = (UINT32 *) LSIDevPath;
      while((*(LSIPointer + Length) != 0xFF)){
        for(Count = (Length + *(LSIPointer + Length)-1); Count > (Length + 1); Count--){
          BusNum = *(LSIPointer + Count) >> 16;
          DevNum = (*(LSIPointer + Count) &0xFF00) >> 8;
          FunNum = *(LSIPointer + Count) & 0xFF;
          DEBUG((DEBUG_INFO, "Device BusNum : %x, DevNum : %x, FunNum : %x\n",BusNum, DevNum, FunNum));
          MmioWrite8(SB_PCIE_CFG_ADDRESS(BusNum,DevNum,FunNum,PCI_BRIDGE_SECONDARY_BUS_REGISTER_OFFSET), (UINT8) (*(LSIPointer + Count - 1) >> 16));
          MmioWrite8(SB_PCIE_CFG_ADDRESS(BusNum,DevNum,FunNum,PCI_BRIDGE_SUBORDINATE_BUS_REGISTER_OFFSET), (UINT8) (*(LSIPointer + Count - 1) >> 16));
        }
        BusNum = *(LSIPointer + Count) >> 16;
        DevNum = (*(LSIPointer + Count) &0xFF00) >> 8;
        FunNum = *(LSIPointer + Count) & 0xFF;
        DEBUG((DEBUG_INFO, " Before PCI_CMD : %x\n",MmioRead16(SB_PCIE_CFG_ADDRESS(BusNum,DevNum,FunNum,PCI_CMD))));
        MmioWrite16(SB_PCIE_CFG_ADDRESS(BusNum,DevNum,FunNum,PCI_CMD), BIT1 + BIT2); // Enable MSE and BME
        DEBUG((DEBUG_INFO, "Device BusNum : %x, DevNum : %x, FunNum : %x\n",BusNum, DevNum, FunNum));
        DEBUG((DEBUG_INFO, "After PCI_CMD : %x\n",MmioRead16(SB_PCIE_CFG_ADDRESS(BusNum,DevNum,FunNum,PCI_CMD))));
        Length += *(LSIPointer + Length);
      }
      DEBUG((DEBUG_INFO, "All LSI device Length : %x\n",Length));
      for(index = 0x0; index < Length ; index++){
        DEBUG((DEBUG_INFO, "LSIDevice[%x] : %x\n",index , *(LSIPointer + index)));
      }
    }
  }
  DEBUG ((DEBUG_INFO, "LSIDevOnEndOfPei - END\n"));

	return Status;
}
#endif

#if defined(POST_TIME_TUNING_SUPPORT) && POST_TIME_TUNING_SUPPORT && SUPPORT_RAID_DRIVER
/**
    This function provides SATA Port Information

    @param PeiServices - Pointer to the PEI services table

    @retval VOID
**/
VOID
DetectSataPortInfo(
    IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_STATUS                          Status;
    UINT16                              HobSize = sizeof(SATA_PRESENT_HOB);
    EFI_GUID                            SataPresentHobGuid = AMI_SATA_PRESENT_HOB_GUID;
    SATA_PRESENT_HOB                    *SataPresentHob;
    UINT16                              SataClassCode;
    UINT16                              SataPortStatus;
    UINT16                              SataPortEnable;
    UINT8                               index;
    UINTN                               VariableSize;
    PCH_SETUP                           PchSetup;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI     *ReadOnlyVariable2;

    SataPortEnable = 0;

    Status = (*PeiServices)->LocatePpi (PeiServices,
                                        &gEfiPeiReadOnlyVariable2PpiGuid,
                                        0,
                                        NULL,
                                        (VOID **)&ReadOnlyVariable2
                                        );
    if(EFI_ERROR(Status)) return;

    VariableSize = sizeof(PCH_SETUP);

    Status = ReadOnlyVariable2->GetVariable (
                                  ReadOnlyVariable2,
                                  L"PchSetup",
                                  &gPchSetupVariableGuid,
                                  NULL,
                                  &VariableSize,
                                  &PchSetup
                                  );
    if (EFI_ERROR(Status)) return;

    Status = (*PeiServices)->CreateHob (PeiServices,
                                        EFI_HOB_TYPE_GUID_EXTENSION,
                                        HobSize,
                                        (VOID **)&SataPresentHob);
    if(EFI_ERROR(Status)) return;

    SataPresentHob->EfiHobGuidType.Name = SataPresentHobGuid;

    // SATA_PRESENT_HOB only define SataInfo[4].
    for (index = 0; index < 4; index++) {
      SataPresentHob->SataInfo[index].ClassCode = 0;
      SataPresentHob->SataInfo[index].PresentPortBitMap = 0;
    }

    // The SATA Mode Select should be configured in PchInitPeim.
    SataClassCode = READ_PCI16_SATA(R_SB_SATA_SUB_CLASS_CODE);

    if ((SataClassCode & 0xFF) == 0x01) {// SATA_SUB_CLASS_CODE_IDE
        return;
    }

    // AHCI or Raid
    SataPresentHob->SataInfo[0].ClassCode = SataClassCode;
    SataPortStatus = READ_PCI32_SATA(R_SATA_CFG_PCS) >> 16;

    for (index = 0; index < MaxSataPortNum(SATA_1_CONTROLLER_INDEX); index++) {
        // SataPort controll is done in DXE, so check Setup value here.
        SataPortEnable |= (PchSetup.SataPort[index] << index);
    }
    SataPortStatus &= SataPortEnable;
    SataPresentHob->SataInfo[0].PresentPortBitMap = (SATA1_BDF << 16) | (SataPortStatus & 0x3F); // Port 0~5
    SataPresentHob->ControllerCount = 1;

}
#endif

VOID
CheckTcoNewCenturyBit (
  BOOLEAN RtcPwrValid
)
{
    UINT16  TcoSts1;
    UINT8   Century;
    UINT8   Value;
    UINT16  TcoSts2;

    TcoSts1 = IoRead16(TCO_BASE_ADDRESS + TCO_IOREG_STS1);

    if (TcoSts1 & 0x80) {
        TcoSts2 = IoRead16(TCO_BASE_ADDRESS + TCO_IOREG_STS2);

        // B_PCH_TCO1_STS_NEWCENTURY is set
        // If RTC Power failure, skip increase the century
        if (RtcPwrValid) {
            IoWrite8(CMOS_ADDR_PORT, ACPI_CENTURY_CMOS);
            Century = IoRead8(CMOS_DATA_PORT); // Read register.
            if ((Century < 0xA0) && ((Century & 0x0F) < 0x0A)) {
                Value = BcdToDecimal8(Century);
                Value++;
                Century = DecimalToBcd8(Value);
                IoWrite8(CMOS_ADDR_PORT, ACPI_CENTURY_CMOS);
                IoWrite8(CMOS_DATA_PORT, Century);
            }
        }

        // clear B_PCH_TCO1_STS_NEWCENTURY bit
        IoWrite8(TCO_BASE_ADDRESS + TCO_IOREG_STS1, 0x80);
        if ((TcoSts1 == 0x80) && (TcoSts2 == 0)) {
            IoWrite32(ACPI_BASE_ADDRESS + R_ACPI_IO_SMI_STS, B_ACPI_IO_SMI_STS_TCO);
        }
    }
}

/**
    This function is the entry point for this PEI. This function
    initializes the chipset SB

    @param FfsHeader Pointer to the FFS file header
    @param PeiServices Pointer to the PEI services table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.

    @note  This function should initialize South Bridge for memory detection.
    Install AMI_PEI_SBINIT_POLICY_PPI to indicate that SB Init PEIM
    is installed
    Following things can be done at this point:
     - Enabling top of 4GB decode for full flash ROM
     - Programming South Bridge ports to enable access to South
      Bridge and other I/O bridge access

**/
EFI_STATUS
EFIAPI
SbPeiInit(
  IN       EFI_PEI_FILE_HANDLE  FileHandle,
  IN CONST EFI_PEI_SERVICES     **PeiServices
)
{
    EFI_STATUS                  Status;
    IN EFI_PEI_PCI_CFG2_PPI     *PciCfg;
    EFI_PEI_CPU_IO_PPI          *CpuIo;
    BOOLEAN                     RtcPwrValid;
#if defined CREATE_CMOS_BAD_HOB && CREATE_CMOS_BAD_HOB != 0
    UINT16                      HobSize = sizeof(CMOS_BAD_HOB);
    CMOS_BAD_HOB                *CmosBadHob;
#endif

    DEBUG((DEBUG_INFO, "SbPeiInit() Start.\n"));

    // Get pointer to the PCI config PPI
    PciCfg = (*PeiServices)->PciCfg;
    CpuIo = (*PeiServices)->CpuIo;

    PEI_PROGRESS_CODE ( PeiServices, PEI_CAR_SB_INIT );

    SbCheckPowerLoss();

    SbWakeupTypeLib();

    WRITE_IO8(PORTB_IO_CNTL, 0x0c); // Disable IOCHK NMI #, PCI SERR#. (0x61)
////////////////
    // Disable Auto-Reset Function
//    SET_IO16_TCO(R_PCH_TCO1_CNT, B_PCH_TCO_CNT_TMR_HLT);
    // Clear status excpet Intrusion.
    WRITE_IO16_TCO(R_TCO_IO_TCO2_STS, READ_IO16_TCO(R_TCO_IO_TCO2_STS) & ~(B_TCO_IO_TCO2_STS_INTRD_DET));
////////////////

#if WdtPei_SUPPORT
{
    WDT_PPI                     *WdtPpi;

    // Locate WDT PPI for access to Wdt->Disable()
    //
    Status = (*PeiServices)->LocatePpi (
                      PeiServices,
                      &gWdtPpiGuid,
                      0,
                      NULL,
                      (VOID **)&WdtPpi
                      );
    if (!EFI_ERROR (Status)) {
        WdtPpi->Disable();
    }
}
#endif

#if SB_STALL_PPI_SUPPORT
    // Install the SB Stall PPI
    Status = (*PeiServices)->InstallPpi( PeiServices, \
                                         &mBeforeBootModePpiList[0] );
    ASSERT_EFI_ERROR (Status);
#endif

    // Install the Ami UsbChipInit Ppi
    Status = (*PeiServices)->InstallPpi(PeiServices, &gAmiUsbChipInitPpiList);
    ASSERT_EFI_ERROR (Status);

#if defined DISABLE_DAYLIGHT_SAVINGS && DISABLE_DAYLIGHT_SAVINGS != 0
    MmioOr8(SB_PCR_ADDRESS(PID_RTC_HOST, R_RTC_PCR_BUC), BIT4);
#endif

    RtcPwrValid = SbIsRtcPwrValid();

#if defined CREATE_CMOS_BAD_HOB && CREATE_CMOS_BAD_HOB != 0
    Status = (*PeiServices)->CreateHob( PeiServices,
                                        EFI_HOB_TYPE_GUID_EXTENSION,
                                        HobSize,
                                        (VOID **)&CmosBadHob);
    if(!EFI_ERROR(Status)) {
      CmosBadHob->Header.Name = gAmiCmosBadHobGuid;
      CmosBadHob->Health = RtcPwrValid;
    }
#endif

#if defined EMUL6064_SUPPORT && EMUL6064_SUPPORT == 1
    //DeCode LPC IO
    ProgramSBIoDecodeRegs(PeiServices, PciCfg);
#endif

    //Program PM Regs.
    InitPMRegs(PeiServices, CpuIo);

    // General power failure handling
    GeneralPowerFailureHandler(PeiServices, CpuIo, PciCfg);

    PeiInitRtc(PeiServices, CpuIo);

    // Check TCO1_STS NewCentury bit
    CheckTcoNewCenturyBit(RtcPwrValid);

    // Install the SB Init Policy PPI
    Status = (*PeiServices)->InstallPpi(PeiServices, &mPpiList[0]);
    ASSERT_EFI_ERROR(Status);

    // Set up necessary PPI notifications
    Status = (*PeiServices)->NotifyPpi( PeiServices, &gNotifyList[0]);
    ASSERT_EFI_ERROR (Status);

    // Update LPC Generic I/O Range
    if ((SB_LPC_IO_DECODE_BASEADDR != 0) && (SB_LPC_IO_DECODE_SIZE != 0)) {
        Status = SbLibSetLpcGenericDecoding(NULL, SB_LPC_IO_DECODE_BASEADDR, SB_LPC_IO_DECODE_SIZE, TRUE);
        ASSERT_EFI_ERROR (Status);
    }

#if defined CMOS_CONTROL_TRACEHUB_MESSAGE && CMOS_CONTROL_TRACEHUB_MESSAGE == 1
    WriteCmos (TRACE_HUB_ENABLE_REG, 1);
#endif

    DEBUG((DEBUG_INFO, "SbPeiInit() End.\n"));

    return EFI_SUCCESS;
}

/**
    USB2PDO and USB3PDO are keep during Sx.
    Perform warm reset to change to the default value if
    the boot mode is not BOOT_ON_S3_RESUME.

    @param PeiServices - Pointer to the PEI services table
    @retval VOID
**/

VOID
AmiOemUsbPerPortDisableWorkaround(
    IN EFI_PEI_SERVICES **PeiServices
)
{
    EFI_STATUS      Status;
    EFI_BOOT_MODE   BootMode;
    UINT64          OrgXhciMmioBase;
    UINT8           OrgCmd;
    UINT64          XhciMmioBase;
    UINT32          XhciUsb2Pdo;
    UINT32          XhciUsb2PdoMask;
    UINT32          XhciUsb3Pdo;
    UINT32          XhciUsb3PdoMask;
    UINT32          HsPortCount;
    UINT32          SsPortCount;
    UINT16          Hciversion;

    XhciUsb2Pdo = 0;
    XhciUsb2PdoMask = 0;
    XhciUsb3Pdo = 0;
    XhciUsb3PdoMask = 0;

    if (PcdGetBool(PcdAmiOemUsbPerPortDisableSupport) == FALSE) {
        return;
    }

    Status = (*PeiServices)->GetBootMode((CONST EFI_PEI_SERVICES **)PeiServices, &BootMode);

    ASSERT_EFI_ERROR(Status);

    if (EFI_ERROR(Status)) {
        return;
    }

    DEBUG((DEBUG_INFO, "AmiOemUsbPerPortDisableWorkaround BootMode = %x\n", BootMode));

    if (PcdGetBool(PcdAmiOemUsbPerPortDisableS4Support) == FALSE) {
        if (BootMode == BOOT_ON_S3_RESUME || BootMode == BOOT_ON_S4_RESUME) {
            return;
        }
    }else {
        if (BootMode == BOOT_ON_S3_RESUME) {
            return;
        }
    }
    OrgXhciMmioBase = READ_PCI32_XHCI(PCI_BASE_ADDRESSREG_OFFSET);
    OrgXhciMmioBase |= LShiftU64((UINT64)READ_PCI32_XHCI(PCI_BASE_ADDRESSREG_OFFSET + 4), 32);
    OrgCmd = READ_PCI8_XHCI(PCI_COMMAND_OFFSET);

    OrgXhciMmioBase &= (~0x0F);

    DEBUG((DEBUG_INFO, "OrgXhciMmioBase %lx OrgCmd %x\n", OrgXhciMmioBase, OrgCmd));

    XhciMmioBase = PcdGet32(PcdSiliconInitTempMemBaseAddr);

    if (OrgXhciMmioBase != XhciMmioBase) {
        WRITE_PCI32_XHCI(PCI_BASE_ADDRESSREG_OFFSET, (UINT32)XhciMmioBase);
        WRITE_PCI32_XHCI(PCI_BASE_ADDRESSREG_OFFSET + 4, 0);
    }
    if ((OrgCmd & EFI_PCI_COMMAND_MEMORY_SPACE) != EFI_PCI_COMMAND_MEMORY_SPACE) {
        WRITE_PCI8_XHCI(PCI_COMMAND_OFFSET, EFI_PCI_COMMAND_MEMORY_SPACE);
    }

    Hciversion = MmioRead16((UINT32)XhciMmioBase + R_XHCI_MEM_HCIVERSION);

    if (Hciversion != B_XHCI_MEM_HCIVERSION) {
        HsPortCount = (MmioRead32((UINT32)XhciMmioBase + R_XHCI_MEM_XECP_SUPP_USB2_2) & 0x0000FF00) >> 8;
        SsPortCount = (MmioRead32((UINT32)XhciMmioBase + R_XHCI_MEM_XECP_SUPP_USB3_2) & 0x0000FF00) >> 8;

        DEBUG((DEBUG_INFO, "HsPortCount %d, SsPortCount %d\n", HsPortCount, SsPortCount));

        XhciUsb2PdoMask = (UINT32)((1 << HsPortCount) - 1);
        XhciUsb3PdoMask = (UINT32)((1 << SsPortCount) - 1);

        DEBUG ((DEBUG_INFO, "XhciUsb2PdoMask 0x%8X, XhciUsb3PdoMask 0x%8X\n", XhciUsb2PdoMask, XhciUsb3PdoMask));

        XhciUsb2Pdo = MmioRead32((UINT32)XhciMmioBase + R_PCH_XHCI_MEM_USB2PDO);
        XhciUsb3Pdo = MmioRead32((UINT32)XhciMmioBase + R_PCH_XHCI_MEM_USB3PDO);

        DEBUG((DEBUG_INFO, "XhciUsb2Pdo 0x%8X, XhciUsb3Pdo 0x%8X\n", XhciUsb2Pdo, XhciUsb3Pdo));
    }

    if ((OrgCmd & EFI_PCI_COMMAND_MEMORY_SPACE) != EFI_PCI_COMMAND_MEMORY_SPACE) {
        WRITE_PCI8_XHCI(PCI_COMMAND_OFFSET, OrgCmd);
    }
    if (OrgXhciMmioBase != XhciMmioBase) {
        WRITE_PCI32_XHCI(PCI_BASE_ADDRESSREG_OFFSET, (UINT32)OrgXhciMmioBase);
        WRITE_PCI32_XHCI(PCI_BASE_ADDRESSREG_OFFSET + 4, (UINT32)RShiftU64(OrgXhciMmioBase, 32));
    }

    if (((XhciUsb2Pdo & XhciUsb2PdoMask) != 0) ||
            ((XhciUsb3Pdo & XhciUsb3PdoMask) != 0)) {
        ResetWarm();
    }
}

/**
    This function can be used to program any SB regisater before
    end of PEI phase.

    @param PeiServices      - Pointer to the PEI services table
    @param NotifyDescriptor - Pointer to the descriptor for the
        notification event.
    @param InvokePpi        - Pointer to the PPI that was installed

    @retval EFI_STATUS
**/

EFI_STATUS
EFIAPI
ProgramSBRegBeforeEndofPei(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
)
{
    EFI_STATUS                  Status;
    EFI_BOOT_MODE               BootMode;
#if defined AMI_CSP_IO_PORT_CHECK && AMI_CSP_IO_PORT_CHECK
    UINT8                       Index;
    UINT8                       IoPort[] = {0x26, 0x27, 0x2A, 0x2B};
#endif
    EFI_PEI_READ_ONLY_VARIABLE2_PPI *ReadOnlyVariable;
    UINTN                           VarSize;
    UINT32                          CspGlobalNvsAreaPtr;
    AMI_CSP_NVS_AREA                *Area;

    Status = (*PeiServices)->GetBootMode((CONST EFI_PEI_SERVICES **)PeiServices, &BootMode);

    ASSERT_EFI_ERROR(Status);


    if ((!EFI_ERROR(Status)) && (BootMode == BOOT_ON_S3_RESUME)) {
#if defined AMI_CSP_IO_PORT_CHECK && AMI_CSP_IO_PORT_CHECK
        for (Index = 0; Index < sizeof(IoPort)/sizeof(UINT8); Index++) {
            if (IoRead8 (IoPort[Index]) != 0xFF) {
                // Hang the system while the read value from IO Port 0x26,0x27,0x2A,0x2B is not 0xFF.
                // IO Port 0x26,0x27,0x2A,0x2B should not be occupied by any PCI controller.
                // It is for debug purpose and the system should not come to here.
                DEBUG((DEBUG_ERROR, "Error!! IO Port 0x26,0x27,0x2A,0x2B is occupied by other PCI controller\n"));
                IoWrite8(0x80, 0xEE);
                while(1);
            }
        }
#endif
                                        // [EIP87695]>
#if SYSTEM_REBOOT_NORMALLY_IF_S3_IS_FAILED
        WRITE_IO16_PM(ACPI_IOREG_PM1_CNTL, READ_IO16_PM(ACPI_IOREG_PM1_CNTL) & 0xe3ff | (S3_SLP_TYP << 10)); // Clear S3 for avoiding S3 resume twice
#endif
                                        // <[EIP87695]
#if defined CMOS_CONTROL_TRACEHUB_MESSAGE && CMOS_CONTROL_TRACEHUB_MESSAGE == 1
        WriteCmos (TRACE_HUB_ENABLE_REG, 0);
#endif

#if defined(LSIPCIEDEVICE_SUPPORT) && LSIPCIEDEVICE_SUPPORT == 1
        Status = PeiServicesNotifyPpi (mLSIDevNotifyList);
        ASSERT_EFI_ERROR(Status);
#endif
        // Porting if needed.
        Status = (*PeiServices)->LocatePpi(
                                    (CONST EFI_PEI_SERVICES**)PeiServices,
                                    &gEfiPeiReadOnlyVariable2PpiGuid,
                                    0,
                                    NULL,
                                    (VOID **) &ReadOnlyVariable
                                    );
        if (!EFI_ERROR(Status)) {
        	VarSize = sizeof(UINT32);
            Status = ReadOnlyVariable->GetVariable(
                                            ReadOnlyVariable,
                                            AMI_CSP_GLOBALNVS_PTR_VARIABLE,
                                            &gAmiCspGlobalNvsPtrGuid,
                                            NULL,
                                            &VarSize,
                                            &CspGlobalNvsAreaPtr
                                            );
            if (!EFI_ERROR(Status)) {
                Area = (AMI_CSP_NVS_AREA *) CspGlobalNvsAreaPtr;
                Area->NotifyPowerBtn = PcdGet8(AmiPcdCspNvsNtpb);
            }
        }
    } else {
        // Porting if needed.
    }

    // Setting 8254
    // program timer 1 as refresh timer
    IoWrite8(LEGACY_TIMER_CTRL,0x54);
    IoWrite8(LEGACY_TIMER_1_COUNT,0x12);

#if defined(POST_TIME_TUNING_SUPPORT) && POST_TIME_TUNING_SUPPORT && SUPPORT_RAID_DRIVER
    DetectSataPortInfo(PeiServices);
#endif

    return  EFI_SUCCESS;
}


/**
    Check RTC Time Update In Progress.

    @param PeiServices - Pointer to the PEI services table

    @retval Boolean
**/
BOOLEAN
IsRtcUipAlwaysSet(
    IN CONST EFI_PEI_SERVICES       **PeiServices
)
{
    EFI_PEI_STALL_PPI   *StallPpi;
    UINTN               Count;
    EFI_STATUS          Status;

    if ((ReadCmos(RTC_REG_A_INDEX) & BIT07) == 0) {
        return FALSE;
    }
    
    Status = (**PeiServices).LocatePpi(
            (CONST EFI_PEI_SERVICES**)PeiServices, 
            &gEfiPeiStallPpiGuid, 0, NULL, (VOID**)&StallPpi);
    
    ASSERT_EFI_ERROR(Status);
    
    if (EFI_ERROR(Status)) {
        return TRUE;
    }

    // Maximum waiting approximates to 1.5 seconds (= 3 msec * 500)
    for (Count = 0; Count < 500; Count++) {
        StallPpi->Stall(PeiServices, StallPpi, 3000);
        if ((ReadCmos(RTC_REG_A_INDEX) & BIT07) == 0) {
            return FALSE;
        }
        
    }

    return TRUE;
}

/**
    This function initializes SB RTC related registers

    @param PeiServices - Pointer to the PEI services table
    @param CpuIo       - Pointer to the CPU I/O PPI

    @retval VOID
**/
VOID
PeiInitRtc(
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN EFI_PEI_CPU_IO_PPI   	*CpuIo
)
{
#if !EXTERNAL_RTC_SUPPORT
    UINT8        Buffer8;
    UINT16       Buffer16;
    BOOLEAN      RtcUipIsAlwaysSet;
    UINT32       PchPwrmBase;
    RTC_REG_A    RegA;
    RTC_REG_B    RegB;

    RegA.REG_A = ReadCmos(RTC_REG_A_INDEX);
    RegB.REG_B = ReadCmos(RTC_REG_B_INDEX);

    PchPwrmBase = PmcGetPwrmBase();

    //
    // PCH BIOS Specification 0.6.0 - Section 19.2, "Power Failure Consideration"
    //
    // When the RTC_PWR_STS bit is set, it indicates that the RTCRST# signal went low.
    // Software should clear this bit. For example, changing the RTC battery sets this bit.
    // System BIOS should reset CMOS to default values if the RTC_PWR_STS is set.
    //
    // The System BIOS should execute the sequence below if the RTC_PWR_STS bit is set before memory initialization.
    // This will ensure that the RTC state machine has been initialized.
    //  1.    If the RTC_PWR_STS bit is set, which indicates a new coin-cell batttery
    //        insertion or a battery failure, steps 2 through 5 should be executed.
    //  2.    Set RTC Register 0Ah[6:4] to '110b' or '111b'.
    //  3.    Set RTC Register 0Bh[7].
    //  4.    Set RTC Register 0Ah[6:4] to '010b'.
    //  5.    Clear RTC Register 0Bh[7].
    Buffer16 = MmioRead16 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_B);

    RtcUipIsAlwaysSet = IsRtcUipAlwaysSet(PeiServices);
    if ((Buffer16 & B_PMC_PWRM_GEN_PMCON_B_RTC_PWR_STS) || RtcUipIsAlwaysSet || (RegA.Bits.Divisor != 2) || (RegB.Bits.Set == 1)) {

        //
        // Step 1.
        // BIOS clears this bit by writing a '0' to it.
        //
        if (Buffer16 & B_PMC_PWRM_GEN_PMCON_B_RTC_PWR_STS) {
            //
            // The global reset is issued in PchEarlyInit() if RTC missing. If clear RTC_PWR_STS bit here,
            // it will cause SbIsDefaultConfigMode fail. The RTC_PWR_STS bit will be cleared in PchConfigureRtc().
            //
            WriteCmos(RTC_DAY_OF_MONTH_REG, 0xFF);
            WriteCmos(RTC_HOURS_REG, 0xFF);
        }

        //
        // Step 2.
        // Set RTC Register 0Ah[6:4] to '110' or '111'.
        //
        WriteCmos(RTC_REG_A_INDEX, 0x66);

        //
        // Step 3.
        // Set RTC Register 0Bh[7].
        //
        Buffer8 = (ReadCmos(RTC_REG_B_INDEX) | 0x80);
        WriteCmos(RTC_REG_B_INDEX, Buffer8);

        // Clear Flag
        ReadCmos(RTC_REG_C_INDEX);

        //
        // Step 4.
        // Set RTC Register 0Ah[6:4] to '010'.
        //
        WriteCmos(RTC_REG_A_INDEX, 0x26);

        //
        // Step 5.
        // Clear RTC Register 0Bh SET[7] & DSE[0].
        //
        Buffer8 = (ReadCmos(RTC_REG_B_INDEX) & ~0x81);
        WriteCmos(RTC_REG_B_INDEX, Buffer8);

        WriteCmos(RTC_SECONDS_ALARM_REG, 0x00);
        WriteCmos(RTC_MINUTES_ALARM_REG, 0x00);
        WriteCmos(RTC_HOURS_ALARM_REG, 0x00);
    }

    //
    // Clear Date Alarm bits in Register 0Dh[5:0].
    //
    Buffer8 = (ReadCmos(RTC_REG_D_INDEX) & 0x40);
    WriteCmos(RTC_REG_D_INDEX, Buffer8);

#endif
}

/**
    This function initializes SB Power Management registers.

    @param PeiServices - Pointer to the PEI services table
    @param CpuIo       - Pointer to the CPU I/O PPI

    @retval VOID
**/
VOID
InitPMRegs (
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN EFI_PEI_CPU_IO_PPI   *CpuIo
    )
{
    WRITE_IO16_PM(R_ACPI_IO_PM1_EN, 0);

    if (PchSeries() == PCH_LP) {
        WRITE_IO32_PM(R_ACPI_IO_GPE0_EN_127_96, 0);
    }
}

/**
    This function initializes SB IO Decide Registers.

    @param PeiServices - Pointer to the PEI services table
    @param PciCfg      - Pointer to the PCI Configuration PPI

    @retval EFI_STATUS
**/
#if defined EMUL6064_SUPPORT && EMUL6064_SUPPORT == 1
EFI_STATUS
ProgramSBIoDecodeRegs (
  IN CONST EFI_PEI_SERVICES	**PeiServices,
  IN EFI_PEI_PCI_CFG2_PPI   *PciCfg
)
{

    // Force KBC_LPC_EN bit (B0:D31:F0 Reg 82h[10]) = 1 if EMUL6064_SUPPORT = 1.
    SbLibSetLpcDeviceDecoding(NULL, 0x60, 0, dsPS2K);
   return EFI_SUCCESS;
}
#endif

/**
    When the PWR_FLR bit is set, it indicates the trickle power
    from the main battery or tricle supply failed while in suspend
    or since last boot. This bit us ub the RTC well and is cleared
    only by RTCRST#. Software writes a "1" to clear this bit.
    System BIUOS should follow cold boot path if PWR_FLR, GEN_RST_STS
    or PWRBTNOR_STS is set to 1 regardless of the value in the SLP_TYP
    field.

    @param PeiServices - Pointer to the PEI services table
    @param CpuIo       - Pointer to the CPU I/O PPI
    @param PciCfg      - Pointer to the PCI Configuration PPI

    @retval EFI_STATUS
**/
EFI_STATUS
GeneralPowerFailureHandler (
  IN CONST EFI_PEI_SERVICES     **PeiServices,
  IN EFI_PEI_CPU_IO_PPI     *CpuIo,
  IN EFI_PEI_PCI_CFG2_PPI   *PciCfg
)
{
    BOOLEAN  PowerFailureState = FALSE;

    //
    // PCH BIOS Specification - "Power Failure Considerations"
    //
    // When the PWR_FLR bit is set, it indicates the trickle power from the main
    // battery or trickle supply failed while in suspend or since last boot.
    // System BIOS should follow cold boot path if PWR_FLR, GEN_RST_STS or
    // PWRBTNOR_STS is set to 1 regardless of the value in the SLP_TYP field.
    //
    if (PmcIsPowerFailureDetected()) {
      PmcClearPowerFailureStatus();
      PowerFailureState = TRUE;
    }

    if (PmcIsPowerButtonOverrideDetected()) {
      WRITE_IO16_PM(R_ACPI_IO_PM1_STS, B_ACPI_IO_PM1_STS_PRBTNOR);
      PowerFailureState = TRUE;
    }

    if (PowerFailureState || !PmcIsRtcBatteryGood()) {
      DEBUG((DEBUG_INFO, "SbPei.c : General Power Failure Detected.\n"));
      //
      // Clear Wake Status (WAK_STS) and Sleep Type (SLP_TYP)
      //
      PmcClearWakeStatus ();
      PmcSetSleepState (PmcInS0State);

      //
      // Clear RTC PWR STS in end of PEI so others won't miss the status.
      // It is done by Intel RC PchOnEndOfPei()
      //
    }

    return EFI_SUCCESS;
}

/**
    This function can be used to program any SB regisater before
    memory is detected.

    @param PeiServices      - Pointer to the PEI services table
    @param NotifyDescriptor - Pointer to the descriptor for the
        notification event.
    @param InvokePpi        - Pointer to the PPI that was installed

    @retval EFI_STATUS
**/

EFI_STATUS
EFIAPI
ProgramSBRegBeforeMrc(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
)
{
    EFI_STATUS                      Status;
    EFI_BOOT_MODE                   BootMode;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI *ReadOnlyVariable;
    UINTN                           VariableSize;
    EFI_GUID                        WarmResetGuid = SB_WARM_RESET_GUID;
    CHAR16                          WarmResetVar[] = SB_WARM_RESET_VARIABLE;
    UINT32                          WarmResetFlag = 0;
#if FixedPcdGetBool(PcdFspModeSelection) == 0
    SI_PREMEM_POLICY_PPI            *SiPreMemPolicyPpi = NULL;
#endif	
    MEMORY_CONFIG_NO_CRC            *MemConfigNoCrc = NULL;
    PEI_CAPSULE_PPI                 *Capsule;
#if FixedPcdGetBool(PcdFspModeSelection) == 1
    VOID                            *FspmUpd = NULL;
#endif

    DEBUG((DEBUG_INFO, "ProgramSBRegBeforeMrc(): Start.\n"));


    Status = (*PeiServices)->GetBootMode((CONST EFI_PEI_SERVICES **)PeiServices, &BootMode);
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
    //
    // To prevent memory is cleaned when PTT is enabled and do Windows Firmware update with MEUD.
    //
    Status = (*PeiServices)->LocatePpi((CONST EFI_PEI_SERVICES **)PeiServices, \
                                        &gEfiPeiReadOnlyVariable2PpiGuid, \
                                        0, \
                                        NULL, \
                                        (VOID **)&ReadOnlyVariable );

    DEBUG((DEBUG_INFO, "LocatePpi gEfiPeiReadOnlyVariable2PpiGuid Status :%x\n", Status));
    
    if (EFI_ERROR(Status)) {
        return Status;
    }
#if FixedPcdGetBool(PcdFspModeSelection) == 1
	FspmUpd = (FSPM_UPD *) PcdGet32 (PcdFspmUpdDataAddress);
    ASSERT (FspmUpd != NULL);
#endif
    if (BootMode != BOOT_ON_S3_RESUME && SbIsWarmBoot()) {
        VariableSize = sizeof(WarmResetFlag);
        Status = ReadOnlyVariable->GetVariable(ReadOnlyVariable,
                                    WarmResetVar,
                                    &WarmResetGuid,
                                    NULL,
                                    &VariableSize,
                                    &WarmResetFlag);
        
        if (!EFI_ERROR(Status)) {
            if (WarmResetFlag == SB_WARM_RESET_TAG) {
                //
                // Update BootMode, if Capsule 2.0 PPI is available.
                //
                Status = (*PeiServices)->LocatePpi(
                                        (CONST EFI_PEI_SERVICES **)PeiServices,
                                        &gPeiCapsulePpiGuid,
                                        0,
                                        NULL,
                                        (VOID **)&Capsule);
                if (!EFI_ERROR(Status)) {
                    DEBUG((DEBUG_INFO, "Capsule 2.0 PPI is available, Update BootMode to Flash Update.\n"));
                    BootMode = BOOT_ON_FLASH_UPDATE;
#if FixedPcdGetBool(PcdFspModeSelection) == 1
                    // Need to update BootMode in FSP to skip BaseMemoryTest.
                    ((FSPM_UPD *)FspmUpd)->FspmArchUpd.BootMode = BOOT_ON_FLASH_UPDATE;
#endif
                    (*PeiServices)->SetBootMode((CONST EFI_PEI_SERVICES **)PeiServices, BootMode);
#if FixedPcdGetBool(PcdFspModeSelection) == 0
                    Status = (*PeiServices)->LocatePpi(
                                            (CONST EFI_PEI_SERVICES **)PeiServices,
                                            &gSiPreMemPolicyPpiGuid,
                                            0,
                                            NULL,
                                            (VOID **)&SiPreMemPolicyPpi);
                    DEBUG((DEBUG_INFO, "LocatePpi gSiPreMemPolicyPpiGuid Status :%r\n", Status));
                    Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gMemoryConfigNoCrcGuid, (VOID *)&MemConfigNoCrc);
                    DEBUG((DEBUG_INFO, "GetConfigBlock gMemoryConfigNoCrcGuid Status :%r\n", Status));
                    if (!EFI_ERROR(Status)) {
                        DEBUG((DEBUG_INFO, "MemConfigNoCrc->CleanMemory :%x\n", MemConfigNoCrc->CleanMemory));
                        if (MemConfigNoCrc->CleanMemory != 0) {
#endif
                        	// cppcheck-suppress nullPointer
                        	UPDATE_POLICY (((FSPM_UPD *) FspmUpd)->FspmConfig.CleanMemory, MemConfigNoCrc->CleanMemory, 0);
#if FixedPcdGetBool(PcdFspModeSelection) == 0
                        }
                    }
#endif
                }
            } 
        }
    }

    DEBUG((DEBUG_INFO, "ProgramSBRegBeforeMrc(): End.\n"));

    return EFI_SUCCESS;
}

/**
    This function can be used to program any SB regisater after
    memory is detected.

    @param PeiServices      - Pointer to the PEI services table
    @param NotifyDescriptor - Pointer to the descriptor for the
        notification event.
    @param InvokePpi        - Pointer to the PPI that was installed

    @retval EFI_STATUS
**/
EFI_STATUS
EFIAPI
ProgramSBRegAfterMrc(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
)
{
    DEBUG((DEBUG_INFO, "ProgramSBRegAfterMrc(): Start.\n"));

    AmiOemUsbPerPortDisableWorkaround(PeiServices);

    DEBUG((DEBUG_INFO, "ProgramSBRegAfterMrc(): End.\n"));

    return EFI_SUCCESS;
}

#if SB_RESET_PPI_SUPPORT
/**
    This function is the reset call interface function published
    by the reset PPI

    @param PeiServices     Pointer to the PEI services table

    @retval SYSTEM RESET
**/
EFI_STATUS
EFIAPI
SbPeiResetSystem(
    IN CONST EFI_PEI_SERVICES         **PeiServices
)
{
#if WdtPei_SUPPORT
    WDT_PPI      *Wdt;
    EFI_STATUS   Status;

    Status = (*PeiServices)->LocatePpi ( PeiServices, \
                                         &gWdtPpiGuid, \
                                         0, \
                                         NULL, \
                                         (VOID **)&Wdt );

    ASSERT_EFI_ERROR (Status);

    Wdt->AllowKnownReset();
#endif

    SBLib_ResetSystem(EfiResetCold);

    // We should never get this far
    return EFI_SUCCESS;
}
#endif

#if SB_STALL_PPI_SUPPORT
/**
    This function provides a blocking stall at least number
    of microseconds by SB ACPI timer

    @param PeiServices  - Pointer to the PEI services table
    @param This         - Pointer to the Stall PPI
    @param MicroSeconds - Number of microseconds for which to stall

    @retval VOID
**/
EFI_STATUS
EFIAPI
SbPeiStall(
    IN CONST EFI_PEI_SERVICES     **PeiServices,
    IN CONST EFI_PEI_STALL_PPI    *This,
    IN UINTN                      MicroSeconds
)
{
    EFI_STATUS              Status;

    // At this time no manipulation needed.  The value passed in is in
    // MicroSeconds(us) and that is what the library function uses

    // Call Library function that is shared with Metronome
    // Architecture Protocol

    Status = CountTime(MicroSeconds, PM_BASE_ADDRESS);

    return Status;
}
#endif

#if defined AhciRecovery_SUPPORT && AhciRecovery_SUPPORT
BOOLEAN
CheckPchSataModeIsAhci(
    VOID
)
{
    UINTN  SataPciRegBase;
    UINT8   SataMode;

    SataPciRegBase = (UINTN) SataPciCfgBase (SATA_1_CONTROLLER_INDEX);
    SataMode       = PciSegmentRead8 (SataPciRegBase + R_PCI_SCC_OFFSET);

    switch (SataMode) {
        case PCI_CLASS_MASS_STORAGE_RAID:
            return FALSE;
            break;
        case PCI_CLASS_MASS_STORAGE_SATADPA:
        default:
            return TRUE;
            break;
    }
}

EFI_STATUS
EFIAPI
GetSbSataLocation (
  IN  EFI_PEI_SERVICES             **PeiServices,
  IN  PEI_AHCI_CONTROLLER_2_PPI    *This,
  IN OUT UINT8                     *Bus,
  IN OUT UINT8                     *Device,
  IN OUT UINT8                     *Function
)
{
    DEBUG((DEBUG_INFO, "\nSbPei.c : GetSbSataLocation\n"));

    if ((CheckPchSataModeIsAhci() == FALSE) &&
            (USE_AMI_AHCI_RECOVERY_IN_RAID_MODE == 0)){
        return EFI_UNSUPPORTED;
    }

    *Bus = 0;
    *Device = SataDevNumber(SATA_1_CONTROLLER_INDEX);
    *Function = SataFuncNumber(SATA_1_CONTROLLER_INDEX);
    return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
RecInitSbSataController (
  IN  EFI_PEI_SERVICES             **PeiServices,
  IN  PEI_AHCI_CONTROLLER_2_PPI    *This,
  IN  UINT32                       AhciMmioBaseAddress
)
{
    UINTN                        SataPciRegBase;

    DEBUG((DEBUG_INFO, "\nSbPei.c : RecInitSbSataController\n"));

    if ((CheckPchSataModeIsAhci() == FALSE) &&
            (USE_AMI_AHCI_RECOVERY_IN_RAID_MODE == 0)) {
        return EFI_UNSUPPORTED;
    }

    SataPciRegBase  = (UINTN) SataPciCfgBase (SATA_1_CONTROLLER_INDEX);

    //MmioWrite32(SataPciRegBase + R_SATA_CFG_AHCI_BAR, AHCI_BASE_ADDRESSES);
    ///
    /// Enable ABAR decode
    ///
    PciSegmentOr16 ( SataPciRegBase + 0x04, BIT02 | BIT01);

    //MmioWrite32 (AHCI_BASE_ADDRESSES + R_SATA_MEM_AHCI_PI, (UINT32)(MmioRead8(SataPciRegBase + R_SATA_CFG_PCS + 1) & (0x03)));
    // Enable all sata ports
    MmioOr32 (AhciMmioBaseAddress + R_SATA_MEM_AHCI_PI, (UINT32) ~(0));

    //
    // Two reads required (C-spec ch. 25 - 1.9.14.1)
    //
    MmioRead32 (AhciMmioBaseAddress + R_SATA_MEM_AHCI_PI);
    MmioRead32 (AhciMmioBaseAddress + R_SATA_MEM_AHCI_PI);

    CountTime(4000, PM_BASE_ADDRESS);

    return EFI_SUCCESS;
}
#endif //AhciRecovery_SUPPORT

/**
    Get the wake type and save it in PCD.

    @param  VOID

    @retval VOID

    @note
**/
VOID
SbWakeupTypeLib (
    VOID
)
{
    SB_WAKEUP_TYPE  SbWakeType = DEFAULT_SYSTEM_WAKEUP_TYPE;

    UINT16          Pm1Status = IoRead16(PM_BASE_ADDRESS + R_ACPI_IO_PM1_STS);
    UINT32          Gpe0Status = IoRead32(PM_BASE_ADDRESS + R_ACPI_IO_GPE0_STS_127_96);
    UINT32          VidDid;
    UINT16          PmeStatus;

    if (Pm1Status & B_ACPI_IO_PM1_STS_WAK) {
        // Power button
        if (Pm1Status & B_ACPI_IO_PM1_STS_PWRBTN) {
            SbWakeType = SbWakeupTypePowerSwitch;
        } else if ((Pm1Status & B_ACPI_IO_PM1_STS_RTC) || (Gpe0Status & B_ACPI_IO_GPE0_STS_127_96_WADT)) {
            SbWakeType = SbWakeupTypeApmTimer;
        } else if (Gpe0Status & B_ACPI_IO_GPE0_STS_127_96_WADT) {
            SbWakeType = SbWakeupTypeApmTimer;
        } else if (Gpe0Status & B_ACPI_IO_GPE0_STS_127_96_PME_B0) {
            SbWakeType = SbWakeupTypePciPme;

            VidDid = READ_PCI32_LAN(PCI_VENDOR_ID_OFFSET);
            if (VidDid != 0xFFFFFFFF) {
                PmeStatus = READ_PCI16_LAN(R_GBE_CFG_PMCS);
                if (PmeStatus & B_GBE_CFG_PMCS_PMES) {
                    SbWakeType = SbWakeupTypeLanRemote;
                }
            }
        }
    }

    PcdSet8S(PcdSbWakeType, SbWakeType);
	//**** PORTING REQUIRED ****
    if ((SbWakeType == SbWakeupTypeApmTimer)) {
        PcdSet8S(AmiPcdCspNvsNtpb, 0);
    } else {
        PcdSet8S(AmiPcdCspNvsNtpb, 1);
    }
    //**** PORTING REQUIRED ****/
}

/**
    This function is PM Specific function to check and save CMOS
    Battery and Power Supply Power loss/failure in PcdSbPwrLossData.

    @param VOID

    @retval VOID

**/
VOID
SbCheckPowerLoss (
    VOID
)
{
    SB_POWER_LOSS_DATA  SbPwrLossData;
    UINT32              GenPmConA;
    UINT32              GenPmConB;
    UINT32              PchPwrmBase;
    UINT32              GblRst0;
    RTC_REG_D           RegD;

    SbPwrLossData.PowerLossData = 0;

    PchPwrmBase = PmcGetPwrmBase ();

    GenPmConA = MmioRead32(PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A);

    GenPmConB = MmioRead32(PchPwrmBase + R_PMC_PWRM_GEN_PMCON_B);

    GblRst0 = MmioRead32(PchPwrmBase + R_PMC_PWRM_1924);

    //Read RTC Power Register
    IoWrite8(CMOS_ADDR_PORT, RTC_REG_D_INDEX);
    RegD.REG_D = IoRead8(CMOS_DATA_PORT); // Read register.

    //TODO//TODO//TODO//TODO//TODO//TODO//TODO//TODO
    //Set the correct Code # here
    //Clear Power Failure/Status bits
    //-------------------------------------------------------
    //this bit means it was a power loss during S0 or S1,
    //cleared by writing 1 to it
    if ((GblRst0 & BIT11) || (GblRst0 & BIT12)) {
        SbPwrLossData.Flags.PwrOkFail = 1;
    }

    //-------------------------------------------------------
    //this bit means it was a power loss on CPU VRM well
    // during S0 or S1, cleared by writing 0 to it
    //if(GblRst0 & BIT12) SbPwrLossData.Flags.CpuPwrFail = 1;

    //-------------------------------------------------------
    //this bit means that S4 signal assertion was not long
    //enough, cleared by writing 1 to it

    if (GenPmConA & B_PMC_PWRM_GEN_PMCON_A_MS4V) {
        SbPwrLossData.Flags.SlpS4Fail = 1;
    }

    //-------------------------------------------------------
    //this bit means that a power was shut down because of
    //CPU Power Trip, cleared by writing 1 to it
    if (GblRst0 & BIT5) {
        SbPwrLossData.Flags.ThermTripSts = 1;
    }

    //-------------------------------------------------------
    //this bit means that RESET# was active
    //cleared by writing 1 to it
    //if(GenPmConA & BIT4) SbPwrLossData.Flags.ResetSts = 1;


    //-------------------------------------------------------
    //this bit means that Battery Bad or was removed
    //cleared by writing 1 to it

    if (GenPmConA & B_PMC_PWRM_GEN_PMCON_A_PWR_FLR) {
        SbPwrLossData.Flags.PwrFail = 1;
    }

    //-------------------------------------------------------
    //this bit means that RTC Battery Bad or was removed
    //cleared by writing 0 to it
    if (GenPmConB & B_PMC_PWRM_GEN_PMCON_B_RTC_PWR_STS) {
        SbPwrLossData.Flags.RtcLostPower = 1;
    }

    if (RegD.Bits.DataValid==0) {
        SbPwrLossData.Flags.RtcLostPower = 1;
    }

    PcdSet16S(PcdSbPwrLossData, SbPwrLossData.PowerLossData);
}

