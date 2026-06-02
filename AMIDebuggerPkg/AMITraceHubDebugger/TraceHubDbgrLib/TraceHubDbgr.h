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

/** @file TraceHubDbgr.h
Contains GUIDs, Data Structures, etc related to the AmiTraceHub Library

Defines the AmiTraceHub Debugger library functions. Also contains GUIDs,
Macros and Typedefs used by the AmiTraceHub Debugger library

*/

//---------------------------------------------------------------------------

#ifndef __TRACE_DBGR__H__
#define __TRACE_DBGR__H__

/*********** DEFINED VALUES **********/

//InBuffer Opcodes:
#define IN_PCIVIEW_OPCODE           0x01    //PCI View Tables Opcode
#define IN_NVRAMVIEW_OPCODE         0x02    //NVRAM View Tables Opcode
#define IN_SMMCONT_OPCODE           0x03    //Smm Outside context Tables Opcode
#define IN_LOADEDMOD_OPCODE_POST    0x04    //Loaded driver view Tables Opcode
#define IN_LOADEDMOD_OPCODE_PRE     0x05    //Loaded driver view Tables Opcode (Premem)
#define IN_CHECKPOINT_OPCODE        0x06    //Checkpoint view Tables Opcode


//OutBuffer Opcodes:
#define OUT_SMMCONT_OPCODE      0x01    //Smm Outside context Tables Opcode

#define ENDOF_TABLES_OPCODE     0xFF    //End of Tables Opcode

///Bit definitions for HostState
#define HOST_NOT_CONNECTED      0x00    //Host is not connected
#define HOST_CONNECTED          BIT0    //Host connected to Target
#define PCI_DATA_READ           BIT1    //Pci Data is read by Host
#define NVRAM_DATA_READ         BIT2    //Nvram data is read by Host
#define CLEAR_LDV_LIST          BIT3    //Clear Loaded module list
#define ENABLE_HALT_MOD         BIT4    //Halt on module is enabled by Host
#define CHK_PNT_VIEW            BIT5    // CheckPoint View consumed by Host.
//#define RESERVEDBIT6          BIT6 - Reserved for future use.
//#define RESERVEDBIT7          BIT7 - Reserved for future use.

#define MEMORY_SIZE_20KB        0x5000
#define LDV_MODULE_COUNT        10
#define CHK_PNT_COUNT           50

#define CLEAR_LDV_LIST_BIT      0xF7    //Clear the CLEAR_LDV_LIST Bit in OutBuffer
#define CLEAR_CHK_PNT_BIT       0xDF    //Clear the CHK_PNT_VIEW Bit in OutBuffer

#pragma pack(1)
/*********** GENERIC HEADER STRUCTURES**********/

/**
  GEN_HEADER

  This structure represents the generic header 
  for each feature specific table.

  Opcode : Opcode of the Table
  Length : Length of the entire table
  Checksum : Checksum of the entire table
  
**/
typedef struct{
    UINT8   Opcode;
    UINT32  Length;
    UINT32  Checksum;
}GEN_HEADER;

/*********** IN BUFFER STRUCTURES**********/
/**
  TH_PCIE_IN_DATA

  This structure represents the data of PCIE 
  view table in InBuffer.

  Hdr : Header of the Table. Opcode is 01h
  PcieBaseAddr : Value of PCIE Base Address
  
**/
typedef struct {
    GEN_HEADER  Hdr;
    UINT64      PcieBaseAddr;
}TH_PCIE_IN_DATA;

/**
  TH_NVRAM_IN_DATA

  This structure represents the data of NVRAM 
  view table in InBuffer.

  Hdr : Header of the Table. Opcode is 02h
  BaseAddress : Value of NVRAM Base Address
  Size : Value of NVRAM Header Size
  
**/
typedef struct {
    GEN_HEADER  Hdr;
    UINT64      BaseAddress;
    UINT32      Size;
}TH_NVRAM_IN_DATA;

typedef struct{
    UINT64      Entrypoint;     //Entrypoint address of the module
    UINT64      ImageBase;      //Image Base Address of the module
    UINT64      SizeofImage;    //Image Size of the module
    UINT32      PdbLength;      //Length of the PdbPath string
    UINT8       PdbPath[1];       //PdbPointer
}LDV_DATA;

typedef struct {
    UINT64      ImageBase;      //Image Base Address of the module
    UINT64      SizeofImage;    //Image Size of the module
}LDV_DATA_PREMEM;

typedef struct {
    GEN_HEADER  Hdr;
    UINT16      Count;          //Number of loaded module entries in structure
    LDV_DATA_PREMEM LdvDataPreMem[LDV_MODULE_COUNT];
}TH_LDV_IN_DATA_PREMEM;

typedef struct {
    GEN_HEADER  Hdr;
    UINT16      Count;          //Number of loaded module entries in structure
    LDV_DATA    LdvData[LDV_MODULE_COUNT];
}TH_LDV_IN_DATA_POSTMEM;

/**
  TH_CHK_PNT_IN_DATA

  This structure represents the data of CheckPoint data in InBuffer.

  Hdr : Header of the Table. Opcode is 06h
  CheckPointCnt: Number Checkpoints updated in InBuffer
  CheckPoint : Array of Checkpoints [50]
  
**/
typedef struct {
    GEN_HEADER  Hdr;
    UINT16      CheckPointCnt;
    UINT8      CheckPoint[CHK_PNT_COUNT];
}TH_CHK_PNT_IN_DATA;

/**
  TRACEHUB_DBG_DATA

  This union represents the memory data of 
  debugbreak structure

  Data : Memory used for debugbreak structure
  
**/
typedef union {
    UINT8 Data[100];
}TRACEHUB_DBG_DATA;

#pragma pack()

/*********** FUNCTION DECLARATIONS **********/

/**
  Assembly function to Set the special Break point in X64

  @param  Inbuffer               Inbuffer Address.
  @param  Outbuffer              Outbuffer Address.

  @return None

**/
VOID
SpecialBpX64 (
    IN UINTN Inbuffer,
    IN UINTN Outbuffer
);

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
);

UINTN IsMemoryInitialized(UINTN Mailbox);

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
  @param PciExBaseAddress - PCI Express Base Address

  @return None
*/
VOID
UpdatePcieDetails (
    IN UINTN InBaseAddress,
    IN UINTN OutBaseAddress,
    IN UINTN PciExBaseAddress
);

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
);

UINTN
GetThDbgDataPointerFromIdtEntry (
    VOID
);

VOID
SetThDbgDataPointerInIdtEntry (
    IN VOID                    *Mailbox
);

VOID
FinalizeStructure (
    IN UINTN BaseAddress
);

#endif  //__TRACE_DBGR__H__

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
