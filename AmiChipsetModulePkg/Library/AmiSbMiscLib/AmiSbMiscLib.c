//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiSbMiscLib.c
    South Bridge Miscellaneous functions Library implementation

*/

#include <Token.h>
#include <Library/AmiSbMiscLib.h>
#include <Library/AmiGpioLib.h>
#include <Library/BaseLib.h>
#include <Library/IoLib.h>
#include <Sb.h>
#include <Library/HobLib.h>
#include <Library/PcdLib.h>
#include <Library/GpioLib.h>
#include <Library/GpioPrivateLib.h>
#include <Library/AmiChipsetIoLib.h>
#include <Library/SbCspLib.h>
#include <Library/PchCycleDecodingLib.h>
#include <Library/PchInfoLib.h>
#include <Library/PmcLib.h>
#include <Register/PmcRegsTgp.h>
#include <PchBdfAssignment.h>
#include <Library/SataSocLib.h>
#include <Library/TimerLib.h>
#include <Register/PchRegs.h>
#include <Register/GbeRegs.h>
#include <Register/HdaRegs.h>
#include <AmiGpioRegs.h>
#include <AmiPchRegsPcr.h>
#include <AmiCpuSbInfo.h>
#include <Register/PchRegsPsth.h>
#include <Register/PchDmiRegs.h>
#include <SbElinks.h>
#include <PciBus.h>
#include <AmiPchRegsPsfPlat.h>
#include <Library/WdtCommonLib.h>
#include <Library/DebugLib.h>
#include <Library/ReportStatusCodeLib.h>

#if defined(POST_TIME_TUNING_SUPPORT) && POST_TIME_TUNING_SUPPORT
#include <FastBoot2.h>
#endif

typedef enum {
    SystemWarmBoot = 1,                 ///< Warm boot
    SystemS3Resume,                     ///< S3 resume
    SystemBootModeMax = 0xFF            ///< 
} SbWarmBootType;

/**
    This function Shuts the system down (S5)

    @param VOID

    @retval VOID

**/
VOID SbLibShutdown (
    VOID
)
{
    //Check if Sleep SMI is enabled we will disable it.
    RESET_IO16_PM(R_ACPI_IO_SMI_EN, BIT04);  // 0x30

    //Clear All PM Statuses
    WRITE_IO16_PM(R_ACPI_IO_PM1_STS, \
           READ_IO16_PM(R_ACPI_IO_PM1_STS)); // 0x00

    //Go to S5
    SET_IO16_PM(R_ACPI_IO_PM1_CNT, 0x0f << 10); // 0x04

    EFI_DEADLOOP()
}

/**
    This function is to perform the initialization before the extended
    reset call interface function provided by SB.

    @param ResetType  - The extended type of reset to be generated

    @retval UINT8     - Output Data to Port 0xCF9. 0xFF means ResetType
                        is not supported.
**/

UINT8 SbLibExtResetSystemInit (
    IN SB_EXT_RESET_TYPE  ResetType
)
{
    //UINT16              GpioBase;
    UINT8               OutputData;
    UINTN               PmcBaseAddress;
    UINT32              PchPwrmBase;
    PCH_SERIES          PCHSeries;
    
    //GpioBase = READ_PCI16_SB (R_PCH_LPC_GPIO_BASE) & B_PCH_LPC_GPIO_BASE_BAR;
    PmcBaseAddress = SB_PCIE_CFG_ADDRESS (
                       DEFAULT_PCI_BUS_NUMBER_PCH,
                       PCI_DEVICE_NUMBER_PCH_PMC,
                       PCI_FUNCTION_NUMBER_PCH_PMC, 0
                       );
  
    PchPwrmBase = PmcGetPwrmBase ();

    // Issue some delay before system reset.
    CountTime(4000, PM_BASE_ADDRESS); // 1ms

    // Disable All SMI Enables, include the Global SMI.
    WRITE_IO32_PM(R_ACPI_IO_SMI_EN, 0); // 0x30

    switch (ResetType) {
        case SbResetFull:
        case SbResetGlobal:
        case SbResetGlobalWithEc:
            /*
            WRITE_IO32 ((GpioBase + R_PCH_GP_RST_SEL), 0);
            WRITE_IO32 ((GpioBase + R_PCH_GP_RST_SEL2), 0);
            WRITE_IO32 ((GpioBase + R_PCH_GP_RST_SEL3), 0);
            */
        
            if ((ResetType == SbResetGlobal) || (ResetType == SbResetGlobalWithEc)) {
                SET_MEM32 (
                  PchPwrmBase + R_PMC_PWRM_ETR3,
                  (UINT32) (B_PMC_PWRM_ETR3_CF9GR)
                  );
            }
        
            if ((ResetType == SbResetGlobalWithEc) &&
                  ((READ_MEM32 (PchPwrmBase + R_PMC_PWRM_S4_PWRGATE_POL) &
                   (B_PMC_PWRM_S4_PWRGATE_POL_S4AC_GATE_SUS | B_PMC_PWRM_S4_PWRGATE_POL_S4DC_GATE_SUS)) == 0) &&
                  ((READ_MEM32 (PchPwrmBase + R_PMC_PWRM_S5_PWRGATE_POL) &
                   (B_PMC_PWRM_S5_PWRGATE_POL_S5AC_GATE_SUS | B_PMC_PWRM_S5_PWRGATE_POL_S5DC_GATE_SUS)) == 0)) {
              PCHSeries = PchSeries();
              if (PCHSeries == PCH_H) {
                /// 1. Set GPIOBASE + offset 00h[30] = 1b (for non-Deep Sx enabled platforms)
                /// 2. Set GPIOBASE + offset 04h[30] = 0b (for non-Deep Sx enabled platforms)
                /// 3. Set GPIOBASE + offset 0Ch[30] = 0b (for non-Deep Sx enabled platforms)
                /// 4. Set GPIOBASE + offset 60h[30] = 1b (for non-Deep Sx enabled platforms)
                /// NOTE: For Deep Sx enabled platforms steps 1,2 and 3 should be skipped and pin should be left in native mode
                /// 5. Set CF9GR bit, D31:F0:ACh[20], issue a Global Reset through a 0xCF9 write of either 06h or 0Eh commands.
                /// Global Reset MEI Message
                /// 1. BIOS makes sure GPIO30 is left in native mode (default mode) before sending a Global Reset MEI message.
                ///
                /*
                SET_IO32(GpioBase + R_PCH_GPIO_USE_SEL, BIT30);
                RESET_IO32(GpioBase + R_PCH_GPIO_IO_SEL, BIT30);
                RESET_IO32(GpioBase + R_PCH_GPIO_LVL, BIT30);
                */
                /*
                SET_IO32(GpioBase + R_PCH_GP_30_CONFIG0, B_PCH_GPIO_OWN0_GPIO_USE_SEL);
                RESET_IO32(GpioBase + R_PCH_GP_30_CONFIG0, B_PCH_GPIO_OWN0_GPIO_IO_SEL);
                RESET_IO32(GpioBase + R_PCH_GP_30_CONFIG0, B_PCH_GPIO_OWN0_GPO_LVL);
                */
              }
              //SET_IO32(GpioBase + R_PCH_GP_RST_SEL, BIT30);
            }
        
            OutputData = V_PCH_IO_RST_CNT_FULLRESET;
            return OutputData;
      
        default:
            return 0xFF;
    }
}

/**
    This function is the extended reset call interface function
    provided by SB.

    @param ResetType - The extended type of reset to be generated

    @retval SYSTEM RESET
**/

VOID SbLibExtResetSystem (
    IN SB_EXT_RESET_TYPE  ResetType
)
{
    UINT8               OutputData;
    
    OutputData = SbLibExtResetSystemInit (ResetType);
    if (OutputData != 0xFF) {
        WRITE_IO8 (R_PCH_IO_RST_CNT, OutputData);
        
        // We should never get this far
        EFI_DEADLOOP(); 
    }
}

