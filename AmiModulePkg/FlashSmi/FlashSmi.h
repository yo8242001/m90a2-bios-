//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Uefi.h>

#define FSMI_SIGNATURE (UINT32)SIGNATURE_32('F','S','M','I')

#define FLASH_SMI_COMMUNICATE_SIZE (OFFSET_OF(EFI_SMM_COMMUNICATE_HEADER, Data) + sizeof(FLASH_SMI_UPDATE))

#define FLASH_SMI_GUID \
    { \
        0x4052ACA8, 0x8D90, 0x4F5A, { 0xBF, 0xE8, 0xB8, 0x95, 0xB1, 0x64, 0xE4, 0x82 } \
    }

#define BDS_CONNECT_DRIVERS_PROTOCOL_GUID \
    { \
        0x3AA83745, 0x9454, 0x4F7A, { 0xA7, 0xC0, 0x90, 0xDB, 0xD0, 0x2F, 0xAB, 0x8E } \
    }

typedef enum
{
    FlashSmiRead,
    FlashSmiWrite,
    FlashSmiErase,
    FlashSmiUpdate,
    FlashSmiEnable,
    FlashSmiDisable,
    FlashSmiUnregister
}FLASH_SMI_SUB_FUNCTION;

#pragma pack(1)
typedef struct
{
    UINT32                  Signature;
    UINTN                   FlashAddress;
    UINTN                   Size;
    EFI_STATUS              Status;
    FLASH_SMI_SUB_FUNCTION  Subfunction;
    UINTN                   DataBuffer;
}FLASH_SMI_UPDATE;
#pragma pack()