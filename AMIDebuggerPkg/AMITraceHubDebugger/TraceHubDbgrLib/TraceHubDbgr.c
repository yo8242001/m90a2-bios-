//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//---------------------------------------------------------------------------

/** @file TraceHubDbgr.c
  This file provides the AmiTraceHub debugger library functionality

  Defines the functions internally used by AmiTraceHub debugger library module

*/

//---------------------------------------------------------------------------

#include <Uefi.h>
#include <Pi/PiBootMode.h>
#include <Pi/PiHob.h>
#include <PiPei.h>
#include <Library/BaseLib.h>
#include <Library/HobLib.h>
#include <Library/BaseMemoryLib.h>
#include <Token.h>
#include <AmiTraceHubDbgrCommon.h>
#include <TraceHubDbgr.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>

#ifndef EFIx64
#include <PiPei.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Library/PeiServicesLib.h>
#include <Ppi/EndOfPeiPhase.h>
#endif

#pragma optimize( "", off )

//---------------------------------------------------------------------------

extern UINTN gDebugDataBaseAddress;
extern UINTN gThDebugDataBaseAddress;

extern UINTN Interrupt3Handle;
extern UINTN Interrupt1Handle;
extern EFI_GUID gTraceHubDebugBkpDataGuid;

#ifndef EFIx64
EFI_STATUS
EFIAPI
ThEndOfPEINotifyCallback (
  IN EFI_PEI_SERVICES           **PeiServices,
  IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
  IN VOID                       *Ppi
  );
EFI_GUID mThEndOfPeiGuid = EFI_PEI_END_OF_PEI_PHASE_PPI_GUID;

static EFI_PEI_NOTIFY_DESCRIPTOR mThEndOfPeiNotifyList = {
  (EFI_PEI_PPI_DESCRIPTOR_NOTIFY_CALLBACK | EFI_PEI_PPI_DESCRIPTOR_TERMINATE_LIST),
  &mThEndOfPeiGuid,
  ThEndOfPEINotifyCallback
};
#endif

EFI_STATUS
PeiBuildHobMemoryAllocation (
    IN EFI_PEI_SERVICES            **PeiServices,
    IN EFI_PHYSICAL_ADDRESS        BaseAddress,
    IN UINT64                      Length,
    IN EFI_GUID                    *Name,
    IN EFI_MEMORY_TYPE             MemoryType
);

AMI_TH_DEBUGGER_INTERFACE  gAmiThDebuggerInterface = {
    "_TP_",
    UpdatePcieData,
    UpdateNvramData,
    SendPhaseNotify,
    SendLoadImageNotify,
    SendCheckPointNotify,
    DoSpecialBreakPoint
};

VOID DoSpecialBreakPoint(UINTN ReturnAddress)
{
    return;
}

/**
  This function checks the HostAck for a specific Opcode

  For the Functionality Opcode provided as input, the Checks the respective 
  bit of the HostState field in OutBuffer. If the Bit is set, return TRUE,
  else FALSE

  @param BaseAddress - Base Address of the OutBuffer
  @param Opcode - Opcode of the function.

  @return BOOLEAN
  @retval  TRUE - Bit is set - Host has acknowledged.
  @retval  FALSE - Bit not set - Host did not acknowledge.
*/
BOOLEAN
CheckHostAck (
    IN UINTN BaseAddress, 
    IN UINT8 Opcode
)
{
    OUT_BUF_HEADER  *OutBufHeader;
    BOOLEAN         HostAck = FALSE;
    
    OutBufHeader = (OUT_BUF_HEADER  *)BaseAddress;
    
    switch(Opcode) {
        case IN_PCIVIEW_OPCODE:
            if(OutBufHeader->HostState & PCI_DATA_READ) {
                //If BIT1 is set, then Host has read the PCI data
                HostAck = TRUE;
            }
            break;
            
        case IN_NVRAMVIEW_OPCODE:
            if(OutBufHeader->HostState & NVRAM_DATA_READ) {
                //If BIT2 is set, then Host has read the NVRAM data
                HostAck = TRUE;
            }
            break;
            
        default:
            break;
    }
    
    return HostAck;
}

/**
  This function checks whether the Table is already available in Buffer.

  For the Table Opcode provided as input, the function Checks the respective
  table data is available in Buffer. If available, return TRUE, else FALSE.

  @param BaseAddress - Base Address of the InBuffer
  @param Opcode - Opcode of the table.

  @return BOOLEAN
  @retval  TRUE - Table is available in Buffer.
  @retval  FALSE - Table is not available in Buffer.
*/
BOOLEAN
IsTablePresent (
    IN UINTN BaseAddress,
    IN UINT8 Opcode,
    OPTIONAL OUT UINT8 **Offset
)
{
    IN_BUF_HEADER   *InBufHeader;
    GEN_HEADER      *TableHeaderOffset;
    BOOLEAN         ValidOffset;
    
    InBufHeader = (IN_BUF_HEADER   *)BaseAddress;
    TableHeaderOffset = (GEN_HEADER *)((UINT8*)InBufHeader + InBufHeader->HeaderLength);
    
    if (Opcode == TableHeaderOffset->Opcode) {
        if(Offset)
            *Offset = (UINT8 *)TableHeaderOffset;
        return TRUE;
    }
    
    ValidOffset = TRUE;
    while((TableHeaderOffset->Opcode != ENDOF_TABLES_OPCODE) && (TableHeaderOffset->Length != 0)) {
        TableHeaderOffset = (GEN_HEADER *)((UINT8*)TableHeaderOffset + TableHeaderOffset->Length);
        
        if((UINT8*)TableHeaderOffset > ((UINT8*)InBufHeader + InBufHeader->MaxSize)) {
            //If Offset is more than the MaxSize, it means end of Memory allocated
            ValidOffset = FALSE;
            break;
        }

        if (Opcode == TableHeaderOffset->Opcode) {
            if(Offset)
                *Offset = (UINT8 *)TableHeaderOffset;
            return TRUE;
        }
    }
    
    if(ValidOffset) {
        if(Offset)
            *Offset = (UINT8 *)TableHeaderOffset;
    } else {
        if(Offset)
            *Offset = (UINT8 *)NULL;
    }
    return FALSE;
}

BOOLEAN
outTablePresent (
    IN UINTN BaseAddress,
    IN UINT8 Opcode,
    OPTIONAL OUT UINT8 **Offset
)
{
    OUT_BUF_HEADER   *OutBufHeader;
    GEN_HEADER      *TableHeaderOffset;
    
    OutBufHeader = (OUT_BUF_HEADER   *)BaseAddress;
    TableHeaderOffset = (GEN_HEADER *)((UINT8*)OutBufHeader + OutBufHeader->HeaderLength);
    
    if (Opcode == TableHeaderOffset->Opcode) 
    {
        if(Offset)
            *Offset = (UINT8 *)TableHeaderOffset;
        return TRUE;
    }
    
    return FALSE;
}

/**
  This function gets the offset in the Buffer where the Table should be added

  For the Table Opcode provided as input, the function Checks whether the 
  respective table data is already available in Buffer. If available, then 
  return the offset of the Table. Else return the offset of the EndOfTable
  Structure or the Offset at the end of the structure.
  If the Offset is more than the allocated Buffer size, then return NULL.

  @param BaseAddress - Base Address of the OutBuffer
  @param Opcode - Opcode of the table.

  @return Address pointer
  @retval  VOID * - Offset where the Table can be added in Buffer.
  @retval  NULL - If the Offset is more than allocated size of Buffer.
*/
VOID *
GetOpcodeAddress (
    IN UINTN BaseAddress, 
    IN UINT8 Opcode
)
{
    IN_BUF_HEADER   *InBufHeader;
    GEN_HEADER      *TableHeaderOffset;
    
    InBufHeader = (IN_BUF_HEADER   *)BaseAddress;
    TableHeaderOffset = (GEN_HEADER *)((UINT8*)InBufHeader + InBufHeader->HeaderLength);
    
    if (Opcode == TableHeaderOffset->Opcode) {
        return (VOID *)TableHeaderOffset;
    }
    
    while((TableHeaderOffset->Opcode != ENDOF_TABLES_OPCODE) && (TableHeaderOffset->Length != 0)) {
        TableHeaderOffset = (GEN_HEADER *)((UINT8*)TableHeaderOffset + TableHeaderOffset->Length);
        
        if((UINT8*)TableHeaderOffset > ((UINT8*)InBufHeader + InBufHeader->MaxSize)) {
            //If Offset is more than the MaxSize, it means end of Memory allocated
            return (VOID *)NULL;
        }

        if (Opcode == TableHeaderOffset->Opcode) {
            return (VOID *)TableHeaderOffset;
        }
    }
    
    return (VOID *)TableHeaderOffset;
}