/**
    This function is the reset call interface function published
    by the reset PPI

    @param ResetType Type of reset to be generated

    @retval VOID

**/
VOID SBLib_ResetSystem (
    IN  EFI_RESET_TYPE  ResetType
)
{
    UINT8               OutputData;
    UINT32              Data32;
    UINTN               PmcBaseAddress;
    UINT16              PmBase;
    UINT32              PchPwrmBase;

    PmcBaseAddress = SB_PCIE_CFG_ADDRESS (
                       DEFAULT_PCI_BUS_NUMBER_PCH,
                       PCI_DEVICE_NUMBER_PCH_PMC,
                       PCI_FUNCTION_NUMBER_PCH_PMC, 0
                       );

    PchPwrmBase = PmcGetPwrmBase ();
    
    PmBase = SbGetAcpiBaseAddress();
    
    // Set WDT to allow known reset
    WdtAllowKnownReset();

    switch (ResetType) {
        case EfiResetWarm:
            CspLibCapsuleUpdateResetWrapper();
            WRITE_IO8 (R_PCH_IO_RST_CNT, V_PCH_IO_RST_CNT_SOFTSTARTSTATE);
            // Follow Intel PchResetCommon.c PchReset() to change WarmReset from 04 to 06 
            OutputData  = V_PCH_IO_RST_CNT_HARDRESET;
            break;

        case EfiResetCold:
            WRITE_IO8 (R_PCH_IO_RST_CNT, V_PCH_IO_RST_CNT_HARDSTARTSTATE);
// [EIP81593]>
#if defined COLD_RESET_WITH_POWER_CYCLE && COLD_RESET_WITH_POWER_CYCLE == 1
            OutputData  = V_PCH_IO_RST_CNT_FULLRESET;
#else
            OutputData  = V_PCH_IO_RST_CNT_HARDRESET;
#endif
// <[EIP81593]
            break;

        case EfiResetShutdown:
            //
            // Firstly, ACPI decode must be enabled
            //

            SET_MEM8 (
                    PchPwrmBase + R_PMC_PWRM_ACPI_CNT,
                    (UINT8) (B_PMC_PWRM_ACPI_CNT_ACPI_EN)
                    );

            //
            // Then, GPE0_EN should be disabled to avoid any GPI waking up the system from S5
            //
            WRITE_IO32 ((UINTN) (PmBase + R_ACPI_IO_GPE0_EN_127_96), 0);

            //
            // Secondly, PwrSts register must be cleared
            //
            // Write a "1" to bit[8] of power button status register at
            // (PM_BASE + PM1_STS_OFFSET) to clear this bit
            //
            WRITE_IO16 ((UINTN) (PmBase + R_ACPI_IO_PM1_STS), B_ACPI_IO_PM1_STS_PWRBTN);

            //
            // Finally, transform system into S5 sleep state
            //
            Data32  = READ_IO32 ((UINTN) (PmBase + R_ACPI_IO_PM1_CNT));
            Data32  = (UINT32) ((Data32 &~(B_ACPI_IO_PM1_CNT_SLP_TYP + B_ACPI_IO_PM1_CNT_SLP_EN)) | V_ACPI_IO_PM1_CNT_S5);
            WRITE_IO32 ((UINTN) (PmBase + R_ACPI_IO_PM1_CNT), Data32);
            Data32 = Data32 | B_ACPI_IO_PM1_CNT_SLP_EN;
            WRITE_IO32 ((UINTN) (PmBase + R_ACPI_IO_PM1_CNT), Data32);

            return;

        default:
            SbLibExtResetSystem(ResetType);
            return;
    }

    WRITE_IO8 (R_PCH_IO_RST_CNT, OutputData);
    //
    // Waiting for system reset
    //
    EFI_DEADLOOP ()
}

/**
    This function determines if the system should boot with the
    default configuration. 

    @param PeiServices Pointer to the PEI services table
    @param ReadVariablePpi Pointer to the Read Variable#2 PPI
                           (The pointer can be used to read and 
                           enumerate existing NVRAM variables)

    @retval TRUE Firmware will boot with default configuration.

    @note  1. If boot with default configuration is detected, default
                 values for NVRAM variables are used.
              2. Normally we have to check RTC power status or CMOS clear
                 jumper status to determine whether the system should boot
                 with the default configuration.
**/
BOOLEAN SbIsDefaultConfigMode (
    IN EFI_PEI_SERVICES                 **PeiServices,
    IN EFI_PEI_READ_ONLY_VARIABLE2_PPI  *ReadVariablePpi )
{
    UINT8           Buffer8;
    UINT32          PchPwrmBase;
    
    PchPwrmBase = PmcGetPwrmBase ();
    Buffer8 = MmioRead8 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_B);
    
    return (Buffer8 & B_PMC_PWRM_GEN_PMCON_B_RTC_PWR_STS) ? TRUE : FALSE;
}

/**
    This function delays for the number of micro seconds passed in

    @param DelayTime Number of microseconds(us) to delay
    @param BaseAddr The I/O base address of the ACPI registers

    @retval EFI_STATUS based on errors that occurred while waiting
                       for time to expire.

**/
EFI_STATUS 
CountTime (
    IN  UINTN   DelayTime,
    IN  UINT16  BaseAddr // only needs to be 16 bit for I/O address
)
{
    MicroSecondDelay(DelayTime);
    
    return EFI_SUCCESS;
}
// End Generic Flash part porting hooks

/**
    This function returns SMI state
              
    @param VOID

    @retval TRUE SMI enabled, FALSE - otherwise

    @note  This function must work at runtime. Do not use boot time services/protocols

**/
BOOLEAN SbLib_GetSmiState(
    VOID
)
{
#if SMM_SUPPORT
    static BOOLEAN    OriginalSmiState = FALSE;
    static BOOLEAN    HadBeenCame = FALSE;
    volatile BOOLEAN  SmiState = (READ_IO32_PM(R_ACPI_IO_SMI_EN) & 1) ? \
                                                                 TRUE : FALSE;

    if (HadBeenCame && SmiState) HadBeenCame = FALSE;

    if (HadBeenCame) {
        SmiState = OriginalSmiState;
    } else {
        OriginalSmiState = SmiState;
        HadBeenCame = TRUE;
    }

    return SmiState;
#else
    return FALSE;
#endif
}

/**
    This function disables SMI
              
    @param VOID

    @retval VOID

    @note  This function should be used ONLY in critical parts of code
           This function must work at runtime. Do not use boot time services/protocols

**/
VOID SbLib_SmiDisable(
    VOID
)
{
#if SMM_SUPPORT
    UINT32  SmiCtl = IoRead32 (PM_BASE_ADDRESS + 0x30) ;
//----------------------------------
    SmiCtl &= (~BIT1); //Mask OFF EOS bit
    IoWrite32 ( PM_BASE_ADDRESS + 0x30, SmiCtl & (~BIT0));
#endif
}

/**
    This function enables SMI
              
    @param VOID

    @retval VOID

    @note  This function should be used ONLY in critical parts of code
           This function must work at runtime. Do not use boot time services/protocols

**/
VOID SbLib_SmiEnable(
    VOID
)
{
#if SMM_SUPPORT
    SET_IO32_PM(R_ACPI_IO_SMI_EN, 2); // 0x30
    SET_IO32_PM(R_ACPI_IO_SMI_EN, 1); // 0x30
#endif
}

