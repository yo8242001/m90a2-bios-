//
// This file contains an 'Intel Peripheral Driver' and is      
// licensed for Intel CPUs and chipsets under the terms of your
// license agreement with Intel or your vendor.  This file may 
// be modified by the user, subject to additional terms of the 
// license agreement                                           
//
/*++
Copyright (c)  2001 - 2002 Intel Corporation. All rights reserved
This software and associated documentation (if any) is furnished
under a license and may only be used or copied in accordance
with the terms of the license. Except as permitted by such
license, no part of this software or documentation may be
reproduced, stored in a retrieval system, or transmitted in any
form or by any means without the express written consent of
Intel Corporation.


Module Name:

    OEMBadingSupport.h

Abstract:

    Header file for EFI OEM badging support driver

Revision History

++*/

#ifndef _EFI_OEM_BADGING_SUPPORT_H
#define _EFI_OEM_BADGING_SUPPORT_H



#include "AmiLib.h"
#include "AmiDxeLib.h"
#include <protocol\AmiCpuInfo.h>
#include <Protocol\FirmwareVolume.h>
#include <Protocol\PciRootBridgeIo.h>
#include <Protocol\EfiOemBadging.h>


//
// Driver Produced Protocol Prototypes
//

//EFI_GUID gEfiOEMBadgingProtocolGuid = EFI_OEM_BADGING_PROTOCOL_GUID;

#ifndef EFI_DEFAULT_BMP_LOGO_GUID
#define EFI_DEFAULT_BMP_LOGO_GUID \
  {0x7BB28B99,0x61BB,0x11d5,0x9A,0x5D,0x00,0x90,0x27,0x3F,0xC1,0x4D}
#endif

#define EFI_DETAILED_LOGO_FILENAME \
  { 0x7c11cddd, 0x5bef, 0x4e46, 0xb8, 0x7d, 0x2a, 0xbf, 0x91, 0xb6, 0xfd, 0x8b }

#define EFI_OEM_BADGING_FILENAME_INTEL \
  { 0xc65a623f, 0x2768, 0x4700, 0xbe, 0x2c, 0x1d, 0x8b, 0xa2, 0xc4, 0x39, 0x98 }

#define Lenovo_BMP_LOGO_GUID \
  { 0x4d3d82ae, 0x2c3a, 0x4c14, 0x99, 0xbd, 0xd5, 0x96, 0x44, 0xef, 0x6b, 0xc0 }

#define LENOVO_BMP_LOGO_GUID \
  { 0x6c9013d0, 0x4059, 0x4723, 0xaf, 0x2a, 0x5, 0xe6, 0x3f, 0xfe, 0xcf, 0x19 }

#define NEC_BMP_LOGO_GUID \
  { 0xeeca931d, 0xa72a, 0x4f7f, 0xa3, 0x5b, 0xc, 0xd0, 0x8, 0xfb, 0xfc, 0xf }  


#define  CHAGNELOGO_CHECKSUM_INDEX     0
#define  ROMHOLELOGO_CHECKSUM_INDXE    1
#define  LOGO_INDXE                    2

EFI_STATUS
LemGetInfo (
  IN      VOID    *Source,
  IN      UINT32  SrcSize,
  OUT     UINT32  *DstSize,
  OUT     UINT32  *ScratchSize
  );

EFI_STATUS
LemDecompress (
  IN      VOID    *Source,
  IN      UINT32  SrcSize,
  IN OUT  VOID    *Destination,
  IN      UINT32  DstSize,
  IN OUT  VOID   *Scratch,
  IN      UINT32  ScratchSize
  );

//BadgingCommunicateFlashGuid
#define BADGING_COMMUNICATE_FLASH_GUID \
  {0xb6af70f2, 0x6b4f, 0x47ae, 0x99, 0x2b, 0x75, 0x81, 0xb3, 0xe1, 0xd, 0x6d}

#pragma pack (1)

typedef struct _BADGING_COMMUNICATE_FLASH_DATA{
    UINT32                  Signature;
    UINT32                  FlashAddress;
    UINTN                   Size;
    UINT32                  DataBuffer;
    EFI_STATUS              Function_Status;
}BADGING_COMMUNICATE_FLASH_DATA;

typedef struct {
  EFI_GUID                  FileName;
  EFI_BADGING_FORMAT        Format;
  EFI_BADGING_DISPLAY_ATTRIBUTE         Attribute;
  UINTN                     CoordinateX;
  UINTN                     CoordinateY;
  BOOLEAN                               Visible;
} EFI_OEM_BADGING_LOGO_DATA;

typedef struct {
  EFI_OEM_BADGING_LOGO_DATA DetailedLogo;
  EFI_OEM_BADGING_LOGO_DATA Logo;

  EFI_OEM_BADGING_LOGO_DATA Logo1;
  EFI_OEM_BADGING_LOGO_DATA Logo2;
  EFI_OEM_BADGING_LOGO_DATA Intel;
} EFI_OEM_BADGING_PROVIDE_DATA;

typedef struct {
  UINT32                        UncompressedLength;
  UINT8                         CompressionType;
} EFI_FFS_COMPRESSION_HEADER;


#pragma pack()

#endif

//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