/**
  This function clears all the Tables in Buffer and initialized Header size

  For the Buffer address provided as input, this function clears all the
  tables in the Buffer and initializes the DataSize field in the Master 
  header of the Buffer.

  @param BaseAddress - Base Address of the OutBuffer

  @return None
*/
VOID
ClearStructure(
    IN UINTN BaseAddress
)
{
    IN_BUF_HEADER   *InBufHeader;
    
    InBufHeader = (IN_BUF_HEADER *)BaseAddress;
    
    SetMem((VOID *)((UINT8*)InBufHeader + InBufHeader->HeaderLength), (InBufHeader->DataSize - InBufHeader->HeaderLength), 0);
    InBufHeader->DataSize = sizeof(IN_BUF_HEADER);
}

/**
  This function adds the EndOfTables structure in the Buffer.

  In the Buffer provided as input, this function checks whether the 
  EndOfTables Structure is already available or not. If available, it will
  return. Else, will add the EndOfTables Buffer at the end of Structure.

  @param BaseAddress - Base Address of the OutBuffer

  @return None
*/
VOID
FinalizeStructure (
    IN UINTN BaseAddress
)
{
    IN_BUF_HEADER   *InBufHeader;
    GEN_HEADER      *EndTblData = (GEN_HEADER*)NULL;
    BOOLEAN         TableFound;

    InBufHeader = (IN_BUF_HEADER *)BaseAddress;
    
    TableFound = IsTablePresent(BaseAddress, ENDOF_TABLES_OPCODE, (UINT8 **)NULL);
    
    if(!TableFound) {
        EndTblData = (GEN_HEADER*)((UINT8*)InBufHeader + InBufHeader->DataSize);
        EndTblData->Opcode = ENDOF_TABLES_OPCODE;
        EndTblData->Length = sizeof(GEN_HEADER);
        EndTblData->Checksum = 0;
        EndTblData->Checksum = CalculateCrc32(EndTblData, EndTblData->Length);
        InBufHeader->DataSize += EndTblData->Length;
        InBufHeader->CheckSum = 0;
        InBufHeader->CheckSum = CalculateCrc32(InBufHeader, sizeof(IN_BUF_HEADER));
    }
}

/**
  Patches Interrupt handlers for INT3 and INT1

  @param  None

  @return None
**/
VOID
PatchDbgIntrHandler()
{
    UINTN                      Interrupt3Handler;
    UINTN                      Interrupt1Handler;
    IA32_DESCRIPTOR            IdtDescriptor;
    UINT16                     CodeSegment;
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;
    UINTN                      IdtInt3;
    UINTN                      IdtInt1;

    AsmReadIdtr (&IdtDescriptor);
    //
    // Use current CS as the segment selector of interrupt gate in IDT
    //
    CodeSegment = AsmReadCs ();

    IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;
    //Get the current Interrupt handler addresses from Idtr
    IdtInt3 = IdtEntry[3].Bits.OffsetLow + (IdtEntry[3].Bits.OffsetHigh << 16);
    IdtInt1 = IdtEntry[1].Bits.OffsetLow + (IdtEntry[1].Bits.OffsetHigh << 16);
    
    Interrupt3Handler = (UINTN) &Interrupt3Handle;
    
    if(Interrupt3Handler != IdtInt3) {
        //If the handler addresses does not match, update our handler address in Idtr
        IdtEntry[3].Bits.OffsetLow  = (UINT16)(UINTN)Interrupt3Handler;
        IdtEntry[3].Bits.OffsetHigh = (UINT16)((UINTN)Interrupt3Handler >> 16);
#ifdef EFIx64
        IdtEntry[3].Bits.OffsetUpper = (UINT32)((UINTN)Interrupt3Handler >> 32);
#endif
        IdtEntry[3].Bits.Selector = CodeSegment;
        IdtEntry[3].Bits.GateType = IA32_IDT_GATE_TYPE_INTERRUPT_32;
    }
    
    Interrupt1Handler = (UINTN) &Interrupt1Handle;
    
    if(Interrupt1Handler != IdtInt1) {
        //If the handler addresses does not match, update our handler address in Idtr
        IdtEntry[1].Bits.OffsetLow  = (UINT16)(UINTN)Interrupt1Handler;
        IdtEntry[1].Bits.OffsetHigh = (UINT16)((UINTN)Interrupt1Handler >> 16);
#ifdef EFIx64
        IdtEntry[1].Bits.OffsetUpper = (UINT32)((UINTN)Interrupt1Handler >> 32);
#endif
        IdtEntry[1].Bits.Selector = CodeSegment;
        IdtEntry[1].Bits.GateType = IA32_IDT_GATE_TYPE_INTERRUPT_32;
    }
}

/**
  This function gets the ReturnAddress and updates in the InBuffer Header.

  The Identifier and the Return Address provided as input is updated in the 
  InBuffer Header and the Special breakpoint is initiated.

  @param ReturnAddress - Return Address of the INT3 interrupt handler

  @return None
*/
VOID
UpdateDbgbreakbuffer (
    IN UINTN ReturnAddress
)
{
    TH_PEI_DEBUGDATA    *ThPeiDebugDataBaseAddress;
    TH_DEBUGDATA        *ThSmmDxeDbgDataBaseAddr;
    IN_BUF_HEADER       *InHdr;
    OUT_BUF_HEADER      *OutHdr;
    UINTN               Mailbox;
    UINT8               MemoryInitialized;
    UINT8               OldIdentifier;
    
    Mailbox = GetTraceHubDbgDataBaseAddress();

    MemoryInitialized = (UINT8)IsMemoryInitialized(Mailbox);
    if(!MemoryInitialized) {
        ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
        InHdr = (IN_BUF_HEADER*)ThPeiDebugDataBaseAddress->InBuffer;
        OutHdr = (OUT_BUF_HEADER*)ThPeiDebugDataBaseAddress->OutBuffer;
    } else {
        ThSmmDxeDbgDataBaseAddr = (TH_DEBUGDATA *)Mailbox;
        InHdr = (IN_BUF_HEADER *)ThSmmDxeDbgDataBaseAddr->InBuffer;
        OutHdr = (OUT_BUF_HEADER*)ThSmmDxeDbgDataBaseAddr->OutBuffer;
    }
    OldIdentifier = InHdr->Identifier;
    InHdr->Identifier = 13;
    InHdr->ReturnAddress = (UINTN)ReturnAddress;
    InHdr->CheckSum = 0;
    InHdr->CheckSum = CalculateCrc32(InHdr, sizeof(IN_BUF_HEADER));
    
    SetSpecialBp((UINTN)(InHdr), (UINTN)OutHdr);
    
    InHdr->Identifier = OldIdentifier;
    InHdr->ReturnAddress = 0;
    InHdr->CheckSum = 0;
    InHdr->CheckSum = CalculateCrc32(InHdr, sizeof(IN_BUF_HEADER));
}

/**
  This function adds the PCIE table structure in the InBuffer.

  In the OutBuffer provided as input, This function checks the Host
  acknowledgment. If the Host has acknowledged, the table will not be added 
  in the InBuffer.
  In the InBuffer provided as input, this function checks whether the 
  PCIE Structure is already available or not. If available, it will update 
  the address in the existing structure. Else, will add the PCIE Table at 
  the end of the Table.

  @param InBaseAddress - Base Address of the InBuffer
  @param OutBaseAddress - Base Address of the OutBuffer

  @return None
*/
VOID
UpdatePcieDetails (
    IN UINTN InBaseAddress,
    IN UINTN OutBaseAddress,
    IN UINTN PciExBaseAddress
)
{
    BOOLEAN         TableFound;
    TH_PCIE_IN_DATA *PcieData;
    IN_BUF_HEADER   *InBufHeader;
    OUT_BUF_HEADER  *OutBufHeader;
    
    OutBufHeader = (OUT_BUF_HEADER  *)OutBaseAddress;
    
    if(OutBufHeader->HostState & PCI_DATA_READ) {
        //If Host has acknowledged, no need to add the table in InBuffer
        return;
    }
    
    //If Table already present, update the existing table. Else add new table
    TableFound = IsTablePresent(InBaseAddress, IN_PCIVIEW_OPCODE, (UINT8 **)&PcieData);
    
    //PcieData = (TH_PCIE_IN_DATA *)GetOpcodeAddress(InBaseAddress, IN_PCIVIEW_OPCODE);

    InBufHeader = (IN_BUF_HEADER *)InBaseAddress;

    if(!TableFound && PcieData) {
        InBufHeader->DataSize -= (PcieData->Hdr).Length;
    }
    if(PcieData) {
        InBufHeader->DataVersion = InBufHeader->DataVersion + 1;
        
        (PcieData->Hdr).Opcode = IN_PCIVIEW_OPCODE;
        (PcieData->Hdr).Length = sizeof(TH_PCIE_IN_DATA);
        PcieData->PcieBaseAddr = PciExBaseAddress;
        (PcieData->Hdr).Checksum = 0;
        (PcieData->Hdr).Checksum = CalculateCrc32(PcieData, sizeof(TH_PCIE_IN_DATA));
    }
    
    if(!TableFound && PcieData) {
        InBufHeader->DataSize += (PcieData->Hdr).Length;
    }
    InBufHeader->CheckSum = 0;
    InBufHeader->CheckSum = CalculateCrc32(InBufHeader, sizeof(IN_BUF_HEADER));
}