/**
    This function is PM Specific function to check and Report to
    the System Status Code - CMOS Battery and Power Supply Power 
    loss/failure.

    @param VOID

    @retval VOID

**/
VOID CspLibCheckPowerLoss(
    VOID
)
{
    SB_POWER_LOSS_DATA  SbPwrLossData;

    SbPwrLossData.PowerLossData = PcdGet16(PcdSbPwrLossData) & PcdGet16(PcdSbPwrLossDataMask);

    if(SbPwrLossData.Flags.PwrOkFail) ReportStatusCode (EFI_ERROR_CODE | EFI_ERROR_MAJOR, 0x00);

    //-------------------------------------------------------
    //this bit means it was a power loss on CPU VRM well 
    // during S0 or S1, cleared by writing 0 to it
    if(SbPwrLossData.Flags.CpuPwrFail) ReportStatusCode (EFI_ERROR_CODE | EFI_ERROR_MAJOR, 0x01);

    //-------------------------------------------------------
    //this bit means that S4 signal assertion was not long 
    //enough, cleared by writing 1 to it
    if(SbPwrLossData.Flags.SlpS4Fail) ReportStatusCode (EFI_ERROR_CODE | EFI_ERROR_MINOR, 0x02);

    //-------------------------------------------------------
    //this bit means that a power was shut down because of 
    //CPU Power Trip, cleared by writing 1 to it
    if(SbPwrLossData.Flags.ThermTripSts) ReportStatusCode (EFI_ERROR_CODE | EFI_ERROR_MAJOR, EFI_COMPUTING_UNIT_HOST_PROCESSOR | EFI_CU_HP_EC_THERMAL);

    //-------------------------------------------------------
    //this bit means that RESET# was active 
    //cleared by writing 1 to it
    if(SbPwrLossData.Flags.ResetSts) ReportStatusCode (EFI_ERROR_CODE | EFI_ERROR_MINOR, 0x04);

    //-------------------------------------------------------
    //this bit means that Battery Bad or was removed
    //cleared by writing 1 to it
    if(SbPwrLossData.Flags.PwrFail) ReportStatusCode (EFI_ERROR_CODE | EFI_ERROR_MAJOR, 0x05);

    if(SbPwrLossData.Flags.RtcLostPower) {
        #if defined(SB_BAD_BATTERY_ERR_CODE_SUPPORT) && (SB_BAD_BATTERY_ERR_CODE_SUPPORT != 0)
        ReportStatusCode (EFI_ERROR_CODE | EFI_ERROR_MAJOR, EFI_COMPUTING_UNIT_CHIPSET | EFI_OEM_SPECIFIC | 0x0000000B);
        #endif
    }
}

/**
    Enable or disable SB common functions.

    @param SbDevType - The type of SB device, refer to SB_DEV_TYPE
    @param Enable - TRUE: Enable / FALSE: Disable

    @retval VOID

**/
VOID SbEnableDisableFunctions (
    IN SB_DEV_TYPE  SbDevType,
    IN BOOLEAN      Enable
)
{
    UINTN         DevBase;
    UINT16        RegOffset;
    PCH_SERIES    PCHSeries;

    if (SbDevType >= SB_DEV_MAX) return;

    switch(SbDevType)
    {
        case SB_DEV_LAN:
            // Before modifying LAN Disable bit, make sure it's not locked.
            if (MmioRead32 (PWRM_BASE_ADDRESS + R_PMC_PWRM_ST_PG_FDIS_PMC_1) & B_PMC_PWRM_ST_PG_FDIS_PMC_1_ST_FDIS_LK) {
                return;
            }
            if (Enable){
                // Enable the Internal GbE Controller
                // Set PWRMBASE + 620h[0] = 0b to enable GbE controller
                MmioAnd32 (PWRM_BASE_ADDRESS + R_PMC_PWRM_ST_PG_FDIS_PMC_1, (UINT32) ~B_PMC_PWRM_ST_PG_FDIS_PMC_1_GBE_FDIS_PMC);
                // Read back for posted write to take effect
            } else {
                // Disable the Internal GbE Controller

                DevBase = SB_PCIE_CFG_ADDRESS(SB_BUS, SB_LAN_DEV, SB_LAN_FUN, 0);

                // Set LANDISCTRL, GbE PCI config + 0xA0 bit[0] to 1
                MmioOr32 (DevBase + R_GBE_CFG_LANDISCTRL, B_GBE_CFG_LANDISCTRL_DISABLE);

                // Set LOCKLANDIS, GbE PCI config + 0xA4 bit[0] to 1
                MmioOr32 (DevBase + R_GBE_CFG_LOCKLANDIS, B_GBE_CFG_LOCKLANDIS_LOCK);

                // Set PWRMBASE + 620h[0] = 1b to statically disable GbE Controller
                MmioOr32 (PWRM_BASE_ADDRESS + R_PMC_PWRM_ST_PG_FDIS_PMC_1, B_PMC_PWRM_ST_PG_FDIS_PMC_1_GBE_FDIS_PMC);
            }
            break;
        case SB_DEV_SATA1:
            if (Enable){
                // Enable SATA Controller
                MmioAnd32 (PWRM_BASE_ADDRESS + R_PMC_PWRM_NST_PG_FDIS_1, (UINT32) ~B_PMC_PWRM_NST_PG_FDIS_1_SATA_FDIS_PMC);

            } else {
                // Disable SATA Controller
                MmioOr32 (PWRM_BASE_ADDRESS + R_PMC_PWRM_NST_PG_FDIS_1, B_PMC_PWRM_NST_PG_FDIS_1_SATA_FDIS_PMC);
            }
            break;
        case SB_DEV_AZALIA:
            if (Enable){
                // Enable High Definition Audio

                // Set PWRMBASE + 628h [23] = 0
                MmioAnd32 (PWRM_BASE_ADDRESS + R_PMC_PWRM_NST_PG_FDIS_1, (UINT32)~B_PMC_PWRM_NST_PG_FDIS_1_ADSP_FDIS_PMC);
            } else {
                // Disable High Definition Audio

                // Set PCR[HDA] + 530h [4,2,0] = 1b,1b,1b (BIOS Configuration Lock Down, ADSP Disabled, HDA Disabled)
                MmioAndThenOr32(SB_PCR_ADDRESS(PID_DSP, R_HDA_PCR_FNCFG), (UINT32)~0, \
                                (UINT32)(B_HDA_PCR_FNCFG_BCLD | B_HDA_PCR_FNCFG_ADSPD | B_HDA_PCR_FNCFG_HDASD));

                // Set PWRMBASE + 628h [23] = 1
                MmioOr32 (PWRM_BASE_ADDRESS + R_PMC_PWRM_NST_PG_FDIS_1, B_PMC_PWRM_NST_PG_FDIS_1_ADSP_FDIS_PMC);

                PCHSeries = PchSeries();
                if (PCHSeries == PCH_LP) {
                  RegOffset = R_VER2_PCH_LP_PSF3_PCR_T0_SHDW_AUD_REG_BASE;
                  // Set PCR[PSF3] + PSF_3_AGNT_T0_SHDW_PCIEN_AUD_RS0_D31_F3[8] to 1
                  MmioAndThenOr32(SB_PCR_ADDRESS(PID_PSF3, RegOffset + R_PCH_PSFX_PCR_T0_SHDW_PCIEN), \
                                (UINT32)~0, \
                                (UINT32)B_PCH_PSFX_PCR_T0_SHDW_PCIEN_FUNDIS);
                }
            }
            break;
        default:
            break;
    } // end of switch
}

