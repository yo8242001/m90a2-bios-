//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiNbBdsLib.c

**/

#include <Library/UefiBootServicesTableLib.h>
#include <IndustryStandard/Pci.h>
#include <PciBus.h>
#include <Register/IgdRegs.h>

// Extern functions from Bds driver.
EFI_DEVICE_PATH_PROTOCOL* AddDevicePath(EFI_DEVICE_PATH_PROTOCOL *pDp1, EFI_DEVICE_PATH_PROTOCOL *pDp2);
VOID ConnectDevicePath(IN EFI_DEVICE_PATH_PROTOCOL *pPath);

/**
    Function that connects Igd controller
    @param  None
    @retval None

**/
VOID
EFIAPI
StartIgdController (
    VOID
    )
{
    EFI_STATUS                  Status;
    EFI_HANDLE                  *Handle;
    UINTN                       Number,i;
    EFI_DEVICE_PATH_PROTOCOL    *OnBoard = NULL;
    UINT64                      PciAttributes;
    EFI_PCI_IO_PROTOCOL         *PciIo;
    PCI_DEV_INFO                *Device;
    EFI_DEVICE_PATH_PROTOCOL    *Dp;
    UINT8                       PciClass;    

    // Get a list of all PCI devices
    Status = pBS->LocateHandleBuffer (
                      ByProtocol, &gEfiPciIoProtocolGuid, NULL, &Number, &Handle
                      );
    if (EFI_ERROR(Status)) return;
    
    for (i=0; i<Number; i++) {
        Status = pBS->HandleProtocol(Handle[i], &gEfiPciIoProtocolGuid, (VOID**)&PciIo);
        if (EFI_ERROR(Status)) continue;
        
        Status = PciIo->Pci.Read(PciIo, EfiPciIoWidthUint8, 0xB, 1, &PciClass);
        if (EFI_ERROR(Status)) continue;
        
        if (PciClass != PCI_CLASS_DISPLAY) continue;
        
        Status = pBS->HandleProtocol(Handle[i], &gEfiDevicePathProtocolGuid, (VOID**)&Dp);
        if (EFI_ERROR(Status)) continue;
        
        Device = (PCI_DEV_INFO*) PciIo;        
        if ((Device->Address.Addr.Bus != IGD_BUS_NUM) || 
            (Device->Address.Addr.Device != IGD_DEV_NUM) ||
            (Device->Address.Addr.Function != IGD_FUN_NUM)) continue;
        
        //We found Display adapter
        // Check if this is on-board device
        //(EFI_PCI_IO_ATTRIBUTE_EMBEDDED_DEVICE is set).
        Status = PciIo->Attributes(
                            PciIo, EfiPciIoAttributeOperationGet, 0, &PciAttributes
                            );
        if (!EFI_ERROR(Status) && (PciAttributes & EFI_PCI_IO_ATTRIBUTE_EMBEDDED_DEVICE)) {
          OnBoard = AddDevicePath(OnBoard,Dp);
        }
    }
    pBS->FreePool(Handle);
    
    if (OnBoard)
    {
        DEBUG((DEBUG_INFO, "Found IGD device and connect the GOP driver before EndOfDxe event.\n"));
        ConnectDevicePath(OnBoard);
        pBS->FreePool(OnBoard);
    }
}
