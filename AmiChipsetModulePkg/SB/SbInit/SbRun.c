//*************************************************************************
//**                                                                     **
//**   Copyright (c) 1985-2020, American Megatrends International LLC.   **
//**                                                                     **
//**      All rights reserved. Subject to AMI licensing agreement.       **
//**                                                                     **
//*************************************************************************

/** @file SbRun.c
    This file contains code for SouthBridge runtime
    protocol

**/

// Module specific Includes

#include <Efi.h>
#include <Token.h>
#include <AmiDxeLib.h>
#include <Guid/Rtc.h>
#include <Library/AmiChipsetRuntimeServiceLib.h>
#include <Library/AmiSbMiscLib.h>
#include <Library/AmiCmosLib.h>
#include <Protocol/Reset.h>
#include <Protocol/SmmBase2.h>
#include <PchBdfAssignment.h>

// Produced Protocols
#include <Protocol/Metronome.h>
#include <Protocol/RealTimeClock.h>
#include <Library/PciSegmentLib.h>
#include <Register/PchRegs.h>
#include <Library/TimerLib.h>
#include <Protocol/PlatformSpecificResetFilter.h>

#ifdef AMI_MODULE_PKG_VERSION
#if AMI_MODULE_PKG_VERSION >= 28
#include <Guid/AmiResetSystemEvent.h>
#endif
#endif

//----------------------------------------------------------------------------
//          Variable Declaration
//----------------------------------------------------------------------------
EFI_HANDLE mResetProtocolHandle  = NULL;
EFI_RESET_SYSTEM gCallSavedIntelPointer = NULL;

EFI_EVENT gAmiSystemResetEvent;
static BOOLEAN gExitBs = FALSE;

#ifdef AMI_MODULE_PKG_VERSION
#if AMI_MODULE_PKG_VERSION < 28
#define AMI_RESET_SYSTEN_EVENT_GUID { 0x62da6a56, 0x13fb, 0x485a, 0xa8, 0xda, 0xa3, 0xdd, 0x79, 0x12, 0xcb, 0x6b }
EFI_GUID gAmiResetSystemEventGuid = AMI_RESET_SYSTEN_EVENT_GUID;
#endif
#endif

extern EFI_GUID gAmiCspFwtsRunTimeSvcProtocolGuid;

// Function Prototypes
VOID
EFIAPI
SbResetCallback (
    IN EFI_RESET_TYPE   ResetType,
    IN EFI_STATUS       ResetStatus,
    IN UINTN            DataSize,
    IN VOID             *ResetData OPTIONAL
);

EFI_STATUS EFIAPI
WaitForTick (
    IN  EFI_METRONOME_ARCH_PROTOCOL     *This,
    IN  UINT32                          TickNumber
);

// Architectural Protocol Definitions
EFI_METRONOME_ARCH_PROTOCOL mMetronomeProtocol = {
    WaitForTick,
    //
    // From PI 1.0 errata, remove 10 us lower bound restriction for 
    // the TickPeriod in the Metronome
    //
    TICK_PERIOD
};

VOID
EFIAPI
CspFwtsRunTimeCallBack(
    IN EFI_EVENT Event,
    IN VOID *Context 
)
{
    UINT64 PchSpiBase;
    
    PchSpiBase = PCI_SEGMENT_LIB_ADDRESS (
                   DEFAULT_PCI_SEGMENT_NUMBER_PCH,
                   DEFAULT_PCI_BUS_NUMBER_PCH,
                   PCI_DEVICE_NUMBER_PCH_SPI,
                   PCI_FUNCTION_NUMBER_PCH_SPI,
                   0
                   );
    
    PciSegmentRegisterForRuntimeAccess(PchSpiBase);
}

// Function Definitions

//----------------------------------------------------------------------------
//   USUALLY NO PORTING REQUIRED FOR THE FOLLOWING ROUTINES
//----------------------------------------------------------------------------

/**
    Check if the system is in SMM or not.

    @param VOID

    @retval TRUE    In SMM
    @retval FALSE   Not in SMM

**/
BOOLEAN
EFIAPI
SbIsSmm (
    VOID
)
{
    EFI_STATUS              Status;
    EFI_SMM_BASE2_PROTOCOL  *SmmBase2;
    BOOLEAN                 SbInSmm;

    SmmBase2 = NULL;
    Status = pBS->LocateProtocol (
                      &gEfiSmmBase2ProtocolGuid,
                      NULL,
                      (VOID **)&SmmBase2
                      );
    if (!EFI_ERROR(Status)) {
        Status = SmmBase2->InSmm(SmmBase2, &SbInSmm);
        if (!EFI_ERROR(Status) && SbInSmm) {
            SbInSmm = TRUE;
        } else {
            SbInSmm = FALSE;
        }
    } else {
        SbInSmm = FALSE;
    }

    return SbInSmm;
}

/**
    This function calculates the time needed to delay and then
    calls a library function to delay that amount of time

    @param This Pointer to the instance of the Metronome Arch Protocol
    @param TickNumber Number of ticks needed based off of tick period
                      defined in Protocol Definition

    @retval Return Status based on errors that occurred while waiting for
            time to expire.

**/