/**
    Save or Restore All Hardware SMIs

    @param Save TRUE  : Save all HW SMIs
                FALSE : Restore saved HW SMIs

    @retval VOID

**/
VOID SbSaveRestoreAllHwSmi (
    IN BOOLEAN      Save
)
{
    static UINT16     Pm1EnSave;
    static UINT32     SmiEnSave;
    static UINT32     Gpe0EnSave;
    static UINT32     GpiSmiEnSave[PCH_H_GPIO_GROUP_MAX];
    static UINT8      IoTrapSaveMap; // IoTrapSaveMap[3:0] = IOTR[3:0]
    UINT32            Data32;
    UINT8             Index;
    UINT32            GpioGroupInfoLength;
    CONST GPIO_GROUP_INFO *GpioGroupInfo;
    
    GpioGroupInfo = GpioGetGroupInfoTable (&GpioGroupInfoLength);
        
    if (Save) {
        Pm1EnSave = READ_IO16_PM (R_ACPI_IO_PM1_EN);
        SmiEnSave = READ_IO32_PM (R_ACPI_IO_SMI_EN) & ~(B_ACPI_IO_SMI_EN_GBL_SMI | B_ACPI_IO_SMI_EN_EOS | B_ACPI_IO_SMI_EN_APMC);
        
        IoTrapSaveMap = 0;
        for ( Index = 0; Index < 4; Index++ ) {
            IoTrapSaveMap |= (MmioRead32(SB_PCR_ADDRESS(PID_PSTH, R_PSTH_PCR_TRPREG0 + Index * 8)) & B_PSTH_PCR_TRPREG_TSE) << Index;
        }
        
        Gpe0EnSave = READ_IO32_PM (R_ACPI_IO_GPE0_EN_127_96);
        
        for ( Index = 0; Index < GpioGroupInfoLength; Index++ ) {
            GpiSmiEnSave[Index] = 0;
            GpiSmiEnSave[Index] = MmioRead32(SB_PCR_ADDRESS(GpioGroupInfo[Index].Community, GpioGroupInfo[Index].SmiEnOffset));
        }
    } else {
        WRITE_IO16_PM (R_ACPI_IO_PM1_EN, Pm1EnSave);
        Data32 = READ_IO32_PM (R_ACPI_IO_SMI_EN);
        Data32 &= (B_ACPI_IO_SMI_EN_GBL_SMI | B_ACPI_IO_SMI_EN_EOS | B_ACPI_IO_SMI_EN_APMC);
        WRITE_IO32_PM (R_ACPI_IO_SMI_EN, (Data32 | SmiEnSave));
        
        for ( Index = 0; Index < 4; Index++ ) {
            Data32 = MmioRead32(SB_PCR_ADDRESS(PID_PSTH, R_PSTH_PCR_TRPREG0 + Index * 8));
            if(IoTrapSaveMap & (1 << Index)){
                Data32 |= B_PSTH_PCR_TRPREG_TSE;
            } else {
                Data32 &= ~B_PSTH_PCR_TRPREG_TSE;
            }
            MmioWrite32(SB_PCR_ADDRESS(PID_PSTH, R_PSTH_PCR_TRPREG0 + Index * 8), Data32);
            MmioWrite32 (SB_PCR_ADDRESS(PID_DMI, R_PCH_DMI_PCR_IOT1 +( Index * 8)), Data32);
        }
        
        WRITE_IO32_PM (R_ACPI_IO_GPE0_EN_127_96, Gpe0EnSave);
        
        for ( Index = 0; Index < GpioGroupInfoLength; Index++ ) {
            MmioWrite32(SB_PCR_ADDRESS(GpioGroupInfo[Index].Community, GpioGroupInfo[Index].SmiEnOffset), GpiSmiEnSave[Index]);
        }
    }
}

/**
    Disable all HW SMIs

    @param VOID

    @retval VOID

**/
VOID
SbDisableAllHwSmi(
    VOID
)
{
    UINT16 PmBase;

    PmBase = SbGetAcpiBaseAddress();
    
    // Clear PM1_EN
    IoAnd16(PmBase + R_ACPI_IO_PM1_EN, 0);  
    // Clear SMI_EN except B_PCH_SMI_EN_GBL_SMI, B_ACPI_IO_SMI_EN_EOS and B_PCH_SMI_EN_APMC.
    IoAnd32(PmBase + R_ACPI_IO_SMI_EN, (B_ACPI_IO_SMI_EN_GBL_SMI | B_ACPI_IO_SMI_EN_EOS | B_ACPI_IO_SMI_EN_APMC));  
    // Clear GPE0_EN.
    IoAnd32(PmBase + R_ACPI_IO_GPE0_EN_127_96, 0);
    // Clear all GPI SMI.
    GpioDisableAllGpiSmi();
}

/**
    Trigger SW SMI and adding extra I/O instructions around
    the SMI port write reduces the failure rate.

    @param SwSmi - The number of Software SMI

    @retval VOID

**/
VOID SbSwSmiTrigger (
    IN UINT8        SwSmi
)
{
    IoWrite8(0x81, 0xEF);
    IoWrite8(0x81, 0xEF);
    IoWrite8(R_PCH_IO_APM_CNT, SwSmi);
    IoWrite8(0x81, 0xEF);
    IoWrite8(0x81, 0xEF);
}

/**
    Trigger SW SMI and return the S/W SMI data from the S/W SMI data port.

    @param SwSmi The number of Software SMI
    @param Data Pointer to the data to be written to the S/W SMI data port.

    @return Data Pointer to the data read from the S/W SMI data port.

**/
VOID SbSwSmiIo (
    IN     UINT8    SwSmi,
    IN OUT UINT8    *Data
)
{
    IoWrite8(R_PCH_IO_APM_STS, *Data);
    SbSwSmiTrigger(SwSmi);
    *Data = IoRead8(R_PCH_IO_APM_STS);
}

/**
    Get data from S/W SMI I/O port and return the address of S/W SMI 
    I/O port.

    @param DataValue Pointer to the data buffer for receiving the S/W SMI
                     number read from S/W SMI I/O port.

    @return DataValue Pointer to the data buffer contained the S/W SMI
                      number read from S/W SMI I/O port.

**/
UINT16 SbGetSwSmi (
    IN OUT UINT32   *DataValue
)
{
    *DataValue = (UINT32)(IoRead8(R_PCH_IO_APM_CNT));
    
    return R_PCH_IO_APM_CNT;
}

/**
    Get Intel TCO2 Status address.(Intel Chipset Only)

    @param AcpiBaseAddr ACPI Base address, it is defined by PM_BASE_ADDRESS
                        normally.

    @return The address of TCO2 status register.
            0xFFFF - not supported.

**/
UINT16 SbGetTco2StsAddress (
    IN UINT16       AcpiBaseAddr
)
{
    return TCO_BASE_ADDRESS + R_TCO_IO_TCO2_STS;
}

/**
    Get Intel TCO2 Control address. (Intel Chipset Only)

    @param AcpiBaseAddr ACPI Base address, it is defined by PM_BASE_ADDRESS
                        normally.

    @retval The address of TCO2 control register.
            0xFFFF - not supported.

**/
UINT16 SbGetTco2CntAddress (
    IN UINT16       AcpiBaseAddr
)
{
    return TCO_BASE_ADDRESS + R_TCO_IO_TCO2_CNT;
}

/**
    Set After G3 bit.

    @param Set
           TRUE  = Enable G3 Bit
           FALSE = Disable G3 Bit

    @retval VOID

**/
VOID SetAfterG3Bit (
    IN BOOLEAN      Set
)
{
    UINT8  Data8;

    UINT32 PchPwrmBase;
    
    PchPwrmBase = PmcGetPwrmBase ();
    Data8 = MmioRead8 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A);
    if (Set) {
        Data8 |= B_PMC_PWRM_GEN_PMCON_A_AFTERG3_EN;
    } else {
        Data8 &= (UINT8)~B_PMC_PWRM_GEN_PMCON_A_AFTERG3_EN;
    }
    
    MmioWrite8 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A, Data8);
}

/**
    Check After G3 bit.

    @param VOID

    @retval TRUE:  G3 bit is set
            FALSE: G3 bit is not set

**/
BOOLEAN SbCheckAfterG3 (
    VOID
)
{

   UINT32 PchPwrmBase;
  
   PchPwrmBase = PmcGetPwrmBase ();
   if (MmioRead8 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A) & B_PMC_PWRM_GEN_PMCON_A_AFTERG3_EN) {
       return TRUE;
   } else {
       return FALSE;
   }
}

