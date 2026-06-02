//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NbPei.c
    This file contains code for North Bridge initialization
    in the PEI stage

**/

//-----------------------------------------------------------------------
// Include(s)
//-----------------------------------------------------------------------
#include <Efi.h>
#include <Pei.h>
#include <Token.h>
#include <AmiPeiLib.h>
#include <IndustryStandard/Pci.h>
#include <Nb.h>
#include <Sb.h>
#include <NbSetupData.h>
#include <Ppi/CpuIo.h>
#include <Ppi/PciCfg2.h>
#include <Ppi/ReadOnlyVariable2.h>
#include <Ppi/EndOfPeiPhase.h>
#include <Ppi/NbPpi.h>
#include <Ppi/BaseMemoryTest.h>
#include <Ppi/Wdt.h>
#include <Library/AmiChipsetIoLib.h>
#include <Library/AmiNbMiscLib.h>
#include <Library/AmiSbMiscLib.h>
#include <Library/AmiShadowLib.h>
#include <Library/SmbusLib.h>
#include <Library/PchInfoLib.h>
#include <Library/HobLib.h>
#include <Library/PeiServicesLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/PcdLib.h>
#include <Library/SiPolicyLib.h>
#include <Protocol/SaPolicy.h>
#include <Guid/S3MemoryVariable.h>
#include <SetupVariable.h>
#include <PolicyUpdateMacro.h>
#include <PcieRegs.h>
#include <Register/SaPcieDmiRegs.h>
#include <McAddress.h>
#include <Library/CpuPlatformLib.h>
#include <Register/CpuPcieRegs.h>
#include <Register/CpuPcieGen3Regs.h>

#if FixedPcdGetBool(PcdFspModeSelection) == 1
#include <FspmUpd.h>
#include <FspsUpd.h>
#endif

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)
#ifdef AMI_PCIE_DYNAMIC_SUPPORT_FLAG
VOID
NBDynamicPcieLengthAdjustment (
    IN CONST EFI_PEI_SERVICES       **PeiServices
);
#endif

EFI_STATUS
EFIAPI
NbPeiBeforeMrcPei(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
);

EFI_STATUS
EFIAPI
NbPeiAfterMrcPei (
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
);

EFI_STATUS
EFIAPI
NbPeiSiPreMemPolicyPpiNotify(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
);

VOID
NbPegDetectNonComplaint (
    IN EFI_PEI_SERVICES             **PeiServices
);

EFI_STATUS
EFIAPI
NbPeiEndOfMrcPei(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
);

EFI_STATUS
EFIAPI
NbPeiInitAfterSiPolicy(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
);

EFI_STATUS
EFIAPI
ProgramNbRegBeforeEndofPei(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
);

EFI_STATUS
EFIAPI
BaseMemoryTest(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN PEI_BASE_MEMORY_TEST_PPI     *This,
    IN EFI_PHYSICAL_ADDRESS         BeginAddress,
    IN UINT64                       MemoryLength,
    IN PEI_MEMORY_TEST_OP           Operation,
    OUT EFI_PHYSICAL_ADDRESS        *ErrorAddress
);

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)

// GUID Definition(s)

// PPI Definition(s)

// PPI that are installed
static AMI_PEI_NBINIT_POLICY_PPI gAMIPEINBInitPolicyPpi = {
    TRUE
};

static PEI_BASE_MEMORY_TEST_PPI gBaseMemoryTest = {
    BaseMemoryTest
};

//  Include any additional PPI needed for memory detection in this
//  list and define the functions in this file
static EFI_PEI_PPI_DESCRIPTOR mPpiList[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI,
      &gPeiBaseMemoryTestPpiGuid,
      &gBaseMemoryTest },
    { (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
      &gAmiPeiNbInitPolicyGuid,
      &gAMIPEINBInitPolicyPpi }
};

// PPI that are notified
static EFI_PEI_NOTIFY_DESCRIPTOR mNotifyList[] = {
    { EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK,
      &gSiPreMemPolicyReadyPpiGuid,
      NbPeiSiPreMemPolicyPpiNotify
    },
    { EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK,
      &gAmiPeiBeforeMrcGuid,
      NbPeiBeforeMrcPei
    },
    { EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK,
      &gAmiPeiAfterMrcGuid,
      NbPeiAfterMrcPei
    },
    { EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK,
      &gAmiPeiEndOfMemDetectGuid,
      NbPeiEndOfMrcPei
    },
    {EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK,
      &gSiPolicyPpiGuid,
      NbPeiInitAfterSiPolicy
    },
    { EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST,
      &gEfiEndOfPeiSignalPpiGuid,
      ProgramNbRegBeforeEndofPei
    },
};

