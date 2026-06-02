//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SpiHcOperation.c
    This file contains code for Spi Hc Operation Protocol initialization
    in the DXE stage

*/

// Module specific Includes

#include "SpiHcOperationDxe.h"
#include <Library/UefiLib.h>
#include <AmiSerialIoRegsPlt.h>
#include <AmiPchBdfAssignment.h>

SPI_BUS_INSTANCE      *gSpiContext = NULL;

PCI_SPI_DEVICE_INFO   gPciSpiDeviceList[] = {
    {0, 0, PCI_DEVICE_NUMBER_PCH_SERIAL_IO_SPI0,   PCI_FUNCTION_NUMBER_PCH_SERIAL_IO_SPI0},
    {0, 0, PCI_DEVICE_NUMBER_PCH_SERIAL_IO_SPI1,   PCI_FUNCTION_NUMBER_PCH_SERIAL_IO_SPI1},
    {0, 0, PCI_DEVICE_NUMBER_PCH_SERIAL_IO_SPI2,   PCI_FUNCTION_NUMBER_PCH_SERIAL_IO_SPI2},
};

/**
    This function initializes SPI location information.

    @param *SpiContext    Pointer of SPI Bus Instance
    @param Index          SPI Index # of gPciSpiDeviceList

    @retval Return Status based on errors that occurred while waiting for
            time to expire.

**/
EFI_STATUS
GetChipInfo(
    IN SPI_BUS_INSTANCE   *SpiContext,
    IN UINTN              Index
    )
{
    UINTN           PciSpiDevBase;
    UINT64          SpiBar;
    BOOLEAN         Mem64Support;

    PciSpiDevBase = PCI_LIB_ADDRESS(gPciSpiDeviceList[Index].BusNum, \
                                    gPciSpiDeviceList[Index].DeviceNum, \
                                    gPciSpiDeviceList[Index].FunctionNum,\
                                    0);

    if (PciRead16(PciSpiDevBase + PCI_VENDOR_ID_OFFSET) == 0xFFFF) {
        return EFI_DEVICE_ERROR;
    }

    SpiBar = PciRead32(PciSpiDevBase + PCI_BASE_ADDRESSREG_OFFSET);
    SpiContext->Location.BaseAddress = SpiBar & 0xFFFFF000;
    Mem64Support = FALSE;

    // For 64-Bit Memory Space BARs
    if ((SpiBar & (BIT1 | BIT2)) == BIT2) {
        Mem64Support = TRUE;
        SpiContext->Location.BaseAddress += (UINTN)((UINT64)LShiftU64((PciRead32(PciSpiDevBase + PCI_BASE_ADDRESSREG_OFFSET + 4) & 0xFFFFFFFF), 32));
    }

    if (SpiContext->Location.BaseAddress == 0) {
        SpiBar = (UINT64)(UINTN)AllocatePages(1);
        PciWrite32 (PciSpiDevBase + PCI_BASE_ADDRESSREG_OFFSET, (UINT32)(SpiBar & 0xFFFFF000));
        if (Mem64Support == TRUE) {
          PciWrite32 (PciSpiDevBase + PCI_BASE_ADDRESSREG_OFFSET + 4, (UINT32)RShiftU64(SpiBar, 32));
        }
        SpiContext->Location.BaseAddress = (UINTN)SpiBar;
    }

    PciWrite8 (PciSpiDevBase + PCI_COMMAND_OFFSET, (EFI_PCI_COMMAND_MEMORY_SPACE|EFI_PCI_COMMAND_BUS_MASTER));

    SpiContext->Location.HcIndex      = Index;
    return EFI_SUCCESS;
}

VOID
EFIAPI
UpdateSpiBaseCallback (
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS          Status;
    VOID                *Protocol;
    UINTN               Index;

    Status = gBS->LocateProtocol (
                      &gEfiPciEnumerationCompleteProtocolGuid,
                      NULL,
                      (VOID **)&Protocol
                      );
    if (EFI_ERROR (Status)) {
        return ;
    }

    for (Index = 0; Index < MAX_SPI_BUS; Index++) {
        //
        // Reinitializes SPI location information
        //
        GetChipInfo(&gSpiContext[Index], Index);
    } // for (Index = 0; Index < MAX_SPI_BUS; Index++)

    if (Event != NULL) {
        gBS->CloseEvent(Event);
    }
}

/**
    This function is the entry point for this DXE. This function
    initializes SPI HC Operation Protocol.

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval Return Status based on errors that occurred while waiting for
            time to expire.

**/
EFI_STATUS
EFIAPI
InitializeSpiHcOperationEntry (
    IN  EFI_HANDLE            ImageHandle,
    IN  EFI_SYSTEM_TABLE      *SystemTable
    )
{
    UINTN         Index;
    EFI_STATUS    Status;
    VOID          *Registration;

    gSpiContext = AllocateZeroPool(sizeof(SPI_BUS_INSTANCE) * MAX_SPI_BUS);
    if (gSpiContext == NULL){
        return EFI_OUT_OF_RESOURCES;
    }

    for (Index = 0; Index < MAX_SPI_BUS; Index++) {
        gSpiContext[Index].Signature  = SPI_PRIVATE_DATA_SIGNATURE;
        gSpiContext[Index].Version    = AMI_SPI_HC_VERSION_1;
        gSpiContext[Index].Handle     = NULL;
        //
        // Initialize the SPI Hc Operation Protocol
        //
        Status = SpiHcOperationProtocolInit (&gSpiContext[Index].SpiHcOpProtocol);
        if (EFI_ERROR(Status)) continue;
        //
        // Initializes SPI location information
        //
        Status = GetChipInfo(&gSpiContext[Index], Index);
        if (EFI_ERROR(Status)) continue;
        //
        // Install AMI SPI Hc Operation Protocol
        //
        Status = gBS->InstallMultipleProtocolInterfaces (
                          &gSpiContext[Index].Handle,
                          &gAmiSpiHcOperationProtocolGuid,
                          &gSpiContext[Index].SpiHcOpProtocol,
                          NULL);
        ASSERT_EFI_ERROR(Status);
    } // for (Index = 0; Index < MAX_SPI_BUS; Index++)

    EfiCreateProtocolNotifyEvent (
        &gEfiPciEnumerationCompleteProtocolGuid,
        TPL_CALLBACK,
        UpdateSpiBaseCallback,
        NULL,
        &Registration
        );

    return EFI_SUCCESS;
}

