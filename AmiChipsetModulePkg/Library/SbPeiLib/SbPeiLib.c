//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SbPeiLib.c
    This file contains code for Southbridge initialization library function
    in the PEI stage

**/

//-------------------------------------------------------------------------
// Include(s)
//-------------------------------------------------------------------------
#include <Efi.h>
#include <Pei.h>
#include <Hob.h>
#include <Token.h>
#include <Ppi/PciCfg2.h>
#include <Ppi/CpuIo.h>
#include <Ppi/SbPpi.h>
#include <Guid/Rtc.h>
#include <Sb.h>
#include <Library/SbCspLib.h>
#include <Library/AmiChipsetIoLib.h>
#include <Library/GpioLib.h>
#include <PlatformBoardId.h>
#include <Library/PeiServicesLib.h>
#include <Library/HobLib.h>
#include <Library/PchCycleDecodingLib.h>
#include <AmiPchRegsPcr.h>
#include <Register/ItssRegs.h>
#include <Ppi/SbChipsetPpi.h>
#include <Library/PmcLib.h>

//----------------------------------------------------------------------------
// GUID Definition(s)
//----------------------------------------------------------------------------

static EFI_GUID gRecoveryBootModeGuid       = EFI_PEI_BOOT_IN_RECOVERY_MODE_PEIM_PPI;

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

BOOLEAN IsRecovery (
    IN EFI_PEI_SERVICES             **PeiServices,
    IN EFI_PEI_PCI_CFG2_PPI         *PciCfg,
    IN EFI_PEI_CPU_IO_PPI           *CpuIo
);

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)

// Protocol Definition(s)

// External Declaration(s)

//----------------------------------------------------------------------------
// Installed PPI Definition(s)
//----------------------------------------------------------------------------

static EFI_PEI_PPI_DESCRIPTOR mBootModePpi[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, \
      &gEfiPeiMasterBootModePpiGuid, NULL },
};

static EFI_PEI_PPI_DESCRIPTOR mRecoveryModePpi[] = {
    { EFI_PEI_PPI_DESCRIPTOR_PPI | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST, \
      &gRecoveryBootModeGuid, NULL },
};

/**
    This function determines CMOS data is available.

    @param PeiServices - Pointer to the Pei Services function and data
        structure.

    @retval TRUE CMOS data is bad
    @retval FALSE CMOS DATA is available
**/

BOOLEAN AmiIsCmosBad (
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN EFI_PEI_CPU_IO_PPI   	*CpuIo
)
{
    UINT8               Nmi;

    ///
    /// Preserve NMI bet setting
    ///
    SET_MEM32(SB_PCR_ADDRESS(PID_ITSS, R_ITSS_PCR_GIC), B_ITSS_PCR_GIC_AME);
    Nmi    = IoRead8 ((UINT64) CMOS_ADDR_PORT) & 0x80;
    RESET_MEM32(SB_PCR_ADDRESS(PID_ITSS, R_ITSS_PCR_GIC), B_ITSS_PCR_GIC_AME);

    IoWrite8 ((UINT64) CMOS_ADDR_PORT, CMOS_BAD_REG | Nmi);
    if (IoRead8 ((UINT64) CMOS_DATA_PORT) & (BIT6 + BIT7)) {
      return TRUE;
    } else {
      return FALSE;
    }
}

#if KBC_SUPPORT && Recovery_SUPPORT
/**
    This function resets Keyboard controller for Ctrl-Home
    recovery function.

    @param PeiServices - Pointer to the Pei Services function and
        data structure
    @param CpuIo       - Pointer to the CPU I/O PPI
    @param PciCfg      - Pointer to the PCI Configuration PPI

    @retval VOID

    @note  No porting required.
**/

VOID ResetKbc (
    IN CONST EFI_PEI_SERVICES   **PeiServices,
    IN EFI_PEI_CPU_IO_PPI   	*CpuIo,
    IN EFI_PEI_PCI_CFG2_PPI     *PciCfg
)
{
    volatile UINT8      KbcSts = 0;
//    volatile UINT8      Buffer8;
    UINT32              TimeOut = 0x100;

    // Reset KBC
    if (CpuIo->IoRead8( PeiServices, CpuIo, KBC_IO_STS ) != 0xff) {
        // Clear KBC buffer
        do {
            CpuIo->IoRead8( PeiServices, CpuIo, KBC_IO_DATA );
            KbcSts = CpuIo->IoRead8( PeiServices, CpuIo, KBC_IO_STS ); // 0x64
            TimeOut--;
        } while ((KbcSts & 3) && (TimeOut != 0));


        // Send BAT command
        CpuIo->IoWrite8( PeiServices, CpuIo, KBC_IO_STS, 0xaa ); // 0x64

        // IBFree
        for (TimeOut = 0; TimeOut < 0x1000; TimeOut++) {
            CpuIo->IoWrite8( PeiServices, CpuIo, IO_DELAY_PORT, KbcSts );
            KbcSts = CpuIo->IoRead8( PeiServices, CpuIo, KBC_IO_STS ); // 0x64
            if ((KbcSts & 2) == 0) break;
        }

        // OBFree
        for (TimeOut = 0; TimeOut < 0x500; TimeOut++) {
            CpuIo->IoWrite8( PeiServices, CpuIo, IO_DELAY_PORT, KbcSts );
            KbcSts = CpuIo->IoRead8( PeiServices, CpuIo, KBC_IO_STS ); // 0x64
            if (KbcSts & 1) break;
        }

        // Get result if needed
        if (KbcSts & 1)
            CpuIo->IoRead8( PeiServices, CpuIo, KBC_IO_DATA );
    }

    // Clear KBC status buffer.
    KbcSts = CpuIo->IoRead8 ( PeiServices, CpuIo, KBC_IO_STS ); // 0x64
}
#endif

