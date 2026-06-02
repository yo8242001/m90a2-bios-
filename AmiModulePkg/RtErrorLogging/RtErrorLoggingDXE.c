//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file RtErrorLoggingDXE.c
    RtErrorLogging DXE.
**/
//---------------------------------------------------------------------------
// Include(s)
//---------------------------------------------------------------------------
#include <Efi.h>
#include <Token.h>
#include <Dxe.h>
#include <AmiDxeLib.h>
#include <Setup.h>

static SETUP_DATA  gSetupData = {0};


/**
  Enable NMI on Ready to Boot

  @param[in] Event                A pointer to the Event that triggered the callback.
  @param[in] Context              A pointer to private data registered with the callback function.

**/
VOID
EFIAPI
NmiEnableReadyToBoot (
  IN EFI_EVENT    Event,
  IN VOID         *Context
)
{
    // clear bit 7 of port 70h to make sure NMI_EN is enabled.
    IoWrite8(0x70,IoRead8(0x74));
}

/**
    RtErrorLogging DXE

    @param ImageHandle - The firmware allocated handle for the EFI image.
    @param SystemTable - Pointer to the system table

    @retval EFI_STATUS

**/
EFI_STATUS
RtErrDXE_Init (
   IN EFI_HANDLE         ImageHandle,
   IN EFI_SYSTEM_TABLE   *SystemTable 
)
{
    EFI_STATUS  Status;
    EFI_EVENT   ReadyToBootEvent;
    EFI_GUID                SetupGuid = SETUP_GUID;
    UINTN                   Size = sizeof(SETUP_DATA);
 
    InitAmiLib ( ImageHandle, SystemTable );
    
    Status = pRS->GetVariable ( L"Setup", \
                                &SetupGuid, \
                                NULL,\
                                &Size, \
                                &gSetupData );
    
    if (gSetupData.RtSystemEnable == 0)
    {
	TRACE((-1,"RtSystemEnable is Disable,so RtErrorlogging is not supported.\n"));
        return EFI_UNSUPPORTED;
    }
   
    //
    // Register a Ready to boot event to Enable NMI.
    //
    Status = pBS->CreateEventEx (
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    NmiEnableReadyToBoot,
                    NULL,
                    &gEfiEventReadyToBootGuid,
                    &ReadyToBootEvent
                    );
    ASSERT_EFI_ERROR (Status);
   
   return EFI_SUCCESS;
}