/**
  This function adds the NVRAM table structure in the InBuffer.

  In the OutBuffer provided as input, This function checks the Host
  acknowledgment. If the Host has acknowledged, the table will not be added 
  in the InBuffer.
  In the InBuffer provided as input, this function checks whether the 
  NVRAM Structure is already available or not. If available, it will update 
  the address in the existing structure. Else, will add the NVRAM Table at 
  the end of the Table.

  @param InBaseAddress - Base Address of the InBuffer
  @param OutBaseAddress - Base Address of the OutBuffer

  @return None
*/
VOID
UpdateNvramDetails (
    IN UINTN InBaseAddress,
    IN UINTN OutBaseAddress
)
{
    BOOLEAN             TableFound;
    TH_NVRAM_IN_DATA    *NvramData;
    IN_BUF_HEADER       *InBufHeader;
    OUT_BUF_HEADER  *OutBufHeader;
    
    OutBufHeader = (OUT_BUF_HEADER  *)OutBaseAddress;
    
    if(OutBufHeader->HostState & NVRAM_DATA_READ) {
        //If Host has acknowledged, no need to add the table in InBuffer
        return;
    }
   
    //If Table already present, update the existing table. Else add new table
    TableFound = IsTablePresent(InBaseAddress, IN_NVRAMVIEW_OPCODE, (UINT8 **)&NvramData); 
    
    //NvramData = (TH_NVRAM_IN_DATA *)GetOpcodeAddress(InBaseAddress, IN_NVRAMVIEW_OPCODE);

    InBufHeader = (IN_BUF_HEADER *)InBaseAddress;
    if(!TableFound && NvramData) {
        InBufHeader->DataSize -= (NvramData->Hdr).Length;
    }
    
    if(NvramData) {
        InBufHeader->DataVersion = InBufHeader->DataVersion + 1;

        (NvramData->Hdr).Opcode = IN_NVRAMVIEW_OPCODE;
        (NvramData->Hdr).Length = sizeof(TH_NVRAM_IN_DATA);
        (NvramData->Hdr).Checksum = 0;
        NvramData->BaseAddress = NVRAM_ADDRESS;
        NvramData->Size = NVRAM_HEADER_SIZE;
        (NvramData->Hdr).Checksum = CalculateCrc32(NvramData, sizeof(TH_NVRAM_IN_DATA));
    }
    
    if(!TableFound && NvramData) {
        InBufHeader->DataSize += (NvramData->Hdr).Length;
    }
    InBufHeader->CheckSum = 0;
    InBufHeader->CheckSum = CalculateCrc32(InBufHeader, sizeof(IN_BUF_HEADER));
}

/**
   Function to get the DebugData pointer from IDT entry 33.

  @param None

  @return UINTN
*/
UINTN
GetThDbgDataPointerFromIdtEntry (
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
   Function to set the DebugData pointer in IDT entry 33.

  @param Mailbox

  @return UINTN
*/
VOID
SetThDbgDataPointerInIdtEntry (
    IN VOID                    *Mailbox
)
{
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;
    IA32_DESCRIPTOR            IdtDescriptor;
    
    AsmReadIdtr (&IdtDescriptor);
    IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;
    
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetLow  = (UINT16)(UINTN)Mailbox;
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetHigh = (UINT16)((UINTN)Mailbox >> 16);
}

UINTN CheckHostConnection()
{
    UINTN               Mailbox;
    TH_PEI_DEBUGDATA    *ThPeiDebugDataBaseAddress;
    TH_DEBUGDATA        *ThSmmDxeDbgDataBaseAddr;
    OUT_BUF_HEADER      *OutHdr;
    
    Mailbox = GetThDbgDataPointerFromIdtEntry();

    if(!IsMemoryInitialized(Mailbox)) {
        ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
        
        if(!ThPeiDebugDataBaseAddress)
            return 0;
        
        //  $AMI - 0x494D4124, $THD - 0x44485424
        if(CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature1), "$AMI", 4) 
                || CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature2), "$THD", 4)) {
            return 0;
        }
        
        OutHdr = (OUT_BUF_HEADER *)ThPeiDebugDataBaseAddress->OutBuffer;
    } else {
        ThSmmDxeDbgDataBaseAddr = (TH_DEBUGDATA *)Mailbox;
        
        //  $AMI - 0x494D4124, $THD - 0x44485424
        if(!ThSmmDxeDbgDataBaseAddr || CompareMem((VOID *)&(ThSmmDxeDbgDataBaseAddr->Signature1), "$AMI", 4) 
                || CompareMem((VOID *)&(ThSmmDxeDbgDataBaseAddr->Signature2), "$THD", 4)) {
            return 0;
        }
        
        OutHdr = (OUT_BUF_HEADER *)ThSmmDxeDbgDataBaseAddr->OutBuffer;
    }
    
    if(OutHdr->HostState & HOST_CONNECTED)
        return 1;
    
    return 0;
}

VOID* GetNextTable(VOID *Buffer) 
{
    GEN_HEADER *TableHeader;
    
    TableHeader = (GEN_HEADER *)Buffer;
    
    return (VOID *)((UINT8*)TableHeader + TableHeader->Length);
}

UINTN IsLastDataTable(VOID *Buffer) 
{
    GEN_HEADER *TableHeader;
    
    TableHeader = (GEN_HEADER *)GetNextTable(Buffer);
    
    if(ENDOF_TABLES_OPCODE == TableHeader->Opcode)
        return 1;
    
    return 0;
}

UINTN MoveTableToLast(VOID **Buffer, UINTN DataSize)
{
    GEN_HEADER  *TableHeader;
    VOID        *TableData;
    UINTN       RemainingTableDataSize;
    UINTN       TableLength;
    
    TableHeader = (GEN_HEADER *)*Buffer;
    TableLength = TableHeader->Length;
    TableData = AllocateZeroPool(TableLength);
    
    if(TableData) {
        CopyMem(TableData, *Buffer, TableLength);
        RemainingTableDataSize = DataSize - TableHeader->Length - sizeof(GEN_HEADER);
    
        CopyMem(*Buffer, GetNextTable(*Buffer), RemainingTableDataSize);
        CopyMem((UINT8*)*Buffer + RemainingTableDataSize, TableData, TableLength);
        
        FreePool(TableData);
        
        return 1;
    }
    
    return 0;
}

VOID ClearLdvList(IN_BUF_HEADER *InBufHeader, UINT8 OpCode)
{
    GEN_HEADER  *TableHeader;
    UINTN       LdvTableLength;
    UINTN       RetStatus;
    UINTN       DataSizeToClear;
    BOOLEAN     TableFound;
    
    //If Table already present, update the existing table. Else add new table
    TableFound = IsTablePresent((UINTN)InBufHeader, OpCode, (UINT8 **)&TableHeader);
    if(!TableFound)
        return;
    
    //TableHeader = (GEN_HEADER *)GetOpcodeAddress((UINTN)InBufHeader, IN_LOADEDMOD_OPCODE);
    LdvTableLength = TableHeader->Length;
    
    if(!IsLastDataTable((VOID *)TableHeader)) {
        RetStatus = MoveTableToLast(&TableHeader, (InBufHeader->DataSize - ((UINT8*)TableHeader - (UINT8*)InBufHeader)));
        if(!RetStatus) {
            return;
        }
        TableHeader = (GEN_HEADER *)GetOpcodeAddress((UINTN)InBufHeader, OpCode);
    }
    
    DataSizeToClear = LdvTableLength + sizeof(GEN_HEADER);
    InBufHeader->DataSize -= (UINT32)DataSizeToClear;
    SetMem(TableHeader, DataSizeToClear, 0);
    
    return;
}

