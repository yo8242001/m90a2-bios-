//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
/** @file HidKeyboardDxe.c
    HID keyboard device support implementation.
**/


#include "HidKeyboardDxe.h"

EFI_DRIVER_BINDING_PROTOCOL gAmiHidKeyboardBinding = {
    AmiHidKeyboardSupported,
    AmiHidKeyboardStart,
    AmiHidKeyboardStop,
    0x10,
    NULL,
    NULL
};

STATIC HID_KB_MOD_TBL   gHidKbMod[] = {
    {HID_L_CTRL_BIT_MASK,    HID_KEYBOARD_LEFT_CTRL  },
    {HID_L_SFT_BIT_MASK,     HID_KEYBOARD_LEFT_SHIFT },
    {HID_L_ALT_BIT_MASK,     HID_KEYBOARD_LEFT_ALT   },
    {HID_L_GUI_BIT_MASK,     HID_KEYBOARD_LEFT_GUI   },
    {HID_R_CTRL_BIT_MASK,    HID_KEYBOARD_RIGHT_CTRL },
    {HID_R_SFT_BIT_MASK,     HID_KEYBOARD_RIGHT_SHIFT},
    {HID_R_ALT_BIT_MASK,     HID_KEYBOARD_RIGHT_ALT  },
    {HID_R_GUI_BIT_MASK,     HID_KEYBOARD_RIGHT_GUI  },
};

