//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

//---------------------------------------------------------------------------

/** @file AmiTraceHubDbgrCommon.h
Contains GUIDs, Data Structures, etc related to the AmiTraceHub Debugger

Defines the AmiTraceHub Debugger library functions. Also contains GUIDs,
Macros and Typedefs commonly used by the AmiTraceHub Debugger library

*/

//---------------------------------------------------------------------------

#ifndef __TRACE_DBGR_COMMON__H__
#define __TRACE_DBGR_COMMON__H__

#include <PiPei.h>

/*********** DEFINED VALUES **********/

//GUID of the memory allocated in HOB
#define TRACE_HUB_DATA_GUID  \
 {0x4e954706, 0x0509, 0x40ae, {0x90, 0x2, 0x37, 0xc0, 0x61, 0xff, 0x2, 0xc1}}

//GUID of the memory allocated in HOB
#define TRACE_HUB_BKP_DATA_GUID  \
 {0xc5e549dd, 0x38a9, 0x4e5d, {0xad, 0x9e, 0x10, 0xb8, 0xde, 0xfc, 0xd7, 0xc}}

#define TRACEHUB_TARGET_VERSION  0x01   // Version of Target module

//Identifier Values
#define ID_PREMEMSEC            0x01    // DEBUG_AGENT_INIT_PREMEM_SEC
#define ID_POSTMEMSEC           0x02    // DEBUG_AGENT_INIT_POSTMEM_SEC
#define ID_ENDOFPEI             0x03    // End of PEI
#define ID_INITDXE              0x04    // DEBUG_AGENT_INIT_DXE_CORE
#define ID_INITSMM              0x05    // DEBUG_AGENT_INIT_SMM
#define ID_ENTERSMM             0x06    // DEBUG_AGENT_INIT_ENTER_SMI
#define ID_EXITSMM              0x07    // DEBUG_AGENT_INIT_EXIT_SMI
#define ID_EXITBS               0x08    // Exit Boot services
#define ID_READYTOBOOT          0x09    // ReadyToBoot

#define ID_DEBUGBRK             0x0D    // Debug break (INT3)
#define ID_LOADDRV              0x0E    // Loaded modules
#define ID_HLTONDRV             0x0F    // Halt on Driver

#define TH_DEBUG_INT1_VECTOR               1
#define TH_DEBUG_INT3_VECTOR               3
//#define DEBUG_TIMER_VECTOR              32
#define TH_DEBUG_MAILBOX_VECTOR            34

#pragma pack(1)
/*********** GENERIC HEADER STRUCTURES**********/
#define DBGCONTEXT_SIZE         0x100       // Total Size = 256 bytes
#define PREMEM_BUFFER_SIZE      0x3E8       // Total Size = 1000 Bytes
#define POSTMEM_BUFFER_SIZE     0x1400000   // Total Size = 20 MB

#define SMM_BUFFER_SIZE     0x2800108   //~40 MB (2 * POSTMEM_BUFFER_SIZE + DBGCONTEXT_SIZE + 8 byte Signature)

typedef struct{
    UINT8   Signature[4];
    VOID    (*UpdatePcieData)();
    VOID    (*UpdateNvramData)();
    VOID    (*SendPhaseNotify)(UINT8 PhaseIdentifier);
    VOID    (*SendLoadImageNotify)(UINTN EntryPoint, UINTN ImageAddr, UINTN ImageSize, VOID *PdbFileName);
    VOID    (*SendCheckPointNotify)(UINT8 CheckPoint);
    VOID    (*DoSpecialBreakPoint)(UINTN ReturnAddress);
}AMI_TH_DEBUGGER_INTERFACE;

typedef struct {
    UINT8   IsMemoryInitialized;
    UINTN   m_PciExBaseAddress;
    VOID*   m_ServicesPointer;
    AMI_TH_DEBUGGER_INTERFACE  *pThDbgrIfc;
}DbgContextData_T;

/**
  IN_BUF_HEADER

  This structure represents the InBuffer data 
  which is filled by Target module. The Data 
  is provided to the Host.

  IdentityString : Specified as ASCII characters. _THDINP_
  HeaderLength : Length of the structure Master Header
  CheckSum : Checksum of the structure Master Header
  Version : Version of the Target module.
  Identifier : Identifier to communicate Host
  ReturnAddress : Address to be used by Host for Suspend.
  DataVersion : Specifies the Version of the Data in Structure.
  DataSize : Total Data size available in the memory.
  MaxSize : Total size of memory allocated for structure.
  
**/
typedef struct {
    UINT64  IdentityString;     //_THDCTX_
    UINT8   HeaderLength;
    UINT32  CheckSum;
    UINT32  Reserved;
    UINT64  Reserved1;
    UINT32  DataSize;
    UINT32  MaxSize;
    DbgContextData_T    ThDbgContext;
}TH_DBG_CONTEXT_BUF;

/**
  IN_BUF_HEADER

  This structure represents the InBuffer data 
  which is filled by Target module. The Data 
  is provided to the Host.

  IdentityString : Specified as ASCII characters. _THDINP_
  HeaderLength : Length of the structure Master Header
  CheckSum : Checksum of the structure Master Header
  Version : Version of the Target module.
  Identifier : Identifier to communicate Host
  ReturnAddress : Address to be used by Host for Suspend.
  DataVersion : Specifies the Version of the Data in Structure.
  DataSize : Total Data size available in the memory.
  MaxSize : Total size of memory allocated for structure.
  
**/
typedef struct {
    UINT64  IdentityString;     //_THDINP_
    UINT8   HeaderLength;
    UINT32  CheckSum;
    UINT8   Version;
    UINT8   Identifier;
    UINT64  ReturnAddress;
    UINT16  DataVersion;
    UINT32  DataSize;
    UINT32  MaxSize;
}IN_BUF_HEADER;

