//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

/** @file  LogDataDxe.h
  The header file for OutputChipsetData protocol. 

**/

#ifndef _LOG_DATA_DXE_H_
#define _LOG_DATA_DXE_H_

//
// Include Header
//
#include "Token.h"
#include <PiDxe.h>

#include <ChipsetFunctionRef.h>
#include <ChipsetLogMap.h>

#include <Library/HobLib.h>
#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiLib.h>
#include <Library/BaseLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

#include <Protocol/GenericElogProtocol.h>
#include <Protocol/ChipsetOutputProtocol.h>
#include <Protocol/ChipsetStoreProtocol.h>

#define AMI_CHIPSET_ERROR_LOG_HOB_GUID \
{ \
    0x5a2b453c, 0x9b4a, 0x3b4b, {0xb5, 0x12, 0x52, 0x9a, 0x42, 0xb4, 0x79, 0x23} \
}

extern EFI_GUID gAmiChipsetErrorLogHobGuid;

//
// The PEI Error Log Structure define
//
typedef struct {
    UINT8                  DataRaw[30];
    EFI_SM_ELOG_REDIR_TYPE DataType;
    UINT16                 LogCount;
} PEI_LOG_RECORD_HEADER;

#define GET_NEXT_ADDRESS(this) \
  (VOID *)(*(UINT8 **)&(this) + sizeof (PEI_LOG_RECORD_HEADER))

//
// Call the report error log function to report error log.
//
EFI_STATUS
EFIAPI
ChipsetErrorReport (
    IN  AMI_CHIPSET_ERROR_REPORT_PROTOCOL *This,
    IN  UINT8                             *Record,
    IN  EFI_SM_ELOG_REDIR_TYPE            DataType);

#endif

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