static EFI_PEI_PPI_DESCRIPTOR gAmiPeiBeforeMrcDesc[] = {
    { (EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
      &gAmiPeiBeforeMrcGuid,
      NULL
    }
};

// External Declaration(s)

// Function Definition(s)
typedef struct {
    UINT8 Bus;
    UINT8 Dev;
    UINT8 Fun;
    UINT8 Reg;
} DEVICES_PCI_LIST;

DEVICES_PCI_LIST gNBPciBridge[] = {
    { PCIEBRN_BUS,      PCIEBRN_DEV,        PCIEBRN_FUN,        PCI_VENDOR_ID_OFFSET },
    { PCIEBRN_BUS,      PCIEBRN_DEV,        PCIEBRN_FUN1,       PCI_VENDOR_ID_OFFSET },
    { PCIEBRN_BUS,      PCIEBRN_DEV,        PCIEBRN_FUN2,       PCI_VENDOR_ID_OFFSET },
    { PCIEBRN_BUS,      SA_PEG6_DEV_NUM,    SA_PEG6_FUN_NUM,    PCI_VENDOR_ID_OFFSET }
};

UINTN gNBPciBridgeCount = sizeof(gNBPciBridge) / sizeof(DEVICES_PCI_LIST);

// Type Definition(s)
typedef struct {
    UINT8  Bus;
    UINT8  Dev;
    UINT8  Fun;
    UINT16 PegBitOffset;
} DEVICES_AFTER_PCIIO;

DEVICES_AFTER_PCIIO gDevicesTable[] = {
    { PCIEBRN_BUS, SA_PEG6_DEV_NUM,  SA_PEG6_FUN_NUM, DEVEN_0_0_0_PCI_D6EN_MSK},
    { PCIEBRN_BUS,     PCIEBRN_DEV,     PCIEBRN_FUN2, DEVEN_0_0_0_PCI_D1F2EN_MSK},
    { PCIEBRN_BUS,     PCIEBRN_DEV,     PCIEBRN_FUN1, DEVEN_0_0_0_PCI_D1F1EN_MSK},
    { PCIEBRN_BUS,     PCIEBRN_DEV,      PCIEBRN_FUN, DEVEN_0_0_0_PCI_D1F0EN_MSK}
};

UINTN gDevicesTableCount = sizeof(gDevicesTable) / sizeof(DEVICES_AFTER_PCIIO);

//----------------------------------------------------------------------------

#ifdef AMI_PCIE_DYNAMIC_SUPPORT_FLAG
VOID
NBDynamicPcieLengthAdjustment (
    IN CONST EFI_PEI_SERVICES             **PeiServices
    )
{
    NB_SETUP_DATA               NbSetupData = {0};
    UINT32                      PcieValue32;
    UINT8                       PcieLenBits = 0;

    DEBUG((DEBUG_INFO, "Dynamic Pcie Length Adjustment -- START\n"));

    GetNbSetupData (PeiServices, &NbSetupData, TRUE);

    if(NbSetupData.PciExpressLengthAdjustment != 0) {

        PcieLenBits = 0;

        PcieValue32 = READ_PCI32(NB_BUS, NB_DEV, NB_FUN, R_SA_PCIEXBAR) & (~BIT0); // Save value 32

        WRITE_PCI32(NB_BUS, NB_DEV, NB_FUN, R_SA_PCIEXBAR, 0); // 0x60

        switch (NbSetupData.PciExpressLengthAdjustment)
        {
            case 1: // 64MB
                PcieValue32 = 0xF8000004;
                break;

            case 2: // 128MB
                PcieValue32 = 0xF0000002;
                break;

            case 3: // 256MB
                PcieValue32 = 0xE0000000;
                break;

            default: // 256MB
                PcieValue32 = 0xE0000000;
                break;
        }

        // Set pcie base and Pcds values
        WRITE_PCI32(NB_BUS, NB_DEV, NB_FUN, R_SA_PCIEXBAR, PcieValue32); // 0x60
        SET_PCI32(NB_BUS, NB_DEV, NB_FUN, R_SA_PCIEXBAR, BIT0); // Enable PCIE base address.
        PcdSet64S (PcdPciExpressBaseAddress, PCIEX_BASE_ADDRESS);

        PcieLenBits = ((UINT8)PcieValue32) & (BIT1 | BIT2);

        if (PcieLenBits == BIT1) {
           PcdSet32S (PcdPciExpressRegionLength, 0x8000000);  // 128 MB
        } else if (PcieLenBits == BIT2) {
           PcdSet32S (PcdPciExpressRegionLength, 0x4000000);  // 64 MB
        } else {
           PcdSet32S (PcdPciExpressRegionLength, 0x10000000); // 256MB
        }

    }

    DEBUG((DEBUG_INFO, "Dynamic Pcie Length Adjustment -- END\n"));
}
#endif

/**
    This function can be Call NB PEI before Mrc.

    @param PeiServices Pointer to the PEI services table
    @param NotifyDescriptor Pointer to the descriptor for the
        notification event.
    @param InvokePpi Pointer to the PPI that was installed

    @retval EFI_STATUS
**/

EFI_STATUS
EFIAPI
NbPeiBeforeMrcPei(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
)
{
    DEBUG((DEBUG_INFO, "NBPeiBeforeMrc Start.\n"));

    DEBUG((DEBUG_INFO, "NBPeiBeforeMrc end.\n"));

    return  EFI_SUCCESS;
}

/**
    This function can be Call NB PEI after Mrc.

    @param PeiServices Pointer to the PEI services table
    @param NotifyDescriptor Pointer to the descriptor for the
        notification event.
    @param InvokePpi Pointer to the PPI that was installed

    @retval EFI_STATUS
**/

EFI_STATUS
EFIAPI
NbPeiAfterMrcPei(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
)
{
    EFI_STATUS                       Status;
    EFI_BOOT_MODE                    BootMode;
    EFI_PHYSICAL_ADDRESS             LegacyMemClear;
#if FixedPcdGetBool(PcdFspModeSelection) == 0
    UINTN                            VariableSize;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI  *ReadOnlyVariable;
    S3_MEMORY_VARIABLE               S3MemVariable;
    SI_PREMEM_POLICY_PPI             *SiPreMemPolicyPpi;
    SA_MISC_PEI_PREMEM_CONFIG        *MiscPeiPreMemConfig;
#endif

    LegacyMemClear      = 0xE0000;
#if FixedPcdGetBool(PcdFspModeSelection) == 0
    MiscPeiPreMemConfig = NULL;
    SiPreMemPolicyPpi   = NULL;
#endif

    DEBUG((DEBUG_INFO, "NBPeiAfterMrc Start.\n"));

    Status = (*PeiServices)->GetBootMode ((CONST EFI_PEI_SERVICES **)PeiServices, &BootMode);
    ASSERT_EFI_ERROR (Status);

    if (BootMode != BOOT_ON_S3_RESUME) {

        DEBUG((DEBUG_INFO, "Clear uninitialized memory E0000 and F0000.\n"));

        NbRuntimeShadowRamWrite(TRUE);
        (*PeiServices)->SetMem ((VOID*)(UINTN)LegacyMemClear, 0x20000, 0);
        NbRuntimeShadowRamWrite(FALSE);

    } else {
#if FixedPcdGetBool(PcdFspModeSelection) == 0

        Status = (*PeiServices)->LocatePpi (
                                     (CONST EFI_PEI_SERVICES **)PeiServices,
                                     &gSiPreMemPolicyPpiGuid,
                                     0,
                                     NULL,
                                     (VOID **) &SiPreMemPolicyPpi
                                     );
        ASSERT_EFI_ERROR(Status);

        Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gSaMiscPeiPreMemConfigGuid, (VOID *)&MiscPeiPreMemConfig);
        ASSERT_EFI_ERROR(Status);

        Status = (*PeiServices)->LocatePpi(
                                     (CONST EFI_PEI_SERVICES **)PeiServices,
                                     &gEfiPeiReadOnlyVariable2PpiGuid,
                                     0,
                                     NULL,
                                     (VOID **)&ReadOnlyVariable
                                     );
        ASSERT_EFI_ERROR(Status);
        //
        // Get S3 Memory Variable
        //

        VariableSize = sizeof (S3_MEMORY_VARIABLE);
        Status = ReadOnlyVariable->GetVariable(
                                        ReadOnlyVariable,
                                        S3_MEMORY_VARIABLE_NAME,
                                        &gS3MemoryVariableGuid,
                                        NULL,
                                        &VariableSize,
                                        &S3MemVariable 
										);
        ASSERT_EFI_ERROR(Status);
        if (Status == EFI_SUCCESS) {
        	MiscPeiPreMemConfig->AcpiReservedMemoryBase = (UINT64)S3MemVariable.AcpiReservedMemoryBase;
        	MiscPeiPreMemConfig->AcpiReservedMemorySize = S3MemVariable.AcpiReservedMemorySize;
        	MiscPeiPreMemConfig->SystemMemoryLength = S3MemVariable.SystemMemoryLength;
		}
        DEBUG((DEBUG_INFO, "AcpiMemoryBase is 0x%8x\n", MiscPeiPreMemConfig->AcpiReservedMemoryBase));
        DEBUG((DEBUG_INFO, "AcpiMemorySize is 0x%8x\n", MiscPeiPreMemConfig->AcpiReservedMemorySize));
        DEBUG((DEBUG_INFO, "SystemMemoryLength is 0x%8x\n", MiscPeiPreMemConfig->SystemMemoryLength));
#endif
    }

    DEBUG((DEBUG_INFO, "NBPeiAfterMrc end.\n"));

    return EFI_SUCCESS;
}

