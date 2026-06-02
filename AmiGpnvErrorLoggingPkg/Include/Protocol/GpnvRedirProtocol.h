//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************



/** @file GpnvRedirProtocol.h
    Redir Elog Protocol definitions

**/

#ifndef _EFI_REDIR_ELOG_PROTOCOL_H_
#define _EFI_REDIR_ELOG_PROTOCOL_H_

typedef struct _EFI_SM_ELOG_REDIR_PROTOCOL EFI_SM_ELOG_REDIR_PROTOCOL;

// Common Defines

typedef enum {
  EfiElogRedirSmSMBIOS,
  EfiElogRedirSmIPMI,
  EfiElogRedirSmMachineCritical,
  EfiElogRedirSmASF,
  EfiElogRedirSmOEM,
  EfiSmElogRedirMax
} EFI_SM_ELOG_REDIR_TYPE;

// Generic ELOG Redir Function Prototypes

typedef
EFI_STATUS
(EFIAPI *EFI_SET_ELOG_REDIR_DATA) (
  IN  EFI_SM_ELOG_REDIR_PROTOCOL        *This,
  IN  UINT8                             *ElogData,
  IN  EFI_SM_ELOG_REDIR_TYPE            DataType,
  IN  BOOLEAN                           AlertEvent,
  IN  UINTN                             DataSize,
  OUT UINT64                            *RecordId );

typedef
EFI_STATUS
(EFIAPI *EFI_GET_ELOG_REDIR_DATA) (
  IN  EFI_SM_ELOG_REDIR_PROTOCOL        *This,
  IN  UINT8                             *ElogData,
  IN  EFI_SM_ELOG_REDIR_TYPE            DataType,
  IN  OUT UINTN                         *DataSize,
  IN OUT UINT64                         *RecordId );

typedef
EFI_STATUS
(EFIAPI *EFI_ERASE_ELOG_REDIR_DATA) (
  IN  EFI_SM_ELOG_REDIR_PROTOCOL        *This,
  IN EFI_SM_ELOG_REDIR_TYPE             DataType,
  IN OUT UINT64                         *RecordId );

typedef
EFI_STATUS
(EFIAPI *EFI_ACTIVATE_ELOG_REDIR) (
  IN  EFI_SM_ELOG_REDIR_PROTOCOL        *This,
  IN EFI_SM_ELOG_REDIR_TYPE             DataType,
  IN BOOLEAN                            *EnableElog,
  OUT BOOLEAN                           *ElogStatus );

typedef struct _EFI_SM_ELOG_REDIR_PROTOCOL {
EFI_SET_ELOG_REDIR_DATA         SetEventLogData;
EFI_GET_ELOG_REDIR_DATA         GetEventLogData;
EFI_ERASE_ELOG_REDIR_DATA       EraseEventLogData;
EFI_ACTIVATE_ELOG_REDIR         ActivateEventLog;
} EFI_SM_ELOG_REDIR_PROTOCOL;

#endif


