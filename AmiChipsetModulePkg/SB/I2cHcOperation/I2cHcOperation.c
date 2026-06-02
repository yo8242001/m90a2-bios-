//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file I2cHcOperation.c
    This file contains code for I2c Hc Operation Protocol initialization
    in the DXE stage

*/

// Module specific Includes

#include "I2cHcOperationDxe.h"
#include <Library/UefiLib.h>
#include <Library/SerialIoAccessLib.h>
#include <Register/SerialIoRegsVer2.h>
#include <PchBdfAssignment.h>

I2C_BUS_INSTANCE      *gI2cContext = NULL;

PCI_I2C_DEVICE_INFO   gPciI2cDeviceList[] = {
  {0, 0, PCI_DEVICE_NUMBER_PCH_SERIAL_IO_I2C0,   PCI_FUNCTION_NUMBER_PCH_SERIAL_IO_I2C0},
  {0, 0, PCI_DEVICE_NUMBER_PCH_SERIAL_IO_I2C1,   PCI_FUNCTION_NUMBER_PCH_SERIAL_IO_I2C1},
  {0, 0, PCI_DEVICE_NUMBER_PCH_SERIAL_IO_I2C2,   PCI_FUNCTION_NUMBER_PCH_SERIAL_IO_I2C2},
  {0, 0, PCI_DEVICE_NUMBER_PCH_SERIAL_IO_I2C3,   PCI_FUNCTION_NUMBER_PCH_SERIAL_IO_I2C3},
  {0, 0, PCI_DEVICE_NUMBER_PCH_SERIAL_IO_I2C4,   PCI_FUNCTION_NUMBER_PCH_SERIAL_IO_I2C4},
  {0, 0, PCI_DEVICE_NUMBER_PCH_SERIAL_IO_I2C5,   PCI_FUNCTION_NUMBER_PCH_SERIAL_IO_I2C5},
};

/**
    This function initializes I2C location information.

    @param *I2cContext    Pointer of I2C Bus Instance
    @param Index          I2C Index # of gPciI2cDeviceList

    @retval Return Status based on errors that occurred while waiting for
            time to expire.

**/
EFI_STATUS
GetChipInfo(
    IN I2C_BUS_INSTANCE   *I2cContext,
    IN UINTN              Index
    )
{
    UINTN           PciI2cDevBase;
    UINT64          I2cBar;
    BOOLEAN         Mem64Support;

    I2cContext->Location.Capabilities = I2C_HC_CAP_10BIT_ADDR;

    PciI2cDevBase = PCI_LIB_ADDRESS(gPciI2cDeviceList[Index].BusNum, \
                                    gPciI2cDeviceList[Index].DeviceNum, \
                                    gPciI2cDeviceList[Index].FunctionNum,\
                                    0);

    if (PciRead16(PciI2cDevBase + PCI_VENDOR_ID_OFFSET) == 0xFFFF) {
      return EFI_DEVICE_ERROR;
    }

    I2cBar = PciRead32(PciI2cDevBase + PCI_BASE_ADDRESSREG_OFFSET);
    I2cContext->I2cBase = I2cBar & 0xFFFFF000;
    Mem64Support = FALSE;

    // For 64-Bit Memory Space BARs
    if ((I2cBar & (BIT1 | BIT2)) == BIT2) {
      Mem64Support = TRUE;
      I2cContext->I2cBase += (UINTN)((UINT64)LShiftU64((PciRead32(PciI2cDevBase + PCI_BASE_ADDRESSREG_OFFSET + 4) & 0xFFFFFFFF), 32));
    }

    if (I2cContext->I2cBase == 0) {
      I2cBar = (UINT64)(UINTN)AllocatePages(1);
      PciWrite32 (PciI2cDevBase + PCI_BASE_ADDRESSREG_OFFSET, (UINT32)(I2cBar & 0xFFFFF000));
      if (Mem64Support == TRUE) {
        PciWrite32 (PciI2cDevBase + PCI_BASE_ADDRESSREG_OFFSET + 4, (UINT32)RShiftU64(I2cBar, 32));
      }
      I2cContext->I2cBase = (UINTN)I2cBar;
    }

    PciWrite8 (PciI2cDevBase + PCI_COMMAND_OFFSET, (EFI_PCI_COMMAND_MEMORY_SPACE|EFI_PCI_COMMAND_BUS_MASTER));

    I2cContext->Location.BaseAddress  = I2cContext->I2cBase;
    I2cContext->Location.HcIndex      = Index;
    return EFI_SUCCESS;
}

VOID
EFIAPI
UpdateI2cBaseCallback (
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

    for (Index = 0; Index < MAX_I2C_BUS; Index++) {
      //
      // Reinitializes I2C location information
      //
      GetChipInfo(&gI2cContext[Index], Index);
    } // for (Index = 0; Index < MAX_I2C_BUS; Index++)

    if (Event != NULL) {
        gBS->CloseEvent(Event);
    }
}

/**
    This function is the entry point for this DXE. This function
    initializes I2C HC Operation Protocol.

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval Return Status based on errors that occurred while waiting for
            time to expire.

**/
EFI_STATUS
EFIAPI
InitializeI2cHcOperationEntry (
    IN  EFI_HANDLE            ImageHandle,
    IN  EFI_SYSTEM_TABLE      *SystemTable
    )
{
    UINTN         Index;
    EFI_STATUS    Status;
    VOID          *Registration;

    gI2cContext = AllocateZeroPool(sizeof(I2C_BUS_INSTANCE) * MAX_I2C_BUS);
    if (gI2cContext == NULL){
      return EFI_OUT_OF_RESOURCES;
    }

    for (Index = 0; Index < MAX_I2C_BUS; Index++) {
      gI2cContext[Index].Signature  = I2C_PRIVATE_DATA_SIGNATURE;
      gI2cContext[Index].Version    = AMI_I2C_HC_VERSION_2;
      gI2cContext[Index].BusNo      = (UINT8)Index;
      gI2cContext[Index].Handle     = NULL;
      //
      // Initialize the I2C Hc Operation Protocol
      //
      Status = I2cHcOperationProtocolInit (&gI2cContext[Index].I2cHcOpProtocol);
      if (EFI_ERROR(Status)) continue;
      //
      // Initializes I2C location information
      //
      Status = GetChipInfo(&gI2cContext[Index], Index);
      if (EFI_ERROR(Status)) continue;
      //
      // Install AMI I2C Hc Operation Protocol
      //
      Status = gBS->InstallMultipleProtocolInterfaces (
                      &gI2cContext[Index].Handle,
                      &gAmiI2cHcOperationProtocolGuid,
                      &gI2cContext[Index].I2cHcOpProtocol,
                      NULL);
      ASSERT_EFI_ERROR(Status);
    } // for (Index = 0; Index < MAX_I2C_BUS; Index++)

    EfiCreateProtocolNotifyEvent (
      &gEfiPciEnumerationCompleteProtocolGuid,
      TPL_CALLBACK,
      UpdateI2cBaseCallback,
      NULL,
      &Registration
      );

    return EFI_SUCCESS;
}

