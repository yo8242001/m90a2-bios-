/** @file
  The OEM Badging Protocol defines the interface to get the OEM badging 
  image with the display attribute. This protocol can be produced based on OEM badging images.

Copyright (c) 2006 - 2010, Intel Corporation. All rights reserved.<BR>
This program and the accompanying materials are licensed and made available under 
the terms and conditions of the BSD License that accompanies this distribution.  
The full text of the license may be found at
http://opensource.org/licenses/bsd-license.php.                                          
    
THE PROGRAM IS DISTRIBUTED UNDER THE BSD LICENSE ON AN "AS IS" BASIS,                     
WITHOUT WARRANTIES OR REPRESENTATIONS OF ANY KIND, EITHER EXPRESS OR IMPLIED.

**/

#ifndef __EFI_OEM_SPECIAL_LOGO_H__
#define __EFI_OEM_SPECIAL_LOGO_H__

#include "AmiLib.h"
#include "AmiDxeLib.h"
#include "token.h"
#include <Protocol\EfiOemBadging.h>
//
// GUID for EFI OEM Badging Protocol
//
#define EFI_OEM_SPECIAL_LOGO_PROTOCOL_GUID \
  { 0x1c482b51, 0x7d24, 0x491a, {0xb2, 0x77, 0x71, 0xd, 0x9e, 0x28, 0xc4, 0x40 } }

typedef struct _EFI_OEM_SPECIAL_LOGO_PROTOCOL EFI_OEM_SPECIAL_LOGO_PROTOCOL;

#define ENERGY_STAR_GUID \
    { 0xdf4e14f2, 0xb24b, 0x47cd, 0x97, 0xdf, 0xbc, 0x51, 0x41, 0xe8, 0xbb, 0x3c}

#define TCO_LOGO_GUID \
    {0xa4c42981, 0x84ad, 0x44ca, 0x87, 0x10, 0x4f, 0x98, 0xe9, 0x4d, 0x26, 0x1}

#define GIF_LOGO_GUID \
  {0x8b42e144, 0x65d9, 0x4a82, 0xb9, 0x82, 0x35, 0x1, 0x9b, 0x19, 0x93, 0x5f}


#pragma pack(push,1)

typedef enum {
  AnimateFormatGIF,     // Animate GIF logo,  Animate GIF Logo only suppprted one piece
  StaticallyFormmatGIF, // Statically GIF logo
  FormatJPEG,           // JPEG logo
  FormatBMP,            // BMP logo
  FormatUnknown
} OEM_LOGO_FORMAT;
typedef struct {
  BOOLEAN                               LogoDrawn;
  EFI_BADGING_DISPLAY_ATTRIBUTE         Attribute;
  OEM_LOGO_FORMAT                       FormatType;
  UINTN                                 Width;
  UINTN                                 Height;
} OEM_SPECIAL_LOGO_CLEAR_DATA;

typedef struct {
  EFI_GUID                              FileName;
  EFI_BADGING_DISPLAY_ATTRIBUTE         Attribute;
  OEM_LOGO_FORMAT                       Format;
  UINT8                                 LogoIndex; 
} EFI_OEM_SPECIAL_LOGO_DATA;

typedef struct {
#if MAX_SPECIAL_LOGO_SUPPORTED > 0		
   EFI_OEM_SPECIAL_LOGO_DATA    Logo1;
#endif   
#if MAX_SPECIAL_LOGO_SUPPORTED > 1	   
   EFI_OEM_SPECIAL_LOGO_DATA    Logo2; 
#endif
#if MAX_SPECIAL_LOGO_SUPPORTED > 2	   
   EFI_OEM_SPECIAL_LOGO_DATA    Logo3;
#endif   
} EFI_OEM_SPECIAL_LOGO_PROVIDE_DATA;


typedef
EFI_STATUS
(EFIAPI *EFI_GET_LOGO_INFO)(
    IN   UINT8                                     *LogoIndex,
    IN   OUT EFI_BADGING_DISPLAY_ATTRIBUTE         *Attribute,
    IN   OUT EFI_GUID                              *OemSpecialLogoGuid,
    IN   OUT OEM_LOGO_FORMAT                       *FormatType
);

struct _EFI_OEM_SPECIAL_LOGO_PROTOCOL {
	EFI_GET_LOGO_INFO           GetLogoInfo;
};

#pragma pack(pop)

#endif