STATIC  HID_KEY_MAP  gHidKeyMapTbl[] = {
//  <HID key code>, <EFI scan code>, <unicode w/o shift>, <unicode w/ shift>, <EFI key>,    <PS2 Scan code>, <shift state>,            <toggle state>
    {0x00,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x00  Reserved
    {0x01,        SCAN_NULL,          0x00,               0x00,               0,                 0xFF,       0,                         0},                        // 0x01  ErrorRollOver
    {0x02,        SCAN_NULL,          0x00,               0x00,               0,                 0xFC,       0,                         0},                        // 0x02  POSTFail
    {0x03,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x03  ErrorUndefined
    {0x04,        SCAN_NULL,          'a',                'A',                EfiKeyC1,          0x1E,       0,                         0},                        // 0x04  a and A
    {0x05,        SCAN_NULL,          'b',                'B',                EfiKeyB5,          0x30,       0,                         0},                        // 0x05  b and B
    {0x06,        SCAN_NULL,          'c',                'C',                EfiKeyB3,          0x2E,       0,                         0},                        // 0x06  c and C
    {0x07,        SCAN_NULL,          'd',                'D',                EfiKeyC3,          0x20,       0,                         0},                        // 0x07  d and D
    {0x08,        SCAN_NULL,          'e',                'E',                EfiKeyD3,          0x12,       0,                         0},                        // 0x08  e and E
    {0x09,        SCAN_NULL,          'f',                'F',                EfiKeyC4,          0x21,       0,                         0},                        // 0x09  f and F
    {0x0A,        SCAN_NULL,          'g',                'G',                EfiKeyC5,          0x22,       0,                         0},                        // 0x0A  g and G
    {0x0B,        SCAN_NULL,          'h',                'H',                EfiKeyC6,          0x23,       0,                         0},                        // 0x0B  h and H
    {0x0C,        SCAN_NULL,          'i',                'I',                EfiKeyD8,          0x17,       0,                         0},                        // 0x0C  i and I
    {0x0D,        SCAN_NULL,          'j',                'J',                EfiKeyC7,          0x24,       0,                         0},                        // 0x0D  j and J
    {0x0E,        SCAN_NULL,          'k',                'K',                EfiKeyC8,          0x25,       0,                         0},                        // 0x0E  k and K
    {0x0F,        SCAN_NULL,          'l',                'L',                EfiKeyC9,          0x26,       0,                         0},                        // 0x0F  l and L
    {0x10,        SCAN_NULL,          'm',                'M',                EfiKeyB7,          0x32,       0,                         0},                        // 0x10  m and M
    {0x11,        SCAN_NULL,          'n',                'N',                EfiKeyB6,          0x31,       0,                         0},                        // 0x11  n and M
    {0x12,        SCAN_NULL,          'o',                'O',                EfiKeyD9,          0x18,       0,                         0},                        // 0x12  o and O
    {0x13,        SCAN_NULL,          'p',                'P',                EfiKeyD10,         0x19,       0,                         0},                        // 0x13  p and P
    {0x14,        SCAN_NULL,          'q',                'Q',                EfiKeyD1,          0x10,       0,                         0},                        // 0x14  q and Q
    {0x15,        SCAN_NULL,          'r',                'R',                EfiKeyD4,          0x13,       0,                         0},                        // 0x15  r and R
    {0x16,        SCAN_NULL,          's',                'S',                EfiKeyC2,          0x1F,       0,                         0},                        // 0x16  s and S
    {0x17,        SCAN_NULL,          't',                'T',                EfiKeyD5,          0x14,       0,                         0},                        // 0x17  t and T
    {0x18,        SCAN_NULL,          'u',                'U',                EfiKeyD7,          0x16,       0,                         0},                        // 0x18  u and U
    {0x19,        SCAN_NULL,          'v',                'V',                EfiKeyB4,          0x2F,       0,                         0},                        // 0x19  v and V
    {0x1A,        SCAN_NULL,          'w',                'W',                EfiKeyD2,          0x11,       0,                         0},                        // 0x1A  w and W
    {0x1B,        SCAN_NULL,          'x',                'X',                EfiKeyB2,          0x2D,       0,                         0},                        // 0x1B  x and X
    {0x1C,        SCAN_NULL,          'y',                'Y',                EfiKeyD6,          0x15,       0,                         0},                        // 0x1C  y and Y
    {0x1D,        SCAN_NULL,          'z',                'Z',                EfiKeyB1,          0x2C,       0,                         0},                        // 0x1D  z and Z
    {0x1E,        SCAN_NULL,          '1',                '!',                EfiKeyE1,          0x02,       0,                         0},                        // 0x1E  1 and !
    {0x1F,        SCAN_NULL,          '2',                '@',                EfiKeyE2,          0x03,       0,                         0},                        // 0x1F  2 and @
    {0x20,        SCAN_NULL,          '3',                '#',                EfiKeyE3,          0x04,       0,                         0},                        // 0x20  3 and #
    {0x21,        SCAN_NULL,          '4',                '$',                EfiKeyE4,          0x05,       0,                         0},                        // 0x21  4 and $
    {0x22,        SCAN_NULL,          '5',                '%',                EfiKeyE5,          0x06,       0,                         0},                        // 0x22  5 and %
    {0x23,        SCAN_NULL,          '6',                '^',                EfiKeyE6,          0x07,       0,                         0},                        // 0x23  6 and ^
    {0x24,        SCAN_NULL,          '7',                '&',                EfiKeyE7,          0x08,       0,                         0},                        // 0x24  7 and &
    {0x25,        SCAN_NULL,          '8',                '*',                EfiKeyE8,          0x09,       0,                         0},                        // 0x25  8 and *
    {0x26,        SCAN_NULL,          '9',                '(',                EfiKeyE9,          0x0A,       0,                         0},                        // 0x26  9 and (
    {0x27,        SCAN_NULL,          '0',                ')',                EfiKeyE10,         0x0B,       0,                         0},                        // 0x27  0 and )
    {0x28,        SCAN_NULL,          0x0D,               0x0D,               EfiKeyEnter,       0x1C,       0,                         0},                        // 0x28  Return(Enter)
    {0x29,        SCAN_ESC,           0x00,               0x00,               EfiKeyEsc,         0x01,       0,                         0},                        // 0x29  Escape
    {0x2A,        SCAN_NULL,          0x08,               0x08,               EfiKeyBackSpace,   0x0E,       0,                         0},                        // 0x2A  Backspace
    {0x2B,        SCAN_NULL,          0x09,               0x09,               EfiKeyTab,         0x0F,       0,                         0},                        // 0x2B  Tab
    {0x2C,        SCAN_NULL,          ' ',                ' ',                EfiKeySpaceBar,    0x39,       0,                         0},                        // 0x2C  Space
    {0x2D,        SCAN_NULL,          '-',                '_',                EfiKeyE11,         0x0C,       0,                         0},                        // 0x2D  - and _
    {0x2E,        SCAN_NULL,          '=',                '+',                EfiKeyE12,         0x0D,       0,                         0},                        // 0x2E  = and +
    {0x2F,        SCAN_NULL,          '[',                '{',                EfiKeyD11,         0x1A,       0,                         0},                        // 0x2F  [ and {
    {0x30,        SCAN_NULL,          ']',                '}',                EfiKeyD12,         0x1B,       0,                         0},                        // 0x30  ] and }
    {0x31,        SCAN_NULL,          '\\',               '|',                EfiKeyD13,         0x2B,       0,                         0},                        // 0x31  \ and |
    {0x32,        SCAN_NULL,          '\\',               '|',                EfiKeyC12,         0x2B,       0,                         0},                        // 0x32  None-US # and ~
    {0x33,        SCAN_NULL,          ';',                ':',                EfiKeyC10,         0x27,       0,                         0},                        // 0x33  ; and :
    {0x34,        SCAN_NULL,          '\'',               '"',                EfiKeyC11,         0x28,       0,                         0},                        // 0x34  ' and "
    {0x35,        SCAN_NULL,          '`',                '~',                EfiKeyE0,          0x29,       0,                         0},                        // 0x35  ` and ~
    {0x36,        SCAN_NULL,          ',',                '<',                EfiKeyB8,          0x33,       0,                         0},                        // 0x36  , and <
    {0x37,        SCAN_NULL,          '.',                '>',                EfiKeyB9,          0x34,       0,                         0},                        // 0x37  . and >
    {0x38,        SCAN_NULL,          '/',                '?',                EfiKeyB10,         0x35,       0,                         0},                        // 0x38  / and ?
    {0x39,        SCAN_NULL,          0x00,               0x00,               EfiKeyCapsLock,    0x3A,       0,                         EFI_CAPS_LOCK_ACTIVE},     // 0x39  Caps Lock
    {0x3A,        SCAN_F1,            0x00,               0x00,               EfiKeyF1,          0x3B,       0,                         0},                        // 0x3A  F1
    {0x3B,        SCAN_F2,            0x00,               0x00,               EfiKeyF2,          0x3C,       0,                         0},                        // 0x3B  F2
    {0x3C,        SCAN_F3,            0x00,               0x00,               EfiKeyF3,          0x3D,       0,                         0},                        // 0x3C  F3
    {0x3D,        SCAN_F4,            0x00,               0x00,               EfiKeyF4,          0x3E,       0,                         0},                        // 0x3D  F4
    {0x3E,        SCAN_F5,            0x00,               0x00,               EfiKeyF5,          0x3F,       0,                         0},                        // 0x3E  F5
    {0x3F,        SCAN_F6,            0x00,               0x00,               EfiKeyF6,          0x40,       0,                         0},                        // 0x3F  F6
    {0x40,        SCAN_F7,            0x00,               0x00,               EfiKeyF7,          0x41,       0,                         0},                        // 0x40  F7
    {0x41,        SCAN_F8,            0x00,               0x00,               EfiKeyF8,          0x42,       0,                         0},                        // 0x41  F8
    {0x42,        SCAN_F9,            0x00,               0x00,               EfiKeyF9,          0x43,       0,                         0},                        // 0x42  F9
    {0x43,        SCAN_F10,           0x00,               0x00,               EfiKeyF10,         0x44,       0,                         0},                        // 0x43  F10
    {0x44,        SCAN_F11,           0x00,               0x00,               EfiKeyF11,         0x57,       0,                         0},                        // 0x44  F11
    {0x45,        SCAN_F12,           0x00,               0x00,               EfiKeyF12,         0x58,       0,                         0},                        // 0x45  F12
    {0x46,        SCAN_NULL,          0x00,               0x00,               EfiKeyPrint,       0x00,       EFI_SYS_REQ_PRESSED,       0},                        // 0x46  Print Screen
    {0x47,        SCAN_NULL,          0x00,               0x00,               EfiKeySLck,        0x46,       0,                         EFI_SCROLL_LOCK_ACTIVE},   // 0x47  Scroll Lock
    {0x48,        SCAN_PAUSE,         0x00,               0x00,               EfiKeyPause,       0x00,       0,                         0},                        // 0x48  Pause
    {0x49,        SCAN_INSERT,        0x00,               0x00,               EfiKeyIns,         0x52,       0,                         0},                        // 0x49  Insert
    {0x4A,        SCAN_HOME,          0x00,               0x00,               EfiKeyHome,        0x47,       0,                         0},                        // 0x4A  Home
    {0x4B,        SCAN_PAGE_UP,       0x00,               0x00,               EfiKeyPgUp,        0x49,       0,                         0},                        // 0x4B  Page Up
    {0x4C,        SCAN_DELETE,        0x00,               0x00,               EfiKeyDel,         0x53,       0,                         0},                        // 0x4C  Delete
    {0x4D,        SCAN_END,           0x00,               0x00,               EfiKeyEnd,         0x4F,       0,                         0},                        // 0x4D  End
    {0x4E,        SCAN_PAGE_DOWN,     0x00,               0x00,               EfiKeyPgDn,        0x51,       0,                         0},                        // 0x4E  Page Down
    {0x4F,        SCAN_RIGHT,         0x00,               0x00,               EfiKeyRightArrow,  0x4D,       0,                         0},                        // 0x4F  Right Arrow
    {0x50,        SCAN_LEFT,          0x00,               0x00,               EfiKeyLeftArrow,   0x4B,       0,                         0},                        // 0x50  Left Arrow
    {0x51,        SCAN_DOWN,          0x00,               0x00,               EfiKeyDownArrow,   0x50,       0,                         0},                        // 0x51  Down Arrow
    {0x52,        SCAN_UP,            0x00,               0x00,               EfiKeyUpArrow,     0x48,       0,                         0},                        // 0x52  Up Arrow
    {0x53,        SCAN_NULL,          0x00,               0x00,               EfiKeyNLck,        0x45,       0,                         EFI_NUM_LOCK_ACTIVE},      // 0x53  Keypad Num Lock
    {0x54,        SCAN_NULL,          '/',                '/',                EfiKeySlash,       0x35,       0,                         0},                        // 0x54  Keypad /
    {0x55,        SCAN_NULL,          '*',                '*',                EfiKeyAsterisk,    0x37,       0,                         0},                        // 0x55  Keypad *
    {0x56,        SCAN_NULL,          '-',                '-',                EfiKeyMinus,       0x4A,       0,                         0},                        // 0x56  Keypad -
    {0x57,        SCAN_NULL,          '+',                '+',                EfiKeyPlus,        0x4E,       0,                         0},                        // 0x57  Keypad +
    {0x58,        SCAN_NULL,          0x0D,               0x0D,               EfiKeyEnter,       0x1C,       0,                         0},                        // 0x58  Keypad Enter
    {0x59,        SCAN_END,           '1',                0x00,               EfiKeyOne,         0x4F,       0,                         0},                        // 0x59  Keypad 1 and End
    {0x5A,        SCAN_DOWN,          '2',                0x00,               EfiKeyTwo,         0x50,       0,                         0},                        // 0x5A  Keypad 2 and Down Arrow
    {0x5B,        SCAN_PAGE_DOWN,     '3',                0x00,               EfiKeyThree,       0x51,       0,                         0},                        // 0x5B  Keypad 3 and PageDn
    {0x5C,        SCAN_LEFT,          '4',                0x00,               EfiKeyFour,        0x4B,       0,                         0},                        // 0x5C  Keypad 4 and Left Arrow
    {0x5D,        SCAN_NULL,          '5',                0x00,               EfiKeyFive,        0x4C,       0,                         0},                        // 0x5D  Keypad 5
    {0x5E,        SCAN_RIGHT,         '6',                0x00,               EfiKeySix,         0x4D,       0,                         0},                        // 0x5E  Keypad 6 and Right Arrow
    {0x5F,        SCAN_HOME,          '7',                0x00,               EfiKeySeven,       0x47,       0,                         0},                        // 0x5F  Keypad 7 and Home
    {0x60,        SCAN_UP,            '8',                0x00,               EfiKeyEight,       0x48,       0,                         0},                        // 0x60  Keypad 8 and Up Arrow
    {0x61,        SCAN_PAGE_UP,       '9',                0x00,               EfiKeyNine,        0x49,       0,                         0},                        // 0x61  Keypad 9 and PageUp
    {0x62,        SCAN_INSERT,        '0',                0x00,               EfiKeyZero,        0x52,       0,                         0},                        // 0x62  Keypad 0 and Insert
    {0x63,        SCAN_DELETE,        '.',                0x00,               EfiKeyPeriod,      0x53,       0,                         0},                        // 0x63  Keypad . and Delete
    {0x64,        SCAN_NULL,          '\\',               '|',                EfiKeyB0,          0x56,       0,                         0},                        // 0x64  Non-US \ and |
    {0x65,        SCAN_NULL,          0x00,               0x00,               EfiKeyA4,          0x00,       EFI_MENU_KEY_PRESSED,      0},                        // 0x65  Application
    {0x66,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x66  Power
    {0x67,        SCAN_NULL,          '=' ,               '=',                0,                 0x59,       0,                         0},                        // 0x67  Keypad =
    {0x68,        SCAN_F13,           0x00,               0x00,               0,                 0x64,       0,                         0},                        // 0x68  F13
    {0x69,        SCAN_F14,           0x00,               0x00,               0,                 0x65,       0,                         0},                        // 0x69  F14
    {0x6A,        SCAN_F15,           0x00,               0x00,               0,                 0x66,       0,                         0},                        // 0x6A  F15
    {0x6B,        SCAN_F16,           0x00,               0x00,               0,                 0x67,       0,                         0},                        // 0x6B  F16
    {0x6C,        SCAN_F17,           0x00,               0x00,               0,                 0x68,       0,                         0},                        // 0x6C  F17
    {0x6D,        SCAN_F18,           0x00,               0x00,               0,                 0x69,       0,                         0},                        // 0x6D  F18
    {0x6E,        SCAN_F19,           0x00,               0x00,               0,                 0x6A,       0,                         0},                        // 0x6E  F19
    {0x6F,        SCAN_F20,           0x00,               0x00,               0,                 0x6B,       0,                         0},                        // 0x6F  F20
    {0x70,        SCAN_F21,           0x00,               0x00,               0,                 0x6C,       0,                         0},                        // 0x70  F21
    {0x71,        SCAN_F22,           0x00,               0x00,               0,                 0x6D,       0,                         0},                        // 0x71  F22
    {0x72,        SCAN_F23,           0x00,               0x00,               0,                 0x6E,       0,                         0},                        // 0x72  F23
    {0x73,        SCAN_F24,           0x00,               0x00,               0,                 0x76,       0,                         0},                        // 0x73  F24
    {0x74,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x74  Keyboard Excute
    {0x75,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x75  Keyboard Help
    {0x76,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x76  Keyboard Menu
    {0x77,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x77  Keyboard Select
    {0x78,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x78  Keyboard Stop
    {0x79,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x79  Keyboard Again
    {0x7A,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x7A  Keyboard Undo
    {0x7B,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x7B  Keyboard Cut
    {0x7C,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x7C  Keyboard Copy
    {0x7D,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x7D  Keyboard Paste
    {0x7E,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x7E  Keyboard Find
    {0x7F,        SCAN_MUTE,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x7F  Keyboard Mute
    {0x80,        SCAN_VOLUME_UP,     0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x80  Keyboard Volume Up
    {0x81,        SCAN_VOLUME_DOWN,   0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x81  Keyboard Volume Dn
    {0x82,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x82  Keyboard Locking Caps Lock
    {0x83,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x83  Keyboard Locking Num Lock
    {0x84,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x84  Keyboard Locking Scroll Lock
    {0x85,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x85     Keyboard Comma
    {0x86,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x86     Keyboard Equal Sign
    {0x87,        SCAN_NULL,          '\\',               '_',                EfiKeyB0,          0x73,       0,                         0},                        // 0x87     Keyboard Int'l 1 (Ro)
    {0x88,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        // 0x88     Keyboard Int'l 2
    {0x89,        SCAN_NULL,          0xA5,               '|',                EfiKeyD13,         0x7D,       0,                         0},                        // 0x89     Keyboard Int'l 3 (Yen)
    {0x8A,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x8B,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x8C,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x8D,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x8E,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x8F,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x90,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x91,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x92,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x93,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x94,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x95,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x96,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x97,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x98,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x99,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x9A,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x9B,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x9C,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x9D,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x9E,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x9F,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xA0,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xA1,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xA2,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xA3,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xA4,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0x00,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xA6,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xA7,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xA8,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xA9,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xAA,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xAB,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xAC,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xAD,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xAE,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xAF,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xB0,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xB1,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xB2,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xB3,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xB4,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xB5,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xB6,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xB7,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xB8,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xB9,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xBA,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xBB,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xBC,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xBD,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xBE,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xBF,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xC0,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xC1,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xC2,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xC3,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xC4,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xC5,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xC6,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xC7,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xC8,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xC9,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xCA,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xCB,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xCC,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xCD,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xCE,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xCF,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xD0,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xD1,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xD2,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xD3,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xD4,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xD5,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xD6,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xD7,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xD8,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xD9,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xDA,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xDB,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xDC,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xDD,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xDE,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xDF,        SCAN_NULL,          0x00,               0x00,               0,                 0x00,       0,                         0},                        //
    {0xE0,        SCAN_NULL,          0x00,               0x00,              EfiKeyLCtrl,        0x00,       EFI_LEFT_CONTROL_PRESSED,  0},                        // 0xE0     LeftControl
    {0xE1,        SCAN_NULL,          0x00,               0x00,              EfiKeyLShift,       0x00,       EFI_LEFT_SHIFT_PRESSED,    0},                        // 0xE1     LeftShift
    {0xE2,        SCAN_NULL,          0x00,               0x00,              EfiKeyLAlt,         0x00,       EFI_LEFT_ALT_PRESSED,      0},                        // 0xE2     LeftAlt
    {0xE3,        SCAN_NULL,          0x00,               0x00,              EfiKeyA0,           0x00,       EFI_LEFT_LOGO_PRESSED,     0},                        // 0xE3     Left GUI
    {0xE4,        SCAN_NULL,          0x00,               0x00,              EfiKeyRCtrl,        0x00,       EFI_RIGHT_CONTROL_PRESSED, 0},                        // 0xE4     RightControl
    {0xE5,        SCAN_NULL,          0x00,               0x00,              EfiKeyRShift,       0x00,       EFI_RIGHT_SHIFT_PRESSED,   0},                        // 0xE5     RightShift
    {0xE6,        SCAN_NULL,          0x00,               0x00,              EfiKeyA2,           0x00,       EFI_RIGHT_ALT_PRESSED,     0},                        // 0xE6     RightAlt
    {0xE7,        SCAN_NULL,          0x00,               0x00,              EfiKeyA3,           0x00,       EFI_RIGHT_LOGO_PRESSED,    0}                         // 0xE7     Right GUI
};

/**
    Initialize the key buffer

    @param KeyBuf    - Points to the Hid key buffer structure

    @retval VOID

**/
VOID
HidKeyBufferInit (
    IN      HID_KEY_BUFFER      *KeyBuf
    )
{
    SetMem (KeyBuf, sizeof (HID_KEY_BUFFER), 0);
}

/**
    Check whether the key buffer is empty

    @param KeyBuffer    - Points to the Hid key buffer structure

    @retval TRUE        - The buffer is empty
    @retval FALSE       - The buffer is not empty

**/
BOOLEAN
HidKeyBufferIsEmpty (
    IN      HID_KEY_BUFFER      *KeyBuf
    )
{
    return (KeyBuf->Head == KeyBuf->Tail);
}

/**

    Check whether Keyboard buffer is full.

    @param KeyBuf    - Points to the Hid key buffer structure

    @retval TRUE     - The buffer is full
    @retval FALSE    - The buffer is not full

**/
BOOLEAN
HidKeyBufferIsFull (
    IN      HID_KEY_BUFFER      *KeyBuf
    )
{
    return ((KeyBuf->Tail + 1) % HID_MAX_KB_BUFFER) == KeyBuf->Head;
}


/**
    Pop a key code off from the hid key buffer.

    @param KeyBuffer    - Points to the key buffer structure
    @param Key          - Points to the buffer thar contains a hid key structure

    @retval EFI_NOT_READY - if key buffer is empty, nothing to pops
    @retval EFI_SUCCESS   - Success.

**/
EFI_STATUS
HidKeyBufferPop (
    IN      HID_KEY_BUFFER      *KeyBuf,
    IN      HID_KEY             *Key
    )
{
    if (HidKeyBufferIsEmpty(KeyBuf)) {
        return EFI_NOT_READY;
    }

    Key->KeyCode = KeyBuf->Buffer[KeyBuf->Head].KeyCode;
    Key->Pressed = KeyBuf->Buffer[KeyBuf->Head].Pressed;
    KeyBuf->Head = (KeyBuf->Head + 1) % HID_MAX_KB_BUFFER;

    return EFI_SUCCESS;
}

/**
    Push a key to key buffer.

    @param KeyBuffer    - Points to the Hid key buffer structure
    @param Key          - The key to be inserted

    @retval VOID

**/
VOID
HidKeyBufferPush (
    IN      HID_KEY_BUFFER      *KeyBuf,
    IN      HID_KEY             *Key
    )
{
    HID_KEY         PopKey;
    if (HidKeyBufferIsFull(KeyBuf)) {
        HidKeyBufferPop(KeyBuf, &PopKey);
    }

    KeyBuf->Buffer[KeyBuf->Tail].KeyCode = Key->KeyCode;
    KeyBuf->Buffer[KeyBuf->Tail].Pressed = Key->Pressed;
    KeyBuf->Tail = (KeyBuf->Tail + 1) % HID_MAX_KB_BUFFER;
}


/**
    Timer event handler for repeat key.

    @param Event    - Event that caused this function to be called
         Context    - Context of the event

    @retval VOID

**/
VOID
HidKeyRepeatEvent (
    IN      EFI_EVENT   Event,
    IN      VOID        *Context
    )
{
    HID_KB_DEV              *HidKbDev = (HID_KB_DEV *)Context;

    if (HidKbDev->RepeatKey.Pressed) {
        HidKeyBufferPush (&HidKbDev->HidKeyBuffer, &HidKbDev->RepeatKey);
        gBS->SetTimer (
                HidKbDev->HidKeyRepeatEvent,
                TimerRelative,
                HID_KB_REPEAT_RATE
                );
    }
}

/**
    Create a timer event handler to service repeat key.

    @param UsbKbd    - Points to HID_KB_DEV instance

    @retval EFI_SUCCESS

**/
EFI_STATUS
CreateHidKeyRepeatEvent (
    HID_KB_DEV          *HidKbDev
    )
{
    EFI_STATUS          Status;

    Status = gBS->CreateEvent (
            EVT_TIMER | EVT_NOTIFY_SIGNAL,
            TPL_NOTIFY,
            HidKeyRepeatEvent,
            HidKbDev,
            &HidKbDev->HidKeyRepeatEvent
            );

    if (EFI_ERROR (Status)) {
        return Status;
    }

    Status = gBS->SetTimer (
            HidKbDev->HidKeyRepeatEvent,
            TimerRelative,
            HID_KB_REPEAT_DELAY
            );

    return Status;
}

/**
    Cancels the timer event for service repeat key.

    @param HidKbDev    - Points to HID_KB_DEV instance

    @retval VOID

**/
VOID
CancleHidKeyRepeatEvent (
    IN  HID_KB_DEV          *HidKbDev
    )
{
    if (HidKbDev->HidKeyRepeatEvent) {
        gBS->CloseEvent(HidKbDev->HidKeyRepeatEvent);
        HidKbDev->HidKeyRepeatEvent = NULL;
    }
}

/**
    Converts HID key code to EFI key Code

    @param HidKbDev    - Points to HID_KB_DEV instance
           HidKey      - Indicates the HID key that will be interpreted.
           EfiKey      - A pointer to a buffer that is filled in with
                         the keystroke information for the key that was pressed.

    @retval EFI_SUCCESS, EFI_NOT_READY

**/
EFI_STATUS
HidKeyToEfiKey (
    IN      HID_KB_DEV          *HidKbDev,
    IN      HID_KEY             *HidKey,
    OUT     EFI_INPUT_KEY       *EfiKey
    )
{
    UINT8                   HidKeyCode;
    UINT32                  KeyShiftState;
    EFI_KEY_TOGGLE_STATE    KeyToggleState;
    HID_KEY_MAP             *HidKeyMap;

    HidKeyCode     = HidKey->KeyCode;
    HidKeyMap      = &gHidKeyMapTbl[HidKeyCode];
    KeyShiftState  = HidKbDev->KeyState.KeyShiftState;
    KeyToggleState = HidKbDev->KeyState.KeyToggleState;

    EfiKey->ScanCode    = HidKeyMap->ScanCode;
    EfiKey->UnicodeChar = HidKeyMap->Unicode;

    //
    // When encountering Ctrl + Alt + Del, then warm reset.
    //
    if ((gHidKeyMapTbl[HidKeyCode].ScanCode == SCAN_DELETE) &&
            (HidKbDev->KeyState.KeyShiftState & (EFI_RIGHT_CONTROL_PRESSED | EFI_LEFT_CONTROL_PRESSED)) &&
            (HidKbDev->KeyState.KeyShiftState & (EFI_RIGHT_ALT_PRESSED | EFI_LEFT_ALT_PRESSED))) {

        //gRT->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
        gBS->SignalEvent (HidKbDev->ResetSystemEvent);
        return EFI_SUCCESS;
    }

    //
    // Right Shift and Left Shift Key handle
    //
    if (KeyShiftState & (EFI_RIGHT_SHIFT_PRESSED | EFI_LEFT_SHIFT_PRESSED)) {
        EfiKey->UnicodeChar = HidKeyMap->ShiftedUnicode;

        // If a class of printable characters that are normally
        // adjusted by shift modifiers (e.g. Shift Key + "f" key)
        // would be presented solely as a KeyData.Key.UnicodeChar
        // without the associated shift state.
        if (HidKeyMap->ShiftedUnicode != HidKeyMap->Unicode) {
            if (HidKeyMap->ScanCode == SCAN_NULL || KeyToggleState & EFI_NUM_LOCK_ACTIVE) {
                HidKbDev->NewKeyState.KeyShiftState &= ~(EFI_RIGHT_SHIFT_PRESSED | EFI_LEFT_SHIFT_PRESSED);
            }
        }
    }

    //
    // CapsLock key handle
    //
    if (KeyToggleState & EFI_CAPS_LOCK_ACTIVE) {
        if (EfiKey->UnicodeChar >= 'a' && EfiKey->UnicodeChar <= 'z') {
            EfiKey->UnicodeChar = HidKeyMap->ShiftedUnicode;
        } else if (EfiKey->UnicodeChar >= 'A' && EfiKey->UnicodeChar <= 'Z') {
            EfiKey->UnicodeChar = HidKeyMap->Unicode;
        }
    }

    //
    // NumLock led on handle
    //
    if (EfiKey->ScanCode != SCAN_NULL && EfiKey->UnicodeChar != SCAN_NULL) {
        if (KeyToggleState & EFI_NUM_LOCK_ACTIVE) {
            EfiKey->ScanCode = SCAN_NULL;
        } else {
            EfiKey->UnicodeChar = CHAR_NULL;
        }
    }

    //
    // Numlock led on and press keypad number 5 handle
    //
    if (!(KeyToggleState & EFI_NUM_LOCK_ACTIVE) &&
        HidKeyMap->EfiKey == EfiKeyFive) {
        EfiKey->UnicodeChar = CHAR_NULL;
    }

    if (EfiKey->ScanCode == SCAN_NULL && EfiKey->UnicodeChar == CHAR_NULL) {
        if (!HidKbDev->IsSupportPartialKey) {
            return EFI_NOT_READY;
        }
    }

    return EFI_SUCCESS;
}

/**
    Set HID Keyboard LED event function

    @param  Event        Event to be signaled when there's input from device.
    @param  Context      Points to HID_KB_DEV instance.

    @retval None

**/
VOID
HidKbLedSet (
    IN EFI_EVENT   Event,
    IN VOID        *Context
    )
{
    HID_KB_DEV               *HidKbDev;
    AMI_HID_IO               *HidIo;
    UINT8                    ReportId;
    UINT8                    Buffer[2];

    HidKbDev  = (HID_KB_DEV*) Context;
    HidIo     = HidKbDev->HidDevice->AmiHidService->HidIo;
    ReportId  = HidKbDev->HidDevice->ReportId;
    Buffer[0] = ReportId;
    Buffer[1] = *((UINT8*)&HidKbDev->KbLedMap);

    HidIo->SendingOutputReport(
            HidIo,
            Buffer,
            2
            );

}

/**
    When encounter Ctrl + Alt + Del, reset the system

    @param  Event        Event to be signaled when there's input from device.
    @param  Context      Points to HID_KB_DEV instance.

    @retval None

**/
VOID
HidKbResetSystemFn (
    IN EFI_EVENT   Event,
    IN VOID        *Context
    )
{
    gRT->ResetSystem(EfiResetWarm, EFI_SUCCESS, 0, NULL);
}

/**
 *
    Check the current key is shift modifier key.

    @param HidKey      - Indicates the HID key that will be parsered.

    @retval TRUE  - The key is modifier key.
            FALSE - The key is not modifier key.

**/
BOOLEAN
HidKeyIsShiftModifier (
    IN      HID_KEY             *HidKey
    )
{
    switch (HidKey->KeyCode) {
        case HID_KEYBOARD_LEFT_CTRL:
        case HID_KEYBOARD_LEFT_SHIFT:
        case HID_KEYBOARD_LEFT_ALT:
        case HID_KEYBOARD_LEFT_GUI:
        case HID_KEYBOARD_RIGHT_CTRL:
        case HID_KEYBOARD_RIGHT_SHIFT:
        case HID_KEYBOARD_RIGHT_ALT:
        case HID_KEYBOARD_RIGHT_GUI:
        case HID_KEYBOARD_SYS_REQ_KEY:
        case HID_KEYBOARD_MEMU_KEY:
        case HID_KEYBOARD_CAPS_LOCK:
        case HID_KEYBOARD_SCROLL_LOCK:
        case HID_KEYBOARD_NUM_LOCK:
            return TRUE;

        default:
            return FALSE;
    }
}

/**
    Check the current key state.

    @param HidKbDev    - Points to HID_KB_DEV instance
           HidKey      - Indicates the HID key that will be parsered.

    @retval VOID

**/
VOID
HidCheckKeyState (
    IN      HID_KB_DEV          *HidKbDev,
    IN      HID_KEY             *HidKey
    )
{
    switch (HidKey->KeyCode) {
        case HID_KEYBOARD_LEFT_CTRL:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyShiftState |= EFI_LEFT_CONTROL_PRESSED;
            } else {
                HidKbDev->KeyState.KeyShiftState &= ~EFI_LEFT_CONTROL_PRESSED;
            }
            break;

        case HID_KEYBOARD_LEFT_SHIFT:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyShiftState |= EFI_LEFT_SHIFT_PRESSED;
            } else {
                HidKbDev->KeyState.KeyShiftState &= ~EFI_LEFT_SHIFT_PRESSED;
            }
            break;

        case HID_KEYBOARD_LEFT_ALT:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyShiftState |= EFI_LEFT_ALT_PRESSED;
            } else {
                HidKbDev->KeyState.KeyShiftState &= ~EFI_LEFT_ALT_PRESSED;
            }
            break;

        case HID_KEYBOARD_LEFT_GUI:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyShiftState |= EFI_LEFT_LOGO_PRESSED;
            } else {
                HidKbDev->KeyState.KeyShiftState &= ~EFI_LEFT_LOGO_PRESSED;
            }
            break;

        case HID_KEYBOARD_RIGHT_CTRL:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyShiftState |= EFI_RIGHT_CONTROL_PRESSED;
            } else {
                HidKbDev->KeyState.KeyShiftState &= ~EFI_RIGHT_CONTROL_PRESSED;
            }
            break;

        case HID_KEYBOARD_RIGHT_SHIFT:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyShiftState |= EFI_RIGHT_SHIFT_PRESSED;
            } else {
                HidKbDev->KeyState.KeyShiftState &= ~EFI_RIGHT_SHIFT_PRESSED;
            }
            break;

        case HID_KEYBOARD_RIGHT_ALT:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyShiftState |= EFI_RIGHT_ALT_PRESSED;
            } else {
                HidKbDev->KeyState.KeyShiftState &= ~EFI_RIGHT_ALT_PRESSED;
            }
            break;

        case HID_KEYBOARD_RIGHT_GUI:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyShiftState |= EFI_RIGHT_LOGO_PRESSED;
            } else {
                HidKbDev->KeyState.KeyShiftState &= ~EFI_RIGHT_LOGO_PRESSED;
            }
            break;

        case HID_KEYBOARD_SYS_REQ_KEY:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyShiftState |= EFI_SYS_REQ_PRESSED;
            } else {
                HidKbDev->KeyState.KeyShiftState &= ~EFI_SYS_REQ_PRESSED;
            }
            break;

        case HID_KEYBOARD_MEMU_KEY:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyShiftState |= EFI_MENU_KEY_PRESSED;
            } else {
                HidKbDev->KeyState.KeyShiftState &= ~EFI_MENU_KEY_PRESSED;
            }
            break;

        case HID_KEYBOARD_CAPS_LOCK:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyToggleState ^= EFI_CAPS_LOCK_ACTIVE;
                HidKbDev->KbLedMap.CapsLock ^= 1;
                gBS->SignalEvent (HidKbDev->HidLedEvent);
            }
            break;

        case HID_KEYBOARD_SCROLL_LOCK:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyToggleState ^= EFI_SCROLL_LOCK_ACTIVE;
                HidKbDev->KbLedMap.ScrollLock ^= 1;
                gBS->SignalEvent (HidKbDev->HidLedEvent);
            }
            break;

        case HID_KEYBOARD_NUM_LOCK:
            if (HidKey->Pressed) {
                HidKbDev->KeyState.KeyToggleState ^= EFI_NUM_LOCK_ACTIVE;
                HidKbDev->KbLedMap.NumLock ^= 1;
                gBS->SignalEvent (HidKbDev->HidLedEvent);
            }
            break;
    }

    if (HidKbDev->IsSupportPartialKey) {
        HidKbDev->KeyState.KeyToggleState |= EFI_KEY_STATE_EXPOSED;
    }

    CopyMem (&HidKbDev->NewKeyState, &HidKbDev->KeyState, sizeof (EFI_KEY_STATE));
}

/**

    Check is the key been registered

    @param  RegKeyData            A pointer to a buffer that is filled in with the keystroke
                                  state data for the key that was registered.
    @param  InputKeyData          A pointer to a buffer that is filled in with the keystroke
                                  state data for the key that was pressed.

    @retval TRUE                  Key be pressed matches a registered key.
    @retval FLASE                 Match failed.

**/
BOOLEAN
HidKeyIsRegistered (
    IN      EFI_KEY_DATA        *RegsiteredData,
    IN      EFI_KEY_DATA        *InputKeyData
    )
{
    ASSERT (RegsiteredData != NULL && InputKeyData != NULL);

    if ((RegsiteredData->Key.ScanCode == 0) && (RegsiteredData->Key.UnicodeChar == 0) &&
            (RegsiteredData->KeyState.KeyShiftState == 0) && (RegsiteredData->KeyState.KeyToggleState == 0)) {
        return TRUE;
    }

    if ((RegsiteredData->Key.ScanCode != InputKeyData->Key.ScanCode) ||
            (RegsiteredData->Key.UnicodeChar != InputKeyData->Key.UnicodeChar)) {
        return FALSE;
    }

    //
    // Assume KeyShiftState/KeyToggleState = 0 in Registered key data means these state could be ignored.
    //
    if (RegsiteredData->KeyState.KeyShiftState != 0 &&
            RegsiteredData->KeyState.KeyShiftState != InputKeyData->KeyState.KeyShiftState) {
        return FALSE;
    }
    if (RegsiteredData->KeyState.KeyToggleState != 0 &&
            RegsiteredData->KeyState.KeyToggleState != InputKeyData->KeyState.KeyToggleState) {
        return FALSE;
    }
    return TRUE;
}

/**

    Free the resource allocated by Hid Keyboard instance

    @param HidKbDev    - Points to HID_KB_DEV instance

    @retval VOID
**/

VOID
HidKbFreeResource (
    IN      HID_KB_DEV          *HidKbDev
    )
{
    KEYBOARD_CONSOLE_IN_EX_NOTIFY       *CurrentNotify;
    LIST_ENTRY                          *Link = NULL;
    LIST_ENTRY                          *NotifyList = NULL;
    UINTN                               Index;

    if (HidKbDev) {
        if (HidKbDev->SimpleInput.WaitForKey) {
            gBS->CloseEvent(HidKbDev->SimpleInput.WaitForKey);
        }

        if (HidKbDev->SimpleInputEx.WaitForKeyEx) {
            gBS->CloseEvent(HidKbDev->SimpleInputEx.WaitForKeyEx);
        }

        if (HidKbDev->HidLedEvent) {
            gBS->CloseEvent(HidKbDev->HidLedEvent);
        }

        if (HidKbDev->ResetSystemEvent) {
            gBS->CloseEvent(HidKbDev->ResetSystemEvent);
        }

        NotifyList = &HidKbDev->NotifyList;
        while (!IsListEmpty (NotifyList)) {
            Link = GetFirstNode(NotifyList);
            CurrentNotify = CR (
                    Link,
                    KEYBOARD_CONSOLE_IN_EX_NOTIFY,
                    NotifyEntry,
                    HID_KB_CONSOLE_IN_EX_NOTIFY_SIGNATURE
                    );

            gBS->CloseEvent (CurrentNotify->KeyNotifyProcessEvent);
            RemoveEntryList(&CurrentNotify->NotifyEntry);
            FreePool(CurrentNotify);
            CurrentNotify = NULL;
        }


        //
        // Release previous keycode array
        //
        for (Index = 0; Index < MAX_KEY_FIELDS; Index++) {
            if (HidKbDev->PrevKeyCodeArray[Index]) {
                FreePool(HidKbDev->PrevKeyCodeArray[Index]);
                HidKbDev->PrevKeyCodeArray[Index] = NULL;
            }
        }
    }
}

/**
    Receive the data then get key code to push into keyboard
    buffer

    @param[in] Context - Struct for HID_KB_DEV
    @param[in] Data - Read data from HID device

    @retval NONE

**/
VOID
HidProcessSimpleTextInData (
    IN     VOID                       *Context,
    IN     UINT8                      *Data
    )
{
    HID_REPORT_FIELD        *KeyCodeField;
    HID_REPORT_FIELD        *ModKeyCodeField;
    HID_KB_DEV              *HidKeyboardDev = (HID_KB_DEV *)Context;
    HID_KEY                 HidKey;
    UINT8                   *Start;
    UINT8                   *KeyCode;
    UINT8                   *PrevKeyCode;
    UINT8                   *ModKeyCode;
    UINT8                   *PrevModKeyCode;
    UINTN                   Index;
    UINTN                   KeyCodeCount;
    UINTN                   ModKeyCodeCount;

    Start = Data;

    ModKeyCodeField = HidKeyboardDev->KeyFiled[MOD_KEY_FIELD];
    ModKeyCode      = Start + (ModKeyCodeField->ReportOffset / 8);
    PrevModKeyCode  = HidKeyboardDev->PrevKeyCodeArray[MOD_KEY_FIELD];
    ModKeyCodeCount = sizeof(gHidKbMod) / sizeof (HID_KB_MOD_TBL);

    KeyCodeField = HidKeyboardDev->KeyFiled[GENERAL_KEY_FIELD];
    KeyCode      = Start + (KeyCodeField->ReportOffset / 8);
    KeyCodeCount = (KeyCodeField->ReportSize * KeyCodeField->ReportCount) / 8;
    PrevKeyCode  = HidKeyboardDev->PrevKeyCodeArray[GENERAL_KEY_FIELD];

    //
    // Handle modifier shift key's situation
    //
    for (Index = 0; Index < ModKeyCodeCount; Index++) {
        //
        // if current modifier shift key state not equal previos,
        // push the current key state to keyboard buffer.
        //
        if ((*ModKeyCode & gHidKbMod[Index].MaskBit) != (*PrevModKeyCode & gHidKbMod[Index].MaskBit)) {
            HidKey.KeyCode = gHidKbMod[Index].ModKeyCode;
            HidKey.Pressed = (BOOLEAN)(*ModKeyCode & gHidKbMod[Index].MaskBit);
            HidKeyBufferPush (
                    &HidKeyboardDev->HidKeyBuffer,
                    &HidKey
                    );
        }
    }

    for (Index = 0; Index < KeyCodeCount; Index++) {
        //
        // General key's release processed.
        // Step 1. To check the key code is valid or not.
        //         0x00 ~ 0x03 is invalid key code.
        // Step 2. If previous specified keycode is not in current key code array list,
        //         that indicated the key is released.
        //
        if (PrevKeyCode[Index] > 0x03 && !ScanMem8(KeyCode, KeyCodeCount, PrevKeyCode[Index])) {
            HidKey.KeyCode = PrevKeyCode[Index];
            HidKey.Pressed = FALSE;
            HidKeyBufferPush (&HidKeyboardDev->HidKeyBuffer, &HidKey);

            //
            // if key is released, reset the Hid repeat key and
            // cancel the repeat key event.
            //
            SetMem (&HidKeyboardDev->RepeatKey, sizeof(HID_KEY), 0);
            CancleHidKeyRepeatEvent(HidKeyboardDev);
        }

        //
        // General key's press processed.
        // Step 1. To check the key code is valid or not.
        //         0x00 ~ 0x03 is invalid key code.
        // Step 2. If current specified keycode is not in previous key code array list,
        //         that indicated the key is pressed.
        //
        if (KeyCode[Index] > 0x03 && !ScanMem8(PrevKeyCode, KeyCodeCount, KeyCode[Index])) {
            HidKey.KeyCode = KeyCode[Index];
            HidKey.Pressed = TRUE;
            HidKeyBufferPush (&HidKeyboardDev->HidKeyBuffer, &HidKey);

            if ((KeyCode[Index] != HID_KEYBOARD_CAPS_LOCK)   &&
                (KeyCode[Index] != HID_KEYBOARD_SCROLL_LOCK) &&
                (KeyCode[Index] != HID_KEYBOARD_NUM_LOCK)) {
                //
                // Start repaet key event
                //
                CopyMem (
                        &HidKeyboardDev->RepeatKey,
                        &HidKey,
                        sizeof(HID_KEY)
                        );
                CancleHidKeyRepeatEvent(HidKeyboardDev);
                CreateHidKeyRepeatEvent(HidKeyboardDev);
            }
        }
    }

    CopyMem (PrevModKeyCode, ModKeyCode, 1);
    CopyMem (PrevKeyCode, KeyCode, KeyCodeCount);
}

/**
    Reset the input device and optionally run diagnostics


    @param  This                 Protocol instance pointer.
    @param  ExtendedVerification Driver may perform diagnostics on reset.

    @retval EFI_SUCCESS          The device was reset.
    @retval EFI_DEVICE_ERROR     The device is not functioning properly and could not be reset.

**/
EFI_STATUS
EFIAPI
HidKeyboardReset (
  IN  EFI_SIMPLE_TEXT_INPUT_PROTOCOL   *This,
  IN  BOOLEAN                          ExtendedVerification
  )
{
    EFI_STATUS          Status = EFI_SUCCESS;
    HID_KB_DEV          *HidKeyboardDev = HID_KB_DEV_FROM_THIS(This, SimpleInput);
    // AMI_HID_IO          *HidIo;

    // HidIo = HidKeyboardDev->HidDevice->AmiHidService->HidIo;

    //
    // Non Exhaustive reset: only reset private data structures.
    //
    if (!ExtendedVerification) {
        HidKeyBufferInit(&HidKeyboardDev->HidKeyBuffer);
        CancleHidKeyRepeatEvent(HidKeyboardDev);
        return EFI_SUCCESS;
    }

    //
    // Exhaustive reset
    //
    SetMem (&HidKeyboardDev->KeyState, sizeof (EFI_KEY_STATE), 0);
    SetMem (&HidKeyboardDev->KbLedMap, sizeof (HID_LED_MAP), 0);
    gBS->SignalEvent (HidKeyboardDev->HidLedEvent);
    HidKeyBufferInit(&HidKeyboardDev->HidKeyBuffer);
    CancleHidKeyRepeatEvent(HidKeyboardDev);

    return Status;
}

/**
    Reads the next keystroke from the input device.

    @param  This                 The EFI_SIMPLE_TEXT_INPUT_PROTOCOL instance.
    @param  Key                  A pointer to a buffer that is filled in with the keystroke
                                 information for the key that was pressed.

    @retval EFI_SUCCESS          The keystroke information was returned.
    @retval EFI_NOT_READY        There was no keystroke data availiable.
    @retval EFI_DEVICE_ERROR     The keystroke information was not returned due to
                                 hardware errors.

**/
EFI_STATUS
EFIAPI
HidKeyboardReadKeyStroke (
  IN  EFI_SIMPLE_TEXT_INPUT_PROTOCOL   *This,
  OUT EFI_INPUT_KEY                    *Key
  )
{
    HID_KB_DEV          *HidKbDev = HID_KB_DEV_FROM_THIS(This, SimpleInput);
    HID_KEY             HidKey;
    EFI_INPUT_KEY       EfiInputKey;
    EFI_STATUS          Status;

    while (TRUE) {
        Status = HidKeyBufferPop (&HidKbDev->HidKeyBuffer, &HidKey);
        if (EFI_ERROR (Status)) {
            return Status;
        }

        if (HidKeyIsShiftModifier (&HidKey)) {
            HidCheckKeyState (HidKbDev, &HidKey);
            continue;
        }

        if (!HidKey.Pressed) {
            continue;
        }

        Status = HidKeyToEfiKey (HidKbDev, &HidKey, &EfiInputKey);
        if (EFI_ERROR (Status)) {
            continue;
        }

        CopyMem (Key, &EfiInputKey, sizeof (EFI_INPUT_KEY));
        return EFI_SUCCESS;
    }
}

/**
    Resets the input device hardware.

    The Reset() function resets the input device hardware. As part
    of initialization process, the firmware/device will make a quick
    but reasonable attempt to verify that the device is functioning.
    If the ExtendedVerification flag is TRUE the firmware may take
    an extended amount of time to verify the device is operating on
    reset. Otherwise the reset operation is to occur as quickly as
    possible. The hardware verification process is not defined by
    this specification and is left up to the platform firmware or
    driver to implement.

    @param This                 A pointer to the EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL instance.

    @param ExtendedVerification Indicates that the driver may perform a more exhaustive
                                verification operation of the device during reset.

    @retval EFI_SUCCESS         The device was reset.
    @retval EFI_DEVICE_ERROR    The device is not functioning correctly and could not be reset.

**/
EFI_STATUS
EFIAPI
HidKeyboardResetEx (
    IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL  *This,
    IN BOOLEAN                            ExtendedVerification
    )
{
    EFI_STATUS          Status;
    HID_KB_DEV          *HidKeyboardDev = HID_KB_DEV_FROM_THIS(This, SimpleInputEx);
    // AMI_HID_IO          *HidIo;

    // HidIo = HidKeyboardDev->HidDevice->AmiHidService->HidIo;

    Status = HidKeyboardDev->SimpleInput.Reset(&HidKeyboardDev->SimpleInput, ExtendedVerification);
    if (EFI_ERROR (Status)) {
        return Status;
    }

    HidKeyboardDev->KeyState.KeyShiftState  = EFI_SHIFT_STATE_VALID;
    HidKeyboardDev->KeyState.KeyToggleState = EFI_TOGGLE_STATE_VALID;
    HidKeyboardDev->IsSupportPartialKey     = FALSE;

    return Status;
}

/**
    Reads the next keystroke from the input device.

    @param  This                   Protocol instance pointer.
    @param  KeyData                A pointer to a buffer that is filled in with the keystroke
                                 state data for the key that was pressed.

    @retval EFI_SUCCESS            The keystroke information was returned.
    @retval EFI_NOT_READY          There was no keystroke data available.
    @retval EFI_DEVICE_ERROR       The keystroke information was not returned due to
                                   hardware errors.
    @retval EFI_INVALID_PARAMETER  KeyData is NULL.

**/
EFI_STATUS
EFIAPI
HidKeyboardReadKeyStrokeEx (
    IN  EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL *This,
    OUT EFI_KEY_DATA                      *KeyData
    )
{
    EFI_STATUS                      Status;
    HID_KB_DEV                      *HidKbDev;
    HID_KEY                         HidKey;
    LIST_ENTRY                      *Link, *NotifyList;
    KEYBOARD_CONSOLE_IN_EX_NOTIFY   *CurrentNotify;
    HID_KEY_BUFFER                  *KeyBuffer;

    HidKbDev = HID_KB_DEV_FROM_THIS(This, SimpleInputEx);
    KeyBuffer = &HidKbDev->HidKeyBuffer;

    while (TRUE) {
        if (HidKeyBufferIsEmpty (KeyBuffer)) {
            if (HidKbDev->IsSupportPartialKey) {
                CopyMem (
                        &KeyData->KeyState,
                        &HidKbDev->KeyState,
                        sizeof (EFI_KEY_STATE)
                        );
            }

            ZeroMem (
                    &KeyData->Key,
                    sizeof(EFI_INPUT_KEY)
                    );
            return EFI_NOT_READY;
        }

        Status = HidKeyBufferPop (KeyBuffer, &HidKey);
        if (EFI_ERROR (Status)) {
            return Status;
        }

        if (HidKeyIsShiftModifier (&HidKey)) {
            HidCheckKeyState (HidKbDev, &HidKey);
            continue;
        }

        if (!HidKey.Pressed) {
            continue;
        }

        Status = HidKeyToEfiKey (HidKbDev, &HidKey, &KeyData->Key);
        if (EFI_ERROR (Status)) {
            continue;
        }

        CopyMem (&KeyData->KeyState, &HidKbDev->NewKeyState, sizeof (EFI_KEY_STATE));
        break;
    }

    //
    // Invoke notification function if exist
    //
    NotifyList = &HidKbDev->NotifyList;
    for (Link = GetFirstNode(NotifyList); !IsNull(NotifyList, Link); Link = GetNextNode(NotifyList, Link)) {
        CurrentNotify = CR (
                Link,
                KEYBOARD_CONSOLE_IN_EX_NOTIFY,
                NotifyEntry,
                HID_KB_CONSOLE_IN_EX_NOTIFY_SIGNATURE
                );
        if (HidKeyIsRegistered(&CurrentNotify->KeyData, KeyData)) {
            gBS->SignalEvent(CurrentNotify->KeyNotifyProcessEvent);
        }
    }

    return EFI_SUCCESS;
}

/**
    Set certain state for the input device.

    @param  This                    Protocol instance pointer.
    @param  KeyToggleState          A pointer to the EFI_KEY_TOGGLE_STATE to set the
                                    state for the input device.

    @retval EFI_SUCCESS             The device state was set appropriately.
    @retval EFI_DEVICE_ERROR        The device is not functioning correctly and could
                                    not have the setting adjusted.
    @retval EFI_UNSUPPORTED         The device does not support the ability to have its state set.
    @retval EFI_INVALID_PARAMETER   KeyToggleState is NULL.

**/
EFI_STATUS
EFIAPI
HidKeyboardSetState (
    IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL  *This,
    IN EFI_KEY_TOGGLE_STATE               *KeyToggleState
    )
{
    HID_KB_DEV          *HidKbDev = HID_KB_DEV_FROM_THIS(This, SimpleInputEx);

    if (KeyToggleState == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    if ((*KeyToggleState & EFI_TOGGLE_STATE_VALID) != EFI_TOGGLE_STATE_VALID) {
        return EFI_UNSUPPORTED;
    }

    //
    // Clear the LED state
    //
    ZeroMem (&HidKbDev->KbLedMap, sizeof (HID_LED_MAP));

    if ((*KeyToggleState & EFI_SCROLL_LOCK_ACTIVE) == (EFI_SCROLL_LOCK_ACTIVE)) {
        HidKbDev->KbLedMap.ScrollLock = 1;
    }

    if ((*KeyToggleState & EFI_NUM_LOCK_ACTIVE) == (EFI_NUM_LOCK_ACTIVE)) {
        HidKbDev->KbLedMap.NumLock = 1;
    }

    if ((*KeyToggleState & EFI_CAPS_LOCK_ACTIVE) == (EFI_CAPS_LOCK_ACTIVE)) {
        HidKbDev->KbLedMap.CapsLock = 1;
    }

    if ((*KeyToggleState & EFI_KEY_STATE_EXPOSED) == EFI_KEY_STATE_EXPOSED) {
        HidKbDev->IsSupportPartialKey = TRUE;
    }

    gBS->SignalEvent (HidKbDev->HidLedEvent);

    HidKbDev->KeyState.KeyToggleState = *KeyToggleState;

    return EFI_SUCCESS;
}

/**

    Handler function for WaitForKey event.

    @param  Event                 Event to be signaled when a key is pressed.
    @param  Context               Points to HID_KB_DEV instance.

    @retval VOID

**/
VOID
EFIAPI
HidKbWaitForKeyEvent (
  IN  EFI_EVENT               Event,
  IN  VOID                    *Context
  )
{
    EFI_STATUS          Status = EFI_SUCCESS;
    HID_KB_DEV          *HidKbDev;
    EFI_INPUT_KEY       Key;
    HID_KEY             HidKey;
    HID_KEY_BUFFER      *KeyBuffer;

    HidKbDev  = (HID_KB_DEV *) Context;
    KeyBuffer = &HidKbDev->HidKeyBuffer;

    while (!HidKeyBufferIsEmpty(&HidKbDev->HidKeyBuffer)) {
        CopyMem (
                &HidKey,
                &KeyBuffer->Buffer[KeyBuffer->Head],
                sizeof (HID_KEY)
                );

        if (HidKeyIsShiftModifier (&HidKey)) {
            HidCheckKeyState (HidKbDev, &HidKey);
            HidKeyBufferPop (KeyBuffer, &HidKey);
            continue;
        }

        Status = HidKeyToEfiKey (HidKbDev, &HidKey, &Key);
        if (EFI_ERROR (Status)) {
            HidKeyBufferPop (KeyBuffer, &HidKey);
            continue;
        }
        gBS->SignalEvent(Event);
        break;
    }
}

/**

    Handler function for WaitForKey event Ex.

    @param  Event                 Event to be signaled when a key is pressed.
    @param  Context               Points to HID_KB_DEV instance.

    @retval VOID

**/
VOID
EFIAPI
HidKbWaitForKeyEventEx (
  IN  EFI_EVENT               Event,
  IN  VOID                    *Context
  )
{
    HID_KB_DEV          *HidKbDev;
    HID_KEY_BUFFER      *KeyBuffer;

    HidKbDev  = (HID_KB_DEV *) Context;
    KeyBuffer = &HidKbDev->HidKeyBuffer;

    while (!HidKeyBufferIsEmpty(KeyBuffer)) {
        gBS->SignalEvent (Event);
        break;
    }
}


/**
    This function is called when registered key is pressed.

    @param Event    - Event that caused this function to be called
        Context    - Context of the event

    @retval VOID

**/
VOID
HidKeyNotifyCallback (
    IN      EFI_EVENT   Event,
    IN      VOID        *Context
    )
{
    KEYBOARD_CONSOLE_IN_EX_NOTIFY    *NotifyLink = (KEYBOARD_CONSOLE_IN_EX_NOTIFY*)Context;
    if (NotifyLink->KeyNotificationFn) {
        NotifyLink->KeyNotificationFn(&NotifyLink->KeyData);
    }
}

/**
    Register a notification function for a particular keystroke for the input device.

    @param  This                        Protocol instance pointer.
    @param  KeyData                     A pointer to a buffer that is filled in with the keystroke
                                        information data for the key that was pressed.
    @param  KeyNotificationFunction     Points to the function to be called when the key
                                        sequence is typed specified by KeyData.
    @param  NotifyHandle                Points to the unique handle assigned to the registered notification.

    @retval EFI_SUCCESS                 The notification function was registered successfully.
    @retval EFI_OUT_OF_RESOURCES        Unable to allocate resources for necessary data structures.
    @retval EFI_INVALID_PARAMETER       KeyData or NotifyHandle or KeyNotificationFunction is NULL.

**/
EFI_STATUS
EFIAPI
HidKeyboardRegisterKeyNotify (
  IN  EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL  *This,
  IN  EFI_KEY_DATA                       *KeyData,
  IN  EFI_KEY_NOTIFY_FUNCTION            KeyNotificationFunction,
  OUT EFI_HANDLE                         *NotifyHandle
  )
{
    EFI_STATUS                          Status = EFI_SUCCESS;
    HID_KB_DEV                          *HidKbDev;
    LIST_ENTRY                          *Link;
    LIST_ENTRY                          *NotifyList;
    KEYBOARD_CONSOLE_IN_EX_NOTIFY       *CurNotify;
    KEYBOARD_CONSOLE_IN_EX_NOTIFY       *NewNotify;

    if (KeyData == NULL || NotifyHandle == NULL || KeyNotificationFunction == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    HidKbDev = HID_KB_DEV_FROM_THIS (This, SimpleInputEx);

    //
    // Return EFI_SUCCESS if the (keyData, NotifycationFunction) is already registered.
    //
    NotifyList = &HidKbDev->NotifyList;
    for (Link = GetFirstNode(NotifyList); !IsNull(NotifyList, Link); Link = GetNextNode(NotifyList, Link)) {
        CurNotify = CR (
                Link,
                KEYBOARD_CONSOLE_IN_EX_NOTIFY,
                NotifyEntry,
                HID_KB_CONSOLE_IN_EX_NOTIFY_SIGNATURE
                );
        if (HidKeyIsRegistered (&CurNotify->KeyData, KeyData)) {
            if (CurNotify->KeyNotificationFn == KeyNotificationFunction) {
                *NotifyHandle = (EFI_HANDLE) CurNotify;
                return EFI_SUCCESS;
            }
        }
    }

    NewNotify = AllocateZeroPool(sizeof(KEYBOARD_CONSOLE_IN_EX_NOTIFY));
    if (NewNotify == NULL) {
        return EFI_OUT_OF_RESOURCES;
    }

    NewNotify->Signature            = HID_KB_CONSOLE_IN_EX_NOTIFY_SIGNATURE;
    NewNotify->KeyNotificationFn    = KeyNotificationFunction;
    CopyMem(&NewNotify->KeyData, KeyData, sizeof(EFI_KEY_DATA));
    Status = gBS->CreateEvent(
            EVT_NOTIFY_SIGNAL,
            TPL_CALLBACK,
            HidKeyNotifyCallback,
            NewNotify,
            &NewNotify->KeyNotifyProcessEvent
            );
    ASSERT_EFI_ERROR(Status);
    if (EFI_ERROR (Status)) {
        FreePool (NewNotify);
        return Status;
    }

    InsertTailList(&HidKbDev->NotifyList, &NewNotify->NotifyEntry);

    //
    // Child's handle will be the address linked list link in the record
    //
    *NotifyHandle = (EFI_HANDLE) NewNotify;

    return Status;
}

/**
    Remove a registered notification function from a particular keystroke.

    @param  This                      Protocol instance pointer.
    @param  NotificationHandle        The handle of the notification function being unregistered.

    @retval EFI_SUCCESS              The notification function was unregistered successfully.
    @retval EFI_INVALID_PARAMETER    The NotificationHandle is invalid
    @retval EFI_NOT_FOUND            Can not find the matching entry in database.

**/
EFI_STATUS
EFIAPI
HidKeyboardUnregisterKeyNotify (
  IN EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL  *This,
  IN EFI_HANDLE                         NotificationHandle
  )
{
    HID_KB_DEV                      *HidKbDev;
    LIST_ENTRY                      *Link, *NotifyList;
    KEYBOARD_CONSOLE_IN_EX_NOTIFY   *CurNotify;

    if (NotificationHandle == NULL) {
        return EFI_INVALID_PARAMETER;
    }

    HidKbDev = HID_KB_DEV_FROM_THIS(This, SimpleInputEx);

    //
    // Traverse notify list of HID keyboard and remove the entry of NotificationHandle.
    //
    NotifyList = &HidKbDev->NotifyList;
    for (Link = GetFirstNode(NotifyList); !IsNull(NotifyList, Link); Link = GetNextNode(NotifyList, Link)) {
        CurNotify = CR (
                Link,
                KEYBOARD_CONSOLE_IN_EX_NOTIFY,
                NotifyEntry,
                HID_KB_CONSOLE_IN_EX_NOTIFY_SIGNATURE
                );

        if (CurNotify == NotificationHandle) {
            gBS->CloseEvent (CurNotify->KeyNotifyProcessEvent);
            RemoveEntryList (&CurNotify->NotifyEntry);
            FreePool (CurNotify);
            return EFI_SUCCESS;
        }
    }

    return EFI_NOT_FOUND;
}

#ifdef AMI_KEYCODE_SUPPORT
/**
    Reads the next keystroke from the input device. This
    routine is a part of AmiEfiKeyCode protocol implementation.

    @param    This - A pointer to the AMI_EFIKEYCODE_PROTOCOL
                      instance.
              KeyData - A pointer to a buffer that is filled in with the keystroke
                        state data for the key that was pressed.

    @retval EFI_SUCCESS            The keystroke information was returned.
    @retval EFI_NOT_READY          There was no keystroke data available.
    @retval EFI_DEVICE_ERROR       The keystroke information was not returned due to
                                   hardware errors.
    @retval EFI_INVALID_PARAMETER  KeyData is NULL.


**/
EFI_STATUS
EFIAPI
HidKbKeycodeInReadEfiKey (
    IN    AMI_EFIKEYCODE_PROTOCOL       *This,
    OUT   AMI_EFI_KEY_DATA              *KeyData
)
{
    EFI_STATUS                      Status;
    HID_KB_DEV                      *HidKbDev;
    HID_KEY                         HidKey;
    LIST_ENTRY                      *Link;
    LIST_ENTRY                      *NotifyList;
    KEYBOARD_CONSOLE_IN_EX_NOTIFY   *CurrentNotify;
    HID_KEY_BUFFER                  *KeyBuffer;

    HidKbDev = HID_KB_DEV_FROM_THIS(This, KeycodeInput);
    KeyBuffer = &HidKbDev->HidKeyBuffer;

    while (TRUE) {
        if (HidKeyBufferIsEmpty (KeyBuffer)) {
            if (HidKbDev->IsSupportPartialKey) {
                CopyMem (
                        &KeyData->KeyState,
                        &HidKbDev->KeyState,
                        sizeof (EFI_KEY_STATE)
                        );
            }

            ZeroMem (
                    &KeyData->Key,
                    sizeof(EFI_INPUT_KEY)
                    );
            return EFI_NOT_READY;
        }

        Status = HidKeyBufferPop (KeyBuffer, &HidKey);
        if (EFI_ERROR (Status)) {
            return Status;
        }

        if (HidKeyIsShiftModifier (&HidKey)) {
            HidCheckKeyState (HidKbDev, &HidKey);
            continue;
        }

        if (!HidKey.Pressed) {
            continue;
        }

        Status = HidKeyToEfiKey (HidKbDev, &HidKey, &KeyData->Key);
        if (EFI_ERROR (Status)) {
            continue;
        }

        CopyMem (&KeyData->KeyState, &HidKbDev->NewKeyState, sizeof (EFI_KEY_STATE));
        KeyData->EfiKey             = gHidKeyMapTbl[HidKey.KeyCode].EfiKey;
        KeyData->EfiKeyIsValid      = KeyData->EfiKey ? 1 : 0;
        KeyData->PS2ScanCode        = gHidKeyMapTbl[HidKey.KeyCode].PS2ScanCode;
        KeyData->PS2ScanCodeIsValid = KeyData->PS2ScanCode ? 1 : 0;
        break;
    }

    //
    // Invoke notification function if exist
    //
    NotifyList = &HidKbDev->NotifyList;
    for (Link = GetFirstNode(NotifyList); !IsNull(NotifyList, Link); Link = GetNextNode(NotifyList, Link)) {
        CurrentNotify = CR (
                Link,
                KEYBOARD_CONSOLE_IN_EX_NOTIFY,
                NotifyEntry,
                HID_KB_CONSOLE_IN_EX_NOTIFY_SIGNATURE
                );

        if (HidKeyIsRegistered(&CurrentNotify->KeyData, (EFI_KEY_DATA*)KeyData)) {
            gBS->SignalEvent(CurrentNotify->KeyNotifyProcessEvent);
        }
    }

    return EFI_SUCCESS;
}
#endif

/**
    Tests to see if this driver supports a given controller. If a child device is provided,
    it further tests to see if this driver supports creating a handle for the specified child device.

    This function checks to see if the driver specified by This supports the device specified by
    ControllerHandle. Drivers will typically use the device path attached to
    ControllerHandle and/or the services from the bus I/O abstraction attached to
    ControllerHandle to determine if the driver supports ControllerHandle. This function
    may be called many times during platform initialization. In order to reduce boot times, the tests
    performed by this function must be very small, and take as little time as possible to execute. This
    function must not change the state of any hardware devices, and this function must be aware that the
    device specified by ControllerHandle may already be managed by the same driver or a
    different driver. This function must match its calls to AllocatePages() with FreePages(),
    AllocatePool() with FreePool(), and OpenProtocol() with CloseProtocol().
    Since ControllerHandle may have been previously started by the same driver, if a protocol is
    already in the opened state, then it must not be closed with CloseProtocol(). This is required
    to guarantee the state of ControllerHandle is not modified by this function.

    @param[in]  This                 A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  ControllerHandle     The handle of the controller to test. This handle
                                     must support a protocol interface that supplies
                                     an I/O abstraction to the driver.
    @param[in]  RemainingDevicePath  A pointer to the remaining portion of a device path.  This
                                     parameter is ignored by device drivers, and is optional for bus
                                     drivers. For bus drivers, if this parameter is not NULL, then
                                     the bus driver must determine if the bus controller specified
                                     by ControllerHandle and the child controller specified
                                     by RemainingDevicePath are both supported by this
                                     bus driver.

    @retval EFI_SUCCESS              The device specified by ControllerHandle and
                                     RemainingDevicePath is supported by the driver specified by This.
    @retval EFI_ALREADY_STARTED      The device specified by ControllerHandle and
                                     RemainingDevicePath is already being managed by the driver
                                     specified by This.
    @retval EFI_ACCESS_DENIED        The device specified by ControllerHandle and
                                     RemainingDevicePath is already being managed by a different
                                     driver or an application that requires exclusive access.
                                     Currently not implemented.
    @retval EFI_UNSUPPORTED          The device specified by ControllerHandle and
                                     RemainingDevicePath is not supported by the driver specified by This.
**/
EFI_STATUS
EFIAPI
AmiHidKeyboardSupported (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                Status;
    AMI_HID_DEVICE_PROTOCOL   *HidDevice;

    //
    // Get AmiHidService binding protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiHidDeviceProtocolGuid,
                    (VOID **)&HidDevice,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    gBS->CloseProtocol (
            Controller,
            &gAmiHidDeviceProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    //
    // check HidDevType is keyboard or not,
    // if already installed, return EFI_ALREADY_STARTED;
    //
    if (HidDevice->HidDevType != HID_DEV_TYPE_KEYBOARD) return EFI_UNSUPPORTED;
    //
    // check the SimpleTextInProtocol is onto AmiHidService->Controller,
    // if already installed, return EFI_ALREADY_STARTED;
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gEfiSimpleTextInProtocolGuid,
                    NULL,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_TEST_PROTOCOL
                    );

    if (!EFI_ERROR (Status)) {
        return EFI_ALREADY_STARTED;
    }

    return EFI_SUCCESS;
}

/**
    Install the related protocols for keyboard.
    1). EFI_SIMPLE_TEXT_INPUT_PROTOCOL
    2). EFI_SIMPLE_TEXT_INPUT_EX_PROTOCOL
    3). AMI_EFIKEYCODE_PROTOCOL

    @param[in]  This                 A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  Controller           The handle of the controller to start. This handle
                                     must support a protocol interface that supplies
                                     an I/O abstraction to the driver.
    @param[in]  DevicePath           A pointer to the remaining portion of a device path.  This
                                     parameter is ignored by device drivers, and is optional for bus
                                     drivers. For a bus driver, if this parameter is NULL, then handles
                                     for all the children of Controller are created by this driver.
                                     If this parameter is not NULL and the first Device Path Node is
                                     not the End of Device Path Node, then only the handle for the
                                     child device specified by the first Device Path Node of
                                     RemainingDevicePath is created by this driver.
                                     If the first Device Path Node of RemainingDevicePath is
                                     the End of Device Path Node, no child handle is created by this
                                     driver.
    @param[in]  HidKeyboardDev       A pointer to the HID_ABS_DEV instance.
    @param[in]  HidDevice            A pointer to the AMI_HID_DEVICE_PROTOCOL instance.

    @retval EFI_SUCCESS              Success to install keyboard protocol.
    @retval Others                   Fail to install keyboard protocol.

**/
EFI_STATUS
InstallKeyboardProtocol(
    IN  EFI_DRIVER_BINDING_PROTOCOL      *This,
    IN  EFI_HANDLE                       Controller,
    IN  EFI_DEVICE_PATH_PROTOCOL         *DevicePath,
    IN  HID_KB_DEV                       *HidKeyboardDev,
    IN  AMI_HID_DEVICE_PROTOCOL          *HidDevice
    )
{
    EFI_STATUS                Status;

    HidKeyboardDev->Signature                         = HID_KB_DEV_SIGNATURE;
    HidKeyboardDev->HidDevice                         = HidDevice;

    HidKeyboardDev->KeyState.KeyShiftState            = EFI_SHIFT_STATE_VALID;
    HidKeyboardDev->KeyState.KeyToggleState           = EFI_TOGGLE_STATE_VALID;

    //
    // Simple Input Protocol initialize
    //
    HidKeyboardDev->SimpleInput.Reset                 = HidKeyboardReset;
    HidKeyboardDev->SimpleInput.ReadKeyStroke         = HidKeyboardReadKeyStroke;
    Status = gBS->CreateEvent (
            EVT_NOTIFY_WAIT,
            TPL_NOTIFY,
            HidKbWaitForKeyEvent,
            HidKeyboardDev,
            &HidKeyboardDev->SimpleInput.WaitForKey);
    ASSERT_EFI_ERROR (Status);

    //
    // Simple InputEx Protocol initialize
    //
    HidKeyboardDev->SimpleInputEx.Reset               = HidKeyboardResetEx;
    HidKeyboardDev->SimpleInputEx.ReadKeyStrokeEx     = HidKeyboardReadKeyStrokeEx;
    HidKeyboardDev->SimpleInputEx.SetState            = HidKeyboardSetState;
    HidKeyboardDev->SimpleInputEx.RegisterKeyNotify   = HidKeyboardRegisterKeyNotify;
    HidKeyboardDev->SimpleInputEx.UnregisterKeyNotify = HidKeyboardUnregisterKeyNotify;
    InitializeListHead (&HidKeyboardDev->NotifyList);
    Status = gBS->CreateEvent (
            EVT_NOTIFY_WAIT,
            TPL_NOTIFY,
            HidKbWaitForKeyEventEx,
            HidKeyboardDev,
            &HidKeyboardDev->SimpleInputEx.WaitForKeyEx);
    ASSERT_EFI_ERROR (Status);

#ifdef AMI_KEYCODE_SUPPORT
    //
    // Ami Keycode Protocol iniailize
    //
    HidKeyboardDev->KeycodeInput.Reset               = HidKeyboardResetEx;
    HidKeyboardDev->KeycodeInput.ReadEfikey          = HidKbKeycodeInReadEfiKey;
    HidKeyboardDev->KeycodeInput.SetState            = HidKeyboardSetState;
    HidKeyboardDev->KeycodeInput.RegisterKeyNotify   = HidKeyboardRegisterKeyNotify;
    HidKeyboardDev->KeycodeInput.UnregisterKeyNotify = HidKeyboardUnregisterKeyNotify;
    Status = gBS->CreateEvent (
            EVT_NOTIFY_WAIT,
            TPL_NOTIFY,
            HidKbWaitForKeyEventEx,
            HidKeyboardDev,
            &HidKeyboardDev->KeycodeInput.WaitForKeyEx);
    ASSERT_EFI_ERROR (Status);
#endif

    Status = gBS->InstallMultipleProtocolInterfaces(
                &Controller,
                &gEfiSimpleTextInProtocolGuid, &HidKeyboardDev->SimpleInput,
                &gEfiSimpleTextInputExProtocolGuid, &HidKeyboardDev->SimpleInputEx,
#ifdef AMI_KEYCODE_SUPPORT
                &gAmiEfiKeycodeProtocolGuid, &HidKeyboardDev->KeycodeInput,
#endif
                NULL
                );

    ASSERT_EFI_ERROR (Status);

    DEBUG((DEBUG_INFO|DEBUG_ERROR, "InstallHidKeyboard: done (%r).\n", Status));

    return Status;
}

/**
    Starts a device controller or a bus controller.

    The Start() function is designed to be invoked from the EFI boot service ConnectController().
    As a result, much of the error checking on the parameters to Start() has been moved into this
    common boot service. It is legal to call Start() from other locations,
    but the following calling restrictions must be followed or the system behavior will not be deterministic.
    1. ControllerHandle must be a valid EFI_HANDLE.
    2. If RemainingDevicePath is not NULL, then it must be a pointer to a naturally aligned
       EFI_DEVICE_PATH_PROTOCOL.
    3. Prior to calling Start(), the Supported() function for the driver specified by This must
       have been called with the same calling parameters, and Supported() must have returned EFI_SUCCESS.

    @param[in]  This                 A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  ControllerHandle     The handle of the controller to start. This handle
                                     must support a protocol interface that supplies
                                     an I/O abstraction to the driver.
    @param[in]  RemainingDevicePath  A pointer to the remaining portion of a device path.  This
                                     parameter is ignored by device drivers, and is optional for bus
                                     drivers. For a bus driver, if this parameter is NULL, then handles
                                     for all the children of Controller are created by this driver.
                                     If this parameter is not NULL and the first Device Path Node is
                                     not the End of Device Path Node, then only the handle for the
                                     child device specified by the first Device Path Node of
                                     RemainingDevicePath is created by this driver.
                                     If the first Device Path Node of RemainingDevicePath is
                                     the End of Device Path Node, no child handle is created by this
                                     driver.

    @retval EFI_SUCCESS              The device was started.
    @retval EFI_DEVICE_ERROR         The device could not be started due to a device error.Currently not implemented.
    @retval EFI_OUT_OF_RESOURCES     The request could not be completed due to a lack of resources.
    @retval Others                   The driver failded to start the device.

**/
EFI_STATUS
EFIAPI
AmiHidKeyboardStart (
    IN EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN EFI_HANDLE                   Controller,
    IN EFI_DEVICE_PATH_PROTOCOL     *RemainingDevicePath
    )
{
    EFI_STATUS                Status;
    AMI_HID_DEVICE_PROTOCOL   *HidDevice;
    HID_KB_DEV                *HidKeyboardDev;
    AMI_HID_IO                *AmiHidIo;
    HID_REPORT_LIST           *HidReportList;
    UINT8                     ReportId;

    //
    // Get Ami gAmiHidServiceBindingProtocol binding protocol
    //
    Status = gBS->OpenProtocol (
                    Controller,
                    &gAmiHidDeviceProtocolGuid,
                    (VOID **)&HidDevice,
                    This->DriverBindingHandle,
                    Controller,
                    EFI_OPEN_PROTOCOL_BY_DRIVER
                    );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    AmiHidIo      = HidDevice->AmiHidService->HidIo;
    HidReportList = &HidDevice->AmiHidService->HidReportList;
    ReportId      = HidDevice->ReportId;

    //
    // Instances of Hid keyboard device private data
    //
    HidKeyboardDev = AllocateZeroPool(sizeof(HID_KB_DEV));
    if (HidKeyboardDev == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        goto ERROR;
    }

    Status = InstallKeyboardProtocol(This, Controller, RemainingDevicePath, HidKeyboardDev, HidDevice);
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    HidKeyboardDev->ReportId = ReportId;
    HidKeyboardDev->HidReport[INPUT_REPORT] = HidGetReportById (
            HidReportList,
            ReportId,
            INPUT_REPORT
            );
    HidKeyboardDev->HidReport[OUTPUT_REPORT] = HidGetReportById (
            HidReportList,
            ReportId,
            OUTPUT_REPORT
            );
    HidKeyboardDev->HidReport[FEATURE_REPORT] = HidGetReportById (
            HidReportList,
            ReportId,
            FEATURE_REPORT
            );

    HidKeyboardDev->KeyFiled[MOD_KEY_FIELD] = HidGetReportFieldByUsage (
                                                HidKeyboardDev->HidReport[INPUT_REPORT],
                                                SET_USAGE(HID_UP_KEYBOARD, HID_KEYBOARD_LEFT_CTRL)
                                                );
    HidKeyboardDev->PrevKeyCodeArray[MOD_KEY_FIELD] = AllocateZeroPool (
            HidKeyboardDev->KeyFiled[MOD_KEY_FIELD]->ReportSize
            );
    if (HidKeyboardDev->PrevKeyCodeArray[MOD_KEY_FIELD] == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        goto ERROR;
    }

    HidKeyboardDev->KeyFiled[GENERAL_KEY_FIELD] = HidGetReportFieldByUsage (
                                                HidKeyboardDev->HidReport[INPUT_REPORT],
                                                SET_USAGE(HID_UP_KEYBOARD, 0)
                                                );
    HidKeyboardDev->PrevKeyCodeArray[GENERAL_KEY_FIELD] = AllocateZeroPool (
            HidKeyboardDev->KeyFiled[GENERAL_KEY_FIELD]->ReportSize
            );
    if (HidKeyboardDev->PrevKeyCodeArray[GENERAL_KEY_FIELD] == NULL) {
        Status = EFI_OUT_OF_RESOURCES;
        goto ERROR;
    }

    HidKeyboardDev->KeyFiled[HID_KB_LED_FIELD] = HidGetReportFieldByUsage (
                                                HidKeyboardDev->HidReport[OUTPUT_REPORT],
                                                SET_USAGE(HID_UP_LED, HID_LED_NUM_LOCK)
                                                );

    Status = gBS->CreateEvent (
            EVT_NOTIFY_SIGNAL,
            TPL_CALLBACK,
            HidKbLedSet,
            HidKeyboardDev,
            &HidKeyboardDev->HidLedEvent
            );
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    Status = gBS->CreateEvent (
            EVT_NOTIFY_SIGNAL,
            TPL_CALLBACK,
            HidKbResetSystemFn,
            HidKeyboardDev,
            &HidKeyboardDev->ResetSystemEvent
            );
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    Status = AmiHidIo->RegisterHidIoCallback (
            AmiHidIo,
            ReportId,
            (VOID*)HidKeyboardDev,
            HidProcessSimpleTextInData
            );
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    Status = AmiHidIo->ConfigureDevice(AmiHidIo, HID_DEV_TYPE_KEYBOARD);
    if (EFI_ERROR (Status)) {
        goto ERROR;
    }

    return Status;

ERROR:

    AmiHidIo->UnRegisterHidIoCallback (
            AmiHidIo,
            ReportId
            );

    gBS->CloseProtocol (
            Controller,
            &gAmiHidDeviceProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    if (HidKeyboardDev) {
        gBS->UninstallMultipleProtocolInterfaces (
            Controller,
            &gEfiSimpleTextInProtocolGuid, &HidKeyboardDev->SimpleInput,
            &gEfiSimpleTextInputExProtocolGuid, &HidKeyboardDev->SimpleInputEx,
#ifdef AMI_KEYCODE_SUPPORT
            &gAmiEfiKeycodeProtocolGuid, &HidKeyboardDev->KeycodeInput,
#endif
            NULL
            );

        HidKbFreeResource (HidKeyboardDev);
        FreePool(HidKeyboardDev);
        HidKeyboardDev = NULL;
    }


    return Status;
}


/**
    Stops a device controller or a bus controller.

    The Stop() function is designed to be invoked from the EFI boot service DisconnectController().
    As a result, much of the error checking on the parameters to Stop() has been moved
    into this common boot service. It is legal to call Stop() from other locations,
    but the following calling restrictions must be followed or the system behavior will not be deterministic.
    1. ControllerHandle must be a valid EFI_HANDLE that was used on a previous call to this
       same driver's Start() function.
    2. The first NumberOfChildren handles of ChildHandleBuffer must all be a valid
       EFI_HANDLE. In addition, all of these handles must have been created in this driver's
       Start() function, and the Start() function must have called OpenProtocol() on
       ControllerHandle with an Attribute of EFI_OPEN_PROTOCOL_BY_CHILD_CONTROLLER.

    @param[in]  This              A pointer to the EFI_DRIVER_BINDING_PROTOCOL instance.
    @param[in]  ControllerHandle  A handle to the device being stopped. The handle must
                                  support a bus specific I/O protocol for the driver
                                  to use to stop the device.
    @param[in]  NumberOfChildren  The number of child device handles in ChildHandleBuffer.
    @param[in]  ChildHandleBuffer An array of child handles to be freed. May be NULL
                                  if NumberOfChildren is 0.

    @retval EFI_SUCCESS           The device was stopped.
    @retval EFI_DEVICE_ERROR      The device could not be stopped due to a device error.

**/
EFI_STATUS
EFIAPI
AmiHidKeyboardStop (
    IN  EFI_DRIVER_BINDING_PROTOCOL  *This,
    IN  EFI_HANDLE                   Controller,
    IN  UINTN                        NumberOfChildren,
    IN  EFI_HANDLE                   *ChildHandleBuffer
    )
{
    EFI_STATUS                          Status;
    EFI_SIMPLE_TEXT_INPUT_PROTOCOL      *SimpleIn;
    HID_KB_DEV                          *HidKeyboardDev;
    AMI_HID_DEVICE_PROTOCOL             *HidDevice;
    AMI_HID_IO                          *AmiHidIo;
    UINT8                               ReportId;

    Status = gBS->OpenProtocol (
            Controller,
            &gEfiSimpleTextInProtocolGuid,
            (VOID **)&SimpleIn,
            This->DriverBindingHandle,
            Controller,
            EFI_OPEN_PROTOCOL_GET_PROTOCOL
            );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    Status = gBS->OpenProtocol (
            Controller,
            &gAmiHidDeviceProtocolGuid,
            (VOID **)&HidDevice,
            This->DriverBindingHandle,
            Controller,
            EFI_OPEN_PROTOCOL_GET_PROTOCOL
            );

    if (EFI_ERROR(Status)) {
        return Status;
    }

    HidKeyboardDev = HID_KB_DEV_FROM_THIS(SimpleIn, SimpleInput);
    AmiHidIo      = HidDevice->AmiHidService->HidIo;
    ReportId      = HidDevice->ReportId;

    AmiHidIo->UnRegisterHidIoCallback (
            AmiHidIo,
            ReportId
            );

    gBS->CloseProtocol (
            Controller,
            &gAmiHidDeviceProtocolGuid,
            This->DriverBindingHandle,
            Controller
            );

    if (HidKeyboardDev) {
        gBS->UninstallMultipleProtocolInterfaces (
                Controller,
                &gEfiSimpleTextInProtocolGuid, &HidKeyboardDev->SimpleInput,
                &gEfiSimpleTextInputExProtocolGuid, &HidKeyboardDev->SimpleInputEx,
#ifdef AMI_KEYCODE_SUPPORT
                &gAmiEfiKeycodeProtocolGuid, &HidKeyboardDev->KeycodeInput,
#endif
                NULL
                );
        HidKbFreeResource (HidKeyboardDev);
        FreePool(HidKeyboardDev);
        HidKeyboardDev = NULL;
    }

    return Status;
}

/**
    The Entry Point for initial Hid Keyboard device driver.

    @param[in] ImageHandle    The firmware allocated handle for the EFI image.
    @param[in] SystemTable    A pointer to the EFI System Table.

    @retval EFI_SUCCESS       The entry point is executed successfully.
    @retval other             Some error occurs when executing this entry point.

**/
EFI_STATUS
EFIAPI
InitializeAmiKeyboard(
    IN EFI_HANDLE           ImageHandle,
    IN EFI_SYSTEM_TABLE     *SystemTable
    )
{
    EFI_STATUS              Status;

    //
    // Install driver model protocol(s).
    //
    Status = EfiLibInstallDriverBindingComponentName2 (
             ImageHandle,
             SystemTable,
             &gAmiHidKeyboardBinding,
             ImageHandle,//NULL,
             &gAmiHidKeyboardComponentName,
             &gAmiHidKeyboardComponentName2
             );
    ASSERT_EFI_ERROR (Status);

    return Status;
}

//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
