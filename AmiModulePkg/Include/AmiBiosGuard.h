//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

/** @file AmiBiosGuard.h
  
*/

#ifndef __AMI_BIOSGUARD_H__
#define __AMI_BIOSGUARD_H__

//
// Common definition
//
#define VKEYMOD_SIZE    0x100
#define VKEYEXP_SIZE    0x4
#define SIGNATURE_SIZE  0x100

#define BIOSGUARD_PACKAGE_CERT   524

#define INVALID_IMAGE_SIZE  0x10000000

#ifndef BIOSGUARD_MEUD_BIOS_SIZE
#define BIOSGUARD_MEUD_BIOS_SIZE        INVALID_IMAGE_SIZE
#endif

#ifndef BIOSGUARD_ME_ALIGNMENT_SIZE
#define BIOSGUARD_ME_ALIGNMENT_SIZE     INVALID_IMAGE_SIZE
#endif

#ifndef EC_FIRMWARE_BIN_ALIGNMENT_SIZE
#define EC_FIRMWARE_BIN_ALIGNMENT_SIZE  INVALID_IMAGE_SIZE+0x1000000
#endif

#ifndef FWCAPSULE_FILE_FORMAT
#define FWCAPSULE_FILE_FORMAT   0
#endif

#ifndef FWCAPSULE_IMAGE_ALLIGN
#define FWCAPSULE_IMAGE_ALLIGN  4096
#endif

#ifndef FV_MEFW_CAPSULE_SIZE
#define FV_MEFW_CAPSULE_SIZE    INVALID_IMAGE_SIZE
#endif

#ifndef EC_FIRMWARE_BIN_SIZE
#define EC_FIRMWARE_BIN_SIZE    INVALID_IMAGE_SIZE+0x1000000
#endif

#define BiosGuardUpdateImageFull 'a' // Full IFWI image.
#define BiosGuardUpdateImageBios 'b' // Bios only image.
#define BiosGuardUpdateImageBiosMe 'c' // Bios only image + ME image.
#define BiosGuardUpdateImageBiosMeEc 'd' // Bios only image + ME image + EC image.
#define BiosGuardUpdateImageBiosEc 'e' // Bios only image + EC image.
#define BiosGuardUpdateBiosGuardBin 'f' // Special BiosGuard bin skip BiosGuardCapsuleValidate.

#define AmiBiosGuardType0 0 // ME type
#define AmiBiosGuardType1 1 // BIOS type
#define AmiBiosGuardType2 2 // EC type
#define AmiBiosGuardType3 3 // N/A 
#define AmiBiosGuardType4 4 // N/A
#define AmiBiosGuardType5 5 // N/A
#define AmiBiosGuardType6 6 // N/A
#define AmiBiosGuardType7 7 // N/A
#define AmiBiosGuardType8 8 // N/A
#define AmiBiosGuardType9 9 // External Me part of flash data. don't need to report to BIOS image.

#define AmiBiosGuardMapSize 50 // define BiosGuard desc map size.
#define AmiBiosGuardBlockTypeSize 100 // define BlockType data size.

#define AMI_BIOSGUARD_COMMUNICATION_GUID \
  {0x7779b22b, 0x49d6, 0x4197, {0x85, 0x26, 0x7, 0x73, 0xcc, 0x29, 0x64, 0x62}}

//
// Structure definition
//
#pragma pack (1)
typedef struct {
    //
    // AmiBiosGuardRecoveryAddress for Tool Interface
    //
    UINT64                      Signature;                  // _AMIBSGD
    UINT16                      Version;                    // 0
    UINT16                      ReoveryMode;                // 1: Recovery, 2: Capsule
    UINT32                      ReoveryAddress;             // AP pointer;
} AMI_BIOS_GUARD_RECOVERY;

typedef struct _PUP_SECTIONINFO {  
    UINT32 Offset;          // Flash region offset
    UINT32 Size;            // Flash region size
    UINT32 PUP_Offset;
    UINT32 PUP_Size;
    UINT32 PUPC_Offset;
    UINT32 PUPC_Size;
    UINT32 StatusFlag;      // Flash status flag. Set 1 to get Flash return status.
    UINT64 RetStatus; 
} PUP_SECTIONINFO, *pPUP_SECTIONINFO;

typedef struct {
  UINT32 FirstByte; ///< Linear flash address of the first byte of the signed range, must be aligned to be first byte in the block. Ordering is little-endian.
  UINT32 LastByte;  ///< Linear flash address of the last byte of the signed range, must be aligned to be last byte in the block. Ordering is little-endian.
} SFAM_DATA2;

typedef struct {
    //
    // BIOS Guard for Tool Interface
    //
    UINT8      AmiBiosGuardFlashWearOutProtection;             // FlashWearOutProtection
    UINT8      AmiBiosGuardEnable;             //
    UINT16     AmiBiosGuardBgtSupportVersion;
    // For AMIBiosGuardFlashFlow variable
    UINT32     FlashFlowSize; 
    UINT8      FlashFlowData[512];
    // For AmiBiosGuardFVSkipList
    UINT32     FVSkipListSize; 
    UINT8      FVSkipListData[512];
    SFAM_DATA2  AmiSfamOemData[64];    
} AMI_BIOS_GUARD_AREA;

#pragma pack ()

typedef struct {
    EFI_FFS_FILE_HEADER         FfsHdr;
    EFI_COMMON_SECTION_HEADER   SecHdr;
    EFI_GUID                    SectionGuid;
    UINT8                       FwCapHdr[0];
} AMI_FFS_COMMON_SECTION_HEADER;

typedef enum {
    FvTypeMain,
    FvTypeBootBlock,
    FvTypeNvRam,
    FvTypeBootBlockBackup,
    FvTypeCustom,
    FvTypeMax
} FLASH_FV_TYPE;

typedef enum
{
    BiosGuardRecoveryMode = 1,
    BiosGuardCapsuleMode = 2
} BIOS_GUARD_RECOVERY_TYPE;

#endif

