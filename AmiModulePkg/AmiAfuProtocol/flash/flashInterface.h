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
FlashInterface.h

This is the header file of flash functions.

*/
#ifndef _SMIINTERFACE_H_
#define _SMIINTERFACE_H_

#include <Token.h>
#include "../basictypes.h"

#define FLASH_PAGE_SIZE		0x400
#define FLASH_PAGE_COUNT	0x44
#define FILE_BUF_SIZE		4096
#define SmiBufferBlockSize 	4096

#define MAXNCBLK    16


void 		SendSmi( UINT8 SMINumber );
int 		EnableFlashIfc();
int 		DisableFlashIfc();
EFI_STATUS 	FLASH_EraseBlock( UINT32 Offset, UINT32 Length, UINTN Section, UINTN Frequency, CallBackFn_T CallBackFunc );
EFI_STATUS 	FLASH_WriteBlock( UINT32 Offset, UINT32 Length, UINT8 *Data, UINTN Section, UINTN Frequency, CallBackFn_T CallBackFunc );
EFI_STATUS 	FLASH_ReadBlock( UINT32 Offset, UINT32 Length, UINT8 *Data, UINTN Section, UINTN Frequency, CallBackFn_T CallBackFunc );
EFI_STATUS  FLASH_VerifyBlock( UINT32 Offset, UINT32 Length, UINT8 *Data, UINTN Section, UINTN Frequency, CallBackFn_T CallBackFunc );
void 		GetBiosInfo();
void        DumpBiosInfo();

void        AllocateMemory();
void        FreeMemory();

EFI_STATUS FlashLibAfterOperation (
    UINT32          Operation,
    UINT32          Offset,
    UINT32          Size,
    VOID            *Data,
    CallBackFn_T    CallBack);

EFI_STATUS FlashLibBeforeOperation (
    UINT32          Operation,
    UINT32          Offset,
    UINT32          Size,
    VOID            *Data,
    CallBackFn_T    CallBack);

/**
 *  The current FLASH library status. There is an internal flag stores the status
 *  the FLASH library. User may use GetLastFlashStatus() to retrieve detail
 *  information.
 */
typedef enum {
    FLASH_ERASE_RTNVHook,        ///< The flash library is erasing FLASH chip.
    FLASH_WRITE_RTNVHook,        ///< The flash library is writing FLASH chip.
    FLASH_READ_RTNVHook,         ///< The flash library is reading FLASH chip.
    FLASH_VERIFY_RTNVHook,       ///< The flash library is verifying FLASH chip.
    FLASH_OEM_RTNVHook,          ///< The flash library is processing OEM SW-SMI.
} ENUM_FLASH_STATUS;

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
