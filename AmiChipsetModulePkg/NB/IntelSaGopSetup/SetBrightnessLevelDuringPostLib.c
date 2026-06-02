//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file SetBrightnessLevelDuringPostLib.c
    GOP Setup Routines

**/

//----------------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------------
#include <Token.h>
#include <Setup.h>
#include <PciBus.h>
#include <Protocol/ComponentName2.h>
#include <Protocol/GraphicsOutput.h>
#include <Protocol/IntelSaGopProtocol.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>

#pragma pack(1)

  typedef struct _NB_GOP_PLATFORM_DATA {
      UINT8   BrightnessAvailable;
      UINT8   GopBistAvailable;
  } NB_GOP_PLATFORM_DATA;

#pragma pack()

static EFI_GUID gSetupGuid                          = SETUP_GUID;
static EFI_GUID gGopDisplayBrightnessProtocolGuid   = GOP_DISPLAY_BRIGHTNESS_PROTOCOL_GUID;

/**
    SetBrightnessLevelCallback

    @param None.
    @retval None.
    @note  None.

**/
VOID 
SetBrightnessLevelCallback (
    IN EFI_EVENT        Event,
    IN VOID             *Context
)
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    GOP_DISPLAY_BRIGHTNESS_PROTOCOL     *GopDisplayBrightnessProtocol = NULL;
    NB_GOP_PLATFORM_DATA                NBGopPlatformData = {0};
    SETUP_DATA                          SetupData;
    UINTN                               SetupSize;
    UINT32                              MaxBrightness = 255;
    UINT32                              VarAttr;
    UINT32                              CurrentBrightness = 255;
    
    Status = gBS->LocateProtocol(&gGopDisplayBrightnessProtocolGuid, 
    		NULL, (VOID **)&GopDisplayBrightnessProtocol);
    
    if (EFI_ERROR(Status)) {
        DEBUG((DEBUG_ERROR, "Fatal Error!!! LocateProtocol gGopDisplayBrightnessProtocolGuid status: %r\n", Status));
        return;
    }
 
    if (GopDisplayBrightnessProtocol->Revision >= GOP_DISPLAY_BRIGHTNESS_PROTOCOL_REVISION_01) {
        NBGopPlatformData.BrightnessAvailable = 1;
        Status = gRT->SetVariable (
                        L"NBGopPlatformData",
                        &gSetupGuid,
                        EFI_VARIABLE_BOOTSERVICE_ACCESS | EFI_VARIABLE_RUNTIME_ACCESS,
                        sizeof (NB_GOP_PLATFORM_DATA),
                        &NBGopPlatformData
                        );
                
        if (EFI_ERROR(Status)) {
            DEBUG((DEBUG_ERROR, "Error!!! Set NBGopPlatformData Status: %r\n", Status));
            return;
        }
                
        Status = GopDisplayBrightnessProtocol->GetMaxBrightnessLevel(GopDisplayBrightnessProtocol, &MaxBrightness);
        if (!EFI_ERROR(Status)) {
            DEBUG((DEBUG_INFO, "GetMaxBrightnessLevel Success! :0x%x\n", MaxBrightness));

            SetupSize = sizeof (SETUP_DATA);
            Status = gRT->GetVariable (L"Setup", &gSetupGuid, &VarAttr, &SetupSize, &SetupData);
            if (EFI_ERROR (Status)) return;

            DEBUG((DEBUG_INFO, "SetupData.GopBrightness: %d\n", SetupData.GopBrightness));

            if (SetupData.GopBrightness > MaxBrightness) {
                SetupData.GopBrightness = MaxBrightness;
                DEBUG((DEBUG_INFO, "Set SetupData.GopBrightness to MaxBrightness(%d)\n", MaxBrightness));
                gRT->SetVariable (L"Setup", &gSetupGuid, VarAttr, SetupSize, &SetupData);
            }

            Status = GopDisplayBrightnessProtocol->GetCurrentBrightnessLevel(GopDisplayBrightnessProtocol, &CurrentBrightness);
            if (!EFI_ERROR(Status)) {
                DEBUG((DEBUG_INFO, "GetCurrentBrightnessLevel Success!:%d\n", CurrentBrightness));
                if(CurrentBrightness != SetupData.GopBrightness){
                    Status = GopDisplayBrightnessProtocol->SetBrightnessLevel(GopDisplayBrightnessProtocol, SetupData.GopBrightness);
                    DEBUG((DEBUG_INFO, "SetBrightnessLevel(%d) Status: %r\n",SetupData.GopBrightness, Status));
                }
            }
        }
    } // GOP_DISPLAY_BRIGHTNESS_PROTOCOL_REVISION_01

    gBS->CloseEvent(Event);
}

/**
    SetBrightnessLevelDuringPost 

    @param None.
    @retval None.
    @note  None.

**/
VOID
SetBrightnessLevelDuringPost()
{
    EFI_EVENT                     Event;
    EFI_STATUS                    Status;
    VOID                          *Registration;

    Status = gBS->CreateEvent (
                    EVT_NOTIFY_SIGNAL,
                    TPL_NOTIFY,
                    SetBrightnessLevelCallback,
                    NULL,
                    &Event
                    );

    if (EFI_ERROR (Status)) {
        DEBUG((DEBUG_ERROR, "Error!!! SetBrightnessLevelCallback Status: %r\n", Status));
        return;
    }

    Status = gBS->RegisterProtocolNotify (
                    &gGopDisplayBrightnessProtocolGuid,
                    Event,
                    &Registration
                    );

    if (EFI_ERROR (Status)) {
        DEBUG((DEBUG_ERROR, "Error!!! RegisterProtocolNotify Status: %r\n", Status));
        return;
    }
}

