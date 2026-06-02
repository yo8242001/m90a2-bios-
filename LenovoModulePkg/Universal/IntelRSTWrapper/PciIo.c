//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <token.h>
#include <Efi.h>
#include <DXE.h>
#include <AmiLib.h>
#include <AmiDxeLib.h>
#include <Pci.h>
#include <Protocol/PciIo.h>
#include "IntelRSTWrapper.h"


//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// Function Definitions
//------------------------------------------------------------------------------

/**
    PciToPciBridgeSecondaryBus

    @param 
    
    @retval 
    
**/
void
PciToPciBridgeSecondaryBus()
{
    EFI_STATUS                  Status = EFI_SUCCESS;
    EFI_PCI_IO_PROTOCOL         *gEfiPciIoProtocol = NULL;
    UINTN                       Count = 0, m = 0;
    EFI_HANDLE                  *Handle;
    PCI_P2P_BRIDGE              PciConfig;
    
    
    Status = pBS->LocateHandleBuffer(ByProtocol, &gEfiPciIoProtocolGuid, NULL, &Count, &Handle);
    if(EFI_ERROR(Status)) return;
    
    for(m=0; m < Count; m++){
        Status = pBS->HandleProtocol(Handle[m], &gEfiPciIoProtocolGuid, &gEfiPciIoProtocol);
        if(EFI_ERROR(Status)) continue;
        
        Status = gEfiPciIoProtocol->Pci.Read ( gEfiPciIoProtocol,
                EfiPciIoWidthUint8,
                0,
                sizeof (PCI_P2P_BRIDGE),
                &PciConfig
                );
        if(PciConfig.Header.ClassCode[2] == PCI_CL_BRIDGE &&
                PciConfig.Header.ClassCode[1] == PCI_CL_BRIDGE_SCL_P2P){
            LEM_DEBUG (( DEBUG_INFO, "[IRST][LNOP] PCIeSlotVID = %x, PCIeSlotDID = %x, SecondaryBus = %x, SubordinateBus = %x \n",
                    PciConfig.Header.VendorId,PciConfig.Header.DeviceId,
                    PciConfig.Bridge.SecondaryBus,PciConfig.Bridge.SubordinateBus));
        }
    }
    
    Status = pBS->FreePool(Handle);
    
    return;
}

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
