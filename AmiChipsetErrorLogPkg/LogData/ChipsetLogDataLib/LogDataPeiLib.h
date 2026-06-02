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

/** @file  LogDataPei.h
  The header file for LogDataPei.c definition. 

**/

#ifndef _LOG_DATA_PEI_H_
#define _LOG_DATA_PEI_H_

//
// Include Header
//
#include <Token.h>
#include <PiPei.h>
#include <ChipsetFunctionRef.h>

#include <Ppi/ChipsetStorePpi.h>

#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Library/PeiServicesTablePointerLib.h>
#include <Library/HobLib.h>

#define GET_NEXT_ADDRESS(this) \
  (VOID *)(*(UINT8 **)&(this) + sizeof (PEI_LOG_RECORD_HEADER))

//
// Store error log function.
//
EFI_STATUS
EFIAPI
ChipsetErrorStorePei (
    IN  AMI_PEI_CHIPSET_ERROR_STORE_PPI *This,
    IN  CONST EFI_PEI_SERVICES          **PeiServices,
    IN  UINT8                           *Data,
    IN  EFI_SM_ELOG_REDIR_TYPE          DataType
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
