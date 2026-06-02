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

/** @file  ChipsetLogData.h
  The header file for ChipsetLogData.h definition. 

**/

#ifndef _CHIPSET_LOG_DATA_H_
#define _CHIPSET_LOG_DATA_H_

//
// Include Header
//
#include <Token.h>
#include <PiDxe.h>

#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/DebugLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/HobLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>

#include <ChipsetFunctionRef.h>

#include <Protocol/ChipsetStoreProtocol.h>
#include <Protocol/ChipsetOutputProtocol.h>
#include <Protocol/GenericElogProtocol.h>

//
// Smm Include Header
//
#include <PiSmm.h>

#include <Library/SmmServicesTableLib.h>

#include <Protocol/SmmBase2.h>

//
// Get next Error Log function
//
EFI_STATUS
EFIAPI
ChipsetErrorGetDxe (
    IN  AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL *This,
    IN OUT UINT64 *MonotonicCount,
    OUT LOG_RECORD_HEADER **Record
);

//
// Store Error Log function
//
EFI_STATUS
EFIAPI
ChipsetErrorStoreDxe (
    IN  AMI_DXE_CHIPSET_ERROR_STORE_PROTOCOL *This,
    IN  UINT8                                *Data,
    IN  EFI_SM_ELOG_REDIR_TYPE               DataType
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