/**
    Disable LPC Super I/O Devices

    @param SioType - The type of SIO device, refer to SB_LPC_SIO_TYPE.

    @retval VOID

**/
VOID SbDisableLpcDevices (
    IN SB_LPC_SIO_TYPE  SioType
)
{
    UINT16 Data16;
    Data16 = READ_PCI16_SB (R_LPC_CFG_IOE);
    switch (SioType) {
      case SbComA:
        Data16 &= ~B_LPC_CFG_IOE_CAE;
        break;
      case SbComB:
        Data16 &= ~B_LPC_CFG_IOE_CBE;
        break;
      case SbLpt:
        Data16 &= ~B_LPC_CFG_IOE_PPE;
        break;
      case SbFdd:
        Data16 &= ~B_LPC_CFG_IOE_FDE;
        break;
      case SbGameL:
        Data16 &= ~B_LPC_CFG_IOE_LGE;
        break;
      case SbGameH:
        Data16 &= ~B_LPC_CFG_IOE_HGE;
        break;
      case SbKbc:
        Data16 &= ~B_LPC_CFG_IOE_KE;
        break;
      case SbMc:
        Data16 &= ~B_LPC_CFG_IOE_ME1;
        break;
      case SbCnf1:
        Data16 &= ~B_LPC_CFG_IOE_SE;
        break;
      case SbCnf2:
        Data16 &= ~B_LPC_CFG_IOE_ME2;
        break;
      default:
        break;
    }
    WRITE_PCI16_SB (R_LPC_CFG_IOE, Data16);
}

/**
    Enable EHCI USB SMI

    @param VOID

    @retval VOID

**/
VOID SbEnableEhciSmi (
    VOID
)
{
  /** PORTING REQUIRED **
  UINT16 PmBase;

  PmBase    = PcdGet16 (PcdAcpiIoPortBaseAddress);
  IoOr32 (PmBase + R_ACPI_IO_SMI_EN, B_PCH_SMI_EN_LEGACY_USB2);
  **/
}

/**
    Disable EHCI USB SMI

    @param VOID

    @retval VOID

**/
VOID SbDisableEhciSmi (
    VOID
)
{
  /** PORTING REQUIRED **
  UINT16 PmBase;

  PmBase    = PcdGet16 (PcdAcpiIoPortBaseAddress);
  IoAnd32 (PmBase + R_ACPI_IO_SMI_EN, ~B_PCH_SMI_EN_LEGACY_USB2);
  IoWrite32 (PmBase + R_ACPI_IO_SMI_STS, B_PCH_SMI_STS_LEGACY_USB2);
  **/
}

/**
    Check power button pressed.

    @param VOID

    @retval TRUE:  Pressed
            FALSE: No Pressed

**/
BOOLEAN
IsPowerButtonPressed(
    VOID
)
{  
    UINT16 PmBase;

    PmBase = SbGetAcpiBaseAddress();

    if (IoRead16 (PmBase + R_ACPI_IO_PM1_STS) & B_ACPI_IO_PM1_STS_PWRBTN) {
        return TRUE;
    } else {
        return FALSE;
    }

    return FALSE;
}

/**
    Enable PCI PME bit.

    @param PciAddress The address got from PCI_LIB_ADDRESS macro in
                      PciLib.h
        #define PCI_LIB_ADDRESS(Bus,Device,Function,Register) \
        (((Register) & 0xfff) | (((Function) & 0x07) << 12) | \
        (((Device) & 0x1f) << 15) | (((Bus) & 0xff) << 20))

    @retval VOID

**/
VOID
SbEnablePciPme(
    IN UINTN        PciAddress
)
{
    UINT8  CapPtr;
    UINTN  PcieBaseAddress;
    UINTN  PcieAddress;
    
    PcieBaseAddress = CspGetPciExpressBaseAddress();
    if (PciAddress >= PcieBaseAddress) {
        PciAddress -= PcieBaseAddress;
    } else {
        ASSERT(PciAddress < 0x10000000);
    }
  
    PcieAddress = CSP_PCIE_CFG_ADDRESS(
                  (PciAddress >> 20) & 0xFF,
                  (PciAddress >> 15) & 0x1F,
                  (PciAddress >> 12) & 0x07,
                  0);  
  
    CapPtr = FindCapPtr (PcieAddress, 0x01);
    // CapPtr is found
    if (CapPtr != 0) {
        // Set PMEE.
        MmioOr16 (PcieAddress + CapPtr + 4, BIT8);
    }
}

/**
    Disable PCI PME bit.

    @param PciAddress The address got from PCI_LIB_ADDRESS macro in
                      PciLib.h
        #define PCI_LIB_ADDRESS(Bus,Device,Function,Register) \
        (((Register) & 0xfff) | (((Function) & 0x07) << 12) | \
        (((Device) & 0x1f) << 15) | (((Bus) & 0xff) << 20))

    @retval VOID

**/
VOID
SbDisablePciPme(
    IN UINTN        PciAddress
)
{
    UINT8  CapPtr;
    UINTN  PcieBaseAddress;
    UINTN  PcieAddress;
    
    PcieBaseAddress = CspGetPciExpressBaseAddress();
    if (PciAddress >= PcieBaseAddress) {
        PciAddress -= PcieBaseAddress;
    } else {
        ASSERT(PciAddress < 0x10000000);
    }
  
    PcieAddress = CSP_PCIE_CFG_ADDRESS(
                  (PciAddress >> 20) & 0xFF,
                  (PciAddress >> 15) & 0x1F,
                  (PciAddress >> 12) & 0x07,
                  0);  
  
    CapPtr = FindCapPtr(PcieAddress, 0x01);
    // CapPtr is found
    if (CapPtr != 0) {
        // Disable PMEE.
        MmioAnd16(PcieAddress + CapPtr + 4, (UINT16)~BIT8);
        // Clear PMES
        MmioWrite16(PcieAddress + CapPtr + 4, BIT15);
    }
}

/**
    Program the related registers for WOL enabled.

    @param VOID

    @retval VOID

**/
VOID SbEnableWolPmConfg (
    VOID
)
{
    UINT32 RegData32;
    UINT32  PchPwrmBase;
    
    PchPwrmBase = PmcGetPwrmBase ();


    ///
    /// PCH BIOS Spec Rev 0.5.0 Section 10.4 Wake-On-LAN (WOL) Implementation
    /// Step 1
    /// Clear D31:F0:A2h[14] = 0b to ensure the LAN PHY will be powered for WOL
    /// when the power source is either the AC or the DC battery.
    ///

    RegData32 = MmioRead32 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A);

    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_DC_PP_DIS;

    ///
    /// Step 2
    /// Clear D31:F0:A2h[13] = 0b to ensure the LAN PHY will be powered for WOL in Deep Sx.
    ///
    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_DSX_PP_DIS;

    ///
    /// Step 3
    /// Set D31:F0:A2h[12] = 1b to ensure the LAN PHY will be powered for WOL after a G3 transition.
    ///
    RegData32 |= (UINT32) B_PMC_PWRM_GEN_PMCON_A_AG3_PP_EN;

    ///
    /// Step 4
    /// Set D31:F0:A2h[11] = 1b to ensure the LAN PHY will be powered for WOL from Sx.
    ///
    RegData32 |= (UINT32) B_PMC_PWRM_GEN_PMCON_A_SX_PP_EN;
    ///
    /// Step 5
    /// Set D31:F0:A2h[0] = 0b and D31:F0:A2h[2] = 0b to avoid clearing write 1 clear bits.
    ///  
    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_GBL_RST_STS;
    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_MS4V;  


    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_HOST_RST_STS;
    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_PWR_FLR;
    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_SUS_PWR_FLR;
    MmioWrite32 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A, RegData32);
}

