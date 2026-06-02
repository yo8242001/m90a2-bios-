//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************

//---------------------------------------------------------------------------

/** @file CommonTraceHubDbgAgent.c
   Defines common functions used by TraceHub Debug Agent library.

*/

//---------------------------------------------------------------------------

#include <Uefi.h>
#include <Library/BaseLib.h>
#include <Library/LocalApicLib.h>

#pragma optimize( "", off )

/**
  Enable/Disable the interrupt of debug timer and return the interrupt state
  prior to the operation.

  @param BOOLEAN
  If EnableStatus is TRUE, enable the interrupt of debug timer.
  If EnableStatus is FALSE, disable the interrupt of debug timer.

  @return BOOLEAN
*/

BOOLEAN
EFIAPI
SaveAndSetDebugTimerInterrupt (
    IN BOOLEAN                EnableStatus
)
{
    BOOLEAN     OldDebugTimerInterruptState;
    
    OldDebugTimerInterruptState = GetApicTimerInterruptState ();
    
    if (OldDebugTimerInterruptState != EnableStatus) {
        if (EnableStatus) {
            EnableApicTimerInterrupt ();
        } else {
            DisableApicTimerInterrupt ();
        }
        //
        // Validate the Debug Timer interrupt state
        // This will make additional delay after Local Apic Timer interrupt state is changed.
        // Thus, CPU could handle the potential pending interrupt of Local Apic timer.
        //
        while (GetApicTimerInterruptState () != EnableStatus) {
            CpuPause ();
        }
    }
    
    return OldDebugTimerInterruptState;
}

#pragma optimize( "", on )

//***********************************************************************
//***********************************************************************
//**                                                                   **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.          **
//**                                                                   **
//**                       All Rights Reserved.                        **
//**                                                                   **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093         **
//**                                                                   **
//**                       Phone: (770)-246-8600                       **
//**                                                                   **
//***********************************************************************
//***********************************************************************
