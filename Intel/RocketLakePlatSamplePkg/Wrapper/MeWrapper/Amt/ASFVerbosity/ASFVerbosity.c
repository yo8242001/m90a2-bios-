//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file ASFVerbosity.c
    Shows ASF POST Message

**/
#include <Uefi.h>
#include <Token.h>
#include <Library/UefiLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Protocol/ConsoleControl.h>
#include <Protocol/SimpleTextOut.h>
#include <Protocol/AsfProtocol.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/BaseMemoryLib.h>
#if (defined(BIOS_TAG))
#include <AmiLib.h>
#endif

#define AMI_EFI_SOL_POST_MESSAGE_GUID \
{ 0xf42f3752, 0x12e, 0x4812, 0x99, 0xe6, 0x49, 0xf9, 0x43, 0x4, 0x84, 0x54 }
EFI_GUID           gAmiEfiSolPostMessageGuid = AMI_EFI_SOL_POST_MESSAGE_GUID;
ASF_BOOT_OPTIONS  *gAsfBootOptions           = NULL;

static CHAR16  *SolString[] = {
    L"Intel Corporation. Copyright 2004-2020.\r\n",
    L"Intel Active Management Technology - Serial Over LAN operational mode.\r\n\r\n",
    L"BIOS Revision: ",
    L"\r\n\r\nBIOS Settings: <ESC>\r\n",
    L"Intel(R) AMT Client BIOS Setup Entry\r\n",
};

/**
    Display SOL Message

    @param Event 
    @param Context 

    @retval VOID

**/
VOID 
EFIAPI
DisplaySolMessageEvent(IN EFI_EVENT Event, IN VOID *Context)
{
    EFI_STATUS                        Status;
    UINT8                             i;
    EFI_CONSOLE_CONTROL_SCREEN_MODE   ScreenMode;
    EFI_CONSOLE_CONTROL_PROTOCOL      *ConsoleControl;
    ALERT_STANDARD_FORMAT_PROTOCOL    *AsfProtocol;
#if (defined(BIOS_TAG))
//EIP601358 [USI][Lenovo-AIO][M90a2]Turn power on from AMT Web GUI bios revision is fail on SUT post screen >>++
    CHAR8                             ProjectVersion[] = CONVERT_TO_STRING(OEM_BIN_FILE);    
    CHAR16                            OutputProjectVersion[sizeof(ProjectVersion)] = {0};
//EIP601358 [USI][Lenovo-AIO][M90a2]Turn power on from AMT Web GUI bios revision is fail on SUT post screen <<++
    AsciiStrToUnicodeStrS(ProjectVersion, OutputProjectVersion, sizeof(OutputProjectVersion)/sizeof(CHAR16));
#endif
    Status = gBS->LocateProtocol (
                  &gAlertStandardFormatProtocolGuid,
                  NULL,
                  (VOID**)&AsfProtocol
                  );

    if (EFI_ERROR (Status)) {
        goto Exit;
    }

    gAsfBootOptions = AllocateZeroPool (sizeof (ASF_BOOT_OPTIONS));
    if (gAsfBootOptions != NULL) {
        ///
        /// Get ASF Boot Options
        ///
        CopyMem (gAsfBootOptions, &AsfProtocol->AsfBootOptions, sizeof (ASF_BOOT_OPTIONS));
    }
    if((gAsfBootOptions->IanaId != ASF_INTEL_CONVERTED_IANA) && 
       (gAsfBootOptions->IanaId != ASF_INDUSTRY_CONVERTED_IANA))
       goto Exit;

    Status = gBS->LocateProtocol (&gEfiConsoleControlProtocolGuid, \
                                  NULL, (VOID**)&ConsoleControl);
    if (EFI_ERROR(Status)) goto Exit;

    ConsoleControl->GetMode(ConsoleControl, &ScreenMode, NULL, NULL);
    if (ScreenMode == EfiConsoleControlScreenGraphics) {
        ConsoleControl->SetMode( ConsoleControl, EfiConsoleControlScreenText );
    }
    gST->ConOut->EnableCursor( gST->ConOut, FALSE );
    gST->ConOut->ClearScreen( gST->ConOut);
    gST->ConOut->SetCursorPosition( gST->ConOut, 0, 0 );

    DEBUG((-1,"AsfBootOptions->BootOptionsMaskByte2 = %08x", gAsfBootOptions->BootOptionsMaskByte2));
    switch ((gAsfBootOptions->BootOptionsMaskByte2))
    {
        case 0x00: //Normal boot
        case FIRMWARE_VERBOSITY_VERBOSE:
            for (i = 0; i <= 3; i++)
            {
                gST->ConOut->OutputString ( gST->ConOut, SolString[i]);
#if (defined(BIOS_TAG))
                if (i == 2)
                {
                    gST->ConOut->OutputString ( gST->ConOut, OutputProjectVersion);
                }
#endif
            }
            break;

        case FIRMWARE_VERBOSITY_QUIET:
            gST->ConOut->OutputString ( gST->ConOut, SolString[0]);
            gST->ConOut->OutputString ( gST->ConOut, L"\n\r");
#if (defined(BIOS_TAG))
            gST->ConOut->OutputString ( gST->ConOut, SolString[2]);
            gST->ConOut->OutputString ( gST->ConOut, OutputProjectVersion);
#endif
            gST->ConOut->OutputString ( gST->ConOut, L"\n\r\n\r" );
            break;

        default:
            break;
    }//switch

    //SOL boot to SETUP
    if ((gAsfBootOptions->SpecialCommandParamLowByte & BIOS_SETUP))
        gST->ConOut->OutputString ( gST->ConOut, SolString[4]);

Exit:
    // Kill Event
    gBS->CloseEvent(Event);
}

/**
    This function is the entry point for this DXE driver. It display mesaage 
    during SOL boot

    @param[in] ImageHandle       Image handle of this driver.
    @param[in] SystemTable       Global system service table.

    @retval EFI_DEVICE_ERROR     Initialization fails
    @retval EFI_SUCCESS          Initialization completes successfully.

**/
EFI_STATUS EFIAPI AsfVerbosityEntryPoint(
    IN EFI_HANDLE       ImageHandle,
    IN EFI_SYSTEM_TABLE *SystemTable
)
{
    EFI_STATUS Status;
    VOID* Registration;
    EFI_EVENT EvtSolMessage;

    //
    // Register for callback to 'gAmiEfiSolPostMessageGuid' protocol installation
    //
    Status = gBS->CreateEvent(
                 EFI_EVENT_NOTIFY_SIGNAL,
                 TPL_CALLBACK,
                 DisplaySolMessageEvent,
                 NULL,
                 &EvtSolMessage
             );
    ASSERT_EFI_ERROR(Status);

    //
    // Register for protocol notifications on this event
    //
    Status = gBS->RegisterProtocolNotify (&gAmiEfiSolPostMessageGuid,
                                          EvtSolMessage,
                                          &Registration);
    ASSERT_EFI_ERROR (Status);
    return EFI_SUCCESS;
}