UINTN IsMemoryInitialized(UINTN Mailbox)
{
#ifndef EFIx64
    TH_PEI_DEBUGDATA    *ThPeiDebugDataBaseAddress;
    TH_DBG_CONTEXT_BUF  *pDbgContextBuf;
    DbgContextData_T    *pDbgContext;
    
    ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
    if(!ThPeiDebugDataBaseAddress)
        return 0;
    
    pDbgContextBuf = (TH_DBG_CONTEXT_BUF  *)ThPeiDebugDataBaseAddress->DbgContext;
    pDbgContext = &(pDbgContextBuf->ThDbgContext);
    
    return pDbgContext->IsMemoryInitialized;
#else
    return 1;
#endif
}

#ifndef EFIx64
/**
  Callback function for End Of Pei.

  Gets the DebugData from IDT and updates the Identifier as EndOfPei.
  Issues special breakpoint for EndOfPeiPhase

  @param PeiServices
  @param NotifyDescriptor
  @param Ppi

  @return EFI_STATUS
*/
EFI_STATUS
EFIAPI
ThEndOfPEINotifyCallback (
    IN EFI_PEI_SERVICES           **PeiServices,
    IN EFI_PEI_NOTIFY_DESCRIPTOR  *NotifyDescriptor,
    IN VOID                       *Ppi
){
    UINTN               Mailbox;
    TH_DEBUGDATA        *ThPeiDebugDataBaseAddress;
    
    Mailbox = GetTraceHubDbgDataBaseAddress();
    
    ThPeiDebugDataBaseAddress = (TH_DEBUGDATA *)Mailbox;
    
    if(!ThPeiDebugDataBaseAddress)
        return EFI_ABORTED;
    
    //  $AMI - 0x494D4124, $THD - 0x44485424
    if(CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature1), "$AMI", 4) 
            || CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature2), "$THD", 4)) {
        return EFI_ABORTED;
    }
    
    SendPhaseNotify(ID_ENDOFPEI);
    
    return EFI_SUCCESS;
}

/**
  Notification function called after memory is discovered.

  Registers notification PPI for EndOfPei.

  @param PeiServices

  @return EFI_STATUS
*/
EFI_STATUS
EFIAPI
MemoryDiscoveredNotify (
    IN EFI_PEI_SERVICES **PeiServices)
{
    EFI_STATUS  Status;
    Status = (**PeiServices).NotifyPpi (PeiServices, &mThEndOfPeiNotifyList);
    return Status;
}
#endif

/**
  Function invoked by PeCoffExtraAction library to update IDT index 33.

  Function invoked by PeCoffExtraAction library to update IDT index 33.

  @param None

  @return None
*/
VOID UpdateLoadedImageInfo(UINTN EntryPoint,
        UINTN EfiImageBase,
        UINTN EfiSize,
        UINT8 *PdbPointer,
        UINTN Mailbox,
        UINT8 MemoryInitialized)
{
//    UINTN               Mailbox;
    TH_PEI_DEBUGDATA    *ThPeiDebugDataBaseAddress;
    TH_DEBUGDATA        *ThSmmDxeDbgDataBaseAddr;
    IN_BUF_HEADER       *InBufHeader;
    OUT_BUF_HEADER      *OutBufHeader;
    UINT8               *TableOffset;
    TH_LDV_IN_DATA_PREMEM      *LdvDataList;
    TH_LDV_IN_DATA_POSTMEM      *LdvDataListPostMem;
//    LDV_DATA            LdvDataEntry;
    UINT32              SizeOfLdvData;
    UINTN               PdbPointerLen;
    BOOLEAN             TableFound;
    UINTN               Ret;
    UINTN               EnableHaltOnDriver;
    LDV_DATA            *LdvDataListEntry;
    LDV_DATA_PREMEM     *LdvDataListEntryPre;
    UINT8               OldIdentifier;
    UINT8               Opcode;
    //DbgContextData_T    *pDbgContext;
    
    if(MemoryInitialized) {
        ThSmmDxeDbgDataBaseAddr = (TH_DEBUGDATA *)Mailbox;
        
        if(!ThSmmDxeDbgDataBaseAddr)
            return;

        //  $AMI - 0x494D4124, $THD - 0x44485424
        if(CompareMem((VOID *)&(ThSmmDxeDbgDataBaseAddr->Signature1), "$AMI", 4) 
                || CompareMem((VOID *)&(ThSmmDxeDbgDataBaseAddr->Signature2), "$THD", 4)) {
            //If signature mismatch, return
            return;
        }

        InBufHeader = (IN_BUF_HEADER*)ThSmmDxeDbgDataBaseAddr->InBuffer;
        OutBufHeader = (OUT_BUF_HEADER*)ThSmmDxeDbgDataBaseAddr->OutBuffer;
        Opcode = IN_LOADEDMOD_OPCODE_POST;

    } else {
        ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;

        if(!ThPeiDebugDataBaseAddress)
            return;
        
        //  $AMI - 0x494D4124, $THD - 0x44485424
        if(CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature1), "$AMI", 4) 
                || CompareMem((VOID *)&(ThPeiDebugDataBaseAddress->Signature2), "$THD", 4)) {
            //If signature mismatch, return
            return;
        }
        
        InBufHeader = (IN_BUF_HEADER*)ThPeiDebugDataBaseAddress->InBuffer;
        OutBufHeader = (OUT_BUF_HEADER*)ThPeiDebugDataBaseAddress->OutBuffer;
        Opcode = IN_LOADEDMOD_OPCODE_PRE;
    }
    
    if(OutBufHeader->HostState & CLEAR_LDV_LIST) {
        ClearLdvList(InBufHeader, Opcode);
        if (Opcode != IN_LOADEDMOD_OPCODE_PRE)
        {
            TableFound = IsTablePresent((UINTN)InBufHeader, IN_LOADEDMOD_OPCODE_PRE, &TableOffset);
            if (TableFound)
            {
                LdvDataList = (TH_LDV_IN_DATA_PREMEM *)TableOffset;
                if (LdvDataList->Count)
                    ClearLdvList(InBufHeader, IN_LOADEDMOD_OPCODE_PRE);
            }
        }
        FinalizeStructure((UINTN)InBufHeader);
        OutBufHeader->HostState = OutBufHeader->HostState & CLEAR_LDV_LIST_BIT;
    }

    EnableHaltOnDriver = OutBufHeader->HostState & ENABLE_HALT_MOD;
    OldIdentifier = InBufHeader->Identifier;
    
    if(!MemoryInitialized) {
        TableFound = IsTablePresent((UINTN)InBufHeader, Opcode, &TableOffset);
       
        SizeOfLdvData = (UINT32)sizeof(LDV_DATA_PREMEM);
        
        if (!TableFound)
        {
            if( (InBufHeader->MaxSize - InBufHeader->DataSize) < (sizeof(LDV_DATA_PREMEM) + sizeof(GEN_HEADER) + sizeof(UINT16)) )
            {
                //Not enough memory in InBuffer to store the data
                return;
            }
        }
        else
        {
            if( (InBufHeader->MaxSize - InBufHeader->DataSize) < (sizeof(LDV_DATA_PREMEM)) )
            {
                //Not enough memory in InBuffer to store the data
                return;
            }
        }
        
        LdvDataList = (TH_LDV_IN_DATA_PREMEM *)TableOffset; //GetOpcodeAddress((UINTN)InBufHeader, IN_LOADEDMOD_OPCODE);
        if(TableFound) {
            if(!IsLastDataTable((VOID *)LdvDataList)) {
                Ret = MoveTableToLast(&LdvDataList, (InBufHeader->DataSize - ((UINT8*)LdvDataList - (UINT8*)InBufHeader)));
                if(!Ret) {
                    return;
                }
                LdvDataList = (TH_LDV_IN_DATA_PREMEM *)GetOpcodeAddress((UINTN)InBufHeader, Opcode);
            }
            InBufHeader->DataSize -= (LdvDataList->Hdr.Length + sizeof(GEN_HEADER));
        }
        else {
            InBufHeader->DataSize -= LdvDataList->Hdr.Length;
        }
        
        if(!TableFound) {
            LdvDataList->Hdr.Opcode = Opcode;
            LdvDataList->Hdr.Length = sizeof(GEN_HEADER) + sizeof(UINT16);
            LdvDataList->Count = 1;
        } else {
            LdvDataList->Count++;
        }
        
        LdvDataListEntryPre = (LDV_DATA_PREMEM *)((UINT8*)LdvDataList + LdvDataList->Hdr.Length);
        
        //SetMem((VOID *)&(LdvDataList->LdvData[LdvDataList->Count-1].Entrypoint) , (UINTN)SizeOfLdvData, 0);
        LdvDataListEntryPre->ImageBase = EfiImageBase;
        LdvDataListEntryPre->SizeofImage = EfiSize;
        
        LdvDataList->Hdr.Length = LdvDataList->Hdr.Length + SizeOfLdvData;
        InBufHeader->DataSize += LdvDataList->Hdr.Length;
        LdvDataList->Hdr.Checksum = 0;
        LdvDataList->Hdr.Checksum = CalculateCrc32(LdvDataList, LdvDataList->Hdr.Length);
        InBufHeader->DataVersion = InBufHeader->DataVersion + 1;
        InBufHeader->CheckSum = 0;
        InBufHeader->CheckSum = CalculateCrc32(InBufHeader, sizeof(IN_BUF_HEADER));
        
        FinalizeStructure((UINTN)InBufHeader);
        
        if((LDV_MODULE_COUNT == LdvDataList->Count) || (EnableHaltOnDriver)) {
            InBufHeader->Identifier = ID_LOADDRV;
            InBufHeader->CheckSum = 0;
            InBufHeader->CheckSum = CalculateCrc32(InBufHeader, sizeof(IN_BUF_HEADER));
            SetSpecialBp((UINTN)InBufHeader, (UINTN)OutBufHeader);
            InBufHeader->Identifier = OldIdentifier;
            ClearLdvList(InBufHeader, Opcode);
            FinalizeStructure((UINTN)InBufHeader);
            OutBufHeader->HostState = OutBufHeader->HostState & CLEAR_LDV_LIST_BIT;
        }
    } else {
        TableFound = IsTablePresent((UINTN)InBufHeader, Opcode, &TableOffset);
       
        if(PdbPointer) {
            PdbPointerLen = AsciiStrLen(PdbPointer);
            SizeOfLdvData = (UINT32)((sizeof(LDV_DATA) - sizeof(UINT8)) + PdbPointerLen);
        } else {
            PdbPointerLen = 0;
            SizeOfLdvData = (UINT32)sizeof(LDV_DATA);
        }
        

        if( (InBufHeader->MaxSize - InBufHeader->DataSize) < SizeOfLdvData)
        {
            //Not enough memory in InBuffer to store the data
            return;
        }
        
        LdvDataListPostMem = (TH_LDV_IN_DATA_POSTMEM *)TableOffset; //GetOpcodeAddress((UINTN)InBufHeader, IN_LOADEDMOD_OPCODE);
        if(TableFound) {
            if(!IsLastDataTable((VOID *)LdvDataListPostMem)) {
                Ret = MoveTableToLast(&LdvDataListPostMem, (InBufHeader->DataSize - ((UINT8*)LdvDataListPostMem - (UINT8*)InBufHeader)));
                if(!Ret) {
                    return;
                }
                LdvDataListPostMem = (TH_LDV_IN_DATA_POSTMEM *)GetOpcodeAddress((UINTN)InBufHeader, Opcode);
            }
            InBufHeader->DataSize -= (LdvDataListPostMem->Hdr.Length + sizeof(GEN_HEADER));
        }
        else {
            InBufHeader->DataSize -= LdvDataListPostMem->Hdr.Length;
        }
        
        if(!TableFound) {
            LdvDataListPostMem->Hdr.Opcode = Opcode;
            LdvDataListPostMem->Hdr.Length = sizeof(GEN_HEADER) + sizeof(UINT16);
            LdvDataListPostMem->Count = 1;
        } else {
            LdvDataListPostMem->Count++;
        }
        
        LdvDataListEntry = (LDV_DATA *)((UINT8*)LdvDataListPostMem + LdvDataListPostMem->Hdr.Length);
        
        //SetMem((VOID *)&(LdvDataListPostMem->LdvData[LdvDataListPostMem->Count-1].Entrypoint) , (UINTN)SizeOfLdvData, 0);
        LdvDataListEntry->Entrypoint = EntryPoint;
        LdvDataListEntry->ImageBase = EfiImageBase;
        LdvDataListEntry->SizeofImage = EfiSize;
        if(PdbPointer) {
            LdvDataListEntry->PdbLength = (UINT32)PdbPointerLen;
            CopyMem((VOID *)&(LdvDataListEntry->PdbPath), (VOID *)PdbPointer, PdbPointerLen);
        } else {
            LdvDataListEntry->PdbLength = 0;
            LdvDataListEntry->PdbPath[0] = 0;
        }
        
        LdvDataListPostMem->Hdr.Length = LdvDataListPostMem->Hdr.Length + SizeOfLdvData;
        InBufHeader->DataSize += LdvDataListPostMem->Hdr.Length;
		LdvDataListPostMem->Hdr.Checksum = 0;
        LdvDataListPostMem->Hdr.Checksum = CalculateCrc32(LdvDataListPostMem, LdvDataListPostMem->Hdr.Length);
        InBufHeader->DataVersion = InBufHeader->DataVersion + 1;
		InBufHeader->CheckSum = 0;
        InBufHeader->CheckSum = CalculateCrc32(InBufHeader, sizeof(IN_BUF_HEADER));
        
        FinalizeStructure((UINTN)InBufHeader);
        
        if((LDV_MODULE_COUNT == LdvDataListPostMem->Count) || (EnableHaltOnDriver)) {
            InBufHeader->Identifier = ID_LOADDRV;
            InBufHeader->CheckSum = 0;
            InBufHeader->CheckSum = CalculateCrc32(InBufHeader, sizeof(IN_BUF_HEADER));
            SetSpecialBp((UINTN)InBufHeader, (UINTN)OutBufHeader);
            InBufHeader->Identifier = OldIdentifier;
            ClearLdvList(InBufHeader, Opcode);
            FinalizeStructure((UINTN)InBufHeader);
            OutBufHeader->HostState = OutBufHeader->HostState & CLEAR_LDV_LIST_BIT;
        }
    }
}