/**
    This function determines the boot mode of the system.
    After the correct boot mode has been determined, the PEI
    Service function SetBootMode is called and then
    the MasterBootModePpi is installed

    @param PeiServices - Pointer to the Pei Services function and
        data structure

    @retval Always returns EFI_SUCCESS
        Also defines the boot mode for the system
**/

EFI_STATUS AmiSbUpdateBootMode (
    IN CONST EFI_PEI_SERVICES  **PeiServices
)
{
    EFI_STATUS              Status;
    EFI_BOOT_MODE           BootMode;
    EFI_PEI_PCI_CFG2_PPI    *PciCfg;
    EFI_PEI_CPU_IO_PPI      *CpuIo;
    BOOLEAN					BootModeChange = FALSE;

    DEBUG ((DEBUG_INFO, "AmiSbPeiLib: AmiSbUpdateBootMode Entry\n"));

    PciCfg = (*PeiServices)->PciCfg;
    CpuIo  = (*PeiServices)->CpuIo;

    // In DetectBootMode() of PlatSamplePkg should already check boot mode.
    (*PeiServices)->GetBootMode (PeiServices, &BootMode);
    DEBUG ((DEBUG_INFO, "AmiSbPeiLib: BootMode = %x\n", (UINTN)BootMode));

    if (BootMode != BOOT_IN_RECOVERY_MODE) {
        if (AmiIsCmosBad(PeiServices, CpuIo)) {
            BootMode = BOOT_WITH_DEFAULT_SETTINGS;
            DEBUG ((DEBUG_INFO, "Boot mode = BOOT_WITH_DEFAULT_SETTING\n"));
            BootModeChange = TRUE;

#if FORCE_USER_TO_SETUP_IF_CMOS_BAD
{
            UINT16              HobSize = sizeof(CMOS_BAD_HOB);
            EFI_GUID            CmosBadHobGuid = CMOS_BAD_HOB_GUID;
            CMOS_BAD_HOB        *CmosBadHob;

            Status = (*PeiServices)->CreateHob( PeiServices,
                                            EFI_HOB_TYPE_GUID_EXTENSION,
                                            HobSize,
                                            &CmosBadHob);
            if (!EFI_ERROR(Status)) {
                CmosBadHob->Header.Name = CmosBadHobGuid;
            }
}
#endif
        }
        if (BootMode != BOOT_ON_S3_RESUME) {
#if KBC_SUPPORT && FORCED_6064_DECODE_ENABLE
            Status = SbLibSetLpcDeviceDecoding(NULL,0x60, 0, dsPS2K);         // Decode SB Port 0x60,0x64
#endif

#if KBC_SUPPORT && Recovery_SUPPORT && PERFORM_KBC_RESET
            ResetKbc(PeiServices,  CpuIo, PciCfg);
#endif

            if (IsRecovery((EFI_PEI_SERVICES **)PeiServices, PciCfg, CpuIo)) {
                BootMode = BOOT_IN_RECOVERY_MODE;
                DEBUG ((DEBUG_INFO, "Boot mode = BOOT_IN_RECOVERY_MODE\n"));
                BootModeChange = TRUE;
            }
        }
    }

    // Set the system BootMode
    if (BootModeChange) {
      (*PeiServices)->SetBootMode(PeiServices, BootMode);
    }

    // Let everyone know that boot mode has been determined by installing the
    // MasterBootMode PPI
//    (*PeiServices)->InstallPpi (PeiServices, mBootModePpi);

    (*PeiServices)->GetBootMode (PeiServices, &BootMode);

    if (BootModeChange && (BootMode == BOOT_IN_RECOVERY_MODE)) {
      // Recovery Boot Mode PPI
      Status = (*PeiServices)->LocatePpi (PeiServices,
                                          &gRecoveryBootModeGuid,
                                          0,
                                          NULL,
                                          NULL);
      if( EFI_ERROR(Status) ) {
        (*PeiServices)->InstallPpi (PeiServices, mRecoveryModePpi);
      }
    }

#if SYSTEM_REBOOT_NORMALLY_IF_S3_IS_FAILED
    if (BootMode == BOOT_ON_S3_RESUME) //S3 Boot Mode PPI
        WRITE_IO16_PM(R_ACPI_IO_PM1_CNT, READ_IO16_PM(R_PCH_ACPI_PM1_CNT) & 0xe3ff ); // Clear S3 for avoiding S3 resume twice
#endif

    DEBUG ((DEBUG_INFO, "AmiSbPeiLib: AmiSbUpdateBootMode Exit\n"));

    return EFI_SUCCESS;
}