/**
  OUT_BUF_HEADER

  This structure represents the OutBuffer data 
  which is updated by Host module. Host uses this structure
  to communicate data to Target

  IdentityString : Specified as ASCII characters. _THDOUT_
  HeaderLength : Length of the structure Master Header
  CheckSum : Checksum of the structure Master Header
  Version : Version of the Host module.
  HostState : Acknowledgment updated by Host.
  Reserved : Reserved field.
  DataVersion : Specifies the Version of the Data in Structure.
  DataSize : Total Data size available in the memory.
  MaxSize : Total size of memory allocated for structure.
  
**/
typedef struct {
    UINT64  IdentityString;     //_THDOUT_
    UINT8   HeaderLength;
    UINT32  CheckSum;
    UINT8   Version;
    UINT8   HostState;
    UINT64  Reserved;
    UINT16  DataVersion;
    UINT32  DataSize;
    UINT32  MaxSize;
}OUT_BUF_HEADER;

/*********** BUFFER FOR STRUCTURES BEFORE INIT MEM**********/

/**
  TH_PEI_DEBUGDATA

  This structure represents the total memory data 
  allocated for Host-Target communication in Pei
  before Memory is initialized.

  Signature1 : First Signature for identification. $AMI
  Signature2 : Second Signature for identification. $THD
  InBuffer : InBuffer Data
  OutBuffer : OutBuffer Data
  
**/
typedef struct {
    UINT32          Signature1;
    UINT32          Signature2;
    unsigned char   DbgContext[DBGCONTEXT_SIZE];
    unsigned char   InBuffer[PREMEM_BUFFER_SIZE];
    unsigned char   OutBuffer[PREMEM_BUFFER_SIZE];
} TH_PEI_DEBUGDATA;

/*********** BUFFER FOR STRUCTURES AFTER MEM INIT**********/

/**
  TH_DEBUGDATA

  This structure represents the total memory data 
  allocated for Host-Target communication in Pei
  after Memory is initialized.

  Signature1 : First Signature for identification. $AMI
  Signature2 : Second Signature for identification. $THD
  InBuffer : InBuffer Data
  OutBuffer : OutBuffer Data
  
**/
typedef struct {
    UINT32          Signature1;         //$AMI
    UINT32          Signature2;         //$THD
    unsigned char   DbgContext[DBGCONTEXT_SIZE];
    unsigned char   InBuffer[POSTMEM_BUFFER_SIZE];
    unsigned char   OutBuffer[POSTMEM_BUFFER_SIZE];
} TH_DEBUGDATA;

#pragma pack()

/*********** FUNCTION DECLARATIONS**********/
/**
  Patches Interrupt handlers for INT3 and INT1

  @param  None

  @return None
**/
VOID
PatchDbgIntrHandler (
    VOID
);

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
);

VOID    SpecialBpWithRet(UINTN InBuf, UINTN OutBuf);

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
);

/**
   This function clears all the Tables in Buffer and initialized Header size

   For the Buffer address provided as input, this function clears all the
   tables in the Buffer and initializes the DataSize field in the Master 
   header of the Buffer.

  @param BaseAddress - Base Address of the OutBuffer

  @return None
*/
VOID
ClearStructure (
    IN UINTN BaseAddress
);

/**
   Returns the Base address of the memory buffer allocated in the Hob

   Searches the Hob Table for the Hob with Guid TRACE_HUB_DATA_GUID. If Hob 
   is found returns the BaseAddress stored in the Hob. Else will return 0.

  @param None

  @return BaseAddress stored in the Debugger memory Hob
*/
UINTN
GetTraceHubDbgDataBaseAddress (
    VOID
);

EFI_STATUS
PeiBuildHobMemoryAllocation (
    IN EFI_PEI_SERVICES            **PeiServices,
    IN EFI_PHYSICAL_ADDRESS        BaseAddress,
    IN UINT64                      Length,
    IN EFI_GUID                    *Name,
    IN EFI_MEMORY_TYPE             MemoryType
);

VOID InitDbgContext(VOID *Base);

VOID UpdatePcieData();
VOID UpdateNvramData();
VOID SendPhaseNotify(UINT8 PhaseIdentifier);
VOID SendLoadImageNotify(UINTN EntryPoint, UINTN ImageAddr, UINTN ImageSize, VOID *PdbFileName);
VOID SendCheckPointNotify(UINT8 CheckPoint);
VOID DoSpecialBreakPoint(UINTN ReturnAddress);

UINTN UpdateServicesPointer (UINTN DbgContextAddr);

UINTN GetDbgDataBaseAddress();
VOID PatchPeiDxeDbgData(UINTN ThPeiDebugDataBaseAddressOld, UINTN ThPeiDebugDataBaseAddress);
VOID PatchContextData(UINTN BaseAddress);
UINTN GetBootPhase();
BOOLEAN
IsTablePresent (
    IN UINTN BaseAddress,
    IN UINT8 Opcode,
    OPTIONAL OUT UINT8 **Offset
);
BOOLEAN
outTablePresent (
    IN UINTN BaseAddress,
    IN UINT8 Opcode,
    OPTIONAL OUT UINT8 **Offset
);
#endif  //__TRACE_DBGR_COMMON__H__
