//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
//*************************************************************************
// $Header: /Alaska/SOURCE/Modules/Whea/SbEinj.c 8     9/21/11 2:40a Manishj $
//
// $Revision: 8 $
//
// $Date: 9/21/11 2:40a $
//*************************************************************************
// Revision History
// ----------------
// $Log: /Alaska/SOURCE/Modules/Whea/SbEinj.c $
// 
// 8     9/21/11 2:40a Manishj
// [TAG]  		EIP69326
// [Description]  	WHEA hardcoded to set up ICH registers for Error
// Injection.
// Moved the implementation of BiosWriteAccess() function from the porting
// section to the Generic part of the code.
// [Files]  		SbEinj.c
// WheaEinj.h
// WheaErst.h
// WheaErst.c
// 
// 
//*************************************************************************
//<AMI_FHDR_START>
//
// Name:  SbEinj.c
//
// Description:
//  This file contains SB related Whea code
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#include "Uefi.h"
#include <Protocol/PciRootBridgeIo.h>
#include "SmmWheaInit.h"
#include <Library/PciLib.h>

#define PCI_DEVICE_NUMBER_PCH_SMBUS   31
#define PCI_FUNCTION_NUMBER_PCH_SMBUS 4
#define DEFAULT_PCI_BUS_NUMBER_PCH    0
#define R_PCH_SMBUS_TCOBASE           0x50
#define R_PCH_TCO1_CNT                0x08
#define R_PCH_NMI_EN                  0x70
#define R_PCH_TCO1_STS                0x04
#define R_PCH_NMI_SC                  0x61
#define B_PCH_PCR_DMI_TCOBASE_TCOBA   0xFFE0                ///< TCO Base Address Mask

#if DEFAULT_WHEA_NMI_SUPPORT
//<AMI_PHDR_START>
//----------------------------------------------------------------------------
// Name :  WheaGenerateNmiNow
//
// Description:
//  This function generates an NMI  to force an entry to the NMI handler
//
// Input:
//  None
//
// Output:
//  None
//----------------------------------------------------------------------------
//<AMI_PHDR_END>

EFI_STATUS
WheaGenerateNmiNow(
  VOID
)
{
    UINT8 Data;
    UINT8 Save_Nmi2Smi_En;
    UINT8 Save_Port70;
    UINT16 Data16;
    EFI_STATUS Status;
    UINT32 SmbusBase;
    //
    // TcoBase was moved to SMBUS device in PCH
    //
    SmbusBase = PciRead32 (
        PCI_LIB_ADDRESS(DEFAULT_PCI_BUS_NUMBER_PCH,
            PCI_DEVICE_NUMBER_PCH_SMBUS,
            PCI_FUNCTION_NUMBER_PCH_SMBUS,
            R_PCH_SMBUS_TCOBASE)
    );

    SmbusBase = SmbusBase & B_PCH_PCR_DMI_TCOBASE_TCOBA; 
    
    // Read the NMI2SMI_EN bit, save it for future restore
    Status = gSmst->SmmIo.Io.Read (&gSmst->SmmIo, SMM_IO_UINT8, (SmbusBase + R_PCH_TCO1_CNT + 1), 1, &Save_Nmi2Smi_En);
       
    // Set the NMI2SMI_EN bit to 0
    // This also clears NMI_NOW if it is already set
    Data = (UINT8)(Save_Nmi2Smi_En & 0xFD);
    Status = gSmst->SmmIo.Io.Write (&gSmst->SmmIo, SMM_IO_UINT8, (SmbusBase + R_PCH_TCO1_CNT + 1), 1, &Data);

    // Enable NMI_EN
    Status = gSmst->SmmIo.Io.Read (&gSmst->SmmIo, SMM_IO_UINT8, 0x74, 1, &Save_Port70);
    Data = (UINT8)(Save_Port70 & 0x7F);
    Status = gSmst->SmmIo.Io.Write (&gSmst->SmmIo, SMM_IO_UINT8, R_PCH_NMI_EN, 1, &Data);

    // Set NMI_NOW = 1
    Status = gSmst->SmmIo.Io.Read (&gSmst->SmmIo, SMM_IO_UINT8, (SmbusBase + R_PCH_TCO1_CNT + 1), 1, &Data);
    Data = (UINT8) (Data | 0x01);
    Status = gSmst->SmmIo.Io.Write (&gSmst->SmmIo, SMM_IO_UINT8, (SmbusBase + R_PCH_TCO1_CNT + 1), 1, &Data);
    
    // Clear the MCHSERR_STS bit, bit 12
    Status = gSmst->SmmIo.Io.Read (&gSmst->SmmIo, SMM_IO_UINT16, (SmbusBase + R_PCH_TCO1_STS), 1, &Data16);
    Data16 = (Data16 | 0x1000);
    Status = gSmst->SmmIo.Io.Write (&gSmst->SmmIo, SMM_IO_UINT16, (SmbusBase + R_PCH_TCO1_STS), 1, &Data16);

    // Clear the NMI2SMI_STS bit if set
    Status = gSmst->SmmIo.Io.Read (&gSmst->SmmIo, SMM_IO_UINT16, (SmbusBase + R_PCH_TCO1_STS), 1, &Data16);
    if (Data16 & 0x0001) {
      // check port 0x61
      Status = gSmst->SmmIo.Io.Read (&gSmst->SmmIo, SMM_IO_UINT8, R_PCH_NMI_SC, 1, &Data);
      if (Data & 0x80) {  
        Status = gSmst->SmmIo.Io.Read (&gSmst->SmmIo, SMM_IO_UINT8, R_PCH_NMI_SC, 1, &Data);
        Data = (UINT8) (Data | 0x04);
        Data = (UINT8) (Data & 0x0F);
        Status = gSmst->SmmIo.Io.Write (&gSmst->SmmIo, SMM_IO_UINT8, R_PCH_NMI_SC, 1, &Data);
        Data = (UINT8) (Data & 0x0B);
        Status = gSmst->SmmIo.Io.Write (&gSmst->SmmIo, SMM_IO_UINT8, R_PCH_NMI_SC, 1, &Data);
      }
    }

    // Restore NMI_EN
    Status = gSmst->SmmIo.Io.Write (&gSmst->SmmIo, SMM_IO_UINT8, R_PCH_NMI_EN, 1, &Save_Port70);

    return EFI_SUCCESS;
  
}
#endif