/**
  Updates the Return Address in InBuffer and Set the special Break point

  @param  Inbuffer               Inbuffer which will be updated by target.
  @param  Outbuffer              Outbuffer which will be updated by Host.

  @return None

**/
VOID
SpecialBpWithRetAddress (
    IN UINTN Inbuffer,
    IN UINTN Outbuffer
)
{
    IN_BUF_HEADER       *InBufHeader;
    PHYSICAL_ADDRESS    CallerAddress;
    
    //Get the return address from compiler Intrinsic function
    //TBD : Not supported for GCC compiler. Need to support.
    CallerAddress = (EFI_PHYSICAL_ADDRESS) (UINTN) _ReturnAddress();
    
    //Update the Return address in InBuffer header
    InBufHeader = (IN_BUF_HEADER *)Inbuffer;
    InBufHeader->ReturnAddress = (UINTN)CallerAddress;
    InBufHeader->CheckSum = 0;
    InBufHeader->CheckSum = CalculateCrc32(InBufHeader, sizeof(IN_BUF_HEADER));
    
    SetSpecialBp(Inbuffer, Outbuffer);
}

/**
  Set the special Break point

  @param  Inbuffer               Inbuffer which will be updated by target.
  @param  Outbuffer              Outbuffer which will be updated by Host.

  @return None

**/
VOID
SetSpecialBp (
    IN UINTN Inbuffer,
    IN UINTN Outbuffer
)
{
#ifndef EFIx64    
    __asm
    {
        cli
        push eax
        push ebx
        push ecx
        push edx
        xor eax,eax
        xor ebx,ebx
        xor ecx,ecx
        xor edx,edx
        mov eax, 0x494D4124    // //"$AMI"
        mov edx, 0x44485424    // //"$THD"
        mov ebx, Inbuffer      //Inbuffer address
        mov ecx, Outbuffer     //Outbuffer  address
        _emit 0xf1
        pop edx
        pop ecx
        pop ebx
        pop eax
    }
#else
    SpecialBpX64(Inbuffer, Outbuffer);
#endif 
}

VOID UpdatePcieData()
{
    UINTN               Mailbox;
    TH_PEI_DEBUGDATA    *ThPeiDebugDataBaseAddress;
    TH_DEBUGDATA        *ThSmmDxeDbgDataBaseAddr;
    TH_DBG_CONTEXT_BUF  *DbgContext;
    UINT8               MemoryInitialized;
    IN_BUF_HEADER       *InBufHeader;
    OUT_BUF_HEADER      *OutBufHeader;
    
    Mailbox = GetTraceHubDbgDataBaseAddress();

    MemoryInitialized = (UINT8)IsMemoryInitialized(Mailbox);
    if(!MemoryInitialized) {
        ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
        InBufHeader = (IN_BUF_HEADER *)ThPeiDebugDataBaseAddress->InBuffer;
        OutBufHeader = (OUT_BUF_HEADER *)ThPeiDebugDataBaseAddress->OutBuffer;
        DbgContext = (TH_DBG_CONTEXT_BUF *)ThPeiDebugDataBaseAddress->DbgContext;
    } else {
        ThSmmDxeDbgDataBaseAddr = (TH_DEBUGDATA *)Mailbox;
        InBufHeader = (IN_BUF_HEADER *)ThSmmDxeDbgDataBaseAddr->InBuffer;
        OutBufHeader = (OUT_BUF_HEADER *)ThSmmDxeDbgDataBaseAddr->OutBuffer;
        DbgContext = (TH_DBG_CONTEXT_BUF *)ThSmmDxeDbgDataBaseAddr->DbgContext;
    }
    
    UpdatePcieDetails ((UINTN)InBufHeader, (UINTN)OutBufHeader, DbgContext->ThDbgContext.m_PciExBaseAddress);
    FinalizeStructure((UINTN)InBufHeader);
    return;
}

