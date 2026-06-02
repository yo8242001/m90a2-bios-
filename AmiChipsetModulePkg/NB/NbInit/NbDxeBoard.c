//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file NbDxeBoard.c
    This file contains DXE stage board component code for NB

**/

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------

#include <Efi.h>
#include <Token.h>
#include <AmiDxeLib.h>
#include <Nb.h>
#include <Library/AmiChipsetIoLib.h>
#include <SetupVariable.h>
#include <Protocol/SaNvsArea.h>

//----------------------------------------------------------------------------
// Constant, Macro and Type Definition(s)
//----------------------------------------------------------------------------
// Constant Definition(s)

// Macro Definition(s)

// Type Definition(s)

// Function Prototype(s)

// Protocols that are installed

//----------------------------------------------------------------------------
// Variable and External Declaration(s)
//----------------------------------------------------------------------------
// Variable Declaration(s)
SYSTEM_AGENT_NVS_AREA_PROTOCOL    *gSaGlobalNvsArea;

// GUID Definition(s)

// Protocol Definition(s)

// External Declaration(s)

// Function Definition(s)
VOID
EFIAPI
NbSaGlobalNvsAreaNotify (
    IN EFI_EVENT        Event,
    IN VOID             *Context
);
//----------------------------------------------------------------------------

/**
    This function initializes the board specific component in
    in the chipset north bridge

    @param ImageHandle Image handle
        SystemTable Pointer to the system table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.
**/

EFI_STATUS
NbDxeBoardInit (
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
    )
{
    EFI_STATUS      Status;
    EFI_EVENT       NbSaGlobalNvsAreaEvent;
    VOID            *NbSaGlobalNvsAreaReg;

    Status = pBS->CreateEvent (
                      EFI_EVENT_NOTIFY_SIGNAL,
                      TPL_CALLBACK,
                      NbSaGlobalNvsAreaNotify,
                      NULL,
                      &NbSaGlobalNvsAreaEvent
                      );

    if (!EFI_ERROR (Status)) {
        Status = pBS->RegisterProtocolNotify (
                          &gSaNvsAreaProtocolGuid,
                          NbSaGlobalNvsAreaEvent,
                          &NbSaGlobalNvsAreaReg
                          );
    }
    return Status;
}

/**
    This callback function is called when a SaGlobalNvsArea Protocol is
    installed.

    @param Event Event of callback
    @param Context Context of callback.

    @retval EFI_SUCCESS
**/

VOID
EFIAPI
NbSaGlobalNvsAreaNotify(
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
  EFI_STATUS              Status;
  SA_SETUP                *SaSetup = NULL;
  UINTN                   VariableSize;

  VariableSize = sizeof (SETUP_DATA);
  Status = pBS->AllocatePool (
                    EfiBootServicesData,
                    VariableSize,
                    (VOID **)&SaSetup
                    );
  ASSERT_EFI_ERROR(Status);

  VariableSize = sizeof (SA_SETUP);
  Status = pRS->GetVariable (
                    L"SaSetup",
                    &gSaSetupVariableGuid,
                    NULL,
                    &VariableSize,
                    SaSetup
                    );
  ASSERT_EFI_ERROR(Status);

  ///  Locate the SA Global NVS Protocol.
  Status = pBS->LocateProtocol (
                    &gSaNvsAreaProtocolGuid,
                    NULL,
                    (VOID **)&gSaGlobalNvsArea
                    );
  if (!EFI_ERROR (Status)) {
      gSaGlobalNvsArea->Area->LidState = 1;
  }

  if (SaSetup != NULL) {
      pBS->FreePool (SaSetup);
  }

  // Kill event
  pBS->CloseEvent(Event);
}

