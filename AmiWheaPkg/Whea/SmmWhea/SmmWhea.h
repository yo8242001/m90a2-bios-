//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
//**********************************************************************
// $Header: /Alaska/Projects/Intel/SandyBridge/Romley/RoseCity_4651_CRB_0ABYV/CORE/EM/WHEA/Whea.h 1     2/21/12 10:46a Stacyh $
//
// $Revision: 1 $
//
// $Date: 2/21/12 10:46a $
//**********************************************************************
// Revision History
// ----------------
// $Log: /Alaska/Projects/Intel/SandyBridge/Romley/RoseCity_4651_CRB_0ABYV/CORE/EM/WHEA/Whea.h $
// 
// 1     2/21/12 10:46a Stacyh
// [TAG]  		EIP80135
// [Description]  	Knoppix Live Boot test failed_0ABYV015_BQA
// [Files]  		Whea.h, WheaErst.c, WheaErst.h
// 
// 7     7/25/11 2:31a Manishj
// [TAG]  		EIP63203
// [Category]  	Bug Fix
// [Severity]  	Minor
// [Symptom]  	Redhat Linux 6.1 reports APEI: Can not request iomem region
// <0000000079b3003e-0000000079b3003f> for GARs.
// [RootCause]  	Use of memory type as EfiACPIMemoryNVS to allocate memory
// for error records and addresses in the ERST.
// [Solution]  	Change memory type allocated error records and addresses
// in the ERST is changed from EfiACPIMemoryNVS to EfiReservedMemoryType.
// This resolved the error message. 
// [Files]  		WheaHest.c
// WheaErst.h
// WheaErst.c
// WheaEinj.c
// Whea.h
// 
// 1     4/13/07 5:14p Koti
//
//**********************************************************************
//<AMI_FHDR_START>
//----------------------------------------------------------------------------
//
// Name:  SmmWhea.h
//
// Description:
//  Contains structures for Whea related AcpiTables in SMM
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef _EFI_SMM_WHEA_H
#define _EFI_SMM_WHEA_H

#include <Include/WheaInclude.h>

#define  ACPI_REV1       0x01

//
//Whea Instruction definition
//

#define WHEA_READ_REG           0x0
#define WHEA_READ_REG_VALUE     0x1
#define WHEA_WRITE_REG          0x2
#define WHEA_WRITE_REG_VALUE    0x3
#define WHEA_NOOP               0x4


#define WHEA_ACCESS_BYTE        0x1
#define WHEA_ACCESS_WORD        0x2
#define WHEA_ACCESS_DWORD       0x3
#define WHEA_ACCESS_QWORD       0x4

#define WHEA_ENTRY_ADDRID_SYSMEM    0x0
#define WHEA_ENTRY_ADDRID_SYSIO     0x1
#define WHEA_ENTRY_ADDRID_RES       0x0

//
//Register bit width
//
#define REG_BIT_WIDTH_BYTE      8
#define REG_BIT_WIDTH_WORD      16
#define REG_BIT_WIDTH_DWORD     32
#define REG_BIT_WIDTH_QWORD     64

//
//Register bit offset
//
#define REG_BIT_OFFSET0         0

#define SOURCEID_OFFSET         0x02


//
//FLAGS
//
#define WHEA_CLEAR_FLAG         0
#define WHEA_SET_FLAG           1

//
//Reserved
//
#define WHEA_RESERVED           0

//
//Mask
//

#define WHEA_BYTE_MASK           0xff
#define WHEA_WORD_MASK           0xffff
#define WHEA_DWORD_MASK          0xffffffff
#define WHEA_QWORD_MASK          0xffffffffffffffff
#define WHEA_CHK_BUSY_STS_MASK   0x01
#define WHEA_GET_CMD_STS_MASK    0xfffe



#pragma pack(1)

//
// ACPI 3.0 Generic Address Space definition
//
typedef struct _EFI_ACPI_3_0_GAS{
  UINT8   AddressSpaceId;
  UINT8   RegisterBitWidth;
  UINT8   RegisterBitOffset;
  UINT8   AccessSize;
  UINT64  Address;
} EFI_ACPI_3_0_GAS;

//
//HEST TABLE
//

//
//Hardware Error Notification
//
typedef struct _HW_ERR_NOTIFY{
  UINT8     NotifyType;
  UINT8     ErrNotifyLen;
  UINT16    ConfigWriteEn;
  UINT32    PollInterval;
  UINT32    Vector;
  UINT32    SwitchPollingThreVal;
  UINT32    SwitchPollingThreWin;
  UINT32    ErrThreholdVal;
  UINT32    ErrThreholdWin;
} HW_ERR_NOTIFY;

//
//Generic Hardware Error Source 
//
typedef struct _GEN_HW_ERRSOURCE{
  UINT16            Type;
  UINT16            SourceID;
  UINT16            RelatedID;
  UINT8             Flags;
  UINT8             Enabled;
  UINT32            NumRecPreallo;
  UINT32            MaxSection;
  UINT32            MaxRawDataLen;
  EFI_ACPI_3_0_GAS  RegisterRegion;
  HW_ERR_NOTIFY     NotificationStruc;
  UINT32            ErrStsBlockLen;
} GEN_HW_ERRSOURCE;

