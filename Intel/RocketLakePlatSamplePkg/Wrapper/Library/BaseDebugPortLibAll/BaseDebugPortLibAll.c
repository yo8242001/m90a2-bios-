/** @file
  Base Debug Port library instance base on all platform supported HW Library.

  Copyright (c) 2017 - 2018, Intel Corporation. All rights reserved.<BR>
  This program and the accompanying materials
  are licensed and made available under the terms and conditions of the BSD License
  which accompanies this distribution.  The full text of the license may be found at
  http://opensource.org/licenses/bsd-license.php.

  THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
  WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.

**/


#include <Base.h>
#include <Library/BaseLib.h>
#include <Library/PcdLib.h>
#include <Library/DebugLib.h>
#include <Library/DebugPortLib.h>
#include <Library/SerialPortLib.h>
#include <Library/Usb3DebugPortLib.h>
#include <Library/RamDebugLib.h>
#include <Library/PchSerialIoUartLib.h>
#include <Library/TraceHubDebugLib.h>
#include <Library/SerialPortParameterLib.h> // @todo Move GetDebugInterface() and SetDebugInterface() out of SerialPortParameterLib

// AMI_OVERRIDE_START >>> For AmiStatusCode module
RETURN_STATUS
EFIAPI
UartInitialize (
  VOID
  );

UINTN
EFIAPI
UartDebugOut (
  IN UINT8     *Buffer,
  IN UINTN     NumberOfBytes
  );

UINTN
EFIAPI
UartDebugIn (
  OUT UINT8     *Buffer,
  IN  UINTN     NumberOfBytes
  );

BOOLEAN
EFIAPI
UartDebugPoll (
  VOID
  );
// AMI_OVERRIDE_END <<< For AmiStatusCode module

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
  )
{
  UINT8      StatusCodeFlags;

  StatusCodeFlags = GetDebugInterface ();

  if (StatusCodeFlags & STATUS_CODE_USE_ISA_SERIAL) {
// AMI_OVERRIDE_START >>> For AmiStatusCode module
#if 0
    SerialPortInitialize ();
#else
    UartInitialize ();
#endif
// AMI_OVERRIDE_END <<< For AmiStatusCode module
  }

  if (StatusCodeFlags & STATUS_CODE_USE_RAM) {
    RamDebugInitialize ();
  }

  if (StatusCodeFlags & STATUS_CODE_USE_USB3) {
    Usb3DebugPortInitialize ();
  }

  if (StatusCodeFlags & STATUS_CODE_USE_SERIALIO) {
// AMI_OVERRIDE_START >>> EIP226329 : POST hang on "0x0D" when use debug-mode with UART2.
#if 0
    PchSerialIoUartInit (2, TRUE, 115200, 3, FALSE);
#else
    PchSerialIoUartInit (PcdGet8 (PcdSerialIoUartNumber),TRUE,115200,3,FALSE);
#endif
// AMI_OVERRIDE_END <<< EIP226329 : POST hang on "0x0D" when use debug-mode with UART2.
  }

  return RETURN_SUCCESS;
}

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
  )
{
  UINT8                     StatusCodeFlags;
  TRACE_HUB_SEVERITY_TYPE   TraceHubSeverityLevel;
// AMI_OVERRIDE_START >>> Fixed PCH UART can't connect to SerialDebugger feature.
  UINTN 					Result = 0;
// AMI_OVERRIDE_END <<< Fixed PCH UART can't connect to SerialDebugger feature.

  StatusCodeFlags = GetDebugInterface ();
  
  if (StatusCodeFlags & STATUS_CODE_USE_ISA_SERIAL) {
// AMI_OVERRIDE_START >>> For AmiStatusCode module
#if 0
    SerialPortWrite (Buffer, NumberOfBytes);
#else
    Result = UartDebugOut (Buffer, NumberOfBytes);
#endif
// AMI_OVERRIDE_END <<< For AmiStatusCode module
  }

  if (StatusCodeFlags & STATUS_CODE_USE_SERIALIO) {
// AMI_OVERRIDE_START >>> Fixed PCH UART can't connect to SerialDebugger feature.
#if 0
    SerialIoUartWrite (PcdGet8 (PcdSerialIoUartNumber), (UINT8 *)Buffer, NumberOfBytes);
#else
    Result = SerialIoUartWrite (PcdGet8 (PcdSerialIoUartNumber), (UINT8 *)Buffer, NumberOfBytes);
#endif
// AMI_OVERRIDE_END <<< Fixed PCH UART can't connect to SerialDebugger feature.
  }

  if (StatusCodeFlags & STATUS_CODE_USE_TRACEHUB) {
    //
    // EDK ErrorLevel to TraceHub Severity Mapping
    //
    TraceHubSeverityLevel = SeverityNormal;
    if (ErrorLevel & EFI_D_ERROR) {
      TraceHubSeverityLevel = SeverityError;
    } else if (ErrorLevel & EFI_D_WARN) {
      TraceHubSeverityLevel = SeverityWarning;
    }

    TraceHubDebugWrite (TraceHubSeverityLevel, Buffer, NumberOfBytes);
  }
  
  if (StatusCodeFlags & STATUS_CODE_USE_RAM) {
    RamDebugWrite (Buffer, NumberOfBytes);
  }

  if (StatusCodeFlags & STATUS_CODE_USE_USB3) {
    Usb3DebugPortWrite (Buffer, NumberOfBytes);
  }

// AMI_OVERRIDE_START >>> Fixed PCH UART can't connect to SerialDebugger feature.
  return Result;
// AMI_OVERRIDE_END <<< Fixed PCH UART can't connect to SerialDebugger feature.
}

