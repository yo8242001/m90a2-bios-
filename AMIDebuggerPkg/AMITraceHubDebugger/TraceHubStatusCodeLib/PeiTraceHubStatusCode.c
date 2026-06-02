//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2014, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
// $Header: /AptioV/SRC/AMIDebugRx/DebugStatusCodeLib/PeiDbgStatusCode.c 6     1/05/16 7:27p Sudhirv $
//
// $Revision: 6 $
//
// $Date: 1/05/16 7:27p $
//
//**********************************************************************
//
// Revision History
// ----------------
// $Log: /AptioV/SRC/AMIDebugRx/DebugStatusCodeLib/PeiDbgStatusCode.c $
// 
//**********************************************************************

#include <AmiTraceHubDbgrCommon.h>

#pragma optimize( "", off )

//VOID PatchIdt(UINTN Mailbox);

VOID PatchIdt(UINTN Mailbox)
{
    IA32_DESCRIPTOR            IdtDescriptor;
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;

    AsmReadIdtr (&IdtDescriptor);
    IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;

    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetLow  = (UINT16)(UINTN)Mailbox;
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetHigh = (UINT16)((UINTN)Mailbox >> 16);

}

/**
  This function will be invoked from core whenever DxeReportCheckpoint, PeiReportCheckpoint
  and SmmReportCheckpoint executed

  This Addes the ELink for CheckPoint of StatusCode ReportCheckpoint 
  (Works with StatusCode Module 15 or later)

  @param PeiServices - pointer to Pei Services
  @param Checkpoint - Checkpoint Value.

  @return VOID
*/
VOID SendCheckPointNotify(UINT8 CheckPoint);
VOID PeiDbgrSendProgressCode(IN VOID *PeiServices, IN UINT8 Checkpoint)
{
    UINTN        Mailbox;
    TH_PEI_DEBUGDATA        *ThPeiDebugDataBaseAddress;
    TH_DBG_CONTEXT_BUF      *pDbgContextBuf;
    DbgContextData_T    *pDbgContext;

    //Patch Interrupt Handlers
    PatchDbgIntrHandler();

    Mailbox = GetTraceHubDbgDataBaseAddress();
    ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
    pDbgContextBuf = (TH_DBG_CONTEXT_BUF *)ThPeiDebugDataBaseAddress->DbgContext;
    pDbgContext = (DbgContextData_T *)&(pDbgContextBuf->ThDbgContext);

    if (GetBootPhase() == 2)
        PatchIdt(Mailbox);

    SendCheckPointNotify(Checkpoint);
}

#pragma optimize( "", on )
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
//**                                                             **//
//**         (C)Copyright 2014, American Megatrends, Inc.        **//
//**                                                             **//
//**                     All Rights Reserved.                    **//
//**                                                             **//
//**   5555 Oakbrook Pkwy, Building 200,Norcross, Georgia 30093  **//
//**                                                             **//
//**                     Phone (770)-246-8600                    **//
//**                                                             **//
//*****************************************************************//
//*****************************************************************//
//*****************************************************************//
