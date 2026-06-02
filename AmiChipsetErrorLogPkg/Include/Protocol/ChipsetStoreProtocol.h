//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2015, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

/** @file Protocol/ChipsetStoreProtocol.h
  This header file contains the ChipsetStoreProtocol.h definition.
  
**/

#ifndef _CHIPSET_STORE_PROTOCOL_H_
#define _CHIPSET_STORE_PROTOCOL_H_

#define AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL_GUID \
  {0x34C719A3, 0x525A, 0x9aab, 0xC8, 0xac, 0xbd, 0x7e, 0x6d, 0x5b, 0xc3, 0x4a}

#define AMI_SMM_CHIPSET_ERROR_STORE_GUID \
  {0x34ab4d3c, 0x9ca3, 0xb45d, {0x6a, 0x75, 0x8a, 0x9d, 0x42, 0xb4, 0x79, 0x23}}

#ifndef _CR
#define _CR(Record, TYPE, Field) ((TYPE *) ((CHAR8 *) (Record) - (CHAR8 *) &(((TYPE *) 0)->Field)))
#endif
#ifndef CR
#define CR(record, TYPE, field, signature) _CR(record, TYPE, field)
#endif

typedef struct _AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL;

//
// The DXE Error Log Structure define
//
typedef struct {
    UINT16                 HeaderSize;
    UINT32                 RecordSize;
    UINT64                 LogCount;
    EFI_SM_ELOG_REDIR_TYPE DataType;
} LOG_RECORD_HEADER;

/**
  Stores Error Logs.

  @param[in]  *This Chipset Log Data protocol.
  @param[in]  *Data Error Log structure.
  
  @retval  EFI_SUCCESS Function executed successfully.
  @retval  Other       Function executed unsuccessfully.
  
**/
typedef
EFI_STATUS
(EFIAPI *AMI_DXE_CHIPSET_ERROR_STORE) (
    IN  AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL *This,
    IN  UINT8                                *Data,
    IN  EFI_SM_ELOG_REDIR_TYPE               DataType
    );

/**
  Get next Error Logs.

  @param[in]  *This           Chipset Log Data protocol.
  @param[in]  *MonotonicCount Count value.
  @param[in]  **Record        Output the record.
  
  @retval EFI_SUCCESS   Find the Error Log record.
  @retval EFI_NOT_FOUND The container is vacant.
  
**/
typedef
EFI_STATUS
(EFIAPI *AMI_DXE_CHIPSET_ERROR_GET) (
    IN  AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL *This,
    IN OUT UINT64                            *MonotonicCount,
    OUT LOG_RECORD_HEADER                    **Record
    );

#define LOG_ENTRY_SIGNATURE  SIGNATURE_32 ('L', 'I', 'N', 'K')
typedef struct {
    UINT32            Signature;
    LIST_ENTRY        Link;
    LOG_RECORD_HEADER *Record;
    UINTN             RecordSize;
} LOG_ENTRY;
#define LOG_ENTRY_FROM_LINK(Link)  CR (Link, LOG_ENTRY, Link, LOG_ENTRY_SIGNATURE)

//
// The AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL structure
//
typedef struct _AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL {
    AMI_DXE_CHIPSET_ERROR_STORE DxeChipsetErrorStore;
    AMI_DXE_CHIPSET_ERROR_GET   DxeChipsetErrorGet;
} AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL;

//
// The AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL instance
//
#define CHIPSET_DATA_INSTANCE_SIGNATURE SIGNATURE_32 ('D', 'A', 'T', 'A')
typedef struct _CHIPSET_DATA_INSTANCE {
    AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL ChipsetLogDataProtocol;
    UINT32                               Signature;
    EFI_HANDLE                           Handle;
    UINT64                               GlobalLogCount;
    LIST_ENTRY                           DataListHead;
} CHIPSET_DATA_INSTANCE;
#define CHIPSET_DATA_INSTANCE_FROM_THIS(This) CR (This, CHIPSET_DATA_INSTANCE, ChipsetLogDataProtocol, CHIPSET_DATA_INSTANCE_SIGNATURE)

extern EFI_GUID gAmiDxeChipsetErrorStoreProtocolGuid;
extern EFI_GUID gAmiSmmChipsetErrorStoreGuid;

#endif

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2015, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