EFI_STATUS EFIAPI
WaitForTick (
    IN  EFI_METRONOME_ARCH_PROTOCOL     *This,
    IN  UINT32                          TickNumber
    )
{
    //
    // Check the value of TickNumber, so a 32-bit overflow can be avoided
    // when TickNumber of converted to nanosecond units
    //
    if (TickNumber < 10000000) {
      //
      // If TickNumber is small, then use NanoSecondDelay()
      //
      NanoSecondDelay (TickNumber * 100);
    } else {
      //
      // If TickNumber is large, then use MicroSecondDelay()
      //
      MicroSecondDelay (TickNumber / 10);
    }
    return EFI_SUCCESS;
}

EFI_STATUS
EFIAPI
ResetSystemDispatcher(
    IN EFI_RESET_TYPE   ResetType,
    IN EFI_STATUS       ResetStatus,
    IN UINTN            DataSize,
    IN CHAR16           *ResetData OPTIONAL
)
{
    EFI_TPL             OldTpl;
	
    if (!gExitBs) {
	    pBS->SignalEvent(gAmiSystemResetEvent);
	    
	    if (!SbIsSmm()) {
	        OldTpl = pBS->RaiseTPL(TPL_HIGH_LEVEL);

	        if (OldTpl > TPL_APPLICATION) {
	            pBS->RestoreTPL(TPL_APPLICATION);
	            pBS->RaiseTPL(OldTpl);
	        } else {
	            pBS->RestoreTPL(OldTpl);
	        }
	    }
	    pBS->CloseEvent(gAmiSystemResetEvent);
    }
		
    gCallSavedIntelPointer( \
          ResetType, \
          ResetStatus, \
          DataSize, \
          ResetData);
    // This should not get here
    return EFI_SUCCESS;
}

/**
    The function saves original Intel reset pointer and changes
    pRS->ResetSystem to ResetSystemDispatcher.
    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/

VOID
EFIAPI
SaveIntelResetPointer(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    gCallSavedIntelPointer = pRS->ResetSystem;
    
    pRS->ResetSystem = (EFI_RESET_SYSTEM)ResetSystemDispatcher;
    
    if (Event) {
        pBS->CloseEvent(Event);
    }
}

/**
    Update the global variable ExitBs before exiting boot services.

    @param Event   Event of callback
    @param Context Pointer to context of callback

    @retval VOID

**/

VOID
EFIAPI
SbExitBs(
    IN EFI_EVENT Event,
    IN VOID *Context 
)
{
    gExitBs = TRUE;
}

/**
    A dummy function.

    @param Event   Event of callback
    @param Context Pointer to context of callback

    @retval VOID

**/
VOID
EFIAPI
SbRunDummyFunction(
    IN EFI_EVENT Event,
    IN VOID *Context
)
{
}

/**
    setup reset call back function
    
    @param[in] ResetType            UEFI defined reset type.
    @param[in] ResetStatus          The status code for the reset.
    @param[in] DataSize             The size of ResetData in bytes.
    @param[in] ResetData            Optional element used to introduce a platform specific reset.
                                    The exact type of the reset is defined by the EFI_GUID that follows
                                    the Null-terminated Unicode string.
**/
VOID
EFIAPI
PlatformSpecificResetNotify (
    IN EFI_RESET_TYPE           ResetType,
    IN EFI_STATUS               ResetStatus,
    IN UINTN                    DataSize,
    IN VOID                     *ResetData OPTIONAL
    )
{
    static BOOLEAN              IsExecuted = FALSE;

    if (IsExecuted) return;
    IsExecuted = TRUE;
    
    DEBUG ((DEBUG_INFO,"PlatformSpecificResetNotify() Executed\n"));
    
    SbResetCallback (ResetType, ResetStatus, DataSize, ResetData);
    
    switch (ResetType) {
        case EfiResetWarm:
            CspLibCapsuleUpdateResetWrapper();
            break;
        case SbResetGlobal:
        case SbResetGlobalWithEc:
            SbLibExtResetSystemInit (ResetType);
            pRS->ResetSystem (EfiResetPlatformSpecific, EFI_SUCCESS, DataSize, ResetData);
            break;
        default:
            break;
    }
}

/**
    The function saves original Intel reset pointer and changes
    pRS->ResetSystem to ResetSystemDispatcher.
    @param Event   - Event of callback
    @param Context - Context of callback.

    @retval VOID
**/

VOID
EFIAPI
PlatformSpecificResetCallback(
    IN EFI_EVENT    Event,
    IN VOID         *Context
)
{
    EFI_STATUS                      Status;
    EFI_RESET_NOTIFICATION_PROTOCOL *ResetNotify;
  
    Status = pBS->LocateProtocol(&gEdkiiPlatformSpecificResetFilterProtocolGuid,
                                  NULL,
                                  (VOID **)&ResetNotify);
    if (!EFI_ERROR (Status)) {
      Status = ResetNotify->RegisterResetNotify (ResetNotify, PlatformSpecificResetNotify);
      if (Event) pBS->CloseEvent(Event);
    }
}

