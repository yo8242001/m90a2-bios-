//***************************************************************************
//**                                                                       **
//**    Copyright (c) 1985-2019, American Megatrends International LLC.    **
//**                                                                       **
//**       All rights reserved. Subject to AMI licensing agreement.        **
//**                                                                       **
//***************************************************************************
/** @file KeyboardLayouts.c
    This module installs KeyboardLayouts
**/
#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiRuntimeServicesTableLib.h>
#include <Library/DebugLib.h>
#include <Library/BaseLib.h>
#include <Protocol/HiiDatabase.h>
#include <Library/HiiLib.h>
#include <KeyboardLayouts.h>
#include <Token.h>
#include <Setup.h>

#include <AmiDxeLib.h>

#if 0
// Not defined in the EDKII, but referenced in the UEFI 2.3.x specification
typedef struct {
//    CHAR16 Language[3];
    CHAR16 Space;
//    CHAR16 *DescriptionString;
} EFI_DESCRIPTION_STRING;

typedef struct {
  UINT16                  DescriptionCount;
  EFI_DESCRIPTION_STRING  DescriptionString[1];
} EFI_DESCRIPTION_STRING_BUNDLE;

static EFI_GUID gBdsAllDriversConnectedProtocolGuid = { 0xdbc9fd21, 0xfad8, 0x45b0, { 0x9e, 0x78, 0x27, 0x15, 0x88, 0x67, 0xcc, 0x93 } };
#else
extern EFI_GUID gBdsAllDriversConnectedProtocolGuid;
#endif

UINT16 KeyboardSelection = 0;

// Handle for string resources that are part of the module
EFI_HII_HANDLE HiiHandle=0;

VOID SetKeyboardLayout (VOID);