VOID UpdateNvramData()
{
    UINTN               Mailbox;
    TH_PEI_DEBUGDATA    *ThPeiDebugDataBaseAddress;
    TH_DEBUGDATA        *ThSmmDxeDbgDataBaseAddr;
    UINT8               MemoryInitialized;
    IN_BUF_HEADER       *InBufHeader;
    OUT_BUF_HEADER      *OutBufHeader;
    
    Mailbox = GetTraceHubDbgDataBaseAddress();

    MemoryInitialized = (UINT8)IsMemoryInitialized(Mailbox);
    if(!MemoryInitialized) {
        ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
        InBufHeader = (IN_BUF_HEADER *)ThPeiDebugDataBaseAddress->InBuffer;
        OutBufHeader = (OUT_BUF_HEADER *)ThPeiDebugDataBaseAddress->OutBuffer;
    } else {
        ThSmmDxeDbgDataBaseAddr = (TH_DEBUGDATA *)Mailbox;
        InBufHeader = (IN_BUF_HEADER *)ThSmmDxeDbgDataBaseAddr->InBuffer;
        OutBufHeader = (OUT_BUF_HEADER *)ThSmmDxeDbgDataBaseAddr->OutBuffer;
    }
    
    UpdateNvramDetails ((UINTN)InBufHeader, (UINTN)OutBufHeader);
    FinalizeStructure((UINTN)InBufHeader);
    
    return;
}

VOID InitializeThDbgData(UINTN InBufHeader, UINTN OutBufHeader)
{
    IN_BUF_HEADER       *InHdr;
    OUT_BUF_HEADER      *OutHdr;

    //Fill the InBuffer Header
    InHdr = (IN_BUF_HEADER *)InBufHeader;
    InHdr->IdentityString = 0x5F504E494448545F;   //_THDINP_
    InHdr->HeaderLength = sizeof(IN_BUF_HEADER);
    InHdr->Identifier = ID_PREMEMSEC;
    InHdr->CheckSum = 0;
    InHdr->Version = TRACEHUB_TARGET_VERSION;
    InHdr->DataVersion = 1;
    InHdr->DataSize = sizeof(IN_BUF_HEADER);
    InHdr->MaxSize = PREMEM_BUFFER_SIZE;
    InHdr->CheckSum = CalculateCrc32(InHdr, InHdr->DataSize);

    //Fill the OutBuffer Header
    OutHdr = (OUT_BUF_HEADER*)OutBufHeader;
    OutHdr->IdentityString = 0x5F54554F4448545F;   //_THDOUT_
    OutHdr->HeaderLength = sizeof(OUT_BUF_HEADER);
    OutHdr->DataVersion = 1;
    OutHdr->DataSize = sizeof(OUT_BUF_HEADER);
    OutHdr->MaxSize = PREMEM_BUFFER_SIZE;
    OutHdr->CheckSum = 0;
    OutHdr->CheckSum = CalculateCrc32(OutHdr, OutHdr->DataSize);
}

VOID SendPhaseNotify(UINT8 PhaseIdentifier)
{
    UINTN               Mailbox;
    TH_PEI_DEBUGDATA    *ThPeiDebugDataBaseAddress;
    TH_DEBUGDATA        *ThSmmDxeDbgDataBaseAddr;
    UINT8               MemoryInitialized;
    IN_BUF_HEADER       *InBufHeader;
    OUT_BUF_HEADER      *OutBufHeader;
    PHYSICAL_ADDRESS    CallerAddress;
    UINT8               SetSpBreakpoint;
    
    //Get the return address from compiler Intrinsic function
    CallerAddress = (EFI_PHYSICAL_ADDRESS) (UINTN) _ReturnAddress();
    
    Mailbox = GetTraceHubDbgDataBaseAddress();

    MemoryInitialized = (UINT8)IsMemoryInitialized(Mailbox);
    if(!MemoryInitialized) {
        ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
        InBufHeader = (IN_BUF_HEADER *)ThPeiDebugDataBaseAddress->InBuffer;
        OutBufHeader = (OUT_BUF_HEADER *)ThPeiDebugDataBaseAddress->OutBuffer;
    } else {
        ThSmmDxeDbgDataBaseAddr = (TH_DEBUGDATA *)Mailbox;
        InBufHeader = (IN_BUF_HEADER *)ThSmmDxeDbgDataBaseAddr->InBuffer;
        OutBufHeader = (OUT_BUF_HEADER *)ThSmmDxeDbgDataBaseAddr->OutBuffer;
    }
    
    SetSpBreakpoint = 1;
    switch(PhaseIdentifier)
    {
    case ID_PREMEMSEC:
        InitializeThDbgData((UINTN)InBufHeader, (UINTN)OutBufHeader);
        
        UpdateNvramDetails((UINTN)InBufHeader, (UINTN)OutBufHeader);
        FinalizeStructure((UINTN)InBufHeader);

        break;
        
    case ID_POSTMEMSEC:
        //Fill InBuffer Header
        InBufHeader->Identifier = ID_POSTMEMSEC;
        InBufHeader->MaxSize = POSTMEM_BUFFER_SIZE;
        InBufHeader->CheckSum = CalculateCrc32(InBufHeader, InBufHeader->DataSize);
        
        OutBufHeader->MaxSize = POSTMEM_BUFFER_SIZE;
        OutBufHeader->CheckSum = CalculateCrc32(OutBufHeader, OutBufHeader->DataSize);
        
        UpdateNvramDetails((UINTN)InBufHeader, (UINTN)OutBufHeader);
        FinalizeStructure((UINTN)InBufHeader);
        
        break;

    case ID_ENDOFPEI:
        InBufHeader->Identifier = ID_ENDOFPEI;
        break;

    case ID_INITDXE:
        InBufHeader->Identifier = ID_INITDXE;
        break;

    case ID_INITSMM:
        InBufHeader->Identifier = ID_INITSMM;
        break;

    case ID_ENTERSMM:
        InBufHeader->Identifier = ID_ENTERSMM;
        break;

    case ID_EXITSMM:
        InBufHeader->Identifier = ID_EXITSMM;
        break;

    case ID_EXITBS:
        InBufHeader->Identifier = ID_EXITBS;
        break;

    case ID_READYTOBOOT:
        InBufHeader->Identifier = ID_READYTOBOOT;
        break;

    default:
        SetSpBreakpoint = 0;
        break;
    }

    if(SetSpBreakpoint) {
        InBufHeader->ReturnAddress = (UINTN)CallerAddress;
        InBufHeader->CheckSum = 0;
        InBufHeader->CheckSum = CalculateCrc32((VOID *)InBufHeader, sizeof(IN_BUF_HEADER));
    
        SetSpecialBp((UINTN)InBufHeader, (UINTN)OutBufHeader);
        
        InBufHeader->ReturnAddress = 0;
        InBufHeader->CheckSum = CalculateCrc32((VOID *)InBufHeader, sizeof(IN_BUF_HEADER));
    }

    return;
}

/**
  Checks whether TraceHub data Hob is available in HobList

  @param None

  @return UINTN
*/
UINTN
CheckThDebugBkpHob (
    VOID
)
{
    EFI_PEI_HOB_POINTERS    Hob;
    
    Hob.Raw = GetHobList ();
    
    while ((Hob.Raw = GetNextHob (EFI_HOB_TYPE_MEMORY_ALLOCATION, Hob.Raw)) != NULL) {
        if (CompareGuid (&Hob.MemoryAllocationModule->MemoryAllocationHeader.Name, &gTraceHubDebugBkpDataGuid)) {
            //TraceHub PeiDebugData Hob Found
            return 1;
        }
        Hob.Raw = GET_NEXT_HOB (Hob);
    }
    
    return 0;
}

