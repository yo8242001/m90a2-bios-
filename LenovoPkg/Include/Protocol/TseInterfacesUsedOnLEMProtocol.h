/** @file
  Simple Text Input protocol from the UEFI 2.0 specification.

  Abstraction of a very simple input device like a keyboard or serial
  terminal.

  Copyright (c) 2006 - 2011, Intel Corporation. All rights reserved.<BR>
  This program and the accompanying materials
  are licensed and made available under the terms and conditions of the BSD License
  which accompanies this distribution.  The full text of the license may be found at
  http://opensource.org/licenses/bsd-license.php

  THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,
  WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.

**/

#ifndef __TSE_INTERFACES_USED_ON_LEM_PROTOCOL_H__
#define __TSE_INTERFACES_USED_ON_LEM_PROTOCOL_H__


// {7A3F0A78-1B78-4e7c-B92C-2E558E191702}
//0x7a3f0a78, 0x1b78, 0x4e7c, 0xb9, 0x2c, 0x2e, 0x55, 0x8e, 0x19, 0x17, 0x2);
#define TSE_INTERFACES_USED_ON_LEM_PROTOCOL_GUID \
  { \
    0x7a3f0a78, 0x1b78, 0x4e7c, 0xb9, 0x2c, 0x2e, 0x55, 0x8e, 0x19, 0x17, 0x2 } \
  }

typedef struct _TSE_INTERFACES_USED_ON_LEM_PROTOCOL  TSE_INTERFACES_USED_ON_LEM_PROTOCOL;


/**
  Stop TSE Key Timer

  @param  NULL

  @retval EFI_SUCCESS          The device was reset.
  @retval EFI_DEVICE_ERROR     The device is not functioning properly and could not be reset.

**/
typedef
EFI_STATUS
(EFIAPI *STOP_TSE_KEY_TIMER)(
  );

/**
  Create TSE Key Timer

  @param  NULL

  @retval EFI_SUCCESS      The keystroke information was returned.
  @retval EFI_NOT_READY    There was no keystroke data available.
  @retval EFI_DEVICE_ERROR The keystroke information was not returned due to
                           hardware errors.

**/
typedef
EFI_STATUS
(EFIAPI *START_TSE_KEY_TIMER)(
  );

/**
  Display MSG BOX EX

  @param  UINT8   MsgBoxType

  @retval UINT8   MsgBoxSel

**/
typedef
UINT8
(EFIAPI *LNV_DISPLAY_MSG_BOX_EX)(
    IN  UINT8   MsgBoxType
);

///
/// The EFI_SIMPLE_TEXT_INPUT_PROTOCOL is used on the ConsoleIn device.
/// It is the minimum required protocol for ConsoleIn.
///
struct _TSE_INTERFACES_USED_ON_LEM_PROTOCOL {
  //LEM firstly call StopTseKeyTimer then StartTseKeyTimer
  //StopTseKeyTimer & StartTseKeyTimer should used in pair
  STOP_TSE_KEY_TIMER        StopTseKeyTimer;
  START_TSE_KEY_TIMER       StartTseKeyTimer;
  LNV_DISPLAY_MSG_BOX_EX    DisplayMsgBoxEx;
};

extern EFI_GUID gTseInterfacesUsedOnLEMProtocolGuid;

#endif