/**
    This function can be Call NB PEI after SaPolicy Ppi Installed.

    @param PeiServices Pointer to the PEI services table
    @param NotifyDescriptor Pointer to the descriptor for the
        notification event.
    @param InvokePpi Pointer to the PPI that was installed

    @retval EFI_STATUS
**/

EFI_STATUS
EFIAPI
NbPeiSiPreMemPolicyPpiNotify(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
)
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    NB_SETUP_DATA               NbSetupData = {0};
    SI_PREMEM_POLICY_PPI        *SiPreMemPolicyPpi;
    CPU_PCIE_RP_PREMEM_CONFIG   *CpuPcieRpPreMemConfig;
    PCIE_PEI_PREMEM_CONFIG_GEN3 *PciePeiPreMemGen3Config;
    VOID                        *FspmUpd;
	NB_PEG_INFO_HOB             *NbPegInfoHob = NULL;
#if defined (NB_SETUP_SUPPORT) && NB_SETUP_SUPPORT == 1
    PCH_SERIES                  PCHSeries;
#endif
    
    SiPreMemPolicyPpi = NULL;
    CpuPcieRpPreMemConfig = NULL;
    PciePeiPreMemGen3Config = NULL;

#if FixedPcdGetBool(PcdFspModeSelection) == 1
    FspmUpd = (FSPM_UPD *) PcdGet32 (PcdFspmUpdDataAddress);
    ASSERT (FspmUpd != NULL);
#else
    // cppcheck-suppress unreadVariable
    FspmUpd = NULL;

    Status = (*PeiServices)->LocatePpi (
                                 (CONST EFI_PEI_SERVICES **)PeiServices,
                                 &gSiPreMemPolicyPpiGuid,
                                 0,
                                 NULL,
                                 (VOID **) &SiPreMemPolicyPpi
                                 );
    ASSERT_EFI_ERROR (Status);
    
    if (IsCmlCpu ()) {
      Status = GetConfigBlock((VOID *)SiPreMemPolicyPpi, &gSaPciePeiPreMemConfigGuid, (VOID *)&PciePeiPreMemGen3Config);
      ASSERT_EFI_ERROR(Status);
    } else {
      Status = GetConfigBlock ((VOID *)SiPreMemPolicyPpi, &gCpuPciePeiPreMemConfigGuid, (VOID *)&CpuPcieRpPreMemConfig);
      ASSERT_EFI_ERROR (Status);
    }        
#endif
    //
    // Get Nb setup data variable.
    //
    GetNbSetupData( PeiServices, &NbSetupData, TRUE );

    DEBUG((DEBUG_INFO, "NBPeiSiPreMemPolicyPpiNotify - START!\n"));

