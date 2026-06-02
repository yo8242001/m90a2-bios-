//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//---------------------------------------------------------------------------

/** @file DxeTraceHubDbgMain.c
   Debug Agent library implementation for Dxe Core and Dxe modules.

*/

//---------------------------------------------------------------------------

#include <Uefi.h>
#include <PiDxe.h>
#include <Library/BaseLib.h>
#include <PiPei.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/DebugAgentLib.h>
#include <Library/HobLib.h>
#include <Library/BaseMemoryLib.h>
#include <AmiTraceHubDbgrCommon.h>
#include <CommonTraceHubDbgAgent.h>
#include <Library/DebugLib.h>

#pragma optimize( "", off )

extern EFI_GUID gTraceHubDebugDataGuid;

/**
  Function sets the DebugData pointer in IDT 33.

  @param VOID * - pointer to Dbg Data

  @return None
*/
VOID
SetThDxeDbgDataPointerInIdtEntry (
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
  This function is used to set up debug environment for Dxe phase.

  If this function is called by Dxe Core, Context must be the pointer
  to HOB list which will be used to get GUIDed HOB. It will get debug agent
  Mailbox from GUIDed HOB, if it exists, debug agent will update the 
  InBuffer with required data and initiate special breakpoint.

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
	if (InitFlag == DEBUG_AGENT_INIT_DXE_CORE) {
	    EFI_PEI_HOB_POINTERS    Hob;
	    EFI_PHYSICAL_ADDRESS    TraceDebugDataBaseaddr = 0;
	    TH_DEBUGDATA            *TraceHubDebugData;
	    BOOLEAN                 HobFound = FALSE;
	    TH_DBG_CONTEXT_BUF      *pDbgContext;
	    
	    PatchDbgIntrHandler();
	    
	    Hob.Raw = Context;
	    while ((Hob.Raw = GetNextHob (EFI_HOB_TYPE_MEMORY_ALLOCATION, Hob.Raw)) != NULL) {
	        if (CompareGuid (&Hob.MemoryAllocationModule->MemoryAllocationHeader.Name, &gTraceHubDebugDataGuid)) {
	            //TraceHub DebugData Hob Found
	            HobFound = TRUE;
	            break;
	        }
	        Hob.Raw = GET_NEXT_HOB (Hob);
	    }
	    
	    if(!HobFound) {
	        return;
	    }
	    
	    //Get the BaseAddress from Hob
	    TraceDebugDataBaseaddr = Hob.MemoryAllocationModule->MemoryAllocationHeader.MemoryBaseAddress;
	    TraceHubDebugData = (TH_DEBUGDATA *)TraceDebugDataBaseaddr;
	    pDbgContext = (TH_DBG_CONTEXT_BUF *)TraceHubDebugData->DbgContext;
	    
	    PatchContextData((UINTN)TraceHubDebugData);
	    
	    SetThDxeDbgDataPointerInIdtEntry((VOID *)TraceHubDebugData);
	    
	    pDbgContext->ThDbgContext.pThDbgrIfc->SendPhaseNotify(ID_INITDXE);
	}

    return;
}

#pragma optimize( "", on )