// AMI_OVERRIDE_START - SerialDebugger feature via PCH UART.
/**
  Read data from buffer to debug input device(s).

  Read NumberOfBytes data bytes from the debug output device(s) to Buffer.
  If Buffer is NULL, then ASSERT().

  @param  ErrorLevel       The error level of the debug message.
  @param  Buffer           Pointer to the data buffer to be read.
  @param  NumberOfBytes    Number of bytes to read from the debug output device(s).

**/

UINTN
EFIAPI
IntelDebugPortRead(
    IN UINTN     ErrorLevel,
    IN UINT8     *Buffer,
    IN UINTN     NumberOfBytes
)
{
    UINT8   StatusCodeFlags;
    UINTN   Result = 0;

    StatusCodeFlags = GetDebugInterface();

    if (StatusCodeFlags & STATUS_CODE_USE_ISA_SERIAL) {
        Result = UartDebugIn(Buffer, NumberOfBytes);
    }

    if (StatusCodeFlags & STATUS_CODE_USE_USB3) {
        Usb3DebugPortRead(Buffer, NumberOfBytes);
    }

    if (StatusCodeFlags & STATUS_CODE_USE_SERIALIO) {
        Result = PchSerialIoUartIn(PcdGet8 (PcdSerialIoUartNumber), Buffer, NumberOfBytes, FALSE);
    }

    return Result;
}

/**
  Polls a serial device to see if there is any data waiting to be read.

  Polls a serial device to see if there is any data waiting to be read.
  If there is data waiting to be read from the serial device, then TRUE is returned.
  If there is no data waiting to be read from the serial device, then FALSE is returned.

  @retval TRUE             Data is waiting to be read from the serial device.
  @retval FALSE            There is no data waiting to be read from the serial device.

**/

BOOLEAN
EFIAPI
IntelDebugPortPoll(
    VOID
)
{
    UINT8   StatusCodeFlags;

    StatusCodeFlags = GetDebugInterface();

    if (StatusCodeFlags & STATUS_CODE_USE_ISA_SERIAL) {
        return UartDebugPoll();
    }

    if (StatusCodeFlags & STATUS_CODE_USE_USB3) {
        return Usb3DebugPortPoll();
    }

    if (StatusCodeFlags & STATUS_CODE_USE_SERIALIO) {
        return PchSerialIoUartPoll(PcdGet8(PcdSerialIoUartNumber));
    }
    return FALSE;
}
// AMI_OVERRIDE_END - SerialDebugger feature via PCH UART.