EFI_STATUS
PeiAMIBuildHobMemoryAllocation (
    IN EFI_PEI_SERVICES            **PeiServices,
    IN EFI_PHYSICAL_ADDRESS        BaseAddress,
    IN UINT64                      Length,
    IN EFI_GUID                    *Name,
    IN EFI_MEMORY_TYPE             MemoryType
)
{
    EFI_STATUS                 Status;
    EFI_HOB_MEMORY_ALLOCATION  *Hob;
    
    Status = (*PeiServices)->CreateHob (
                 PeiServices,
                 EFI_HOB_TYPE_MEMORY_ALLOCATION,
                 sizeof(EFI_HOB_MEMORY_ALLOCATION),
                 &Hob
                 );
    if (EFI_ERROR(Status)) {
        return Status;
    }
    
    if (Name != NULL) {
        Hob->AllocDescriptor.Name = *Name;
    } else {
        (*PeiServices)->SetMem(&(Hob->AllocDescriptor.Name), sizeof(EFI_GUID), 0);
    }
    
    Hob->AllocDescriptor.MemoryBaseAddress = BaseAddress;
    Hob->AllocDescriptor.MemoryLength      = Length;
    Hob->AllocDescriptor.MemoryType  = MemoryType;
    
    return EFI_SUCCESS;
}

EFI_STATUS
DebugSupportCreateBkpHob (
   IN EFI_PEI_SERVICES **PeiServices
)
{
    EFI_STATUS              Status;
    EFI_PHYSICAL_ADDRESS    TraceDebugDataBaseaddr = 0;
    TH_DEBUGDATA            *ThPeiDebugDataBaseAddress;
    TH_PEI_DEBUGDATA        *ThPeiDebugDataBaseAddressOld;
    VOID                    *Mailbox;
    EFI_PHYSICAL_ADDRESS    PeiDebugDataBaseAddressOld = 0;
    UINTN                   GlobalBufSize = 0;
    IA32_DESCRIPTOR            IdtDescriptor;
    IA32_IDT_GATE_DESCRIPTOR   *IdtEntry;
    
    if(CheckThDebugBkpHob()) {
        //If Hob is already created, then return.
        return EFI_ABORTED;
    }
    
    //Get the TracHub Debug data stored in Pei before Mem Init
    PeiDebugDataBaseAddressOld = (EFI_PHYSICAL_ADDRESS)GetTraceHubDbgDataBaseAddress();
    Mailbox = (VOID *)(UINTN)PeiDebugDataBaseAddressOld;
    //DEBUG((DEBUG_ERROR, "\nDebugger: DebugSupportCreateHob->Mailbox - %x\n", Mailbox));
    
    ThPeiDebugDataBaseAddressOld = (TH_PEI_DEBUGDATA *)Mailbox;
    
    GlobalBufSize = sizeof(TH_PEI_DEBUGDATA);
    
    DEBUG((DEBUG_ERROR, "\n Debugger: PeiDebugDataBaseAddressOld - %x\n", PeiDebugDataBaseAddressOld));
    
    //Allocate memory for size GlobalBufSize
    Status = (*PeiServices)->AllocatePages (
                              PeiServices,
                              EfiReservedMemoryType,
                              EFI_SIZE_TO_PAGES ((UINT32)GlobalBufSize + sizeof(VOID*)),
                              &TraceDebugDataBaseaddr);
    
    DEBUG((DEBUG_ERROR, "\n Debugger: TraceDebugDataBaseaddr - %x\n", TraceDebugDataBaseaddr));

    if(EFI_ERROR(Status)) {
        return EFI_ABORTED;
    }

    (*PeiServices)->SetMem((VOID *)(UINTN)TraceDebugDataBaseaddr, GlobalBufSize, 0);
    
    //Build Hob to store Allocated Memory address
    Status = PeiAMIBuildHobMemoryAllocation (
                 PeiServices,
                 TraceDebugDataBaseaddr,
                 EFI_SIZE_TO_PAGES ((UINT32)GlobalBufSize) * EFI_PAGE_SIZE,
                 &gTraceHubDebugBkpDataGuid,
                 EfiReservedMemoryType);
    
    /*BuildMemoryAllocationHob (
            PeiDebugDataBaseAddressOld,
            EFI_SIZE_TO_PAGES ((UINT32)GlobalBufSize) * EFI_PAGE_SIZE,
            EfiRuntimeServicesData
            );*/
    
    DEBUG((DEBUG_ERROR, "\n Debugger: After PeiBuildHobMemoryAllocation \n"));

    if(EFI_ERROR(Status)) {
        return EFI_ABORTED;
    }


    ThPeiDebugDataBaseAddress = (TH_DEBUGDATA *)(UINTN)TraceDebugDataBaseaddr;
//    SetThDbgDataPointerInIdtEntry((VOID *)ThPeiDebugDataBaseAddress);
    
    CopyMem((VOID *)ThPeiDebugDataBaseAddress, Mailbox, GlobalBufSize);
    
    AsmReadIdtr (&IdtDescriptor);
    IdtEntry = (IA32_IDT_GATE_DESCRIPTOR *) IdtDescriptor.Base;
    IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.Reserved_0  = 0;
    
    DEBUG((DEBUG_ERROR, "\nDebugger:  DebugSupportCreateHob->OffsetLow - %x, OffsetHigh - %x #\n",IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetLow, IdtEntry[TH_DEBUG_MAILBOX_VECTOR].Bits.OffsetHigh));
    
    ThPeiDebugDataBaseAddress->Signature1 = 0x494D4124;   //"$AMI"
    ThPeiDebugDataBaseAddress->Signature2 = 0x44485424;   //"$THD"

    return EFI_SUCCESS;
}

VOID SendLoadImageNotify(UINTN EntryPoint,
        UINTN EfiImageBase,
        UINTN EfiSize,
        UINT8 *PdbPointer)
{
    UINTN               Mailbox;
    TH_PEI_DEBUGDATA    *ThPeiDebugDataBaseAddress;
    TH_DEBUGDATA        *ThSmmDxeDbgDataBaseAddr;
    //OUT_BUF_HEADER      *OutHdr;
    DbgContextData_T    *DbgContext;
    UINT8               MemoryInitialized;
//    EFI_PEI_SERVICES        **PeiServices;
    TH_DBG_CONTEXT_BUF  *pDbgContextBuf;
//    IA32_DESCRIPTOR         IdtDescriptor;
    
    Mailbox = GetTraceHubDbgDataBaseAddress();

    MemoryInitialized = (UINT8)IsMemoryInitialized(Mailbox);
    if(!MemoryInitialized) {
        ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
        pDbgContextBuf = (TH_DBG_CONTEXT_BUF *)ThPeiDebugDataBaseAddress->DbgContext;
        DbgContext = &(pDbgContextBuf->ThDbgContext);
    } else {
        ThSmmDxeDbgDataBaseAddr = (TH_DEBUGDATA *)Mailbox;
        pDbgContextBuf = (TH_DBG_CONTEXT_BUF *)ThSmmDxeDbgDataBaseAddr->DbgContext;
        DbgContext = &(pDbgContextBuf->ThDbgContext);
    }
    /*if(!DbgContext->m_ServicesPointer)
    {
        
        AsmReadIdtr (&IdtDescriptor);
        PeiServices = (EFI_PEI_SERVICES **) (*(UINTN*)(IdtDescriptor.Base - sizeof (UINTN)));
        //PeiServices = (VOID*)UpdateServicesPointer((UINTN)&DbgContext);
        if (PeiServices)
        {
            if (!DbgContext->IsMemoryInitialized)
                DebugSupportCreateBkpHob(PeiServices);
            DbgContext->m_ServicesPointer = PeiServices;
        }
    }*/
    
    UpdateLoadedImageInfo(EntryPoint, EfiImageBase, EfiSize, PdbPointer, Mailbox, MemoryInitialized);
}

