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

/** @file  LogDataSmm.h
  The header file for LogDataSmm.c. 

**/

#ifndef _LOG_DATA_SMM_H_
#define _LOG_DATA_SMM_H_

#include <Token.h>
#include <PiSmm.h>

#include <ChipsetFunctionRef.h>
#include <ChipsetLogMap.h>

#include <Library/UefiDriverEntryPoint.h>
#include <Library/UefiLib.h>
#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/SmmServicesTableLib.h>

#include <Protocol/GenericElogProtocol.h>
#include <Protocol/ChipsetOutputProtocol.h>
#include <Protocol/ChipsetStoreProtocol.h>

//
// Call the report error log function to report error log.
//
EFI_STATUS
EFIAPI
SmmChipsetErrorReport (
  IN  AMI_CHIPSET_ERROR_REPORT_PROTOCOL *This,
  IN  UINT8                             *Record,
  IN  EFI_SM_ELOG_REDIR_TYPE            DataType
  );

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