#if defined (NB_SETUP_SUPPORT) && NB_SETUP_SUPPORT == 1
    DEBUG((DEBUG_INFO, " PrimaryPeg         : 0x%X\n", NbSetupData.PrimaryPeg));
    DEBUG((DEBUG_INFO, " PrimaryPcie        : 0x%X\n", NbSetupData.PrimaryPcie));
    DEBUG((DEBUG_INFO, " DetectNonComplaint : 0x%X\n", NbSetupData.DetectNonComplaint));
    PCHSeries = PchSeries();
    if (NbSetupData.DetectNonComplaint == 1 && !((PCHSeries == PCH_LP) | (PCHSeries == PCH_N))) {
        Status = PeiServicesCreateHob (
                   EFI_HOB_TYPE_GUID_EXTENSION,
                   sizeof(NB_PEG_INFO_HOB),
                   (VOID **)&NbPegInfoHob
                   );
        if (EFI_ERROR (Status)) {
            return Status;
        }

        NbPegInfoHob->Header.Name = gAmiNbPegInfoGuid;
#if FixedPcdGetBool(PcdFspModeSelection) == 1
        // Intel RC PortIndex = 0 always corresponds to PEG 060 in BIOS
            NbPegInfoHob->PegXMaxLinkSpeed[0] = ((FSPM_UPD *) FspmUpd)->FspmConfig.CpuPcieRpPcieSpeed[2];
            NbPegInfoHob->PegXMaxLinkSpeed[1] = ((FSPM_UPD *) FspmUpd)->FspmConfig.CpuPcieRpPcieSpeed[1];
            NbPegInfoHob->PegXMaxLinkSpeed[2] = ((FSPM_UPD *) FspmUpd)->FspmConfig.CpuPcieRpPcieSpeed[0];
#else
        if (IsCmlCpu ()) {
          NbPegInfoHob->PegXMaxLinkSpeed[0] = PciePeiPreMemGen3Config->Peg3MaxLinkSpeed;
          NbPegInfoHob->PegXMaxLinkSpeed[1] = PciePeiPreMemGen3Config->Peg2MaxLinkSpeed;
          NbPegInfoHob->PegXMaxLinkSpeed[2] = PciePeiPreMemGen3Config->Peg1MaxLinkSpeed;
		  NbPegInfoHob->PegXMaxLinkSpeed[3] = PciePeiPreMemGen3Config->Peg0MaxLinkSpeed;
        } else {
          NbPegInfoHob->PegXMaxLinkSpeed[0] = CpuPcieRpPreMemConfig->PcieSpeed[3];
          NbPegInfoHob->PegXMaxLinkSpeed[1] = CpuPcieRpPreMemConfig->PcieSpeed[2];
          NbPegInfoHob->PegXMaxLinkSpeed[2] = CpuPcieRpPreMemConfig->PcieSpeed[1];
		  NbPegInfoHob->PegXMaxLinkSpeed[3] = CpuPcieRpPreMemConfig->PcieSpeed[0];
        }
#endif
        // 
        // Set PEG MaxLinkSpeed to Gen1, ensure that the PciExpressInit is successful.
        // Intel RC PciExpressInit() already set TLS to gen1.
        //
    }
#endif

#ifndef FSP_API_FLAG
    Status = PeiServicesInstallPpi(&gAmiPeiBeforeMrcDesc[0]);
    DEBUG((DEBUG_INFO, "Install Ami Before Mrc Ppi.\n"));
    ASSERT_EFI_ERROR (Status);
#endif

    DEBUG((DEBUG_INFO, "NBPeiSiPreMemPolicyPpiNotify - END!\n"));

    return Status;
}

/**
    This function is Adjust Peg Device Link Speed,
    If the command is 0, just execute device retrain.

    @param
    @retval VOID

**/
VOID AdjustPegDeviceLinkSpeed (
    IN UINT8  PegBus,
    IN UINT8  PegDev,
    IN UINT8  PegFun,
    IN UINT8  CapId,
    IN UINT16 Command
)
{
    if (IsCmlCpu ()){
        ///
        /// Link Disable
        ///
        WRITE_PCI16(PegBus, PegDev, PegFun, CapId + R_SA_PEG_LCTL_OFFSET, B_PCIE_LCTL_LD);
        CountTime(50 * 4000, PM_BASE_ADDRESS); // delay 200ms

        ///
        /// Adjust Link Speed (TLS), If the command is 0 then do nothing.
        ///
        if(Command) {
            RW_PCI16(PegBus, PegDev, PegFun, CapId + R_SA_PEG_LCTL2_OFFSET, (UINT16)(Command), B_PCIE_LCTL2_TLS);
            CountTime(50 * 4000, PM_BASE_ADDRESS); // delay 200ms
        }

        ///
        /// Retrain Link
        ///
        WRITE_PCI16(PegBus, PegDev, PegFun, CapId + R_SA_PEG_LCTL_OFFSET, B_PCIE_LCTL_RL);
        CountTime(50 * 8000, PM_BASE_ADDRESS); // delay 400ms
    }else {
        ///
        /// Link Disable
        ///
        WRITE_PCI16(PegBus, PegDev, PegFun, CapId + R_PCIE_LCTL, B_PCIE_LCTL_LD);
        CountTime(50 * 4000, PM_BASE_ADDRESS); // delay 200ms

        ///
        /// Adjust Link Speed (TLS), If the command is 0 then do nothing.
        ///
        if(Command) {
            RW_PCI16(PegBus, PegDev, PegFun, CapId + R_PCIE_LCTL2, (UINT16)(Command), B_PCIE_LCTL2_TLS);
            CountTime(50 * 4000, PM_BASE_ADDRESS); // delay 200ms
        }

        ///
        /// Retrain Link
        ///
        WRITE_PCI16(PegBus, PegDev, PegFun, CapId + R_PCIE_LCTL, B_PCIE_LCTL_RL);
        CountTime(50 * 8000, PM_BASE_ADDRESS); // delay 400ms
    }
}


