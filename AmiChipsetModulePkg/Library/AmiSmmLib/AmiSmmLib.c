//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiSmmLib.c
    South Bridge SMM Library implementation

*/

#include <Token.h>
#include <Library/AmiSmmLib.h>
#include <Library/IoLib.h>
#include <Guid/Rtc.h>
#include <Sb.h>
#include <Library/SbCspLib.h>
#if defined HPET_PROTOCOL_SUPPORT && HPET_PROTOCOL_SUPPORT == 1
#include <Library/AmiHpetApicLib.h>
#endif
#include <CpuRegs.h>
#include <Library/PciSegmentLib.h>


//---------------------------------------------------------------------------
#if SMM_SUPPORT
//---------------------------------------------------------------------------

/**
    This hook is called in the very SMI entry and exit.
    Save/Restore chipset data if needed.

    @param Save - TRUE = Save / FALSE = Restore

    @retval EFI_SUCCESS
**/

EFI_STATUS SbSmmSaveRestoreStates (
    IN BOOLEAN                      Save )
{

    static volatile UINT8   StoreCMOS;
    static volatile UINT8   StoreExtCMOS;
#if defined SB_SMM_SAVE_RESTORE_IO_CF8 && SB_SMM_SAVE_RESTORE_IO_CF8 == 1
    static volatile UINT32  StoreCF8;
#endif
    static volatile UINT8   RtcRegA;
    static volatile UINT8   StorePm2Cnt;
    static volatile UINT32  StoreSpiBar0 = 0;
    UINT32                  SpiBar0;

#if defined HPET_PROTOCOL_SUPPORT && HPET_PROTOCOL_SUPPORT == 1
    static volatile BOOLEAN IsHpetApicEn = FALSE;
    static volatile UINT8   StoreIoApicIndex;
    volatile UINT8  Irq;
#endif
   
    if (Save) {
        // 
        //  Before SmmDispatch 
        //
#if defined SB_SMM_SAVE_RESTORE_IO_CF8 && SB_SMM_SAVE_RESTORE_IO_CF8 == 1
        StoreCF8 = IoRead32(0xcf8);    // Store CF8 (PCI index)
#endif
        StoreCMOS = IoRead8(CMOS_IO_INDEX_BACKDOOR); // Save 0x74 (alias to 0x70)
        StoreExtCMOS = IoRead8(CMOS_IO_INDEX_BACKDOOR+2);  // Save 0x76

        StorePm2Cnt = READ_IO8_PM(R_ACPI_IO_PM2_CNT); // Store PM_BASE+0x50

#if defined HPET_PROTOCOL_SUPPORT && HPET_PROTOCOL_SUPPORT == 1
        StoreIoApicIndex = MMIO_READ8((UINTN)APCB);
        IsHpetApicEn = IsHpetApicEnable();
        if (IsHpetApicEn){
            Irq = GetHpetApicPin();
            IoApicMaskIrq(Irq);
        }
#endif
        SpiBar0 = PciSegmentRead32(PCI_SEGMENT_LIB_ADDRESS(
                                    0,
                                    SB_SPI_BUS,
                                    SB_SPI_DEV,
                                    SB_SPI_FUN,
                                    R_SB_SPI_CFG_BAR0)) & ~SPI_BAR0_MASK;

        if (SpiBar0 != SPI_BASE) {
            //
            // Confirm if SPI_BASE is used
            //
            if (MmioRead32 (SPI_BASE) == 0xFFFFFFFF) {
                StoreSpiBar0  = SpiBar0;
                SpiBar0       = SPI_BASE;
                PciSegmentWrite32(PCI_SEGMENT_LIB_ADDRESS(
                                0,
                                SB_SPI_BUS,
                                SB_SPI_DEV,
                                SB_SPI_FUN,
                                R_SB_SPI_CFG_BAR0),
                                SpiBar0);        
            } else {
                StoreSpiBar0 = 0;
            }
        } else {
            StoreSpiBar0 = 0;
        }
    } else {
        if (StoreSpiBar0) {
            PciSegmentWrite32(PCI_SEGMENT_LIB_ADDRESS(
                                0,
                                SB_SPI_BUS,
                                SB_SPI_DEV,
                                SB_SPI_FUN,
                                R_SB_SPI_CFG_BAR0),
                                StoreSpiBar0);
        }

        // 
        //  After SmmDispatch 
        //
        if (StoreCMOS <=9) {
            //
            // Confirm UIP is 0 before reading date and time
            // Register.  
            //
            do {
                RtcRegA = READ_IO8_RTC(0x8a);
            } while (RtcRegA & 0x80);
        }

        IoWrite8(RTC_IO_INDEX, StoreCMOS | (CSP_CMOS_NMI_BIT_VALUE & 0x80));     // Restore 0x74 (alias to 0x70)
        IoWrite8(CMOS_IO_INDEX_BACKDOOR + 2, StoreExtCMOS); // Restore 0x76
       
        WRITE_IO8_PM (R_ACPI_IO_PM2_CNT, StorePm2Cnt); // Restore PM_BASE+0x50
#if defined SB_SMM_SAVE_RESTORE_IO_CF8 && SB_SMM_SAVE_RESTORE_IO_CF8 == 1
        IoWrite32(0xcf8, StoreCF8);    // Restore 0xCF8 (PCI index)
#endif

#if defined HPET_PROTOCOL_SUPPORT && HPET_PROTOCOL_SUPPORT == 1
        if (IsHpetApicEn) {
            Irq = GetHpetApicPin();
            IoApicUnmaskIrq(Irq);
            IoApicEoi(Irq);
        }

        MMIO_WRITE8((UINTN)APCB, StoreIoApicIndex);
        StoreIoApicIndex = MMIO_READ8((UINTN)APCB);
#endif
    }
    return EFI_SUCCESS;
}

//---------------------------------------------------------------------------
#endif  // END OF SMM Related Porting Hooks
//---------------------------------------------------------------------------