/**
  Function invoked by SendCheckPointNotify interface to update Checkpoint value in InBuffer.

  Add checkpoint value in InBuffer with opcode 06. It will append till 50 checkpoints. Once host read the 
  checkpoints, opcode 06 data will be cleared and start from the beginning.

  @param InBaseAddress - Base address of InBuffer
  @param OutBaseAddress - Base address of OutBuffer
  @param CheckPoint - CheckPoint value from core

  @return VOID
*/
VOID UpdateCheckPointInfo(UINTN InBaseAddress, UINTN OutBaseAddress,UINT8 CheckPoint)
{
    BOOLEAN             TableFound;
    TH_CHK_PNT_IN_DATA    *ChkPntData;
    IN_BUF_HEADER       *InBufHeader;
    OUT_BUF_HEADER  *OutBufHeader;
    UINT8 TmpCheckPnt[CHK_PNT_COUNT];
    
    OutBufHeader = (OUT_BUF_HEADER  *)OutBaseAddress;
    InBufHeader = (IN_BUF_HEADER  *)InBaseAddress;
    
    if(OutBufHeader->HostState & CHK_PNT_VIEW) {
        //If Host has acknowledged, clear the checkpoint data from inbuffer
        ClearLdvList(InBufHeader, IN_CHECKPOINT_OPCODE);
        FinalizeStructure((UINTN)InBufHeader);
        OutBufHeader->HostState = OutBufHeader->HostState & CLEAR_CHK_PNT_BIT;
    }
   
    //If Table already present, update the existing table. Else add new table
    TableFound = IsTablePresent(InBaseAddress, IN_CHECKPOINT_OPCODE, (UINT8 **)&ChkPntData); 
    
    InBufHeader = (IN_BUF_HEADER *)InBaseAddress;
    if(!TableFound && ChkPntData) {
        InBufHeader->DataSize -= (ChkPntData->Hdr).Length;
        ChkPntData->CheckPointCnt = 0;
    }
    
    if (ChkPntData->CheckPointCnt >= CHK_PNT_COUNT)
    {
        CopyMem(&TmpCheckPnt[0], &(ChkPntData->CheckPoint[0]), CHK_PNT_COUNT);
        ZeroMem ((VOID *) &(ChkPntData->CheckPoint[0]), CHK_PNT_COUNT);
        CopyMem(&(ChkPntData->CheckPoint[0]), &TmpCheckPnt[1], CHK_PNT_COUNT);
        ChkPntData->CheckPointCnt--;
    }
    
    if(ChkPntData) {
        InBufHeader->DataVersion = InBufHeader->DataVersion + 1;

        (ChkPntData->Hdr).Opcode = IN_CHECKPOINT_OPCODE;
        (ChkPntData->Hdr).Length = sizeof(TH_CHK_PNT_IN_DATA);
        (ChkPntData->Hdr).Checksum = 0;
        ChkPntData->CheckPointCnt = ChkPntData->CheckPointCnt + 1;
        ChkPntData->CheckPoint[ChkPntData->CheckPointCnt - 1] = CheckPoint;
        (ChkPntData->Hdr).Checksum = CalculateCrc32(ChkPntData, sizeof(TH_CHK_PNT_IN_DATA));
    }
    
    if(!TableFound && ChkPntData) {
        InBufHeader->DataSize += (ChkPntData->Hdr).Length;
    }
    InBufHeader->CheckSum = 0;
    InBufHeader->CheckSum = CalculateCrc32(InBufHeader, sizeof(IN_BUF_HEADER));
}

/**
  Interface invoked by PeiDbgrSendProgressCode to update Checkpoint value in InBuffer.

  It will get InBuffer and OutBuffer from IDT or HOB and pass it to UpdateCheckPointInfo to 
  update Checkpoint value in InBuffer

  @param CheckPoint - CheckPoint value from core

  @return VOID
*/
VOID SendCheckPointNotify(UINT8 CheckPoint)
{
    UINTN               Mailbox;
    TH_PEI_DEBUGDATA    *ThPeiDebugDataBaseAddress;
    TH_DEBUGDATA        *ThSmmDxeDbgDataBaseAddr;
    UINT8               MemoryInitialized;
    IN_BUF_HEADER       *InBufHeader;
    OUT_BUF_HEADER      *OutBufHeader;
    
    Mailbox = GetTraceHubDbgDataBaseAddress();

    MemoryInitialized = (UINT8)IsMemoryInitialized(Mailbox);
    if(!MemoryInitialized) {
        ThPeiDebugDataBaseAddress = (TH_PEI_DEBUGDATA *)Mailbox;
        InBufHeader = (IN_BUF_HEADER *)ThPeiDebugDataBaseAddress->InBuffer;
        OutBufHeader = (OUT_BUF_HEADER *)ThPeiDebugDataBaseAddress->OutBuffer;
    } else {
        ThSmmDxeDbgDataBaseAddr = (TH_DEBUGDATA *)Mailbox;
        InBufHeader = (IN_BUF_HEADER *)ThSmmDxeDbgDataBaseAddr->InBuffer;
        OutBufHeader = (OUT_BUF_HEADER *)ThSmmDxeDbgDataBaseAddr->OutBuffer;
    }
    
    UpdateCheckPointInfo((UINTN)InBufHeader, (UINTN)OutBufHeader, CheckPoint);
    
    FinalizeStructure((UINTN)InBufHeader);
}

VOID InitDbgContext(VOID *Base)
{
    TH_DBG_CONTEXT_BUF  *pDbgContextBuf;
    DbgContextData_T    *pDbgContext;
    
    pDbgContextBuf = (TH_DBG_CONTEXT_BUF *)Base;
    pDbgContext = &(pDbgContextBuf->ThDbgContext);
    
    pDbgContextBuf->IdentityString = 0x5F5854434448545F;     //_THDCTX_
    pDbgContextBuf->HeaderLength = sizeof(TH_DBG_CONTEXT_BUF) - sizeof(DbgContextData_T *);
    pDbgContextBuf->DataSize = DBGCONTEXT_SIZE;
    pDbgContextBuf->MaxSize = DBGCONTEXT_SIZE;
    pDbgContextBuf->CheckSum = CalculateCrc32(pDbgContextBuf, pDbgContextBuf->HeaderLength);
    
    pDbgContext->IsMemoryInitialized = 0;
    pDbgContext->m_ServicesPointer = 0;
    pDbgContext->m_PciExBaseAddress = 0;
    pDbgContext->pThDbgrIfc = (AMI_TH_DEBUGGER_INTERFACE *)&gAmiThDebuggerInterface;
}

VOID PatchPeiDxeDbgData(UINTN ThPeiDebugDataBaseAddressOld, UINTN ThPeiDebugDataBaseAddress)
{
    TH_PEI_DEBUGDATA        *BaseAddressOld;
    TH_DEBUGDATA            *BaseAddressNew;
    IN_BUF_HEADER           *InBufferOld;
    IN_BUF_HEADER           *InHdr;
    OUT_BUF_HEADER          *OutBufferOld;
    OUT_BUF_HEADER          *OutHdr;
    TH_DBG_CONTEXT_BUF      *pDbgContextBufOld;
    TH_DBG_CONTEXT_BUF      *pDbgContextBuf;
    DbgContextData_T        *pDbgContextOld;
    DbgContextData_T        *pDbgContext;

    BaseAddressOld = (TH_PEI_DEBUGDATA *)ThPeiDebugDataBaseAddressOld;
    InBufferOld = (IN_BUF_HEADER *)BaseAddressOld->InBuffer;
    OutBufferOld = (OUT_BUF_HEADER *)BaseAddressOld->OutBuffer;
    pDbgContextBufOld = (TH_DBG_CONTEXT_BUF *)BaseAddressOld->DbgContext;

    BaseAddressNew = (TH_DEBUGDATA *)ThPeiDebugDataBaseAddress;
    InHdr = (IN_BUF_HEADER *)BaseAddressNew->InBuffer;
    OutHdr = (OUT_BUF_HEADER *)BaseAddressNew->OutBuffer;
    pDbgContextBuf = (TH_DBG_CONTEXT_BUF *)BaseAddressNew->DbgContext;
    
    CopyMem(InHdr, InBufferOld, InBufferOld->DataSize);
    CopyMem(OutHdr, OutBufferOld, OutBufferOld->DataSize);
    CopyMem(pDbgContextBuf, pDbgContextBufOld, (pDbgContextBufOld->DataSize - sizeof(DbgContextData_T)));

    pDbgContextOld = &(pDbgContextBufOld->ThDbgContext);
    pDbgContext = &(pDbgContextBuf->ThDbgContext);
    
    SetMem((VOID *)pDbgContext, (UINTN)sizeof(DbgContextData_T), 0);
    
    pDbgContext->pThDbgrIfc = (AMI_TH_DEBUGGER_INTERFACE *)&gAmiThDebuggerInterface;
    pDbgContext->IsMemoryInitialized = 1;

    return;
}

VOID PatchContextData(UINTN BaseAddress)
{
    TH_DEBUGDATA        *DebugData;
    TH_DBG_CONTEXT_BUF  *pDbgContext;
    DbgContextData_T    *pThDbgContextData;
    
    gThDebugDataBaseAddress = BaseAddress;
    
    DebugData = (TH_DEBUGDATA *)BaseAddress;
    
    pDbgContext = (TH_DBG_CONTEXT_BUF *)DebugData->DbgContext;
    pThDbgContextData = &(pDbgContext->ThDbgContext);
    pThDbgContextData->m_ServicesPointer = 0;
    pThDbgContextData->pThDbgrIfc = (AMI_TH_DEBUGGER_INTERFACE *)&gAmiThDebuggerInterface;
}

#pragma optimize( "", on )