/**
    This function is Detect peg NonComplaint devices.

    @param PeiServices Pointer to the PEI services table
        NB_SETUP_DATA    - NbSetupData - NB Setup data stored in NVRAM

    @retval VOID

**/
VOID
NbPegDetectNonComplaint (
    IN EFI_PEI_SERVICES             **PeiServices
    )
{
    UINT16                  index;
    UINT8                   PegBus;
    UINT8                   PegDev;
    UINT8                   PegFun;
    NB_PEG_INFO_HOB         *NbPegInfoHob;
    UINT8                   CapId;
    UINT16                  Command;
    UINT32                  PegAddress;
    UINT8                   PegDisableMask;
    UINT8                   NbPegSlotsts;

    DEBUG((DEBUG_INFO, "NbPegDetectNonComplaint - START!\n"));

    CapId = 0;

    NbPegInfoHob = (NB_PEG_INFO_HOB *)GetFirstGuidHob(&gAmiNbPegInfoGuid);

    //
    // Bit 0 : Indicate B0/D1/F0 shall be disabled if Bit0 is set
    // Bit 1 : Indicate B0/D1/F1 shall be disabled if Bit1 is set
    // Bit 2 : Indicate B0/D1/F2 shall be disabled if Bit2 is set
    // Bit 3 : Indicate B0/D6/F0 shall be disabled if Bit3 is set
    //
    PegDisableMask = 0;

    for (index = 0; index < gDevicesTableCount; index++) {
        PegBus = gDevicesTable[index].Bus;
        PegDev = gDevicesTable[index].Dev;
        PegFun = gDevicesTable[index].Fun;

        if (NbPegInfoHob->PegXMaxLinkSpeed[index] != 0x0){
            continue;
        }

        if (READ_PCI32(PegBus, PegDev, PegFun, 0) == 0xffffffff){
            continue;
        }

        if (IsCmlCpu () && (PegDev == SA_PEG6_DEV_NUM)){
            continue;
        }

        PegAddress = NB_PCIE_CFG_ADDRESS(PegBus, PegDev, PegFun, 0);

        ///
        ///
        /// Set PEG PortBus = 1 to Read Endpoint (Assign temp bus)
        /// (Bus Numbers)  Primary(18)    Secondary(19)   Subordinate(1A)
        /// --------------------------------------------------------------
        ///                        00               01                01
        ///
        WRITE_PCI32 (PegBus, PegDev, PegFun, PCI_BRIDGE_PRIMARY_BUS_REGISTER_OFFSET, 0x00010100);

        ///
        /// A config write is required in order for the device to re-capture the Bus number,
        /// according to PCI Express Base Specification, 2.2.6.2
        /// Write to a read-only register VendorID to not cause any side effects.
        ///
        WRITE_PCI16 (1, 0, 0, PCI_VENDOR_ID_OFFSET, 0x0);

        CountTime(50 * 8000, PM_BASE_ADDRESS); // delay 400ms

        ///
        /// Find the PCIe Capability ID
        ///
        CapId = (UINT8)NbFindCapPtr(PegAddress, EFI_PCI_CAPABILITY_ID_PCIEXP);

        ///
        /// Try to speed to Gen3 (TLS to Gen 3)
        ///
        DEBUG((DEBUG_INFO, "Set Speed to Gen3 frist.\n"));
        Command = V_PCIE_LCTL2_TLS_GEN3;
        AdjustPegDeviceLinkSpeed (PegBus, PegDev, PegFun, CapId, Command);

        if (READ_PCI16(1, 0, 0, PCI_VENDOR_ID_OFFSET) == 0xFFFF) {

            DEBUG((DEBUG_INFO, " Can't find Device... Retrain device.\n"));

            ///
            /// Retrain device
            ///
            Command = 0;
            AdjustPegDeviceLinkSpeed (PegBus, PegDev, PegFun, CapId, Command);

            if (READ_PCI16(1, 0, 0, PCI_VENDOR_ID_OFFSET) == 0xFFFF) {

                DEBUG((DEBUG_INFO, "  Can't find Device in Gen3 Speed...\n  Set Speed to Gen2 and delay 1000 ms.\n"));

                ///
                /// Set Speed to Gen2 (TLS to Gen 2)
                ///
                Command = V_PCIE_LCTL2_TLS_GEN2;
                AdjustPegDeviceLinkSpeed (PegBus, PegDev, PegFun, CapId, Command);

                if (READ_PCI16(1, 0, 0, PCI_VENDOR_ID_OFFSET) == 0xFFFF) {

                    DEBUG((DEBUG_INFO, "   Still can't find Device in Gen2 Speed...\n   Set Speed to Gen1 and delay 1000 ms.\n"));

                    ///
                    /// Set Speed to Gen1 (TLS to Gen 1)
                    ///
                    Command = V_PCIE_LCTL2_TLS_GEN1;
                    AdjustPegDeviceLinkSpeed (PegBus, PegDev, PegFun, CapId, Command);

                    if (READ_PCI16(1, 0, 0, PCI_VENDOR_ID_OFFSET) == 0xFFFF) {

                        DEBUG((DEBUG_INFO, "    Still can't find Device in Gen1 Speed...\n    Retrain device again !!!\n"));

                        ///
                        /// Retrain device again
                        ///
                        Command = 0;
                        AdjustPegDeviceLinkSpeed (PegBus, PegDev, PegFun, CapId, Command);

                        if (READ_PCI16(1, 0, 0, PCI_VENDOR_ID_OFFSET) == 0xFFFF) {

                            ///
                            /// PDS - Presence Detect State: Slot Empty
                            ///
                            if (IsCmlCpu ()){
                                NbPegSlotsts = READ_PCI8 (PegBus, PegDev, PegFun, R_SA_PEG_SLOTSTS_OFFSET) & BIT06;							
                            }else {
                                NbPegSlotsts = READ_PCI8 (PegBus, PegDev, PegFun, R_PCIE_SLSTS) & BIT06; 
                            }
                            
                            DEBUG((DEBUG_INFO, "Presence Detect State: 0x%X.\n", NbPegSlotsts ));
                            if (NbPegSlotsts == 0) {
                                if (PegDev == PCIEBRN_DEV) {
                                    PegDisableMask |= (BIT0 << PegFun);
                                    //
                                    // Here is to prevent PEG10(root port) from disabling when PEG11 or PEG12 is existed.
                                    //
                                    if (((PegDisableMask >> PCIEBRN_FUN2) & 0x01) == 0 || ((PegDisableMask >> PCIEBRN_FUN1) & 0x01) == 0) {
                                        PegDisableMask &= ~BIT0;
                                    }
                                } else if (PegDev == SA_PEG6_DEV_NUM) {
                                    PegDisableMask |= BIT3;
                                }

                                if (((PegDev == PCIEBRN_DEV) && ((PegDisableMask >> PegFun) & 0x01) == 1) 
                                    || ( (PegDev == SA_PEG6_DEV_NUM) && ((PegDisableMask & BIT3) == BIT3))) {
                                    ///
                                    /// Link Disable
                                    ///
                                    WRITE_PCI16(PegBus, PegDev, PegFun, CapId + R_PCIE_LCTL_OFFSET, B_PCIE_LCTL_LD);

                                    ///
                                    /// Clear D0.F0.R 054h (DEVEN) enable bit.
                                    ///
                                    RESET_PCI8(NB_BUS, NB_DEV, NB_FUN, R_SA_DEVEN, gDevicesTable[index].PegBitOffset);
                                }
                            }
                         } else { // Always set device to Gen1
                             DEBUG((DEBUG_INFO, "VID on PEG: 0x%X.\n", READ_PCI16 (1, 0, 0, PCI_VENDOR_ID_OFFSET)));
                             DEBUG((DEBUG_INFO, "Force device to Gen1.\n"));
                         }
                    } else { // Find the device in Gen1
                         DEBUG((DEBUG_INFO, "VID on PEG: 0x%X.\n", READ_PCI16 (1, 0, 0, PCI_VENDOR_ID_OFFSET)));
                    }

                } else { // Find the device in Gen2
                     DEBUG((DEBUG_INFO, "VID on PEG: 0x%X.\n", READ_PCI16 (1, 0, 0, PCI_VENDOR_ID_OFFSET)));
                }
            } else { // Find the device in Gen3
                DEBUG((DEBUG_INFO, "VID on PEG: 0x%X.\n", READ_PCI16 (1, 0, 0, PCI_VENDOR_ID_OFFSET)));
            }
        }
        WRITE_PCI32 (PegBus, PegDev, PegFun, PCI_BRIDGE_PRIMARY_BUS_REGISTER_OFFSET, 0x00000000);
    }

    DEBUG((DEBUG_INFO, "NbPegDetectNonComplaint - END!\n"));
}