/**
    Program the related registers for WOL disabled.

    @param VOID

    @retval VOID

**/
VOID SbDisableWolPmConfg (
    VOID
)
{
    UINT32 RegData32;
    UINT32  PchPwrmBase;
    
    PchPwrmBase = PmcGetPwrmBase ();

    ///
    /// D31:F0:A2h[14:11] and D31:F0:A4h[13] are all in RTC or DSW well, so BIOS also
    /// needs to program them while WOL setup option is disabled.
    ///

    RegData32 = MmioRead32 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A);

    RegData32 |= (UINT32) (B_PMC_PWRM_GEN_PMCON_A_DC_PP_DIS | B_PMC_PWRM_GEN_PMCON_A_DSX_PP_DIS);
    RegData32 &= (UINT32) ~(B_PMC_PWRM_GEN_PMCON_A_AG3_PP_EN | B_PMC_PWRM_GEN_PMCON_A_SX_PP_EN);
    ///
    /// Set D31:F0:A2h[0] = 0b and D31:F0:A2h[2] = 0b to avoid clearing write 1 clear bits.
    ///  
    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_GBL_RST_STS;
    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_MS4V;    
    

    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_HOST_RST_STS;
    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_PWR_FLR;
    RegData32 &= (UINT32) ~B_PMC_PWRM_GEN_PMCON_A_SUS_PWR_FLR;
    MmioWrite32 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A, RegData32);

}

/**
    Enable wake on LAN PM Confg3

    @param VOID

    @retval VOID

**/
VOID SbEnableWolPmConfg3 ( VOID )
{
  UINT16 RegData16;

  UINT32  PchPwrmBase;
  
  PchPwrmBase = PmcGetPwrmBase ();


  ///
  /// Step 6
  /// Set "WOL Enable Override", D31:F0:A4h:[13], bit to 1b to guarantee the
  /// LAN-Wakes are enabled at the Power Management Controller, even in surprise
  /// S5 cases such as power loss/return and Power Button Override
  ///

  RegData16 = MmioRead16 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_B);

  RegData16 |= (UINT16) B_PMC_PWRM_GEN_PMCON_B_WOL_EN_OVRD;


  MmioWrite16 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_B, RegData16);
}

/**
    Disable wake on LAN PM Confg3

    @param VOID

    @retval VOID

**/
VOID SbDisableWolPmConfg3 ( VOID )
{
  UINT16 RegData16;

  UINT32  PchPwrmBase;
  
  PchPwrmBase = PmcGetPwrmBase ();


  ///
  /// D31:F0:A2h[14:11] and D31:F0:A4h[13] are all in RTC or DSW well, so BIOS also
  /// needs to program them while WOL setup option is disabled.
  ///

  RegData16 = MmioRead16 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_B);

  RegData16 &= (UINT16) ~(B_PMC_PWRM_GEN_PMCON_B_WOL_EN_OVRD);

  MmioWrite16 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_B, RegData16);

}

/**
    Get I/O Trap Info

    @param TrappedIoData Pointer to a 32bit data buffer for receiving the
                         data of I/O trap information.

    @return TrappedIoData Pointer to a 32bit data buffer contained the
                          data of I/O trap information.
            I/O Trap address

**/
UINT16 SbGetIoTrapInfo (
    IN OUT UINT32   *TrappedIoData 
)
{
    UINT32 Data32;
    
    Data32 = MmioRead32(SB_PCR_ADDRESS(PID_PSTH, R_PSTH_PCR_TRPC));
    if (Data32 & B_PSTH_PCR_TRPC_RW){
        //  Trapped cycle was a read cycle
        *TrappedIoData = 0;
    } else {
        //  Trapped cycle was a write cycle
        *TrappedIoData = MmioRead32(SB_PCR_ADDRESS(PID_PSTH, R_PSTH_PCR_TRPD));
    }
    
    // Return Trapped I/O Address
    return (MmioRead32(SB_PCR_ADDRESS(PID_PSTH, R_PSTH_PCR_TRPC)) & B_PSTH_PCR_TRPC_IOA);  
}

/**
    Get ACPI Base Address

    @param VOID

    @return The address of ACPI Base.

**/
UINT16
SbGetAcpiBaseAddress(
    VOID
)
{
    return PcdGet16(AmiPcdAcpiIoPortBaseAddress);
}

/**
    Get PM1 Control Register Offset

    @param VOID

    @return The offset of PM1 Control Register

**/
UINT16 SbGetPm1CntOffset (
    VOID
)
{
    return SbGetAcpiBaseAddress() + R_ACPI_IO_PM1_CNT;
}

/**
    Get Intel RCBB Address (Intel Chipset Only)

    @param VOID

    @return The address of RCRB

**/
UINT32 SbGetRcrbAddress (
    VOID
)
{
    return 0xFFFFFFFF;
}

/**
    Get South Bridge Miscellaneous BIT Status

    @param SbMiscType   Please check SB_MISC_TYPE for the details
    @param BitStatus    The value of the Miscellaneous BIT

    @retval EFI_UNSUPPORTED   This Miscellaneous BIT is not supported
    @retval EFI_SUCCESS       Success to get the value of the Miscellaneous BIT

**/
EFI_STATUS SbGetMiscBitStatus(
    IN SB_MISC_TYPE         SbMiscType,
    IN OUT UINT8            *BitStatus
)
{
/**** PORTING REQUIRED ****
    // Please check the datasheet of the chipset for the register to know
    // how to get the value of the Miscellaneous BIT indicated by SbMiscType.
    // If the type is not supported by the chip, please return EFI_UNSUPPORTED.
    switch (SbMiscType) {
      case CPU_THERMAL_TRIP_STATUS:
      case AFTERG3_EN:
      case PWR_FLR:
        return EFI_SUCCESS;
        break;
      default: 
        break;
    }
**** PORTING REQUIRED ****/    
    return EFI_UNSUPPORTED;
}

/**
    Program South Bridge Miscellaneous BIT

    @param SbMiscType   Please check SB_MISC_TYPE for the details
    @param Set          Set/Clear the value of the Miscellaneous BIT

    @retval EFI_UNSUPPORTED   This Miscellaneous BIT is not supported
    @retval EFI_SUCCESS       Success to Set/Clear the value of the Miscellaneous BIT

**/
EFI_STATUS SbProgramMiscBit(
    IN SB_MISC_TYPE         SbMiscType,
    IN BOOLEAN              Set
)
{
/**** PORTING REQUIRED ****
    // Please check the datasheet of the chipset for the register to know
    // how to program the value of the Miscellaneous BIT indicated by SbMiscType.
    // If the type is not supported by the chip, please return EFI_UNSUPPORTED.
    switch (SbMiscType) {
      case CPU_THERMAL_TRIP_STATUS:
      case AFTERG3_EN:
      case PWR_FLR:
        return EFI_SUCCESS;
        break;
      default: 
        break;
    }
**** PORTING REQUIRED ****/
    return EFI_UNSUPPORTED;
}

/**
    Check if any USB port is routed to XHCI controller

    @param VOID

    @return TRUE  There is
    @return FALSE There is not

**/
BOOLEAN
SbIsXhciRouting( 
    VOID 
)
{
    /**** PORTING REQUIRED ****
        Please check the datasheet of the chipset for the register to know
        if any USB port is routed to XHCI controller.
        
        From TigerLake platform, there is only xhci controller
        so all usb ports are under xhci controller
    **** PORTING REQUIRED ****/
    return  TRUE;
}

/**
    Get the Mac Address of the LAN inside the chipset

    @param  MacAddress        Pointer to the buffer used to store the Mac Address

    @retval EFI_UNSUPPORTED   This function is not supported
    @retval EFI_SUCCESS       Success to get the Mac Address

**/
EFI_STATUS SbGetChipLanMacAddress ( 
    IN OUT UINT8            *MacAddress
)
{
/**** PORTING REQUIRED ****
    Please check the datasheet of the chipset for the register to know
    how to get the Mac Address of the LAN inside the chipset.
    For Intel chip, you also can get MAC address from Gbe Region of 
    the flash.
    If it is not supported by the chip or there is no LAN inside the 
    chip, please return EFI_UNSUPPORTED.
**** PORTING REQUIRED ****/
    return EFI_UNSUPPORTED;
}

