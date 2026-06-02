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

/** @file PeiTraceHubDbgMain.c
  Debug Agent library implementation for Pei Core and Pei modules.

*/

//---------------------------------------------------------------------------

#include <Token.h>
#include <CommonTraceHubSupport.h>
#include <PiPei.h>
#include <Library/PeiServicesLib.h>
#include <Library/BaseMemoryLib.h>

#pragma optimize( "", off )

EFI_PEI_SERVICES ** GetPeiServicesTablePointer (VOID);
UINTN UpdateServicesPointer (UINTN DbgContextAddr)
{
    DbgContextData_T    *DbgContext;

    DbgContext = (DbgContextData_T *)DbgContextAddr;

    DbgContext->m_ServicesPointer = (VOID*)GetPeiServicesTablePointer();

    return (UINTN)DbgContext->m_ServicesPointer;
}

UINTN GetBootPhase()
{
    return 1;
}

/**
   Function to get the DebugData pointer from IDT entry 33.

  @param None

  @return UINTN
*/
UINTN
GetPeiDbgDataPointerFromIdtEntry (
    VOID
)
{
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;
    IA32_DESCRIPTOR            IdtDescriptor;
    UINTN                      Mailbox;
    
    AsmReadIdtr (&IdtDescriptor);
    IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;
    
    //Get the TraceHub Debug data address from IDT index 33.
    Mailbox = IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetLow + (IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetHigh << 16);
    return Mailbox;
}

/**
  Returns the Base address of the memory buffer allocated in the Hob

  Searches the Hob Table for the Hob with Guid TRACE_HUB_DATA_GUID. If Hob 
  is found returns the BaseAddress stored in the Hob. Else will return 0.

  @param None

  @return BaseAddress stored in the Debugger memory Hob
*/
UINTN
GetTraceHubDbgDataBaseAddress()
{
    return GetPeiDbgDataPointerFromIdtEntry();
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