/**
    This function is Clear PEG 0x3E bit3 for 3D card.

    @param PeiServices Pointer to the PEI services table
        NB_SETUP_DATA    - NbSetupData - NB Setup data stored in NVRAM

    @retval VOID

**/
VOID
NbClearPegCtrlRegVgaEnable (
    VOID
    )
{
    UINT16  index;
    UINT8   PegBus;
    UINT8   PegDev;
    UINT8   PegFun;

    for (index = 0; index < gDevicesTableCount; index++)
    {
        PegBus = gDevicesTable[index].Bus;
        PegDev = gDevicesTable[index].Dev;
        PegFun = gDevicesTable[index].Fun;
        if (READ_PCI32(PegBus, PegDev, PegFun, 0) == 0xffffffff){
            continue;
        }
		if (IsCmlCpu () && (PegDev == SA_PEG6_DEV_NUM)){
            continue;
        }
        if (IsCmlCpu ()){
            if ((READ_PCI8 (PegBus, PegDev, PegFun, R_SA_PEG_SLOTSTS_OFFSET) & BIT06) == 0){
                continue; // 0xBA
            }
		}else {
            if ((READ_PCI8 (PegBus, PegDev, PegFun, R_PCIE_SLSTS) & BIT06) == 0){
                continue; // 0x5A
            }
        }

        WRITE_PCI32 (PegBus, PegDev, PegFun, PCI_BRIDGE_PRIMARY_BUS_REGISTER_OFFSET, 0x00010100);
        WRITE_PCI16 (1, 0, 0, PCI_VENDOR_ID_OFFSET, 0);

        // Clear Peg VgaEnable
        RESET_PCI8(PegBus, PegDev, PegFun, PCI_BRIDGE_CONTROL_REGISTER_OFFSET, BIT03);
        WRITE_PCI32 (PegBus, PegDev, PegFun, PCI_BRIDGE_PRIMARY_BUS_REGISTER_OFFSET, 0x00000000);
    }
}
//(EIP73801)
/**
    This function can be Call NB PEI after Mrc.

    @param PeiServices Pointer to the PEI services table
    @param NotifyDescriptor Pointer to the descriptor for the
        notification event.
    @param InvokePpi Pointer to the PPI that was installed

    @retval EFI_STATUS
**/

