//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//---------------------------------------------------------------------------

/** @file SmmTraceHubDbgMain.c
   Debug Agent library implementation for Smm Core and Smm modules.

*/

//---------------------------------------------------------------------------

#include <Uefi.h>
#include <Library/BaseLib.h>
#include <PiPei.h>
#include <Library/DebugAgentLib.h>
#include <AmiTraceHubDbgrCommon.h>
#include <CommonTraceHubDbgAgent.h>
#include <Library/DebugLib.h>
#include "Library/UefiBootServicesTableLib.h"
extern EFI_GUID  mDxeDebugDataGuidDbgSup;
#pragma optimize( "", off )

//UINT8   ThSmmDebugDataBase[SMM_BUFFER_SIZE];
UINTN   gThSavedDebugRegisters[6];

/**
  Saves debug registers on SMI entry.

  @param None

  @return None
*/
VOID
SaveDebugRegister (
    VOID
)
{
    gThSavedDebugRegisters[0] = AsmReadDr0 ();
    gThSavedDebugRegisters[1] = AsmReadDr1 ();
    gThSavedDebugRegisters[2] = AsmReadDr2 ();
    gThSavedDebugRegisters[3] = AsmReadDr3 ();
    gThSavedDebugRegisters[4] = AsmReadDr6 ();
    gThSavedDebugRegisters[5] = AsmReadDr7 ();
}

/**
  Restore debug registers on SMI exit.

  @param None

  @return None
*/
VOID
RestoreDebugRegister (
    VOID
)
{
    AsmWriteDr7 (0);
    AsmWriteDr0 (gThSavedDebugRegisters[0]);
    AsmWriteDr1 (gThSavedDebugRegisters[1]);
    AsmWriteDr2 (gThSavedDebugRegisters[2]);
    AsmWriteDr3 (gThSavedDebugRegisters[3]);
    AsmWriteDr6 (gThSavedDebugRegisters[4]);
    AsmWriteDr7 (gThSavedDebugRegisters[5]);
}

/**
  Updates the TraceHub debug data in the IDT vector number 33.

  @param VOID * - Address of the TraceHub debugger data

  @return None
*/
VOID
SetThSmmDbgDataPointerInIdtEntry (
    IN VOID                    *Mailbox
)
{
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;
    IA32_DESCRIPTOR            IdtDescriptor;
    
    AsmReadIdtr (&IdtDescriptor);
    IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;
    
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetLow  = (UINT16)(UINTN)Mailbox;
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetHigh = (UINT16)((UINTN)Mailbox >> 16);
    
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.Reserved_0  = 0;
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.Reserved_1  = 0;
}

EFI_STATUS
PeiBuildHobMemoryAllocation (
    IN EFI_PEI_SERVICES            **PeiServices,
    IN EFI_PHYSICAL_ADDRESS        BaseAddress,
    IN UINT64                      Length,
    IN EFI_GUID                    *Name,
    IN EFI_MEMORY_TYPE             MemoryType
)
{
    return EFI_SUCCESS;
}

/**
  This function is used to set up debug environment for source level debug 
  in Smm code.

  If InitFlag is DEBUG_AGENT_INIT_SMM, it will override IDT table entries
  with debugger interrupt handlers. It will get debug agent Mailbox from 
  GUIDed HOB, if it exists, debug agent will update the InBuffer with 
  required data and initiate special breakpoint.
  If InitFlag is DEBUG_AGENT_INIT_ENTER_SMI, debug agent will save Debug
  Registers and get local Mailbox in Smm space.
  If InitFlag is DEBUG_AGENT_INIT_EXIT_SMI, debug agent will restore Debug
  Registers. 

  @param InitFlag     Init flag is used to decide initialize process.
  @param Context      Context needed according to InitFlag.
  @param Function     Continue function called by debug agent library; it was
                           optional.

  @return None
*/
VOID
EFIAPI
InitializeDebugAgent (
    IN UINT32                InitFlag,
    IN VOID                  *Context, OPTIONAL
    IN DEBUG_AGENT_CONTINUE  Function  OPTIONAL
)
{
    UINT8 				InterruptState;
    TH_DEBUGDATA        *ThSmmDxeDbgDataBaseAddr;
    TH_DBG_CONTEXT_BUF  *pDbgContext;
    EFI_STATUS          Status = EFI_SUCCESS;
    ThSmmDxeDbgDataBaseAddr = (TH_DEBUGDATA *)GetTraceHubDbgDataBaseAddress();
    pDbgContext = (TH_DBG_CONTEXT_BUF *)ThSmmDxeDbgDataBaseAddr->DbgContext;
    
    if(!ThSmmDxeDbgDataBaseAddr) {
        //If Hob not found, return
        return;
    }
    
    InterruptState = SaveAndDisableInterrupts ();
    
    switch (InitFlag) {
    case DEBUG_AGENT_INIT_SMM:
        
        PatchDbgIntrHandler();
		//Try to use the get smm get variable to get the base address.
        //if not able to get the address from the get variable, fall back to HOB method to get the variable.
        //access the HOB in SMM will cause the page fault excepetion.
        //So in SMM init, will save the base address to the vairable. 
        //Then we can get it from the variable, after enter SMM.
        Status = gST->RuntimeServices->SetVariable( L"SMMDxeDbgDataBaseAddr", \
                                                 	&mDxeDebugDataGuidDbgSup, \
                                                 	EFI_VARIABLE_BOOTSERVICE_ACCESS, 
                                                 	sizeof(UINTN), 
                                                 	&ThSmmDxeDbgDataBaseAddr);
        SetThSmmDbgDataPointerInIdtEntry((VOID *)ThSmmDxeDbgDataBaseAddr);
        
        pDbgContext->ThDbgContext.pThDbgrIfc->SendPhaseNotify(ID_INITSMM);
        break;
        
    case DEBUG_AGENT_INIT_ENTER_SMI:
        PatchDbgIntrHandler();
        
        //TBD - Based on bit set in HostState
        //pDbgContext->ThDbgContext.pThDbgrIfc->SendPhaseNotify(ID_ENTERSMM);
        break;
        
    case DEBUG_AGENT_INIT_EXIT_SMI:
        //TBD - Based on bit set in HostState
        //pDbgContext->ThDbgContext.pThDbgrIfc->SendPhaseNotify(ID_EXITSMM);
        break;
    }

    SetInterruptState (InterruptState);
}

#pragma optimize( "", on )