#if ENGLISH_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR English409Keys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          L'`',   L'~',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE1,          L'1',   L'!',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE2,          L'2',   L'@',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE3,          L'3',   L'#',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE4,          L'4',   L'$',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE5,          L'5',   L'%',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE6,          L'6',   L'^',   0x001e, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE7,          L'7',   L'&',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L'(',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L')',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'-',   L'_',   0x001f, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         L'=',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         L'[',   L'{',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD12,         L']',   L'}',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD13,         L'\\',  L'|',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         L';',   L':',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC11,         L'\'',  L'\"',  0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // key does not exist
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // key does not exist
    {EfiKeyB1,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L'<',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L'>',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB10,         L'/',   L'?',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS EnglishDescriptor = {English409Keys, sizeof(English409Keys), 
                                STRING_TOKEN(STR_KBD_LANGUAGE_ENGLISH), EFI_KEYBOARD_ENGLISH_409_GUID};
#endif

#if SPANISH_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Spanish40AKeys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          0x00ba, 0x00aa, L'\\',  0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // masculine ordinal indicator, feminine ordinal indicator
    {EfiKeyE1,          L'1',   L'!',   L'|',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE2,          L'2',   L'\"',  L'@',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE3,          L'3',   0x00b7, L'#',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // middle dot
    {EfiKeyE4,          L'4',   L'$',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},

    // Tilde deadkeys
    {EfiKeyE4,          0x0000, 0x0000, L'~',   0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e3, 0x00c3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with tilde
    {EfiKeyB6,          0x00f1, 0x00d1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter N with tilde
    {EfiKeyD9,          0x00f5, 0x00d5, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with tilde

    {EfiKeyE5,          L'5',   L'%',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE6,          L'6',   L'&',   0x00ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // not sign
    {EfiKeyE7,          L'7',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'(',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L')',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L'=',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'\'',  L'?',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         0x00a1, 0x00bf, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // inverted exclamation mark, inverted question mark
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         0x0000, 0x0000, L'[',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    // Grave Accent deadkeys
    {EfiKeyD11,         L'`',   0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e0, 0x00c0, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with grave
    {EfiKeyD3,          0x00e8, 0x00c8, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with grave
    {EfiKeyD8,          0x00ec, 0x00cc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with grave
    {EfiKeyD9,          0x00f2, 0x00d2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with grave
    {EfiKeyD7,          0x00f9, 0x00d9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with grave
    // Circumflex Accent deadkeys
    {EfiKeyD11,         0x0000, L'^',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e2, 0x00c2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with circumflex
    {EfiKeyD3,          0x00ea, 0x00ca, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with circumflex
    {EfiKeyD8,          0x00ee, 0x00ce, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with circumflex
    {EfiKeyD9,          0x00f4, 0x00d4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with circumflex
    {EfiKeyD7,          0x00fb, 0x00db, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with circumflex
    {EfiKeyD12,         L'+',   L'*',   L']',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD13,         0x00e7, 0x00c7, L'}',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter C with cedilla
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         0x00f1, 0x00d1, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter N with tilde
    {EfiKeyC11,         0x0000, 0x0000, L'{',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    // Acute Accent deadkeys
    {EfiKeyC11,         0x00b4, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e1, 0x00c1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with acute
    {EfiKeyD3,          0x00e9, 0x00c9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with acute
    {EfiKeyD8,          0x00ed, 0x00cd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with acute
    {EfiKeyD9,          0x00f3, 0x00d3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with acute
    {EfiKeyD7,          0x00fa, 0x00da, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with acute
    {EfiKeyD6,          0x00fd, 0x00dd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with acute
    // Diaresis deadkeys
    {EfiKeyC11,         0x0000, 0x00a8, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e4, 0x00c4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with diaresis
    {EfiKeyD3,          0x00eb, 0x00cb, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with diaresis
    {EfiKeyD8,          0x00ef, 0x00cf, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with diaresis
    {EfiKeyD9,          0x00f6, 0x00d6, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with diaresis
    {EfiKeyD7,          0x00fc, 0x00dc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with diaresis
    {EfiKeyD6,          0x00ff, 0x0178, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with diaresis
    {EfiKeyC12,         0x00e7, 0x00c7, L'}',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter C with cedilla
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          L'<',   L'>',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB1,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L';',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L':',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB10,         L'-',   L'_',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS SpanishDescriptor = {Spanish40AKeys, sizeof(Spanish40AKeys), 
                            STRING_TOKEN(STR_KBD_LANGUAGE_SPANISH), EFI_KEYBOARD_SPANISH_40A_GUID};
#endif

#if FRENCH_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR French40CKeys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          0x00b2, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // superscript two
    {EfiKeyE1,          L'&',   L'1',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE2,          0x00e9, L'2',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin small letter e with acute

    // Tilde deadkeys
    {EfiKeyE2,          0x0000, 0x0000, L'~',   0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD1,          0x00e3, 0x00c3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with tilde
    {EfiKeyB6,          0x00f1, 0x00d1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter N with tilde
    {EfiKeyD9,          0x00f5, 0x00d5, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with tilde

    {EfiKeyE3,          L'\"',  L'3',   L'#',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE4,          L'\'',  L'4',   L'{',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE5,          L'(',   L'5',   L'[',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE6,          L'-',   L'6',   L'|',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE7,          0x00e8, L'7',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin small letter e with grave

    // Grave Accent deadkeys
    {EfiKeyE7,          0x0000, 0x0000, L'`',   0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD1,          0x00e0, 0x00c0, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with grave accent
    {EfiKeyD3,          0x00e8, 0x00c8, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with grave accent
    {EfiKeyD8,          0x00ec, 0x00cc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with grave accent
    {EfiKeyD9,          0x00f2, 0x00d2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with grave accent
    {EfiKeyD7,          0x00f9, 0x00d9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with grave accent

    {EfiKeyE8,          L'_',   L'8',   L'\\',  0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE9,          0x00e7, L'9',   L'^',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin small letter c with cedilla
    {EfiKeyE10,         0x00e0, L'0',   L'@',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin small letter a with grave
    {EfiKeyE11,         L')',   0x00b0, L']',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // degree sign
    {EfiKeyE12,         L'=',   L'+',   L'}',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},

    // Circumflex Accent deadkeys
    {EfiKeyD11,         L'^',   0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD1,          0x00e2, 0x00c2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with circumflex accent
    {EfiKeyD3,          0x00ea, 0x00ca, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with circumflex accent
    {EfiKeyD9,          0x00f4, 0x00d4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with circumflex accent
    {EfiKeyD7,          0x00fb, 0x00db, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with circumflex accent
    // Diaresis deadkeys
    {EfiKeyD11,         0x0000, 0x00a8, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD1,          0x00e4, 0x00c4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with diaresis
    {EfiKeyD3,          0x00eb, 0x00cb, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with diaresis
    {EfiKeyD8,          0x00ef, 0x00cf, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with diaresis
    {EfiKeyD9,          0x00f6, 0x00d6, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with diaresis
    {EfiKeyD7,          0x00fc, 0x00dc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with diaresis
    {EfiKeyD6,          0x00ff, 0x0178, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with diaresis

    {EfiKeyD12,         L'$',   0x00a3, 0x00a4, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // pound sign; currency sign
    {EfiKeyD13,         L'*',   0x00B5, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // micro sign
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         L'm',   L'M',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC11,         0x00f9, L'%',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin small letter u with grave
    {EfiKeyC12,         L'*',   0x00B5, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // micro sign
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          L'<',   L'>',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB1,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L',',   L'?',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L';',   L'.',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB9,          L':',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB10,         L'!',   0x00a7, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},     // section sign
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},

};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS FrenchDescriptor = {French40CKeys, sizeof(French40CKeys), 
                        STRING_TOKEN(STR_KBD_LANGUAGE_FRENCH), EFI_KEYBOARD_FRENCH_40C_GUID};
#endif

#if PORTUGUESE_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Portuguese416Keys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          L'\'',  L'\"',  0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE1,          L'1',   L'!',   0x00b9, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // superscript one
    {EfiKeyE2,          L'2',   L'@',   0x00b2, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // superscript two
    {EfiKeyE3,          L'3',   L'#',   0x00b3, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // superscript three
    {EfiKeyE4,          L'4',   L'$',   0x00a3, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // pound sign
    {EfiKeyE5,          L'5',   L'%',   0x00a2, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // cent sign
    {EfiKeyE6,          L'6',   0x0000, 0x00ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // not sign

    // Diaresis deadkeys
    {EfiKeyE6,          0x0000, 0x00a8, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e4, 0x00c4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with diaresis
    {EfiKeyD3,          0x00eb, 0x00cb, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with diaresis
    {EfiKeyD8,          0x00ef, 0x00cf, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with diaresis
    {EfiKeyD9,          0x00f6, 0x00d6, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with diaresis
    {EfiKeyD7,          0x00fc, 0x00dc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with diaresis
    {EfiKeyD6,          0x00ff, 0x0178, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with diaresis

    {EfiKeyE7,          L'7',   L'&',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L'(',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L')',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'-',   L'_',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         L'=',   L'+',   0x00a7, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // section sign
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          L'q',   L'Q',   L'/',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   L'?',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x00b0, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // degree sign
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    // Acute Accent deadkeys
    {EfiKeyD11,         0x00b4, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e1, 0x00c1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with acute accent
    {EfiKeyD3,          0x00e9, 0x00c9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with acute accent
    {EfiKeyD8,          0x00ed, 0x00cd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with acute accent
    {EfiKeyD9,          0x00f3, 0x00d3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with acute accent
    {EfiKeyD7,          0x00fa, 0x00da, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with acute accent
    {EfiKeyD6,          0x00fd, 0x00dd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with acute accent

    // Grave Accent deadkeys
    {EfiKeyD11,         0x0000, L'`',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e0, 0x00c0, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with grave accent
    {EfiKeyD3,          0x00e8, 0x00c8, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with grave accent
    {EfiKeyD8,          0x00ec, 0x00cc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with grave accent
    {EfiKeyD9,          0x00f2, 0x00d2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with grave accent
    {EfiKeyD7,          0x00f9, 0x00d9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with grave accent

    {EfiKeyD12,         L'[',   L'{',   0x00aa, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT}, // feminine ordinal indicator
    {EfiKeyD13,         L']',   L'}',   0x00ba, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // masculine ordinal indicator
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         0x00e7, 0x00c7, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter C with cedilla
    {EfiKeyC11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    // Tilde deadkeys
    {EfiKeyC11,         L'~',   0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e3, 0x00c3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with tilde
    {EfiKeyB6,          0x00f1, 0x00d1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter N with tilde
    {EfiKeyD9,          0x00f5, 0x00d5, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with tilde

    // Circumflex Accent deadkeys
    {EfiKeyC11,         0x0000, L'^',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e2, 0x00c2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with circumflex accent
    {EfiKeyD3,          0x00ea, 0x00ca, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with circumflex accent
    {EfiKeyD8,          0x00ee, 0x00ce, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with circumflex accent
    {EfiKeyD9,          0x00f4, 0x00d4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with circumflex accent
    {EfiKeyD7,          0x00fb, 0x00db, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with circumflex accent

    {EfiKeyC12,         L']',   L'}',   0x00ba, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},                            // masculine ordinal indicator
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          L'\\',  L'|',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB1,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x20a2, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // cruzeiro sign
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L'<',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L'>',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB10,         L';',   L':',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},

    // special key, only found on brazilian keyboards; PS/2 scancode: 0x73; degree sign
    {0xA5A5,            L'/',   L'?',   0x00b0, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS PortugueseDescriptor = {Portuguese416Keys, sizeof(Portuguese416Keys), 
            STRING_TOKEN(STR_KBD_LANGUAGE_BRAZILIAN), EFI_KEYBOARD_PORTUGUESE_416_GUID};
#endif

#if DUTCH_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Dutch413Keys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          L'@',   0x00a7, 0x00ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // section sign, not sign
    {EfiKeyE1,          L'1',   L'!',   0x00b9, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // superscript one
    {EfiKeyE2,          L'2',   L'\"',  0x00b2, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // superscript two
    {EfiKeyE3,          L'3',   L'#',   0x00b3, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // superscript three
    {EfiKeyE4,          L'4',   L'$',   0x00bc, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // vulgar fraction one quarter
    {EfiKeyE5,          L'5',   L'%',   0x00bd, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // vulgar fraction one half
    {EfiKeyE6,          L'6',   L'&',   0x00be, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // vulgar fraction three quarters
    {EfiKeyE7,          L'7',   L'_',   0x00a3, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // pound sign
    {EfiKeyE8,          L'8',   L'(',   L'{',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L')',   L'}',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L'\'',  0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'/',   L'?',   L'\\',  0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         0x00b0, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // degree sign

    // Tilde deadkeys
    {EfiKeyE12,         0x0000, L'~',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e3, 0x00c3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with tilde
    {EfiKeyB6,          0x00f1, 0x00d1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter N with tilde
    {EfiKeyD9,          0x00f5, 0x00d5, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with tilde

    // Cedilla deadkeys
    {EfiKeyE12,         0x0000, 0x0000, 0x00b8, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB3,          0x00e7, 0x00c7, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter C with cedilla
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x00b6, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // pilcrow sign
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    // Diaresis deadkeys
    {EfiKeyD11,         0x00a8, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e4, 0x00c4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with diaresis
    {EfiKeyD3,          0x00eb, 0x00cb, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with diaresis
    {EfiKeyD8,          0x00ef, 0x00cf, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with diaresis
    {EfiKeyD9,          0x00f6, 0x00d6, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with diaresis
    {EfiKeyD7,          0x00fc, 0x00dc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with diaresis
    {EfiKeyD6,          0x00ff, 0x0178, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with diaresis

    // Circumflex Accent deadkeys
    {EfiKeyD11,         0x0000, L'^',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e2, 0x00c2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with circumflex accent
    {EfiKeyD3,          0x00ea, 0x00ca, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with circumflex accent
    {EfiKeyD8,          0x00ee, 0x00ce, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with circumflex accent
    {EfiKeyD9,          0x00f4, 0x00d4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with circumflex accent
    {EfiKeyD7,          0x00fb, 0x00db, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with circumflex accent

    {EfiKeyD12,         L'*',   L'|',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD13,         L'<',   L'>',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x00df, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin small letter sharp s
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         L'+',   0x00b1, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // plus-minus sign
    {EfiKeyC11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    // Acute Accent deadkeys
    {EfiKeyC11,         0x00b4, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e1, 0x00c1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with acute accent
    {EfiKeyD3,          0x00e9, 0x00c9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with acute accent
    {EfiKeyD8,          0x00ed, 0x00cd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with acute accent
    {EfiKeyD9,          0x00f3, 0x00d3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with acute accent
    {EfiKeyD7,          0x00fa, 0x00da, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with acute accent
    {EfiKeyD6,          0x00fd, 0x00dd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with acute accent

    // Grave Accent deadkeys
    {EfiKeyC11,         0x0000, L'`',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e0, 0x00c0, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with grave accent
    {EfiKeyD3,          0x00e8, 0x00c8, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with grave accent
    {EfiKeyD8,          0x00ec, 0x00cc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with grave accent
    {EfiKeyD9,          0x00f2, 0x00d2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with grave accent
    {EfiKeyD7,          0x00f9, 0x00d9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with grave accent
    {EfiKeyC12,         L'<',   L'>',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          L']',   L'[',   0x00a6, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // broken bar
    {EfiKeyB1,          L'z',   L'Z',   0x00ab, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // left-pointing double angle quotation mark
    {EfiKeyB2,          L'x',   L'X',   0x00bb, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // right-pointing double angle quotation mark
    {EfiKeyB3,          L'c',   L'C',   0x00a2, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cent sign
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x00b5, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // micro sign
    {EfiKeyB8,          L',',   L';',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L':',   0x00b7, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // middle dot
    {EfiKeyB10,         L'-',   L'=',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS DutchDescriptor = {Dutch413Keys, sizeof(Dutch413Keys), 
                STRING_TOKEN(STR_KBD_LANGUAGE_DUTCH), EFI_KEYBOARD_DUTCH_413_GUID};
#endif

#if GERMAN_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR German407Keys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          0x0000, 0x00b0, 0x0000, 0x0000, 0x0000,                             EFI_AFFECTED_BY_STANDARD_SHIFT},    // degree sign

    // Circumflex Accent deadkeys
    {EfiKeyE0,          L'^',   0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e2, 0x00c2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with circumflex accent
    {EfiKeyD3,          0x00ea, 0x00ca, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with circumflex accent
    {EfiKeyD8,          0x00ee, 0x00ce, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with circumflex accent
    {EfiKeyD9,          0x00f4, 0x00d4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with circumflex accent
    {EfiKeyD7,          0x00fb, 0x00db, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with circumflex accent

    {EfiKeyE1,          L'1',   L'!',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE2,          L'2',   L'\"',  0x00b2, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // supercript two
    {EfiKeyE3,          L'3',   0x00a7, 0x00b3, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // section sign, superscript three
    {EfiKeyE4,          L'4',   L'$',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE5,          L'5',   L'%',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE6,          L'6',   L'&',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE7,          L'7',   L'/',   L'{',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE8,          L'8',   L'(',   L'[',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE9,          L'9',   L')',   L']',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE10,         L'0',   L'=',   L'}',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyE11,         0x00df, L'?',   L'\\',  0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin small letter sharp s
    {EfiKeyE12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    // Acute Accent deadkeys
    {EfiKeyE12,         0x00b4, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e1, 0x00c1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with acute accent
    {EfiKeyD3,          0x00e9, 0x00c9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with acute accent
    {EfiKeyD8,          0x00ed, 0x00cd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with acute accent
    {EfiKeyD9,          0x00f3, 0x00d3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with acute accent
    {EfiKeyD7,          0x00fa, 0x00da, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with acute accent
    {EfiKeyB1,          0x00fd, 0x00dd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with acute accent
    // Grave Accent deadkeys
    {EfiKeyE12,         0x0000, L'`',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e0, 0x00c0, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with grave accent
    {EfiKeyD3,          0x00e8, 0x00c8, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with grave accent
    {EfiKeyD8,          0x00ec, 0x00cc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with grave accent
    {EfiKeyD9,          0x00f2, 0x00d2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with grave accent
    {EfiKeyD7,          0x00f9, 0x00d9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with grave accent
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          L'q',   L'Q',   L'@',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         0x00fc, 0x00dc, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter U with diaresis
    {EfiKeyD12,         L'+',   L'*',   L'~',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         0x00f6, 0x00d6, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter O with diaresis
    {EfiKeyC11,         0x00e4, 0x00c4, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter A with diaresis
    {EfiKeyC12,         L'#',   L'\'',  0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
// This entry is added to deal with the PS/2 controller only being able to return EfiKeyD13 for ScanCode 0x2B instead of EfiKeyC12
    {EfiKeyD13,         L'#',   L'\'',  0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},

    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          L'<',   L'>',   L'|',   0x0000, EFI_NULL_MODIFIER,                 EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB1,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x00b5, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L';',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB9,          L'.',   L':',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB10,         L'-',   L'_',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L',',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS GermanDescriptor = {German407Keys, sizeof(German407Keys), 
                                STRING_TOKEN(STR_KBD_LANGUAGE_GERMAN), EFI_KEYBOARD_GERMAN_407_GUID};
#endif

#if ITALIAN_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Italian410Keys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          L'\\',  L'|',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE1,          L'1',   L'!',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE2,          L'2',   L'\"',  0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE3,          L'3',   0x00a3, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // pound sign
    {EfiKeyE4,          L'4',   L'$',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE5,          L'5',   L'%',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE6,          L'6',   L'&',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE7,          L'7',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'(',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L')',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L'=',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'\'',  L'?',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         0x00ec, L'^',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // latin small letter i with grave
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab

    {EfiKeyD1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         0x00e8, 0x00e9, L'[',   L'{',   EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // latin small letter e with grave, latin small letter e with acute
    {EfiKeyD12,         L'+',   L'*',   L']',   L'}',   EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD13,         0x00f9, 0x00a7, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // latin small letter u with grave, section sign
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         0x00f2, 0x00e7, L'@',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // latin small letter o with grave, latin small letter c with cedilla
    {EfiKeyC11,         0x00e0, 0x00b0, L'#',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // latin small letter a with grave, degree sign
    {EfiKeyC12,         0x00f9, 0x00a7, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // latin small letter u with grave, section sign
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          L'<',   L'>',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB1,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L';',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L':',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB10,         L'-',   L'_',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS ItalianDescriptor = {Italian410Keys, sizeof(Italian410Keys), 
                            STRING_TOKEN(STR_KBD_LANGUAGE_ITALIAN), EFI_KEYBOARD_ITALIAN_410_GUID};
#endif

#if SWEDISH_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Swedish41DKeys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          0x00a7, 0x00bd, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // section sign, vulgar fraction one half
    {EfiKeyE1,          L'1',   L'!',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE2,          L'2',   L'\"',  L'@',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE3,          L'3',   L'#',   0x00a3, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // pound sign
    {EfiKeyE4,          L'4',   0x00a4, L'$',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // currency sign
    {EfiKeyE5,          L'5',   L'%',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE6,          L'6',   L'&',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE7,          L'7',   L'/',   L'{',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'(',   L'[',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L')',   L']',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L'=',   L'}',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'+',   L'?',   L'\\',  0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    // Acute Accent deadkeys
    {EfiKeyE12,         0x00b4, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e1, 0x00c1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with acute accent
    {EfiKeyD3,          0x00e9, 0x00c9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with acute accent
    {EfiKeyD8,          0x00ed, 0x00cd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with acute accent
    {EfiKeyD9,          0x00f3, 0x00d3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with acute accent
    {EfiKeyD7,          0x00fa, 0x00da, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with acute accent
    {EfiKeyD6,          0x00fd, 0x00dd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with acute accent
    // Grave Accent deadkeys
    {EfiKeyE12,         0x0000, L'`',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e0, 0x00c0, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with grave accent
    {EfiKeyD3,          0x00e8, 0x00c8, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with grave accent
    {EfiKeyD8,          0x00ec, 0x00cc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with grave accent
    {EfiKeyD9,          0x00f2, 0x00d2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with grave accent
    {EfiKeyD7,          0x00f9, 0x00d9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with grave accent
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         0x00e5, 0x00c5, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter A with ring above
    {EfiKeyD12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    // Diaresis deadkeys
    {EfiKeyD12,         0x00a8, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e4, 0x00c4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with diaresis
    {EfiKeyD3,          0x00eb, 0x00cb, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with diaresis
    {EfiKeyD8,          0x00ef, 0x00cf, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with diaresis
    {EfiKeyD9,          0x00f6, 0x00d6, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with diaresis
    {EfiKeyD7,          0x00fc, 0x00dc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with diaresis
    {EfiKeyD6,          0x00ff, 0x0178, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with diaresis
    // Circumflex Accent deadkeys
    {EfiKeyD12,         0x0000, L'^',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e2, 0x00c2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with circumflex accent
    {EfiKeyD3,          0x00ea, 0x00ca, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with circumflex accent
    {EfiKeyD8,          0x00ee, 0x00ce, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with circumflex accent
    {EfiKeyD9,          0x00f4, 0x00d4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with circumflex accent
    {EfiKeyD7,          0x00fb, 0x00db, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with circumflex accent
    // Tilde deadkeys
    {EfiKeyD12,         0x0000, 0x0000, L'~',   0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e3, 0x00c3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with tilde
    {EfiKeyB6,          0x00f1, 0x00d1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter N with tilde
    {EfiKeyD9,          0x00f5, 0x00d5, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with tilde

    {EfiKeyD13,         L'\'',  L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         0x00f6, 0x00d6, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter O with diaresis
    {EfiKeyC11,         0x00e4, 0x00c4, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter A with diaresis
    {EfiKeyC12,         L'\'',  L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          L'<',   L'>',   L'|',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB1,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x00b5, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L';',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L':',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB10,         L'-',   L'_',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS SwedishDescriptor = {Swedish41DKeys, sizeof(Swedish41DKeys), 
                            STRING_TOKEN(STR_KBD_LANGUAGE_SWEDISH), EFI_KEYBOARD_SWEDISH_41D_GUID};
#endif

#if DANISH_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Danish406Keys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          0x00bd, 0x00a7, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // vulgar fraction one half, section sign
    {EfiKeyE1,          L'1',   L'!',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE2,          L'2',   L'\"',  L'@',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE3,          L'3',   L'#',   0x00a3, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // pound sign
    {EfiKeyE4,          L'4',   0x00a4, L'$',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // currency sign
    {EfiKeyE5,          L'5',   L'%',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE6,          L'6',   L'&',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE7,          L'7',   L'/',   L'{',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'(',   L'[',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L')',   L']',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L'=',   L'}',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'+',   L'?',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         0x0000, 0x0000, L'|',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},

    // Acute Accent deadkeys
    {EfiKeyE12,         0x00b4, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e1, 0x00c1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with acute accent
    {EfiKeyD3,          0x00e9, 0x00c9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with acute accent
    {EfiKeyD8,          0x00ed, 0x00cd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with acute accent
    {EfiKeyD9,          0x00f3, 0x00d3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with acute accent
    {EfiKeyD7,          0x00fa, 0x00da, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with acute accent
    {EfiKeyD6,          0x00fd, 0x00dd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with acute accent
    // Grave Accent deadkeys
    {EfiKeyE12,         0x0000, L'`',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e0, 0x00c0, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with grave accent
    {EfiKeyD3,          0x00e8, 0x00c8, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with grave accent
    {EfiKeyD8,          0x00ec, 0x00cc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with grave accent
    {EfiKeyD9,          0x00f2, 0x00d2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with grave accent
    {EfiKeyD7,          0x00f9, 0x00d9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with grave accent
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab

    {EfiKeyD1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         0x00e5, 0x00c5, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter A with ring above
    {EfiKeyD12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    // Diaresis deadkeys
    {EfiKeyD12,         0x00a8, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e4, 0x00c4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with diaresis
    {EfiKeyD3,          0x00eb, 0x00cb, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with diaresis
    {EfiKeyD8,          0x00ef, 0x00cf, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with diaresis
    {EfiKeyD9,          0x00f6, 0x00d6, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with diaresis
    {EfiKeyD7,          0x00fc, 0x00dc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with diaresis
    {EfiKeyD6,          0x00ff, 0x0178, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with diaresis
    // Circumflex Accent deadkeys
    {EfiKeyD12,         0x0000, L'^',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e2, 0x00c2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with circumflex accent
    {EfiKeyD3,          0x00ea, 0x00ca, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with circumflex accent
    {EfiKeyD8,          0x00ee, 0x00ce, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with circumflex accent
    {EfiKeyD9,          0x00f4, 0x00d4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with circumflex accent
    {EfiKeyD7,          0x00fb, 0x00db, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with circumflex accent
    // Tilde deadkeys
    {EfiKeyD12,         0x0000, 0x0000, L'~',   0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e3, 0x00c3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with tilde
    {EfiKeyB6,          0x00f1, 0x00d1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter N with tilde
    {EfiKeyD9,          0x00f5, 0x00d5, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with tilde

    {EfiKeyD13,         L'\'',  L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         0x00e6, 0x00c6, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter AE
    {EfiKeyC11,         0x00f8, 0x00d8, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter O with stroke
    {EfiKeyC12,         L'\'',  L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          L'<',   L'>',   L'\\',  0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB1,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x00b5, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L';',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L':',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB10,         L'-',   L'_',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS DanishDescriptor = {Danish406Keys, sizeof(Danish406Keys), 
        STRING_TOKEN(STR_KBD_LANGUAGE_DANISH), EFI_KEYBOARD_DANISH_406_GUID};
#endif

#if FINNISH_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Finnish40BKeys[] =
// Identical to Swedish
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          0x00a7, 0x00bd, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // section sign, vulgar fraction one half
    {EfiKeyE1,          L'1',   L'!',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE2,          L'2',   L'\"',  L'@',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE3,          L'3',   L'#',   0x00a3, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // pound sign
    {EfiKeyE4,          L'4',   0x00a4, L'$',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // currency sign
    {EfiKeyE5,          L'5',   L'%',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE6,          L'6',   L'&',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE7,          L'7',   L'/',   L'{',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'(',   L'[',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L')',   L']',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L'=',   L'}',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'+',   L'?',   L'\\',  0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    // Acute Accent deadkeys
    {EfiKeyE12,         0x00b4, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e1, 0x00c1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with acute accent
    {EfiKeyD3,          0x00e9, 0x00c9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with acute accent
    {EfiKeyD8,          0x00ed, 0x00cd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with acute accent
    {EfiKeyD9,          0x00f3, 0x00d3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with acute accent
    {EfiKeyD7,          0x00fa, 0x00da, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with acute accent
    {EfiKeyD6,          0x00fd, 0x00dd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with acute accent
    // Grave Accent deadkeys
    {EfiKeyE12,         0x0000, L'`',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e0, 0x00c0, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with grave accent
    {EfiKeyD3,          0x00e8, 0x00c8, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with grave accent
    {EfiKeyD8,          0x00ec, 0x00cc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with grave accent
    {EfiKeyD9,          0x00f2, 0x00d2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with grave accent
    {EfiKeyD7,          0x00f9, 0x00d9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with grave accent
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab

    {EfiKeyD1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         0x00e5, 0x00c5, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter A with ring above
    {EfiKeyD12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    // Diaresis deadkeys
    {EfiKeyD12,         0x00a8, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e4, 0x00c4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with diaresis
    {EfiKeyD3,          0x00eb, 0x00cb, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with diaresis
    {EfiKeyD8,          0x00ef, 0x00cf, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with diaresis
    {EfiKeyD9,          0x00f6, 0x00d6, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with diaresis
    {EfiKeyD7,          0x00fc, 0x00dc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with diaresis
    {EfiKeyD6,          0x00ff, 0x0178, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with diaresis
    // Circumflex Accent deadkeys
    {EfiKeyD12,         0x0000, L'^',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e2, 0x00c2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with circumflex accent
    {EfiKeyD3,          0x00ea, 0x00ca, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with circumflex accent
    {EfiKeyD8,          0x00ee, 0x00ce, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with circumflex accent
    {EfiKeyD9,          0x00f4, 0x00d4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with circumflex accent
    {EfiKeyD7,          0x00fb, 0x00db, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with circumflex accent
    // Tilde deadkeys
    {EfiKeyD12,         0x0000, 0x0000, L'~',   0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e3, 0x00c3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with tilde
    {EfiKeyB6,          0x00f1, 0x00d1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter N with tilde
    {EfiKeyD9,          0x00f5, 0x00d5, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with tilde

    {EfiKeyD13,         L'\'',  L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         0x00f6, 0x00d6, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter O with diaresis
    {EfiKeyC11,         0x00e4, 0x00c4, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter A with diaresis
    {EfiKeyC12,         L'\'',  L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          L'<',   L'>',   L'|',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB1,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x00b5, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L';',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L':',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB10,         L'-',   L'_',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS FinnishDescriptor = {Finnish40BKeys, sizeof(Finnish40BKeys), 
                            STRING_TOKEN(STR_KBD_LANGUAGE_FINNISH), EFI_KEYBOARD_FINNISH_40B_GUID};
#endif

#if NORWEGIAN_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Norwegian414Keys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          L'|',   0x00a7, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // section sign,
    {EfiKeyE1,          L'1',   L'!',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE2,          L'2',   L'\"',  L'@',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE3,          L'3',   L'#',   0x00a3, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // pound sign
    {EfiKeyE4,          L'4',   0x00a4, L'$',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // currency sign
    {EfiKeyE5,          L'5',   L'%',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE6,          L'6',   L'&',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE7,          L'7',   L'/',   L'{',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'(',   L'[',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L')',   L']',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L'=',   L'}',   0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'+',   L'?',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         L'\\',  0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},

    // Acute Accent deadkeys
    {EfiKeyE12,         0x0000, 0x0000, 0x00b4, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e1, 0x00c1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with acute accent
    {EfiKeyD3,          0x00e9, 0x00c9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with acute accent
    {EfiKeyD8,          0x00ed, 0x00cd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with acute accent
    {EfiKeyD9,          0x00f3, 0x00d3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with acute accent
    {EfiKeyD7,          0x00fa, 0x00da, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with acute accent
    {EfiKeyD6,          0x00fd, 0x00dd, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with acute accent
    // Grave Accent deadkeys
    {EfiKeyE12,         0x0000, L'`',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e0, 0x00c0, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with grave accent
    {EfiKeyD3,          0x00e8, 0x00c8, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with grave accent
    {EfiKeyD8,          0x00ec, 0x00cc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with grave accent
    {EfiKeyD9,          0x00f2, 0x00d2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with grave accent
    {EfiKeyD7,          0x00f9, 0x00d9, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with grave accent
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x20ac, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         0x00e5, 0x00c5, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter A with ring above
    {EfiKeyD12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    // Diaresis deadkeys
    {EfiKeyD12,         0x00a8, 0x0000, 0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e4, 0x00c4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with diaresis
    {EfiKeyD3,          0x00eb, 0x00cb, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with diaresis
    {EfiKeyD8,          0x00ef, 0x00cf, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with diaresis
    {EfiKeyD9,          0x00f6, 0x00d6, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with diaresis
    {EfiKeyD7,          0x00fc, 0x00dc, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with diaresis
    {EfiKeyD6,          0x00ff, 0x0178, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter Y with diaresis
    // Circumflex Accent deadkeys
    {EfiKeyD12,         0x0000, L'^',   0x0000, 0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e2, 0x00c2, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with circumflex accent
    {EfiKeyD3,          0x00ea, 0x00ca, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter E with circumflex accent
    {EfiKeyD8,          0x00ee, 0x00ce, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter I with circumflex accent
    {EfiKeyD9,          0x00f4, 0x00d4, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with circumflex accent
    {EfiKeyD7,          0x00fb, 0x00db, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter U with circumflex accent
    // Tilde deadkeys
    {EfiKeyD12,         0x0000, 0x0000, L'~',   0x0000, EFI_NS_KEY_MODIFIER,                EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC1,          0x00e3, 0x00c3, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter A with tilde
    {EfiKeyB6,          0x00f1, 0x00d1, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter N with tilde
    {EfiKeyD9,          0x00f5, 0x00d5, 0x0000, 0x0000, EFI_NS_KEY_DEPENDENCY_MODIFIER,     EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},   // latin letter O with tilde

    {EfiKeyD13,         L'\'',  L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         0x00f8, 0x00d8, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter O with stroke
    {EfiKeyC11,         0x00e6, 0x00c6, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // latin letter AE
    {EfiKeyC12,         L'\'',  L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          L'<',   L'>',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB1,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x00b5, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L';',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L':',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB10,         L'-',   L'_',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS NorwegianDescriptor = {Norwegian414Keys, sizeof(Norwegian414Keys), 
                STRING_TOKEN(STR_KBD_LANGUAGE_NORWEGIAN), EFI_KEYBOARD_NORWEGIAN_414_GUID};
#endif

#if RUSSIAN_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Russian419Keys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          0x0451, 0x0401, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter io
    {EfiKeyE1,          L'1',   L'!',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE2,          L'2',   L'"',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE3,          L'3',   0x2116, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},    // numero sign
    {EfiKeyE4,          L'4',   L';',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE5,          L'5',   L'%',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE6,          L'6',   L':',   0x001e, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE7,          L'7',   L'?',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L'(',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L')',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'-',   L'_',   0x001f, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         L'=',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          0x0439, 0x0419, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter short i
    {EfiKeyD2,          0x0446, 0x0426, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter tse
    {EfiKeyD3,          0x0443, 0x0423, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter u
    {EfiKeyD4,          0x043a, 0x041a, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter ka
    {EfiKeyD5,          0x0435, 0x0415, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter ie
    {EfiKeyD6,          0x043d, 0x041d, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter en
    {EfiKeyD7,          0x0433, 0x0413, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter ghe
    {EfiKeyD8,          0x0448, 0x0428, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter sha
    {EfiKeyD9,          0x0449, 0x0429, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter shcha
    {EfiKeyD10,         0x0437, 0x0417, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter ze
    {EfiKeyD11,         0x0445, 0x0425, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter ha
    {EfiKeyD12,         0x044a, 0x042a, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter hard sign
    {EfiKeyD13,         L'\\',  L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          0x0444, 0x0424, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter ef
    {EfiKeyC2,          0x044b, 0x042b, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter yeru
    {EfiKeyC3,          0x0432, 0x0412, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter ve
    {EfiKeyC4,          0x0430, 0x0410, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter a
    {EfiKeyC5,          0x043f, 0x041f, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter pe
    {EfiKeyC6,          0x0440, 0x0420, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter er
    {EfiKeyC7,          0x043e, 0x041e, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter o
    {EfiKeyC8,          0x043b, 0x041b, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter el
    {EfiKeyC9,          0x0434, 0x0414, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter de
    {EfiKeyC10,         0x0436, 0x0416, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter zhe
    {EfiKeyC11,         0x044d, 0x042d, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter e
    {EfiKeyC12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // key does not exist
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // key does not exist
    {EfiKeyB1,          0x044f, 0x042f, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter ya
    {EfiKeyB2,          0x0447, 0x0427, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter che
    {EfiKeyB3,          0x0441, 0x0421, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter es
    {EfiKeyB4,          0x043c, 0x041c, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter em
    {EfiKeyB5,          0x0438, 0x0418, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter i
    {EfiKeyB6,          0x0442, 0x0422, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter te
    {EfiKeyB7,          0x044c, 0x042c, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter soft sign
    {EfiKeyB8,          0x0431, 0x0411, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter be
    {EfiKeyB9,          0x044e, 0x042e, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},    // cyrillic letter yu
    {EfiKeyB10,         L'.',   L',',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS RussianDescriptor = {Russian419Keys, sizeof(Russian419Keys), 
                        STRING_TOKEN(STR_KBD_LANGUAGE_RUSSIAN), EFI_KEYBOARD_RUSSIAN_419_GUID};
#endif


#if JAPANESE_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Japanese411Keys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE1,          L'1',   L'!',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE2,          L'2',   L'\"',  0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE3,          L'3',   L'#',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE4,          L'4',   L'$',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE5,          L'5',   L'%',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE6,          L'6',   L'&',   0x001e, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE7,          L'7',   L'\'',  0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'(',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L')',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'-',   L'=',   0x001f, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         L'^',   L'~',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},

    // AMITODO: Add special case in In.c to handle this case (scancode == 7d)
    {0xA5A6,            0x00A5, 0x00A6, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},

    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         L'@',   L'`',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD12,         L'[',   L'{',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD13,         0xA5,   L'|',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         L';',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC11,         L':',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC12,         L']',   L'}',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB1,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L'<',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L'>',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB10,         L'/',   L'?',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB0,          L'\\',  L'_',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},

    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS JapaneseDescriptor = {Japanese411Keys, sizeof(Japanese411Keys), 
                            STRING_TOKEN(STR_KBD_LANGUAGE_JAPANESE), EFI_KEYBOARD_JAPANESE_411_GUID};
#endif

#if KOREAN_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Korean412Keys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE1,          L'1',   L'!',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE2,          L'2',   L'@',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE3,          L'3',   L'#',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE4,          L'4',   L'$',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE5,          L'5',   L'%',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE6,          L'6',   L'^',   0x001e, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE7,          L'7',   L'&',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L'(',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L')',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'-',   L'_',   0x001f, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         L'=',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         L'[',   L'{',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD12,         L']',   L'}',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD13,         0x00A2, L'|',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         L';',   L':',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC11,         L'\'',  L'\"',  0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // key does not exist
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // key does not exist
    {EfiKeyB1,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L'<',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L'>',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB10,         L'/',   L'?',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS KoreanDescriptor = {Korean412Keys, sizeof(Korean412Keys), 
                        STRING_TOKEN(STR_KBD_LANGUAGE_KOREAN), EFI_KEYBOARD_KOREAN_412_GUID};
#endif

#if CHINESE_KEYBOARD_LAYOUT == 1
static EFI_KEY_DESCRIPTOR Chinese404Keys[] =
{
    {EfiKeyEsc,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyF1,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ONE_MODIFIER,      0x0000},
    {EfiKeyF2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWO_MODIFIER,      0x0000},
    {EfiKeyF3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_THREE_MODIFIER,    0x0000},
    {EfiKeyF4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FOUR_MODIFIER,     0x0000},
    {EfiKeyF5,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_FIVE_MODIFIER,     0x0000},
    {EfiKeyF6,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SIX_MODIFIER,      0x0000},
    {EfiKeyF7,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_SEVEN_MODIFIER,    0x0000},
    {EfiKeyF8,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_EIGHT_MODIFIER,    0x0000},
    {EfiKeyF9,          0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_NINE_MODIFIER,     0x0000},
    {EfiKeyF10,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TEN_MODIFIER,      0x0000},
    {EfiKeyF11,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_ELEVEN_MODIFIER,   0x0000},
    {EfiKeyF12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_FUNCTION_KEY_TWELVE_MODIFIER,   0x0000},
    {EfiKeyPrint,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PRINT_MODIFIER,                 0x0000},
    {EfiKeySLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_SCROLL_LOCK_MODIFIER,           0x0000},
    {EfiKeyPause,       0x0000, 0x0000, 0x0000, 0x0000, EFI_PAUSE_MODIFIER,                 0x0000},

    {EfiKeyE0,          L'`',   L'~',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE1,          L'1',   L'!',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE2,          L'2',   L'@',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE3,          L'3',   L'#',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE4,          L'4',   L'$',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE5,          L'5',   L'%',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE6,          L'6',   L'^',   0x001e, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE7,          L'7',   L'&',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE8,          L'8',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE9,          L'9',   L'(',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE10,         L'0',   L')',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE11,         L'-',   L'_',   0x001f, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyE12,         L'=',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyBackSpace,   0x0008, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // backspace
    {EfiKeyIns,         0x0000, 0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                0x0000},
    {EfiKeyHome,        0x0000, 0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  0x0000},
    {EfiKeyPgUp,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               0x0000},
    {EfiKeyNLck,        0x0000, 0x0000, 0x0000, 0x0000, EFI_NUM_LOCK_MODIFIER,              0x0000},
    {EfiKeySlash,       L'/',   L'/',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyAsterisk,    L'*',   L'*',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyMinus,       L'-',   L'-',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyTab,         0x0009, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // tab
    {EfiKeyD1,          L'q',   L'Q',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD2,          L'w',   L'W',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD3,          L'e',   L'E',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD4,          L'r',   L'R',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD5,          L't',   L'T',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD6,          L'y',   L'Y',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD7,          L'u',   L'U',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD8,          L'i',   L'I',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD9,          L'o',   L'O',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD10,         L'p',   L'P',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyD11,         L'[',   L'{',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD12,         L']',   L'}',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyD13,         L'\\',  L'|',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyDel,         0x0000, 0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                0x0000},
    {EfiKeyEnd,         0x0000, 0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   0x0000},
    {EfiKeyPgDn,        0x0000, 0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             0x0000},
    {EfiKeySeven,       L'7',   0x0000, 0x0000, 0x0000, EFI_HOME_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyEight,       L'8',   0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyNine,        L'9',   0x0000, 0x0000, 0x0000, EFI_PAGE_UP_MODIFIER,               EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyCapsLock,    0x0000, 0x0000, 0x0000, 0x0000, EFI_CAPS_LOCK_MODIFIER,             0x0000},
    {EfiKeyC1,          L'a',   L'A',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC2,          L's',   L'S',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC3,          L'd',   L'D',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC4,          L'f',   L'F',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC5,          L'g',   L'G',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC6,          L'h',   L'H',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC7,          L'j',   L'J',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC8,          L'k',   L'K',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC9,          L'l',   L'L',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyC10,         L';',   L':',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC11,         L'\'',  L'\"',  0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyC12,         0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // key does not exist
    {EfiKeyEnter,       0x000D, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // carriage return
    {EfiKeyFour,        L'4',   0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyFive,        L'5',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeySix,         L'6',   0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPlus,        L'+',   L'+',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},

    {EfiKeyLShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_SHIFT_MODIFIER,            0x0000},
    {EfiKeyB0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000}, // key does not exist
    {EfiKeyB1,          L'z',   L'Z',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB2,          L'x',   L'X',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB3,          L'c',   L'C',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB4,          L'v',   L'V',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB5,          L'b',   L'B',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB6,          L'n',   L'N',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB7,          L'm',   L'M',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT|EFI_AFFECTED_BY_CAPS_LOCK},
    {EfiKeyB8,          L',',   L'<',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB9,          L'.',   L'>',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyB10,         L'/',   L'?',   0x0000, 0x0000, EFI_NULL_MODIFIER,                  EFI_AFFECTED_BY_STANDARD_SHIFT},
    {EfiKeyRShift,      0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_SHIFT_MODIFIER,           0x0000},
    {EfiKeyUpArrow,     0x0000, 0x0000, 0x0000, 0x0000, EFI_UP_ARROW_MODIFIER,              0x0000},
    {EfiKeyOne,         L'1',   0x0000, 0x0000, 0x0000, EFI_END_MODIFIER,                   EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyTwo,         L'2',   0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyThree,       L'3',   0x0000, 0x0000, 0x0000, EFI_PAGE_DOWN_MODIFIER,             EFI_AFFECTED_BY_NUM_LOCK},

    {EfiKeyLCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_CONTROL_MODIFIER,          0x0000},
    {EfiKeyA0,          0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_LOGO_MODIFIER,             0x0000},
    {EfiKeyLAlt,        0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ALT_MODIFIER,              0x0000},
    {EfiKeySpaceBar,    L' ',   0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA2,          0x0000, 0x0000, 0x0000, 0x0000, EFI_NULL_MODIFIER,                  0x0000},
    {EfiKeyA3,          0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_LOGO_MODIFIER,            0x0000},
    {EfiKeyA4,          0x0000, 0x0000, 0x0000, 0x0000, EFI_MENU_MODIFIER,                  0x0000},
    {EfiKeyRCtrl,       0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_CONTROL_MODIFIER,         0x0000},
    {EfiKeyLeftArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_LEFT_ARROW_MODIFIER,            0x0000},
    {EfiKeyDownArrow,   0x0000, 0x0000, 0x0000, 0x0000, EFI_DOWN_ARROW_MODIFIER,            0x0000},
    {EfiKeyRightArrow,  0x0000, 0x0000, 0x0000, 0x0000, EFI_RIGHT_ARROW_MODIFIER,           0x0000},
    {EfiKeyZero,        L'0',   0x0000, 0x0000, 0x0000, EFI_INSERT_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
    {EfiKeyPeriod,      L'.',   0x0000, 0x0000, 0x0000, EFI_DELETE_MODIFIER,                EFI_AFFECTED_BY_NUM_LOCK},
};
// The string is of the format <Lang-Code-of-the-string><space><String>, as specificed in the UEFI specification
MY_DESCRIPTORS ChineseDescriptor = {Chinese404Keys, sizeof(Chinese404Keys), 
                            STRING_TOKEN(STR_KBD_LANGUAGE_CHINESE), EFI_KEYBOARD_CHINESE_404_GUID};
#endif

/// Global variable of pointers to MY_DESCRIPTORS structures for the keyboard layouts that will be installed to the Hii Database.
MY_DESCRIPTORS *KeyboardLayoutsTable[] = {
#if ENGLISH_KEYBOARD_LAYOUT == 1
    &EnglishDescriptor,
#endif
#if SPANISH_KEYBOARD_LAYOUT == 1
    &SpanishDescriptor,
#endif
#if FRENCH_KEYBOARD_LAYOUT == 1
    &FrenchDescriptor,
#endif
#if PORTUGUESE_KEYBOARD_LAYOUT == 1
    &PortugueseDescriptor,
#endif
#if DUTCH_KEYBOARD_LAYOUT == 1
    &DutchDescriptor,
#endif
#if GERMAN_KEYBOARD_LAYOUT == 1
    &GermanDescriptor,
#endif
#if ITALIAN_KEYBOARD_LAYOUT == 1
    &ItalianDescriptor,
#endif
#if SWEDISH_KEYBOARD_LAYOUT == 1
    &SwedishDescriptor,
#endif
#if DANISH_KEYBOARD_LAYOUT == 1
    &DanishDescriptor,
#endif
#if FINNISH_KEYBOARD_LAYOUT == 1
    &FinnishDescriptor,
#endif
#if NORWEGIAN_KEYBOARD_LAYOUT == 1
    &NorwegianDescriptor,
#endif
#if RUSSIAN_KEYBOARD_LAYOUT == 1
    &RussianDescriptor,
#endif
#if JAPANESE_KEYBOARD_LAYOUT == 1
    &JapaneseDescriptor,
#endif
#if KOREAN_KEYBOARD_LAYOUT == 1
    &KoreanDescriptor,
#endif
#if CHINESE_KEYBOARD_LAYOUT == 1
    &ChineseDescriptor,
#endif
    NULL
};
/// Global variable that defines the number of keyboard layouts contained in the KeyboardLayoutsTable global variable
UINT16 NumLayouts = sizeof(KeyboardLayoutsTable) / sizeof(MY_DESCRIPTORS*) - 1;

#pragma pack(1)
/**
 This structure is a holding structure for information about a keyboard layout.  It hold a list
 of string translations and the Languages that go along with them.  It also tracks the size, in 
 bytes of that string
 */
typedef struct _DESCRIPTOR_BUNDLE {
    UINTN   Size;  ///< number of bytes that the String Bundle takes up
    EFI_DESCRIPTION_STRING_BUNDLE *StringBundle; ///< pointer to the String Bundle for a specific Keyboard Layout
} DESCRIPTOR_BUNDLE;
#pragma pack()

// Constant that tells max length of the Language strings.  This is just a starter value to allocate space.  
//  If we run out of space, we will allocate a larger amount of memory
#define DESCRIPTOR_STRING_LENGTH 30

/**
 This function gets the list of languages that are supported within the HiiDatabase indicated by HiiHandle
 
 @param PackageLanguages On exit. a semicolon separated list of languages in RFC-4646 format
 @param NumLanguages On exit, contains the number of languages found in the Hii Package
 @return EFI_STATUS
 @retval EFI_SUCCESS List of languages collected and returned as expected
 @retval EFI_INVALID_PARAMETER No languages were returned from HiiGetSupportedLanguages
 */
EFI_STATUS GetLanguages(CHAR8 **PackageLanguages, UINT8 *NumLanguages )
{
    CHAR8 *StringPtr;
    
    // Get the packed string list from the Hii Database
    *PackageLanguages = HiiGetSupportedLanguages(HiiHandle);
    ASSERT(*PackageLanguages != NULL);
    if (*PackageLanguages == NULL)
        return EFI_INVALID_PARAMETER;
    
    // Count the number of languages rreturn
    StringPtr = *PackageLanguages;
    while (*StringPtr != '\0')
    {
        if (*StringPtr == ';')
            (*NumLanguages)++;
        StringPtr++;
    } 
    // the last string should be NULL terminated not semicolon terminated, 
    //  but this is a check just in case the last string was in error and 
    //  String ended in a semicolon and then a NULL value
    if (*(StringPtr - 1) != ';')
        (*NumLanguages)++;
        
    return EFI_SUCCESS;
}


/**
  This function is used to create the Descriptor String Bundle and calculate its size
  
  This function takes the Keyboard descriptor and generates two things:
  1) It produces the Descriptor String Bundle which contains a byte packed list of Descriptor Strings
      and the languages that each String apples to.  
  2) Calculates the size of the EFI_DESCRIPTION_STRING_BUNDLE and returns it to the parent function
  See the Definition of EFI_DESCRIPTION_STRING_BUNDLE and EFI_DESCRIPTION_STRING in the UEFI Spec 
  for more information on how the strings are supposed to be formed.
  
 @param Descriptor input - pointer to a Keyboard layout
 @param DescriptorBundle On exit this will point to a memory buffer that contains the EFI_DESCRIPTION_STRING_BUNDLE for the layout passed in
 @return UINTN Size of the Description String Bundle for the Keyboard Layout passed in
 */
UINTN CreateDescriptorBundleForLayoutSize( 
        IN MY_DESCRIPTORS *Descriptor, 
        OUT EFI_DESCRIPTION_STRING_BUNDLE **DescriptorBundle)
{
    EFI_STATUS Status;
    CHAR8 *PackageLanguages = NULL;
    CHAR8 *LangPtr = NULL;
    UINT8 NumLanguages = 0;
    UINTN BundleLength = 0;
    CHAR16 *CurrentPosition;
    STRING_REF StrToken;
    UINTN StringLength = 0;
    UINTN Idx = 0;
    UINTN Size = 0;
    
    // get the list of languages and how many there are in the HII package
    Status = GetLanguages(&PackageLanguages, &NumLanguages);
    if (EFI_ERROR(Status))
        return 0;  // if no languages are found in the database return no need to continue to process

    // Allocate memory for the Descriptor String Bundle
    //     DescriptionBundle size                   +  # Lang *  sizeof(CHAR16) *  length per descriptor string
    Size = sizeof(EFI_DESCRIPTION_STRING_BUNDLE) + NumLanguages * (sizeof(CHAR16) * DESCRIPTOR_STRING_LENGTH);
    gBS->AllocatePool(EfiBootServicesData, Size, (VOID**)DescriptorBundle);
    
    // starts the length of the bundle with the size of the Description Count
    // the count will increase as we add strings for each language
    BundleLength = sizeof(UINT16); 
    (*DescriptorBundle)->DescriptionCount = 0;

    // Get one string at a time.  The Bundle is EFI_DESCRIPTION_STRING_BUNDLE
            // UINT16 DescriptionCount;
            // EFI_DESCRIPTION_STRING DescriptionString[];
    // EFI_DESCRIPTION_STRING are:
            //CHAR16 Language[];
            //CHAR16 Space;
            //CHAR16 DescriptionString[];
    // Calculate the total length return it and a pointer to the string bundle

    // this is the string token to get for each language  Stored on the Layout Descriptor
    StrToken = Descriptor->Token; 
    LangPtr = PackageLanguages;
    CurrentPosition = (CHAR16*)(&(*DescriptorBundle)->DescriptionString);
    // loop through the languages to find them all and put them in the Descriptor Bundle
    for (Idx = 0; Idx < NumLanguages; Idx++)
    {
        CHAR16 *String;
        CHAR8 Lang[20];
        UINT8 i;
        
        i = 0;
        // get the next language
        while ((*LangPtr != ';') && (*LangPtr != '\0'))
        {
            Lang[i] = *LangPtr;
            i++;
            LangPtr++;
        }
        // NULL Terminate Lang
        Lang[i] = 0;
        
        // Move LangPtr passed to the next language if next character is not a NULL
        if (*LangPtr != '\0')
            LangPtr++;  
        
        // get string for that language
        // Possible problem here.  Get string gets one of a couple strings
        //  the string from the language you request, 
        //  the String from the current language, 
        //  the String from the frist language it comes to if the first two fail
        //  or NULL if none of the above exist.
        String = HiiGetString(HiiHandle, StrToken, Lang);
        if (String == NULL)
            continue;
    
        // Get the length of the new string
        // add one for null character and multiple by size of unicode characters to get Byte length
        StringLength = (StrLen(String) + 1) * sizeof(CHAR16); 

        if (BundleLength + StringLength > Size)
        {
            UINTN NewSize = 0;
            UINT8 *NewString;
            
            // reallocate the string and copy it into the new string
            DEBUG((-1,"ReAllocate Bundle String\n\r"));
            // Zero Based Counter for number of languages left
            NewSize = Size + (NumLanguages - Idx - 1) * DESCRIPTOR_STRING_LENGTH;  
            // Allocate memory
            Status = gBS->AllocatePool(EfiBootServicesData, NewSize, &NewString);
            if (EFI_ERROR(Status))
            {
                // if not enough memory is available, then free allocations and exit 
                gBS->FreePool(*(DescriptorBundle));
                gBS->FreePool(PackageLanguages);
                return 0;
            }
            
            // Copy string across and set Size to the new string size
            gBS->CopyMem(NewString, *(DescriptorBundle), Size);
            Size = NewSize;
    
            // Now clean up
            gBS->FreePool(*DescriptorBundle);
            (*DescriptorBundle) = (EFI_DESCRIPTION_STRING_BUNDLE *)NewString;
        }
        
        // Copy the new string into the Bundle
        gBS->CopyMem(CurrentPosition, String, StringLength);
        // keep track of the current size of the StringBundle
        BundleLength += StringLength;
        
        // Advance pointer to the position for the next EFI_DESCRIPTION_STRING
        // remember that StringLength is in Bytes and CurrentPosition is a CHAR16* so divide the 
        // amount to move the pointer forward by sizeof (CHAR16)
        CurrentPosition += (StringLength / sizeof(CHAR16)); 
        (*DescriptorBundle)->DescriptionCount++;

        gBS->FreePool(String);

    }
    
    
    // free the list of languages allocated in call to HiiGetSupportedLanguages
    gBS->FreePool(PackageLanguages);
    
    return BundleLength;
}

/**
    Using the ELINK-defined list of keyboard layouts, installs
    an HiiPackageList containing the EFI_HII_KEYBOARD_LAYOUTs.

    @param ImageHandle the ImageHandle on which this module resides.
    @param SystemTable pointer to the EFI_SYSTEM_TABLE


    @retval EFI_SUCCESS The package was successfully installed
    @retval EFI_NOT_FOUND The HiiDatabase Protocol could not be found
    @retval EFI_OUT_OF_RESOURCES Not enough memory to perform operation

**/
EFI_STATUS InstallKeyboards( IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS Status;
    EFI_HII_PACKAGE_LIST_HEADER *HiiPackage = NULL;
    EFI_HII_HANDLE KeyBoardHiiHandle = 0;
    EFI_GUID KeyboardPackageGuid = EFI_KEYBOARD_PACKAGE_LIST_GUID;
    EFI_HII_DATABASE_PROTOCOL *HiiDatabase = NULL;
    UINTN i;
    UINTN Size;
    DESCRIPTOR_BUNDLE *DescriptorBundleSizeArray;

    // Allocate the memory needed for holding the Descriptor String Bundle array.
    Status = gBS->AllocatePool(EfiBootServicesData, NumLayouts * sizeof(DESCRIPTOR_BUNDLE), (VOID**)&DescriptorBundleSizeArray);
	if (EFI_ERROR(Status))
	    return EFI_OUT_OF_RESOURCES;
	
    // determine the size of the package list header, and the header of the ending package header
    Size =  sizeof(EFI_HII_PACKAGE_LIST_HEADER) +
            sizeof(EFI_HII_KEYBOARD_PACKAGE_HDR) +
            sizeof(EFI_HII_PACKAGE_HEADER);
    
    DEBUG((-1,"InstallKeyboards: Number of Layouts = %d\n\r",NumLayouts));
    // Now add to that the size of each keyboard.
    for (i = 0; (i < NumLayouts) && (KeyboardLayoutsTable[i]->KeyDescriptors != NULL); i++)
    {   
        // store the size of the Descriptor Bundle for future reference in the function
        DescriptorBundleSizeArray[i].Size = CreateDescriptorBundleForLayoutSize(KeyboardLayoutsTable[i], 
                                                                                &(DescriptorBundleSizeArray[i].StringBundle));
        // don't forget to add the Descriptor Bundle Size to this
        Size += sizeof(EFI_HII_KEYBOARD_LAYOUT) + KeyboardLayoutsTable[i]->Size + DescriptorBundleSizeArray[i].Size;
    }
    
    // Allocate space to create the HII list packages
    Status = gBS->AllocatePool(EfiBootServicesData, Size, (VOID**)&HiiPackage);
    if (!EFI_ERROR(Status))
    {
        EFI_HII_KEYBOARD_PACKAGE_HDR *KeyboardPackageHeader;
        EFI_HII_KEYBOARD_LAYOUT *Keyboard;
        EFI_HII_PACKAGE_HEADER *PackageHeader;
        EFI_DESCRIPTION_STRING_BUNDLE *DescriptionStringBundle;

        // clear out the freshly allocated memory
        gBS->SetMem(HiiPackage, Size, 0);

        gBS->CopyMem(&(HiiPackage->PackageListGuid), &KeyboardPackageGuid, sizeof(EFI_GUID));
        HiiPackage->PackageLength = (UINT32)Size;

        // Point to just past the HII Package List header structure
        KeyboardPackageHeader = (EFI_HII_KEYBOARD_PACKAGE_HDR*)(HiiPackage + 1);

        // Fill out the EFI_HII_PACKAGE_HEADER type of the EFI_HII_KEYBOARD_PACKAGE_HDR structure
        KeyboardPackageHeader->Header.Length = (UINT32)(Size - sizeof(EFI_HII_PACKAGE_LIST_HEADER) - sizeof(EFI_HII_PACKAGE_HEADER));
        KeyboardPackageHeader->Header.Type = EFI_HII_PACKAGE_KEYBOARD_LAYOUT;
        KeyboardPackageHeader->LayoutCount = NumLayouts;

        // Move to first keyboard layout
        Keyboard = (EFI_HII_KEYBOARD_LAYOUT*)(KeyboardPackageHeader+1);

        // now copy the layouts into the package data.
        for (i = 0; i < NumLayouts && KeyboardLayoutsTable[i]->KeyDescriptors != NULL; i++) 
        {
            Keyboard->LayoutLength = (UINT16)(  KeyboardLayoutsTable[i]->Size +
                                                sizeof(EFI_HII_KEYBOARD_LAYOUT) +
                                  // This is the size of both the Bundle struct and the descriptors 
                                                DescriptorBundleSizeArray[i].Size ); 

            gBS->CopyMem(&(Keyboard->Guid), &KeyboardLayoutsTable[i]->Guid, sizeof(EFI_GUID));
            Keyboard->DescriptorCount = (UINT8)(KeyboardLayoutsTable[i]->Size / sizeof(EFI_KEY_DESCRIPTOR));
            gBS->CopyMem((UINT8*)(Keyboard+1), (UINT8*)(KeyboardLayoutsTable[i]->KeyDescriptors), KeyboardLayoutsTable[i]->Size);

            // AMITODO: Support multiple languages for the DescriptionString
            Keyboard->LayoutDescriptorStringOffset = (UINT32)(KeyboardLayoutsTable[i]->Size + sizeof(EFI_HII_KEYBOARD_LAYOUT));
            DescriptionStringBundle = (EFI_DESCRIPTION_STRING_BUNDLE*)((UINT8*)Keyboard + Keyboard->LayoutDescriptorStringOffset);

            
            // Set the description string bundle. this is just EFI_DESCRIPTION_STRING_BUNDLE which is 
            //  a count and a series of EFI_DESCRIPTION_STRINGs
            //  EFI_DESCRIPTION_STRING is just a series of specially formatted EFI_STRINGs
            gBS->CopyMem(
                DescriptionStringBundle,
                DescriptorBundleSizeArray[i].StringBundle,
                DescriptorBundleSizeArray[i].Size);
            // now that we have copied the descriptor string bundle into the package, free it
            gBS->FreePool(DescriptorBundleSizeArray[i].StringBundle);
            // Move to next keyboard layout
            Keyboard = (EFI_HII_KEYBOARD_LAYOUT*)((UINT8*)Keyboard + Keyboard->LayoutLength);
        }

        // Keyboard pointer is already at the end of the keyboard layouts
        PackageHeader = (EFI_HII_PACKAGE_HEADER*)Keyboard;
        PackageHeader->Length = sizeof(EFI_HII_PACKAGE_HEADER);
        PackageHeader->Type = EFI_HII_PACKAGE_END;

        Status = gBS->LocateProtocol(&gEfiHiiDatabaseProtocolGuid, NULL, (VOID**)&HiiDatabase);
        if (!EFI_ERROR(Status))
            Status = HiiDatabase->NewPackageList(HiiDatabase, HiiPackage, ImageHandle, &KeyBoardHiiHandle);

        gBS->FreePool(HiiPackage);
    }
    
    gBS->FreePool(DescriptorBundleSizeArray);
    return Status;
}

/**
	Callback to verify keyboard layout is correct before continuing to keyboard input
	
    Callback for gEfiSimpleTextOutProtocolGuid event. Check if the keyboard
    layout has changed since it was installed at the entry point. If it
    has changed, reinstall keyboard layout by calling SetKeyboardLayout().

    @param Event Callback event.
    @param Context Context for this callback.  Unused.


    @return VOID

**/
VOID VerifyKeyboardLayout(IN EFI_EVENT Event, IN VOID* Context)
{
	EFI_STATUS Status;
    EFI_GUID SetupGuid = SETUP_GUID;
    SETUP_DATA mSetupData;
    UINTN mSetupDataSize = sizeof(SETUP_DATA);

    DEBUG((-1, "Callback VerifyKeyboardLayout has been called\n\r"));
    
    Status = gRT->GetVariable(
        L"Setup", 
        &SetupGuid, 
        NULL, 
        &mSetupDataSize, 
        &mSetupData
    );
    if (!EFI_ERROR(Status)) 
    {
        DEBUG((-1, "found Setup Data\n\r"));
    	if (KeyboardSelection != mSetupData.KeyboardSelection)        	
    	{
    	    DEBUG((-1, "KeyboardSelection was changed\n\r"));

    		SetKeyboardLayout();
    	}
    	else
    	{
    	    DEBUG((-1, "NO change\n\r"));
    		
    	}
    }
    
    if (Event != NULL)
    	gBS->CloseEvent(Event);
}

/**
    Read the setup data variable and set the keyboard layout accordingly

    @param Event the event which caused this function to be executed
    @param Context Context for this callback.

    @retval VOID
**/
VOID SetKeyboardLayout (VOID)
{
    EFI_STATUS Status;

    EFI_GUID SetupGuid = SETUP_GUID;
    SETUP_DATA mSetupData;
    UINTN mSetupDataSize = sizeof(SETUP_DATA);

    EFI_HII_DATABASE_PROTOCOL *HiiDatabase = NULL;
    UINT16 LayoutGuidBufferLength = sizeof(EFI_GUID);
    EFI_GUID *KeyboardLayoutGuidBuffer = NULL;

    UINTN numGuids = 0;
    BOOLEAN mKeyboardsPresent[MAX_KEYBOARD_LAYOUTS];
    UINTN mKeyboardsPresentSize = sizeof(mKeyboardsPresent);

    Status = gBS->LocateProtocol(&gEfiHiiDatabaseProtocolGuid, NULL, (VOID**)&HiiDatabase);
    if (!EFI_ERROR(Status)) {
        gBS->SetMem(mKeyboardsPresent, mKeyboardsPresentSize, 0);

        // Allocate some space for some GUIDs
        Status = gBS->AllocatePool(EfiBootServicesData, LayoutGuidBufferLength, (VOID**)&KeyboardLayoutGuidBuffer);
        if (!EFI_ERROR(Status)) {
            Status = HiiDatabase->FindKeyboardLayouts(HiiDatabase, &LayoutGuidBufferLength, KeyboardLayoutGuidBuffer);
            if (Status == EFI_BUFFER_TOO_SMALL) {
                // We need space for more GUIDs, reallocate the buffer and try again
                gBS->FreePool(KeyboardLayoutGuidBuffer);
                Status = gBS->AllocatePool(EfiBootServicesData, LayoutGuidBufferLength, (VOID**)&KeyboardLayoutGuidBuffer);
                if (!EFI_ERROR(Status))
                    Status = HiiDatabase->FindKeyboardLayouts(HiiDatabase, &LayoutGuidBufferLength, KeyboardLayoutGuidBuffer);
                else
                    return;
            }
            if (!EFI_ERROR(Status)) {
                // Got the list of GUIDs. They should be in the same order as they were when the strings were initialized
                numGuids = LayoutGuidBufferLength / sizeof(EFI_GUID);

                // Try to get the setup data
                Status = gRT->GetVariable(L"Setup", &SetupGuid, NULL, &mSetupDataSize, &mSetupData);
                if (!EFI_ERROR(Status)) {
                    Status = gRT->GetVariable(L"KeyboardsPresent", &SetupGuid, NULL, &mKeyboardsPresentSize, &mKeyboardsPresent);
                    if (!EFI_ERROR(Status))
                    {
                        if (mSetupData.KeyboardSelection < numGuids && mKeyboardsPresent[mSetupData.KeyboardSelection] == TRUE)
                        {
                            HiiDatabase->SetKeyboardLayout(HiiDatabase, &(KeyboardLayoutGuidBuffer[mSetupData.KeyboardSelection]));
                            KeyboardSelection = mSetupData.KeyboardSelection;
                        }
                        else
                        {
                            // Set to the first layout defined if the setup data was not valid
                            HiiDatabase->SetKeyboardLayout(HiiDatabase, &(KeyboardLayoutGuidBuffer[0]));
                            KeyboardSelection = 0;
                        }
                    }
                }
            }
            gBS->FreePool(KeyboardLayoutGuidBuffer);
        }
    }
}


/**
    Entry point for Uefi21Keyboards. Installs the Keyboard Layout
    package and registers a callback to set the current keyboard layout.

    @param ImageHandle the ImageHandle on which this module resides.
    @param SystemTable pointer to the EFI_SYSTEM_TABLE


    @retval EFI_SUCCESS The keyboard layout package was successfully installed
    @retval EFI_NOT_FOUND The HiiDatabase Protocol could not be found
    @retval EFI_OUT_OF_RESOURCES Not enough memory to perform operation

**/
EFI_STATUS EFIAPI KeyboardLayoutsEntry(IN EFI_HANDLE ImageHandle, IN EFI_SYSTEM_TABLE *SystemTable)
{
    EFI_STATUS Status;
    EFI_EVENT Event = NULL;
    VOID *pRegistration = NULL;

    InitAmiLib(ImageHandle, SystemTable);
    // Load the Language strings for use when creating 
    //  the keyboard layout string descriptor bundle
    Status = LoadStrings(ImageHandle, &HiiHandle);
    if (EFI_ERROR(Status))
        ASSERT(Status == EFI_SUCCESS);
    
    // Register a callback for All Devices Connected protocol.
    // This lets us set the keyboard layout after everything's been loaded.
    Status = InstallKeyboards(ImageHandle, SystemTable);

    SetKeyboardLayout();
    if (!EFI_ERROR(Status))
    {
        Status = gBS->CreateEvent(
            EVT_NOTIFY_SIGNAL, 
            TPL_CALLBACK, 
            VerifyKeyboardLayout, 
            NULL, 
            &Event
        );
        if(!EFI_ERROR(Status)) 
		{
            Status = gBS->RegisterProtocolNotify(
                &gEfiSimpleTextOutProtocolGuid, 
                Event, 
                &pRegistration
            );
        }
    }

    return Status;
}
