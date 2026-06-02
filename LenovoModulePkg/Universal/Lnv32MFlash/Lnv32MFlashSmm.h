//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
#include <Uefi.h>
#include <PiSmm.h>

#include <Library/BaseLib.h>
#include <Library/BaseMemoryLib.h>
#include <Library/DebugLib.h>
#include <Library/MemoryAllocationLib.h>
#include <Library/SmmServicesTableLib.h>
#include <Library/UefiDriverEntryPoint.h>

#include <Library/AmiBufferValidationLib.h>
#include <Library/AmiFlashLib.h>
#include <Library/ExtSpiFlashLib.h>

#include <Protocol/SmmCpu.h>
#include <Protocol/SmmSwDispatch2.h>

//[EIP494113] AMDFlashx64.exe dose not flash full SPI Rom with Pinnacle CPU++>>>
#include <Token.h>
//[EIP494113] AMDFlashx64.exe dose not flash full SPI Rom with Pinnacle CPU++<<<

#define LENOVO_32M_FLASH_TOOL_SMI_NUMBER (UINT8)0xEA
#define LENOVO_32M_FLASH_SIGN SIGNATURE_32('$', 'L', 'V', 'A')

#define LENOVO_32M_FLASH_SUCCESS (UINT8)0x00
#define LENOVO_32M_FLASH_FAIL (UINT8)0x01

#define LENOVO_16MB_LENGTH (UINT32)0x1000000
#define LENOVO_16MB_FLASH_BASE (UINTN)((UINT32)0x00 - LENOVO_16MB_LENGTH)
#define TOP_AREA TRUE
#define BOTTOM_AREA FALSE

#if defined(AMI_MODULE_PKG_VERSION) && (AMI_MODULE_PKG_VERSION >= 52)
//AMI_MODULE_PKG_VERSION >= 52, AmiFlashErase() is declared in AmiFlashLib.h
#if defined(FLASH_VERSION) && (FLASH_VERSION >= 30)
//FLASH_VERSION >= 30, AmiFlashErase() implements AdressOffset parameter
#define LENOVO_32M_FLASH_ERASE(Address,Length,AdressOffset) \
            AmiFlashErase((VOID*)Address,Length,TRUE)
#else
//FLASH_VERSION < 30, AmiFlashErase() doesn't implement AdressOffset parameter,
// changing to use old FlashErase() to avoid conflicting with AmiFlashLib.h
BOOLEAN
FlashErase(
    IN  volatile UINT8  *BlockAddress,
    IN  UINT32          Length
);
#define LENOVO_32M_FLASH_ERASE(Address,Length,AdressOffset) \
            FlashErase((volatile UINT8*)Address,Length)
#endif
#else
//AMI_MODULE_PKG_VERSION < 52, AmiFlashErase() is only defined in AmiFlashLibCommon.c
BOOLEAN
AmiFlashErase(
    IN  VOID    *BlockAddress,
    IN  UINT32  Length
);
#define LENOVO_32M_FLASH_ERASE(Address,Length,AdressOffset) \
            AmiFlashErase((VOID*)Address,Length)
#endif

#pragma pack(1)

typedef struct
{
    UINT32      Signature;      // Signature '$LVA'
    UINT64      BufAddr;        // Physical address of data buffer
    UINT32      BlockAddr;      // Block address of Rom image
    UINT32      BlockSize;      // Size of block (Default 4KBytes)
    UINT32      Checksum;       // Data Checksum
    UINT8       ErrorCode;      // Error code (0: Update Success, 1: Update Fail, 2~255: Preserve)
    UINT8       Reserved[3];    // Reserved bytes
}AMD_32M_FLASH_FUNC_BLOCK;

#pragma pack()
//**********************************************************************
//**********************************************************************
//**                                                                  **
//**        (C)Copyright 1985-2019, American Megatrends, Inc.         **
//**                                                                  **
//**                       All Rights Reserved.                       **
//**                                                                  **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093        **
//**                                                                  **
//**                       Phone: (770)-246-8600                      **
//**                                                                  **
//**********************************************************************
//**********************************************************************