EFI_STATUS
EFIAPI
NbPeiEndOfMrcPei(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
)
{
    EFI_STATUS                      Status;
    EFI_PEI_READ_ONLY_VARIABLE2_PPI *ReadOnlyVariable;
    SA_SETUP                        SaSetup;
    CPU_SETUP                       CpuSetup;
    WDT_PPI                         *WdtPpi;
    EFI_BOOT_MODE                   BootMode;
    UINTN                           VariableSize;

    WdtPpi = NULL;

    DEBUG((DEBUG_INFO, "NBPeiEndOfMrc Start.\n"));

    Status = (*PeiServices)->LocatePpi(
                                 (CONST EFI_PEI_SERVICES **)PeiServices,
                                 &gEfiPeiReadOnlyVariable2PpiGuid,
                                 0,
                                 NULL,
                                 (VOID **)&ReadOnlyVariable
                                 );
    if (EFI_ERROR (Status)) {
        DEBUG((DEBUG_WARN, "NbPeiEndOfMrcPei () :: Locate gEfiPeiReadOnlyVariable2PpiGuid is %r\n", Status));
        ASSERT_EFI_ERROR(Status);
        return Status;
    }

    //
    // Get Cpu/Sa Setup Data variable.
    //
    VariableSize = sizeof (CPU_SETUP);
    Status = ReadOnlyVariable->GetVariable (
                                   ReadOnlyVariable,
                                   L"CpuSetup",
                                   &gCpuSetupVariableGuid,
                                   NULL,
                                   &VariableSize,
                                   &CpuSetup
                                   );
    ASSERT_EFI_ERROR(Status);

    VariableSize = sizeof (SA_SETUP);
    Status = ReadOnlyVariable->GetVariable (
                                   ReadOnlyVariable,
                                   L"SaSetup",
                                   &gSaSetupVariableGuid,
                                   NULL,
                                   &VariableSize,
                                   &SaSetup
                                   );
    ASSERT_EFI_ERROR(Status);

    Status = (*PeiServices)->GetBootMode ((CONST EFI_PEI_SERVICES **)PeiServices, &BootMode);
    if ((!EFI_ERROR (Status)) && (BootMode == BOOT_ON_S3_RESUME)) {
      // Set DRAM Initialization Bit.
      if ((READ_MMIO8(SB_PMC_MMIO_REG(0xA2)) & BIT07) == 0) {
        SET_MMIO8(SB_PMC_MMIO_REG(0xA2), BIT07);
      }
    }

    //
    // Locate WDT PPI for access to Wdt->Disable() if OverclockingSupport is disabled
    //
    if (CpuSetup.OverclockingSupport == 0x0){
        Status = (*PeiServices)->LocatePpi (
                                     (CONST EFI_PEI_SERVICES **)PeiServices,
                                     &gWdtPpiGuid,
                                     0,
                                     NULL,
                                     (VOID **)&WdtPpi
                                     );
        if (!EFI_ERROR (Status)) {
            WdtPpi->Disable();
        }
    }

    // if SG and have pGPU
    if (SaSetup.PrimaryDisplay == 4) {
        if (READ_PCI32(0, 2, 0, 0) != 0xffffffff){
            // Clear PEG 0x3E bit3 for SG mode.
            NbClearPegCtrlRegVgaEnable();
        }
    }

    DEBUG((DEBUG_INFO, "NBPeiEndOfMrc end.\n"));

    return  Status;
}

/**
    This function can be used to program any NB register after
    SiPolicyPpiGuid is installed.

    @param PeiServices Pointer to the PEI services table
    @param NotifyDescriptor Pointer to the descriptor for the
        notification event.
    @param InvokePpi Pointer to the PPI that was installed

    @retval EFI_STATUS
**/

EFI_STATUS
EFIAPI
NbPeiInitAfterSiPolicy(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
)
{
    NB_SETUP_DATA   NbSetupData = {0};
    PCH_SERIES      PchSku;

    PchSku = PchSeries();
    if (!((PchSku == PCH_LP) || (PchSku == PCH_N))){
        GetNbSetupData(PeiServices, &NbSetupData, TRUE);
        if (NbSetupData.DetectNonComplaint == 1) {
            // Peg Detect NonComplaint devices.
            NbPegDetectNonComplaint(PeiServices);
        }
    }

    return EFI_SUCCESS;
}

/**
    This function can be used to program any NB regisater before
    end of PEI phase.

    @param PeiServices Pointer to the PEI services table
    @param NotifyDescriptor Pointer to the descriptor for the
        notification event.
    @param InvokePpi Pointer to the PPI that was installed

    @retval EFI_STATUS
**/

EFI_STATUS
EFIAPI
ProgramNbRegBeforeEndofPei(
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR    *NotifyDescriptor,
    IN VOID                         *InvokePpi
)
{
    EFI_STATUS                  Status;
    EFI_BOOT_MODE               BootMode;
    UINTN                       PegAddress;
    UINT8                       CapPtr;
    UINT8                       index;
    UINT8                       PrimaryBus;
    UINT8                       SecondaryBus;
    UINT8                       PegBus;
    UINT8                       PegDev;
    UINT8                       PegFun;
    UINT8                       PegReg;

    CapPtr = 0;

    Status = (*PeiServices)->GetBootMode((CONST EFI_PEI_SERVICES **)PeiServices, &BootMode);

    ASSERT_EFI_ERROR(Status);

    if (EFI_ERROR(Status)) {
        return Status;
    }

    if (BootMode == BOOT_ON_S3_RESUME) {
        // Porting if needed.

        for (index = 0; index < gNBPciBridgeCount; index++) {

            PegBus = gNBPciBridge[index].Bus;
            PegDev = gNBPciBridge[index].Dev;
            PegFun = gNBPciBridge[index].Fun;
            PegReg = gNBPciBridge[index].Reg;

            if (READ_PCI32(PegBus, PegDev, PegFun, PegReg) == 0xFFFFFFFF) {
                continue;
            }
            if (IsCmlCpu () && (PegDev == SA_PEG6_DEV_NUM)) {
                continue;
            }

            if (IsCmlCpu ()){
                if (!(READ_PCI8(PegBus, PegDev, PegFun, R_SA_PEG_SLOTSTS_OFFSET) & BIT06)){
                    continue;
                }
            }else {
                if (!(READ_PCI8(PegBus, PegDev, PegFun, R_PCIE_SLSTS) & BIT06)){
                    continue;
                }
            }

            PrimaryBus = READ_PCI8(PegBus, PegDev, PegFun, PCI_BRIDGE_PRIMARY_BUS_REGISTER_OFFSET + 1);
            SecondaryBus = READ_PCI8(PegBus, PegDev, PegFun, PCI_BRIDGE_PRIMARY_BUS_REGISTER_OFFSET + 2);

            for (; PrimaryBus <= SecondaryBus; PrimaryBus++) {
                PegAddress = NB_PCIE_CFG_ADDRESS(PrimaryBus, 0, 0, 0);

                // Network Card.
                if (READ_MEM8(PegAddress + 0x0B) == 0x02) {
                    // Find Cap ID 0x01
                    CapPtr = (UINT8)NbFindCapPtr(PegAddress, 0x01);
                    if(CapPtr != 0) {
                        // Clear PME status
                        SET_MEM16((PegAddress + CapPtr + 0x04), BIT15);
                    }
                }
            }

            if (IsCmlCpu ()){
                // Clear root port PME status
                SET_PCI8(PegBus, PegDev, PegFun, 0xC2, BIT01);
            }else {
                // Clear root port PME status
                SET_PCI8(PegBus, PegDev, PegFun, 0x62, BIT01);
            }
        }

    } else {

#if (defined ENABLE_ABOVE_4G_MEM_DURING_BIOS_POST && (ENABLE_ABOVE_4G_MEM_DURING_BIOS_POST == 0))
       EFI_PEI_HOB_POINTERS    Hob;

       //
       // Get the HOB list for processing
       //
       Hob.Raw = GetHobList ();

       //
       // Collect memory ranges
       //
        while (!END_OF_HOB_LIST (Hob)) {
          if (Hob.Header->HobType == EFI_HOB_TYPE_RESOURCE_DESCRIPTOR) {
             if ((Hob.ResourceDescriptor->PhysicalStart >= BASE_4GB) &&
               (Hob.ResourceDescriptor->ResourceType == EFI_RESOURCE_SYSTEM_MEMORY)) {
            	 Hob.Header->HobType = EFI_HOB_TYPE_UNUSED;
            	 DEBUG((DEBUG_INFO, "NBPEI: Remove memory above 4G!.\n"));
             }
          }
          Hob.Raw = GET_NEXT_HOB (Hob);
        }
#endif

    }

    return  EFI_SUCCESS;
}

