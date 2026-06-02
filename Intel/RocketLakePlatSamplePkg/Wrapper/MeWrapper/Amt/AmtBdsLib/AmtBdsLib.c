//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmtBdsLib.c

**/

//----------------------------------------------------------------------------
// Includes
// Statements that include other files
#include <Library/DxeAsfLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/BaseMemoryLib.h>

//----------------------------------------------------------------------------
// Function Externs
EFI_INSTALL_PROTOCOL_INTERFACE  gSavedInstallProtocol;

VOID InstallConInStartedProtocol(VOID);

//----------------------------------------------------------------------------
// Local prototypes
/**
    Save Protocol Interface
**/
EFI_STATUS
EFIAPI
PrivateInstallProtocolInterface (
    IN OUT EFI_HANDLE     *UserHandle,
    IN EFI_GUID           *Protocol,
    IN EFI_INTERFACE_TYPE InterfaceType,
    IN VOID               *Interface
    )
{
    if (!CompareMem(Protocol, &gAmiConInStartedProtocolGuid, sizeof(EFI_GUID))) return EFI_SUCCESS;
    return gSavedInstallProtocol(UserHandle, Protocol, InterfaceType, Interface);
}

/**
    If USER Password enabled with SOL enabled, the Password is checked if
    ConOut,ConIn and ConsoleControll Protocols are installed, but
    when the Terminal and PciSerial are not connected yet, so, here we
    hooks the pBS->InstallProtocolInterface to postpone the
    ConInStartedProtocol to be installed after "ConnectEverything" hook.

    @param VOID

    @retval VOID

**/
VOID AmtSolBeforeConInProtocolHook()
{
    if (AsfIsSolEnabled() == FALSE) return;

    gSavedInstallProtocol = gBS->InstallProtocolInterface;
    gBS->InstallProtocolInterface = PrivateInstallProtocolInterface;
}

/**
    Install ConInStartedProtocol after ConnectEverything hook

    @param VOID

    @retval VOID

**/
VOID AmtSolAfterDriverConnectedHook()
{
    if (AsfIsSolEnabled() == FALSE) return;

    gBS->InstallProtocolInterface = gSavedInstallProtocol;
    InstallConInStartedProtocol();
}