/**
    Get Bus/Dev/Func of SbDevType

    @param SbDevType - The type of SB device, refer to SB_DEV_TYPE

    @retval 0xFFFFFFFF        This function is not supported
    @retval Not 0xFFFFFFFF    Bus[31:24]/Dev[23:16]/Func[15:8] of SbDevType

**/
UINTN SbGetPciBusDevFunc ( 
    IN SB_DEV_TYPE  SbDevType
)
{
    switch (SbDevType) {
        case SB_DEV_XHCI:
            return SB_XHCI_REG(0);
        case SB_DEV_SATA1:
            return SB_SATA_REG(0);
        case SB_DEV_PCIEX_PORT1:
            return SB_PCIERP0_REG(0);
        case SB_DEV_PCIEX_PORT2:
            return SB_PCIERP1_REG(0);
        case SB_DEV_PCIEX_PORT3:
            return SB_PCIERP2_REG(0);
        case SB_DEV_PCIEX_PORT4:
            return SB_PCIERP3_REG(0);
        case SB_DEV_PCIEX_PORT5:
            return SB_PCIERP4_REG(0);
        case SB_DEV_PCIEX_PORT6:
            return SB_PCIERP5_REG(0);
        case SB_DEV_PCIEX_PORT7:
            return SB_PCIERP6_REG(0);
        case SB_DEV_PCIEX_PORT8:
            return SB_PCIERP7_REG(0);
        case SB_DEV_PCIEX_PORT9:
            return SB_PCIERP8_REG(0);
        case SB_DEV_PCIEX_PORT10:
            return SB_PCIERP9_REG(0);
        case SB_DEV_PCIEX_PORT11:
            return SB_PCIERP10_REG(0);
        case SB_DEV_PCIEX_PORT12:
            return SB_PCIERP11_REG(0);
        case SB_DEV_PCIEX_PORT13:
            return SB_PCIERP12_REG(0);
        case SB_DEV_PCIEX_PORT14:
            return SB_PCIERP13_REG(0);
        case SB_DEV_PCIEX_PORT15:
            return SB_PCIERP14_REG(0);
        case SB_DEV_PCIEX_PORT16:
            return SB_PCIERP15_REG(0);
        case SB_DEV_PCIEX_PORT17:
            return SB_PCIERP16_REG(0);
        case SB_DEV_PCIEX_PORT18:
            return SB_PCIERP17_REG(0);
        case SB_DEV_PCIEX_PORT19:
            return SB_PCIERP18_REG(0);
        case SB_DEV_PCIEX_PORT20:
            return SB_PCIERP19_REG(0);
        case SB_DEV_PCIEX_PORT21:
            return SB_PCIERP20_REG(0);
        case SB_DEV_PCIEX_PORT22:
            return SB_PCIERP21_REG(0);
        case SB_DEV_PCIEX_PORT23:
            return SB_PCIERP22_REG(0);
        case SB_DEV_PCIEX_PORT24:
            return SB_PCIERP23_REG(0);
        case SB_DEV_SMBUS:
            return SB_SMBUS_REG(0);
        case SB_DEV_AZALIA:
            return SB_HDA_REG(0);
        case SB_DEV_LAN:
            return SB_LAN_REG(0);
        default:
            return 0xFFFFFFFF;
    }
}

#if defined(AMI_COMPATIBILITY_PKG_VERSION)&&(AMI_COMPATIBILITY_PKG_VERSION > 18)
#if KBC_SUPPORT
/**
    This function detects if the Ctrl + Home key press has been made.
    Is function is only included if KBC_SUPPORT is enabled.  It enables
    the keyboard checks for the Ctrl + Home key press and then disables
    the keyboard

        
    @param PeiServices pointer to the PeiServices Table

    @retval TRUE - Ctrl + Home was pressed
            FALSE - Ctrl + Home not detected

    @note  Please make sure the following items have been done before
           calling IsCtrlHomePressed.
           - The decode of Port 60/64 has been enabled.
           - KBC controller has been enabled in SIO/EC device.
  
**/
BOOLEAN IsCtrlHomePressed (
    EFI_PEI_SERVICES **PeiServices
)
{
  UINT8               Index;
  UINT8               KeyValue = 0;
  UINT8               KeyScan = 0;
  UINT8               LoopCount = CTRL_HOME_CHECK_LOOP;
  UINT8               KbcSts;
  UINT8               KbcSts1;
  UINT8               KbcSts2;
  BOOLEAN             KbcIBF = TRUE;
  BOOLEAN             KbcIBF1 = TRUE;
  UINT8               KbcRes;

#if defined(POST_TIME_TUNING_SUPPORT) && POST_TIME_TUNING_SUPPORT
{
    EFI_GUID                              EfiPeiReadOnlyVariable2PpiGuid = EFI_PEI_READ_ONLY_VARIABLE2_PPI_GUID;        
    EFI_PEI_READ_ONLY_VARIABLE2_PPI       *ReadVariablePpi;
    UINTN                                 Size;
    UINT16                                PowerFailure;
    FAST_BOOT2                            FastBootVar;
    EFI_GUID                              FastBootVarGuid = FAST_BOOT_VARIABLE_GUID;
    EFI_STATUS                            Status;
    UINT32                                PchPwrmBase;

    Status = (*PeiServices)->LocatePpi (
                               (CONST EFI_PEI_SERVICES **)PeiServices, 
                               &EfiPeiReadOnlyVariable2PpiGuid,
                               0,
                               NULL,
                               (VOID **)&ReadVariablePpi
                               );
    if (EFI_ERROR(Status)) return FALSE;
    
    PchPwrmBase = PmcGetPwrmBase ();
    PowerFailure = MmioRead16 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A) & B_PMC_PWRM_GEN_PMCON_A_PWR_FLR;
   
    Size = sizeof(FastBootVar);
    Status = ReadVariablePpi->GetVariable(
                                ReadVariablePpi, 
                                L"LastBoot",
                                &FastBootVarGuid, 
                                NULL,
                                &Size, 
                                &FastBootVar
                                );
    if ((!EFI_ERROR(Status)) && (PowerFailure == 0)) {
      // Fast Boot is enabled and no Power Failure, so skip detecting CtrlHome.
      return FALSE;
    }
}
#endif 

  //
  // Enable KBD
  //
  KbcSts = IoRead8 (0x64);
  //
  // Check KeyBoard Presence
  //
  if (KbcSts != 0xFF) {
    //
    // Save the Sys Bit for later use
    //
    KbcRes = KbcSts & 0x04;
    IoWrite8 (0x64, 0x60);  
    //
    // Wait for Input Buffer Empty
    //
    while(KbcIBF) {
      KbcIBF = FALSE;
      KbcSts1 = IoRead8 (0x64);
      if ((KbcSts1 & 0x02) == 0x02) {
        KbcIBF = TRUE;
      }
    }
    //
    // Keyboard enable, Mouse disable
    //
    IoWrite8 (0x60, KbcRes | 0x61);          
    //  
    // Wait for Input Buffer Empty
    //
    while(KbcIBF1) {
      KbcIBF1 = FALSE;
      KbcSts2 = IoRead8 (0x64);
      if ((KbcSts2 & 0x02) == 0x02) {
        KbcIBF1 = TRUE;
      }
    } 
  }  
  //
  // Loop for Key scan
  //
  for (Index = 0 ; Index < LoopCount ; Index++) {
    //
    // Wait at least for 6ms
    //
    CountTime(6000, PM_BASE_ADDRESS);
    //
    // Read Key stroke
    //
    if (IoRead8 (0x64) & 0x01) {
      KeyValue = IoRead8 (0x60);
    }
    //
    // Check for valid key
    //
    if (KeyValue == 0x1d) {
      //
      // Set BIT0 if it is CTRL key
      //
      KeyScan |= (1 << 0);
    }
    
    if (KeyValue == 0x47) {
      //
      // Set BIT1 if it is HOME key
      //
      KeyScan |= (1 << 1);
    }
    //
    // Check for CTRL_HOME Combination
    //
    if ((KeyScan & 0x03) == 0x03) {
      //
      // Disable KeyBoard Controller
      //
      IoWrite8 (0x64, 0x60);
      IoWrite8 (0x60, 0x30);
      return TRUE;
    }
  } // for (Index = 0 ; Index < LoopCount ; Index++)
  //
  // Disable KeyBoard Controller
  //
  IoWrite8 (0x64, 0x60);
  IoWrite8 (0x60, 0x30);
  //
  // No valid key is pressed
  //
  return FALSE;
}
#endif        // KBC_SUPPORT
#endif        // AMI_COMPATIBILITY_PKG_VERSION