//----------------------------------------------------------------------------
// BaseMemoryTest
//----------------------------------------------------------------------------

/**
    This function performs the base memory test.

    @param PeiServices Pointer to the PEI services table
    @param This Pointer to the Base Memory Test PPI
    @param BeginAddress The begin address for test.
    @param MemoryLength The length in byte for test.
    @param Operation The memort test operated policy.
    @param ErrorAddress The error address when test is failed.

        EFI_STATUS
    @retval EFI_DEVICE_ERROR Tge base memory test is failure.
**/

EFI_STATUS
EFIAPI
BaseMemoryTest(
    IN  EFI_PEI_SERVICES            **PeiServices,
    IN  PEI_BASE_MEMORY_TEST_PPI    *This,
    IN  EFI_PHYSICAL_ADDRESS        BeginAddress,
    IN  UINT64                      MemoryLength,
    IN  PEI_MEMORY_TEST_OP          Operation,
    OUT EFI_PHYSICAL_ADDRESS        *ErrorAddress
)
{

#if defined PEI_MRC_BASE_MEMORY_TEST_ENABLE && PEI_MRC_BASE_MEMORY_TEST_ENABLE == 1
    UINT32                                 TestPattern;
    UINT32                                 TestMask;
    UINT32                                 SpanSize;
    EFI_PHYSICAL_ADDRESS                   TempAddress;

    (*PeiServices)->ReportStatusCode (
                        PeiServices,
                        EFI_PROGRESS_CODE,
                        EFI_COMPUTING_UNIT_MEMORY + EFI_CU_MEMORY_PC_TEST,
                        0,
                        NULL,
                        NULL
                        );

    TestPattern = 0x5A5A5A5A;
    TestMask = 0;
    SpanSize = 0;

    //
    // Make sure we don't try and test anything above the max physical address range
    //
    ASSERT_EFI_ERROR ((BeginAddress + MemoryLength < 0xFFFFFFFFFFFFFFFF));

    switch (Operation) {
        case Extensive:
            SpanSize = 0x4;
            break;
        case Sparse:
        case Quick:
            SpanSize = 0x40000;
            break;
        case Ignore:
            return EFI_SUCCESS;
    }

    //
    // Write the test pattern into memory range
    //
    TempAddress = BeginAddress;
    while (TempAddress < BeginAddress + MemoryLength) {
        (*(UINT32*)(UINTN)TempAddress) = TestPattern;
        TempAddress += SpanSize;
    }

    //
    // Read pattern from memory and compare it
    //
    TempAddress = BeginAddress;
    while (TempAddress < BeginAddress + MemoryLength) {
        if ((*(UINT32*)(UINTN)TempAddress) != TestPattern) {
            *ErrorAddress = TempAddress;
            (*PeiServices)->ReportStatusCode (
                                PeiServices,
                                EFI_ERROR_CODE + EFI_ERROR_UNRECOVERED,
                                EFI_COMPUTING_UNIT_MEMORY + EFI_CU_MEMORY_EC_UNCORRECTABLE,
                                0,
                                NULL,
                                NULL
                                  );
            return EFI_DEVICE_ERROR;
        } else {
            (*(UINT32*)(UINTN)TempAddress)  = 0;
        }
        TempAddress += SpanSize;
    }
#endif

    return EFI_SUCCESS;
}

/**
    This function is the entry point for this PEI.
    it must be ported to do NB specific programming needed
    at power-on, both in wakeup path as well as power-on path.

    @param FfsHeader   Pointer to the FFS file header
        PeiServices Pointer to the PEI services table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.

    @note  This function should initialize North Bridge before memory
              detection.
              Install AMI_PEI_NBINIT_POLICY_PPI to indicate that NB Init
              PEIM is installed
**/

EFI_STATUS
EFIAPI
NbPeiInit (
    IN       EFI_PEI_FILE_HANDLE  FileHandle,
    IN CONST EFI_PEI_SERVICES     **PeiServices
    )
{
    EFI_STATUS                  Status;

    PEI_PROGRESS_CODE (PeiServices, PEI_CAR_NB_INIT);

    //
    // For PCIE Length dymanic adjustment (If this feature supported)
    //
#ifdef AMI_PCIE_DYNAMIC_SUPPORT_FLAG
    NBDynamicPcieLengthAdjustment(PeiServices);
#endif

    // Install the NB Init Policy PPI
    Status = (*PeiServices)->InstallPpi(PeiServices, &mPpiList[0] );
    ASSERT_EFI_ERROR (Status);

    // Set up necessary PPI notifications
    Status = (*PeiServices)->NotifyPpi( PeiServices, &mNotifyList[0] );
    ASSERT_EFI_ERROR (Status);

    return EFI_SUCCESS;
}
