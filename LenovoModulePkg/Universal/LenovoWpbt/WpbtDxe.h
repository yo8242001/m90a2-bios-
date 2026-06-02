//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************

/** @file WpbtDxe.h
    This header file includes the definitions of WpbtDxe.c.

**/

#ifndef _WPBT_DXE_H_
#define _WPBT_DXE_H_

#include <Token.h>
#include <AmiDxeLib.h>
#include <ACPI30.h>

#include <Library/BaseMemoryLib.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/UefiLib.h>
#include <Library/MemoryAllocationLib.h>

#include <Acpi.h>
#include <Protocol/AcpiTable.h>
#include <Protocol/FirmwareVolume2.h>
#include <Protocol/AcpiSupport.h>

#include <UserModeApplicationBinary.h>
#include <AcpiRes.h>

typedef struct {
  // CHAR16   *Arguments;
    CHAR16   *Arguments;
} TYPE1_COMMAND_ARGUMENTS;

//
// Ensure proper structure formats
//
#pragma pack(1)

typedef struct {
  UINT16 ArgumentsLength;
  // VOID   *Arguments;
} TYPE1_COMMAND_LINE_ARGUMENTS;

//
// Windows Platform Binary Table definition.
//
typedef struct {
  ACPI_HDR                                  Header;
  UINT32                                    HandoffMemorySize;
  UINT64                                    HandoffMemoryLocation;
  UINT8                                     CurrentLayout;
  UINT8                                     CurrentType;
} ACPI_WINDOWS_PPLATFORM_BINARY_DESCRIPTION_TABLE;

#pragma pack()

#endif

//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2016, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
