/** @file
  Provides services to direct debug messages to one or more debug output devices.

  Copyright (c) 2017, Intel Corporation. All rights reserved.<BR>
  This program and the accompanying materials are licensed and made available under
  the terms and conditions of the BSD License that accompanies this distribution.
  The full text of the license may be found at
  http://opensource.org/licenses/bsd-license.php.

  THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
  WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.

**/

#ifndef __DEBUG_PORT_LIB_H__
#define __DEBUG_PORT_LIB_H__

/**
  Initialize the debug output device(s) hardware.

  If no initialization is required, then return RETURN_SUCCESS.
  If all devices were successfully initialized, then return RETURN_SUCCESS.
  If one device could not be initialized, then return RETURN_DEVICE_ERROR.

  @retval RETURN_SUCCESS        The serial device was initialized.
  @retval RETURN_DEVICE_ERROR   The serial device could not be initialized.

**/
RETURN_STATUS
EFIAPI
// AMI_OVERRIDE_START - For AmiStatusCode module
#if 0
DebugPortInitialize (
#else
IntelDebugPortInitialize (
#endif
// AMI_OVERRIDE_END - For AmiStatusCode module
  VOID
  );

/**
  Write data from buffer to debug outpu device(s).

  Writes NumberOfBytes data bytes from Buffer to the debug output device(s).
  If Buffer is NULL, then ASSERT(). 

  @param  ErrorLevel       The error level of the debug message.
  @param  Buffer           Pointer to the data buffer to be written.
  @param  NumberOfBytes    Number of bytes to written to the debug output device(s).

**/
// AMI_OVERRIDE_START - For AmiStatusCode module
#if 0
VOID
EFIAPI
DebugPortWrite (
#else
UINTN
EFIAPI
IntelDebugPortWrite (
#endif
// AMI_OVERRIDE_END - For AmiStatusCode module
  IN UINTN     ErrorLevel,
  IN UINT8     *Buffer,
  IN UINTN     NumberOfBytes
  );

// AMI_OVERRIDE_START - SerialDebugger feature via PCH UART.
UINTN
EFIAPI
IntelDebugPortRead (
  IN UINTN     ErrorLevel,
  IN UINT8     *Buffer,
  IN UINTN     NumberOfBytes
  );

BOOLEAN
EFIAPI
IntelDebugPortPoll (
  VOID
);
// AMI_OVERRIDE_END - SerialDebugger feature via PCH UART.

#endif
