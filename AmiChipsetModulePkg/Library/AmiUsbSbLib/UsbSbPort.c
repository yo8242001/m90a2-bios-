//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file UsbSb.c
    USB South Bridge Porting Hooks

**/

#include <Usb/Rt/AmiUsb.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/AmiUsbSmmGlobalDataValidationLib.h>
#include <Library/DxeSmmUsbSbLib.h>
#include <AmiPchRegsPmc.h>
#include <SbCspLib.h>

/**
    This function is call to get SMI source.
    
    @param  SmiSource        Ptr to SMI source.
                             0x00: No SMI source enable. 
                             0x01: Timer SMI source is enable. 

    @retval EFI_UNSUPPORTED  This routine is not support.
            EFI_SUCCESS      Success to get SMI source.           
**/

EFI_STATUS
EFIAPI
GetSmiSource(
  IN UINT8  *SmiSource
)
{
    UINT32  SmiEn;
     
    SmiEn = READ_IO32_PM(R_ACPI_IO_SMI_EN);
    //
    // Get SMI source 
    //
    // *SmiSource  = 0x00  : No SMI enable
    // *SmiSource |= 0x01  : Timer SMI source is enable.   //PERIODIC_TIMER_SMI_SOURCE_IS_ENABLE
    //
    if (SmiEn & B_ACPI_IO_SMI_EN_SWSMI_TMR) {
        *SmiSource = 0x01;                             
    } else {
        *SmiSource = 0x00;    
    }   
    return EFI_SUCCESS;
}

/**
    This function is for enable/disable Timer SMI.
    @param  EnableSmi        TRUE: Enable timer SMI; otherwise, disable timer SMI.
    @retval EFI_STATUS       Status of the operation
**/

EFI_STATUS
EFIAPI
SettingTimerSMI(
  IN BOOLEAN  EnableSmi
){
    UINT32  SmiEn;
    
    SmiEn = READ_IO32_PM(R_ACPI_IO_SMI_EN);
    
    if (EnableSmi == TRUE) {
        //
        // Re-enable Periodic Timer SMI 
        //
        SmiEn |= B_ACPI_IO_SMI_EN_SWSMI_TMR;
        WRITE_IO32_PM(R_ACPI_IO_SMI_EN, SmiEn);
    } else {
        //
        // Disable Periodic Timer SMI
        //
        SmiEn &= ~(B_ACPI_IO_SMI_EN_SWSMI_TMR);
        WRITE_IO32_PM(R_ACPI_IO_SMI_EN, SmiEn);
    }
    
    return EFI_SUCCESS;
}