/**
    Submit runtime services both SMM and runtime.

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.

**/
EFI_STATUS
SbRuntimeServiceInit (
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
  )
{
    EFI_STATUS                      Status;
    VOID                            *ProtocolPointer;
    EFI_EVENT                       Event = NULL;
    VOID                            *Registration = NULL;
    EFI_RESET_NOTIFICATION_PROTOCOL *ResetNotify;
    
    Status = pBS->LocateProtocol(&gEfiResetArchProtocolGuid,
                                  NULL,
                                  (VOID **)&ProtocolPointer);

    if (EFI_ERROR(Status)) {
        pRS->ResetSystem = (EFI_RESET_SYSTEM)ResetSystemDispatcher;
        Status = RegisterProtocolCallback(
                   &gEfiResetArchProtocolGuid,
                   SaveIntelResetPointer,
                   NULL,
                   &Event,
                   &Registration);
        ASSERT_EFI_ERROR(Status);
    } else {
        SaveIntelResetPointer(NULL, NULL);
    }

    Status = pBS->LocateProtocol(&gEdkiiPlatformSpecificResetFilterProtocolGuid,
                                  NULL,
                                  (VOID **)&ResetNotify);

    if (EFI_ERROR(Status)) {
        Status = RegisterProtocolCallback(
                   &gEdkiiPlatformSpecificResetFilterProtocolGuid,
                   PlatformSpecificResetCallback,
                   NULL,
                   &Event,
                   &Registration);
        ASSERT_EFI_ERROR(Status);
    } else {
        PlatformSpecificResetCallback(NULL, NULL);
    }

    pRS->GetTime        = AmiChipsetGetTime;
    pRS->SetTime        = AmiChipsetSetTime;
    pRS->GetWakeupTime  = AmiChipsetGetWakeupTime;
    pRS->SetWakeupTime  = AmiChipsetSetWakeupTime;

    return EFI_SUCCESS;
}

/**
    This function is the entry point for this DXE. This function
    installs the runtime services related to SB

    @param ImageHandle Image handle
    @param SystemTable Pointer to the system table

    @retval Return Status based on errors that occurred while waiting for
        time to expire.

**/
EFI_STATUS
EFIAPI
SbRuntimeInitEntryPoint (
  IN EFI_HANDLE       ImageHandle,
  IN EFI_SYSTEM_TABLE *SystemTable
  )
{
    EFI_STATUS              Status;
    EFI_HANDLE              Handle;
    EFI_EVENT               ExitBsEvent;
    EFI_EVENT               RunTimeEvent;
    VOID                    *RunTimeNotifyReg;

    InitAmiRuntimeLib(ImageHandle, SystemTable, NULL, NULL);

    PROGRESS_CODE(DXE_SBRUN_INIT);
    //
    // Install runtime services
    //
    Status = SbRuntimeServiceInit(ImageHandle, SystemTable);
    ASSERT_EFI_ERROR(Status);

    Status = pBS->InstallProtocolInterface (
                    &ImageHandle, \
                    &gEfiMetronomeArchProtocolGuid, \
                    EFI_NATIVE_INTERFACE, \
                    &mMetronomeProtocol
                    );
    ASSERT_EFI_ERROR(Status);

    Status = pBS->CreateEventEx(
                    EVT_NOTIFY_SIGNAL,
                    TPL_CALLBACK,
                    SbRunDummyFunction,
                    NULL,
                    &gAmiResetSystemEventGuid,
                    &gAmiSystemResetEvent );
    ASSERT_EFI_ERROR(Status);

    Status = pBS->CreateEvent(
                    EVT_SIGNAL_EXIT_BOOT_SERVICES,
                    TPL_CALLBACK,
                    SbExitBs,
                    NULL,
                    &ExitBsEvent );
    ASSERT_EFI_ERROR(Status);

    Status = pBS->CreateEvent(
                    EVT_NOTIFY_SIGNAL,
                    TPL_NOTIFY,
                    CspFwtsRunTimeCallBack,
                    NULL,
                    &RunTimeEvent
                    );
    ASSERT_EFI_ERROR(Status);

    Status = pBS->RegisterProtocolNotify(
                    &gAmiCspFwtsRunTimeSvcProtocolGuid,
                    RunTimeEvent,
                    &RunTimeNotifyReg
                    );
    ASSERT_EFI_ERROR(Status);
    //
    // Read "Register C - Flag Register" to clear "Alarm Flag"
    //
    ReadCmos(RTC_REG_C_INDEX);
    //
    // This protocol is to notify core that the Runtime Table has been
    // updated, so it can update the runtime table CRC.
    //
    Handle = NULL;
    return pBS->InstallMultipleProtocolInterfaces (
                    &Handle, \
                    &gEfiRealTimeClockArchProtocolGuid, \
                    NULL, \
                    NULL
                    );
}

