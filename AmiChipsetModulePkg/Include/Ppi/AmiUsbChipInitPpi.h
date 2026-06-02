//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiUsbChipInitPpi.h
    This header file contains the PPI definition for the Usb Chip initialization.
*/

#ifndef __AMI_USB_CHIP_INIT_PPI_H__
#define __AMI_USB_CHIP_INIT_PPI_H__

#define AMI_USB_CHIP_INIT_PPI_GUID \
  {0xdb75358d, 0xfef0, 0x4471, { 0xa8, 0xd, 0x2e, 0xeb, 0x13, 0x8, 0x2d, 0x2d}}

typedef 
EFI_STATUS 
(EFIAPI *PEI_ENABLE_CHIP_USB_RECOVERY) (
    IN EFI_PEI_SERVICES   **PeiServices
);

typedef struct _AMI_USB_CHIP_INIT_PPI   AMI_USB_CHIP_INIT_PPI;

struct _AMI_USB_CHIP_INIT_PPI {
    PEI_ENABLE_CHIP_USB_RECOVERY  EnableChipUsbRecovery;           
};

extern EFI_GUID gAmiUsbChipInitPpiGuid;

#endif