//
//Error source structure
//

typedef struct _ERR_SOURCE_STRUCT{
  GEN_HW_ERRSOURCE  UncorrGenErrSource;
  GEN_HW_ERRSOURCE  CorrGenErrSource;
} ERR_SOURCE_STRUCT;

typedef struct _WHEA_HEST_ACPI_TABLE{
  EFI_ACPI_DESCRIPTION_HEADER  Header;
  UINT32                       HestErrSourceCount;
} WHEA_HEST_ACPI_TABLE;

//
//BERT ACPI Table
//

typedef struct _WHEA_BERT_CONTEXT{
  UINT32	BootErrRegLen;
  UINT64	BootErrRegPtr;
} WHEA_BERT_CONTEXT;

typedef struct _WHEA_BERT_ACPI_TABLE{
   EFI_ACPI_DESCRIPTION_HEADER  Header;
  WHEA_BERT_CONTEXT             BertContext;
} WHEA_BERT_ACPI_TABLE;


//
//EINJ Table
//Injection Header Struct
//
typedef struct _WHEA_SERIALIZATION_HEADER {
  UINT32   InjectionHeaderSize;
  UINT32   Reserved;
  UINT32   InjectionInstEntryCount;
} WHEA_SERIALIZATION_HEADER;


typedef struct _WHEA_SERIALIZATION_INST_ENTRY {
  UINT8             SerializationAction;
  UINT8             Instruction;
  UINT8             Flags;
  UINT8             Reserved;
  EFI_ACPI_3_0_GAS  RegisterRegion;
  UINT64            Value;
  UINT64            Mask;
} WHEA_SERIALIZATION_INST_ENTRY;

#define WHEA_EINJ_INSTR_ENTRIES 8

typedef struct _WHEA_EINJ_ACPI_TABLE{
   EFI_ACPI_DESCRIPTION_HEADER   Header;
  WHEA_SERIALIZATION_HEADER      InjectionHeader;
  WHEA_SERIALIZATION_INST_ENTRY  InjectionInstEntry[WHEA_EINJ_INSTR_ENTRIES];
} WHEA_EINJ_ACPI_TABLE;

//
// WHEA ERST ACPI TAble
//

#define WHEA_ERST_INSTR_ENTRIES 16

typedef struct _WHEA_ERST_ACPI_TABLE{
   EFI_ACPI_DESCRIPTION_HEADER   AcpiHeader;
  WHEA_SERIALIZATION_HEADER      SerializationHeader;
  WHEA_SERIALIZATION_INST_ENTRY  SerializationInstEntry[WHEA_ERST_INSTR_ENTRIES];
} WHEA_ERST_ACPI_TABLE;

//
// WHEA Private Data
//

typedef struct _WHEA_MODULE_PRIVATE_DATA{
  VOID	                          *ErrorLogAddressRange;
  VOID                             *ErrorStatusBlock;
  VOID                            *PersistentStoreBuffer;
  WHEA_ERST_ACPI_TABLE            *Erst;
  WHEA_BERT_ACPI_TABLE            *Bert;
  WHEA_HEST_ACPI_TABLE            *Hest;
  WHEA_EINJ_ACPI_TABLE            *Einj;
} WHEA_MODULE_PRIVATE_DATA;


typedef struct _WHEA_INTERFACE {
      UINTN                       Signature;
      WHEA_MODULE_PRIVATE_DATA    *WheaData;
      EFI_WHEA_PROTOCOL           EfiWheaProtocol;
} WHEA_INTERFACE;

#pragma pack ()

VOID
WheaLogErrInfo(
IN UINT32 ErrorType,
IN UINT32 ErrorSeverity,
IN void   *ErrData
);
void
WheaZeroMemory (
    void               *Buffer,
    UINTN               Size
 );

#ifndef _CR
#define _CR(Record, TYPE, Field)           ((TYPE *) ((CHAR8 *) (Record) - (CHAR8 *) &(((TYPE *) 0)->Field)))
#endif
#ifndef CR
#define CR(record, TYPE, field, signature) _CR(record, TYPE, field)
#endif
#ifndef EFI_SIGNATURE_16
#define EFI_SIGNATURE_16(A, B)             ((A) | (B << 8))
#endif
#ifndef EFI_SIGNATURE_32
#define EFI_SIGNATURE_32(A, B, C, D)       (EFI_SIGNATURE_16 (A, B) | (EFI_SIGNATURE_16 (C, D) << 16))
#endif

#define EFI_WHEA_INTERFACE_SIGNATURE EFI_SIGNATURE_32 ('W', 'H', 'E', 'A')

#define WHEA_INTERFACE_INSTANCE_FROM_THIS(a) \
  CR (a, WHEA_INTERFACE, EfiWheaProtocol, EFI_WHEA_INTERFACE_SIGNATURE)


#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
