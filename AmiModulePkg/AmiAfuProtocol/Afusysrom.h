//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
/** @file 
Afusysrom.h

This is the header file of AFU generic functions .

*///**********************************************************************
#ifndef _AFUSYSROM_H_
#define _AFUSYSROM_H_

#include "afucommon.h"

#define EFI_FFS_GUID\
        {0x7a9354d9, 0x0468, 0x444a, {0x81, 0xce, 0x0b, 0xf6, 0x17, 0xd8, 0x90, 0xdf}}

// For ME_CAPSULE_FV
#define FV_ME_CAPSULE_GUID\
        {0x9f8b1def, 0xb62b, 0x45f3, {0x82, 0x82, 0xbf, 0xd7, 0xea, 0x19 ,0x80, 0x1b}}


#define AFU_MAXBLOCKSIZE    0x10000

#define MAXNCBLK    16

enum{
    RH_NULL = 0,
    RH_ROMHOLE,
    RH_SLP,

    RH_MAX
};

#pragma pack(1)

// struct EFI_FFS_FILE_HEADER;
// Firmware Volume Header definition
typedef struct EFI_FIRMWARE_VOLUME_HEADER {
    UINT8                   ZeroVector[16];
    EFI_GUID                FileSystemGuid; 
    UINT32                  FvLength;
    UINT32                  Reserve;
    UINT32                  Signature;
    UINT32                  Attributes;
    UINT16                  HeaderLength;
    UINT16                  Checksum;
    UINT8                   Reserved[3];
    UINT8                   Revision;
    EFI_FV_BLOCK_MAP_ENTRY  FvBlockMap[1];  //Variable number of entries
}FVHDR, *LPFVHDR;

// Ffs header Definition
typedef struct EFI_FFS_HEADER {
    EFI_GUID                Name; 
    UINT16                  IntegrityCheck;
    UINT8                   Type;
    UINT8                   Attributes;
    UINT8                   Size[3];
    UINT8                   State;
}FFSHDR, *LPFFSHDR;


#pragma pack()

BOOLEAN     AFU_SysRom_GetFVRang(UINT8 Fvtype, UINT32* pFVStAddr, UINT32* pFV_AllSize, UINT16* pPrevBlockIndex);
BOOLEAN     AFU_SysRom_FV_FFS_DMIGUID(LPFFSHDR lpFfsHand);
BOOLEAN     AFU_SysRom_FV_FFS_OA31KEYGUID(LPFFSHDR lpFfsHand);
INT32       AFU_SysRom_FV_FFS_GUIDRang(LPFFSHDR lpFfsHand);
DWORD       AFU_SysRom_GetRomHole(PBYTE lpSysbuff, DWORD StartAddr, DWORD BlockSize, LPROMHOLEREC lpRomHoleRec);
BOOLEAN     AFU_SysRom_SearchNCB(PBYTE lpSysbuff);
BOOLEAN     AFU_SysRom_HaveSLP20();
BOOLEAN     AFU_SysRom_CheckRomLayoutData(PBYTE pSysBuffer, DWORD gRomSize);
EFI_FFS_FILE_HEADER*  AFU_SysRom_Get_RomLayout_pFFS_Hander();
PBYTE       AFU_SysRom_Get_RomLayout_pRomAreaData(UINT32 * Size);

#endif
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
