//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file KeyboardLayouts.h
    The KeyboardLayouts header file which defines GUIDs for each of the supported layouts
**/

#ifndef __KEYBOARD_LAYOUTS_H_
#define __KEYBOARD_LAYOUTS_H_

#include "UefiHii.h"

/// Definition of the Keyboard Package List GUID. Guid is used when building the Hii Package List that is submitted to the Hii Database
#define EFI_KEYBOARD_PACKAGE_LIST_GUID \
    {0x3214f54a, 0x45f9, 0x46c1, {0xa9, 0x98, 0x7f, 0x91, 0x3f, 0x3a, 0x18, 0xb9}}

/// Definition of the GUID used for describing the English keyboard layout
#define EFI_KEYBOARD_ENGLISH_409_GUID \
    {0x3b3e0065, 0x3398, 0x45fa, {0xb2, 0xec, 0xf0, 0xa1, 0x97, 0x23, 0x9e, 0x9}}

/// Definition of the GUID used for describing the Spanish keyboard layout
#define EFI_KEYBOARD_SPANISH_40A_GUID \
    {0xacfb6326, 0x653b, 0x4b1b, {0x89, 0xa1, 0x35, 0xe7, 0xca, 0x43, 0xbc, 0x36}}

/// Definition of the GUID used for describing the French keyboard layout
#define EFI_KEYBOARD_FRENCH_40C_GUID \
    {0xc1ffbdf7, 0xcf57, 0x47cf, {0xad, 0x5f, 0x58, 0xd9, 0xba, 0x26, 0xf5, 0xca}}

/// Definition of the GUID used for describing the Portuguese keyboard layout
#define EFI_KEYBOARD_PORTUGUESE_416_GUID \
    {0xe7cbd77d, 0xb7aa, 0x446d, {0xa2, 0x2c, 0xc7, 0xd9, 0xab, 0x75, 0xb8, 0xca}}

/// Definition of the GUID used for describing the Dutch keyboard layout
#define EFI_KEYBOARD_DUTCH_413_GUID \
    {0xf1c6da4b, 0x3ab6, 0x42f0, {0xa9, 0x65, 0xa3, 0x1b, 0x1e, 0x0b, 0x43, 0xed}}

/// Definition of the GUID used for describing the German keyboard layout
#define EFI_KEYBOARD_GERMAN_407_GUID \
    {0xa9ad71e9, 0x1ebb, 0x4fe9, {0xac, 0x2c, 0xc6, 0xa6, 0xe4, 0xd9, 0xf6, 0x9e}}

/// Definition of the GUID used for describing the Italian keyboard layout
#define EFI_KEYBOARD_ITALIAN_410_GUID \
    {0x1ecfa48e, 0x18cb, 0x4034, {0x8c, 0xcd, 0x63, 0x78, 0x78, 0x1b, 0xc0, 0xd5}}

/// Definition of the GUID used for describing the Swedish keyboard layout
#define EFI_KEYBOARD_SWEDISH_41D_GUID \
    {0x71944aa3, 0xb8a5, 0x4240, {0x8f, 0x0d, 0x43, 0x49, 0xca, 0x02, 0xb8, 0x34}}

/// Definition of the GUID used for describing the Danish keyboard layout
#define EFI_KEYBOARD_DANISH_406_GUID \
    {0xd3f5e5ff, 0x4d06, 0x4202, {0x94, 0xf6, 0x5e, 0x70, 0x9b, 0xda, 0x9b, 0x17}}

/// Definition of the GUID used for describing the Finnish keyboard layout
#define EFI_KEYBOARD_FINNISH_40B_GUID \
    {0x85d59840, 0xcd5d, 0x4d58, {0x80, 0x99, 0x3c, 0xd1, 0xb5, 0x1c, 0xac, 0x01}}

/// Definition of the GUID used for describing the Norwegian keyboard layout
#define EFI_KEYBOARD_NORWEGIAN_414_GUID \
    {0xcc7b4bd3, 0x6bd0, 0x4902, {0xa7, 0x87, 0xdd, 0x71, 0xc8, 0x5f, 0x6a, 0x4f}}

/// Definition of the GUID used for describing the Russian keyboard layout
#define EFI_KEYBOARD_RUSSIAN_419_GUID \
    {0x255bd70f, 0x2ad7, 0x4d1b, {0xbc, 0xc1, 0xc5, 0xa6, 0x76, 0x01, 0xdf, 0xd9}}

/// Definition of the GUID used for describing the Japanese keyboard layout
#define EFI_KEYBOARD_JAPANESE_411_GUID \
    {0xecd17560, 0x7f6e, 0x4277, {0xa0, 0x1a, 0x1b, 0x4c, 0xff, 0xdb, 0xa0, 0x40}}

/// Definition of the GUID used for describing the Chinese keyboard layout
#define EFI_KEYBOARD_CHINESE_404_GUID \
    {0x5eb6f32c, 0xba5f, 0x4a5b, {0x98, 0x0d, 0x80, 0xc4, 0x77, 0x2d, 0xa9, 0x33}}

/// Definition of the GUID used for describing the Korean keyboard layout
#define EFI_KEYBOARD_KOREAN_412_GUID \
    {0xa351d072, 0xebe4, 0x497e, {0xb8, 0x73, 0xd4, 0x8e, 0x83, 0xe4, 0x47, 0x51}}

/**
  @struct MY_DESCRIPTORS
  @brief Structure used to define an individual keyboard layout
  
  Structure used to collect the keyboard layout information into a single structure.  This is used to make the process
  of determining which keyboard layouts to install into the HiiDatabase easier.
**/
typedef struct {
    EFI_KEY_DESCRIPTOR* KeyDescriptors; ///< Pointer to the EFI_KEY_DESCRIPTOR array of keys that describe a keyboard layout
    UINT16              Size;           ///< Size, in bytes, of the EFI_KEY_DESCRIPTOR structure pointed to by the KeyDescriptors field
    STRING_REF          Token;           ///< Token value of the Unicode string that describes this keyboard layout pointed to by KeyDescriptors
    EFI_GUID            Guid;           ///< Guid associated with the keyboard layout pointed to by KeyDescriptors
} MY_DESCRIPTORS;


#endif
