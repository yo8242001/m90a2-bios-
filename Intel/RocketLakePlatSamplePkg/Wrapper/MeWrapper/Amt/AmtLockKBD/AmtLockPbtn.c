//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmtLockPbtn.c
    AMT Lock KeyBoard Functions.

**/
#include <Token.h>
#include <Base.h>
#include <Protocol/AsfProtocol.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/IoLib.h>
#include <Library/DebugLib.h>
//============================================================================
// Local defines for transaction types
//============================================================================

/**
    This routine to disables Power Button SMI if Lock Power Button
    bit of Boot Option BitMask is set.

    @param VOID

    @retval VOID

**/
VOID
ClearPowerButtonSmi (VOID)
{
    UINT32                      dPwrMgValue;

    // Read PM_1 Status/Enable Register
    dPwrMgValue = IoRead32(PM_BASE_ADDRESS);
    dPwrMgValue |= BIT8;           // clear Power Button Status
    dPwrMgValue &= ~BIT24;          // clear Power Button Enable
    IoWrite32 ( PM_BASE_ADDRESS, dPwrMgValue );
}

/**

    @param Event 
    @param Context 

    @retval EFI_STATUS Status

**/
VOID
EFIAPI
DisablePowerButtonSmiEvent  (
    IN EFI_EVENT        Event,
    IN VOID             *Context
    )
{
    ClearPowerButtonSmi();
    gBS->CloseEvent(Event);
}

/**
    This function is the entry point for this DXE driver. It implements
    AMT lock power button function

    @param[in] ImageHandle       Image handle of this driver.
    @param[in] SystemTable       Global system service table.

    @retval EFI_DEVICE_ERROR     Initialization fails
    @retval EFI_SUCCESS          Initialization completes successfully.

**/
EFI_STATUS EFIAPI AmtLockPbtnEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS                      Status;
    ALERT_STANDARD_FORMAT_PROTOCOL  *AsfProtocol;
    ASF_BOOT_OPTIONS                *AsfBootOptions;
    EFI_EVENT                       EventAsfBdsConnectDrivers;
    VOID                            *RgnAsfBdsConnectDrivers;

    Status = gBS->LocateProtocol (
                  &gAlertStandardFormatProtocolGuid,
                  NULL,
                  (VOID**)&AsfProtocol
                  );

    if (EFI_ERROR (Status)) {
      return Status;
    }

    AsfBootOptions = AllocateZeroPool (sizeof (ASF_BOOT_OPTIONS));
    if (AsfBootOptions != NULL) {
        ///
        /// Get ASF Boot Options
        ///
        CopyMem (AsfBootOptions, &AsfProtocol->AsfBootOptions, sizeof (ASF_BOOT_OPTIONS));
    }

    if (AsfBootOptions->BootOptionsMaskByte1 & LOCK_POWER_BUTTON) 
    {        
        Status = gBS->CreateEvent (
                      EVT_NOTIFY_SIGNAL,
                      TPL_CALLBACK,
                      DisablePowerButtonSmiEvent,
                      NULL,
                      &EventAsfBdsConnectDrivers
                      );
        ASSERT_EFI_ERROR (Status);

        gBS->RegisterProtocolNotify (
            &gAmiBdsConnectDriversProtocolGuid,
            EventAsfBdsConnectDrivers,
            &RgnAsfBdsConnectDrivers
            );

        ClearPowerButtonSmi();
    }
    return EFI_SUCCESS;
}