/**
    Get South Bridge Information Data

    @param SB_INFO_DATA     Pointer to the SB Information Data.

    @retval VOID

**/
VOID GetSbInfoData ( 
    IN OUT SB_INFO_DATA    *SbInfoData
)
{
    SbInfoData->ChipVendor = CHIPSET_VENDOR;
    SbInfoData->Stepping = PchStepping();
    SbInfoData->PciePortNum = GetPchMaxPciePortNum();
    SbInfoData->SataPortNum = MaxSataPortNum(SATA_1_CONTROLLER_INDEX);
    SbInfoData->UsbPhysicalPortNum = GetPchUsb2MaxPhysicalPortNum();
    SbInfoData->Usb2PortNum = GetPchXhciMaxUsb2PortNum();
    SbInfoData->Usb3PortNum = GetPchXhciMaxUsb3PortNum();
}

/**
    This function searches the PCI address space for the PCI
    device specified for a particular capability ID and returns
    the offset in the PCI address space if one found

    @param UINT64  PciAddress,
    @param UINT8   CapId

    @retval Capability ID Address if one found
        Otherwise returns 0
**/
UINT32 SbFindCapPtr(
    IN UINT64  PciAddress,
    IN UINT8   CapId
)
{
    UINT8   Value;
    UINT32  Address = (UINT32)PciAddress;

    Address = (Address & 0xffffff00) | 6; //PCI Status Register.
    Value = READ_MEM8(Address + 0);

    if (Value == 0xff) return 0;          // No device.
    if (!(Value & (1 << 4))) return 0;    // Check if capabilities list.
   
    *(UINT8*)&Address = 0x34;             // Register to First capabilities pointer
                                        // if 0, then capabilities
    for(;;) {
        Value = READ_MEM8(Address + 0);
        if (Value == 0) return 0;

        *(UINT8*)&Address = Value;          // PciAddress = ptr to CapID
        Value = READ_MEM8(Address + 0);     // New cap ptr.

        //If capablity ID, return register that points to it.
        if (Value == CapId) return Address; 

        ++Address;                          // Equals to next capability pointer.
    }
}

VOID
SbLibBeforeShutdown(
    VOID
)
{
    UINT8           DevNo;
    UINT8           FunNo;

    for (DevNo = 0; DevNo < 0x20 ; DevNo++) {
        if (READ_PCI32(0, DevNo, 0, PCI_VID) != 0xffffffff) {
            FunNo = (READ_PCI8(0, DevNo, 0, PCI_HDR) & 0x80) ? 8 : 1;
            do {
                FunNo--;
                if (READ_PCI32(0, DevNo, FunNo, PCI_VID) != 0xffffffff) {
                    RESET_PCI16(0, DevNo, FunNo, PCI_CMD, 4);
                }
            } while (FunNo);
        }
    }
}


/**
    Shutdown the system (Enter soft-off/S5)

    @param VOID

    @retval VOID
**/

VOID
SBLib_Shutdown(
    VOID
)
{
    UINT16          Buffer16;

    // Disable Sleep SMI
    RESET_IO32_PM(R_ACPI_IO_SMI_EN, B_ACPI_IO_SMI_EN_ON_SLP_EN); // 0x30

    SbLibBeforeShutdown();

    // Clear power button status
    Buffer16 = READ_IO16(PM_BASE_ADDRESS) | (UINT16)(1 << 8);
    do {
        WRITE_IO16(PM_BASE_ADDRESS, Buffer16);
        for (Buffer16 = 0; Buffer16 < 0x100; Buffer16++)
            WRITE_IO8(IO_DELAY_PORT, (UINT8)Buffer16);
        Buffer16 = READ_IO16(PM_BASE_ADDRESS);
    } while (Buffer16 & 0x100);

    // Enter soft-off/S5
    RW_IO16(PM_BASE_ADDRESS + R_ACPI_IO_PM1_CNT, \
                                              (SLP_S5 | 8 ) << 10, 15 << 10);

    // We should never get this far
    EFI_DEADLOOP();
}

/**
    Clear the ME wake up status.

    @param VOID

    @retval VOID

**/

VOID
ClearMeWakeSts(
    VOID
)
{
    UINT32              PchPwrmBase;

    PchPwrmBase = PmcGetPwrmBase ();
    WRITE_MEM8 (PchPwrmBase + R_PMC_PWRM_PRSTS, B_PMC_PWRM_PRSTS_ME_WAKE_STS);
}

BOOLEAN
SbIsWarmBoot (
    VOID
)
{
    /**** PORTING REQUIRED ****
    // Please check the datasheet of the chipset for the register to know
    // how to check warm boot status.
    // If it is not supported by the chip, please return FALSE.
    **** PORTING REQUIRED ****/
#if 0// AmiChipsetModulepkg Template default - START
    return FALSE;
#else// AmiChipsetModulepkg Template default - END

    UINT32        PmConA;
    UINT32        PchPwrmBase;
    UINT8         SbWarmBootType = SystemBootModeMax;

    PchPwrmBase = PmcGetPwrmBase ();
    PmConA = READ_MEM32 (PchPwrmBase + R_PMC_PWRM_GEN_PMCON_A);

    if(GetBootModeHob () == BOOT_ON_S3_RESUME) {
        SbWarmBootType = SystemS3Resume;
    } else if ((PmConA & B_PMC_PWRM_GEN_PMCON_A_MEM_SR)) {
        //
        // If B_PMC_PWRM_GEN_PMCON_A_MEM_SR can be Set. (Reference: PmcIsMemoryPlacedInSelfRefreshState() )
        // But the Boot Mode type is not S3 resume, it mean warm boot. (narrow sense)
        //
        SbWarmBootType = SystemWarmBoot;
    }

    DEBUG ((DEBUG_INFO, "SbIsWarmBoot: %s\n", ((SbWarmBootType == SystemWarmBoot) ? L"Warm Boot" : ((SbWarmBootType == SystemS3Resume) ? L"S3 Resume" : L"Cold Boot" ) )));

    return (SbWarmBootType == SystemWarmBoot) ? TRUE : FALSE;

#endif
}

/**
    Use this function to know Sleep Type value.

    @param VOID

    @retval UINT32  BOOT_ON_S3_RESUME/BOOT_ON_S4_RESUME/BOOT_ON_S5_RESUME/0: S3 Resume/S4 Resume/S5 Resume/Not a wakeup.

**/
UINT32
SbGetSleepType( 
    VOID
)
{
    PMC_SLEEP_STATE SleepType;
    
    SleepType = PmcGetSleepTypeAfterWake();
    
    switch (SleepType) {
        case PmcS3SleepState:
            return BOOT_ON_S3_RESUME;
        case PmcS4SleepState:
            return BOOT_ON_S4_RESUME;
        case PmcS5SleepState:
            return BOOT_ON_S5_RESUME;
        default:
            break;
    }
    
    return 0; // Not a wakeup
}

