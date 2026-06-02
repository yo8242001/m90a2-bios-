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
//**********************************************************************
/** @file 
RuntimeNvramHook.c

This is the flash interface used for AARCH64 platform.

*/
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: FlashLib.cpp
//
// Description:
//
//<AMI_FHDR_END>
//**********************************************************************
#include <AmiDxeLib.h>
#include <Library/BaseLib.h>
#include <Token.h>
#include <Efi.h>
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/AmiAfuProtocol.h>

#include "FakeNvramVar.h"
#include "../flashvar.h"
#include "../../basictypes.h"
#include "../flashInterface.h" 

#define CHECK_STATUS_AND_RETURN(s, expr)    \
        s = expr;                           \
        if (EFI_SUCCESS != s) return s;

UINT8 * gpIntrBuf = (UINT8*)NULL;
UINTN   gIntrBufPhyAddr = 0;


// Module Private Variables
static ENUM_FLASH_STATUS    FlashStatus;
static UINT64               LastFlashAddr;
static UINT32               LastFlashSize;
static UINT8                *LocalStaticData;
static BOOL                 FlashEnabled;

static AFRI_FLASH_UTILITY_BUFFER    Buffer;

static CHAR     m_FlashChipName[MAX_FLASH_CHIP_NAME_LENGTH];
static CHAR16   m_FlashChipName_W[MAX_FLASH_CHIP_NAME_LENGTH];

UINT32 Accumulator = 0;
UINT32 TotalAreaSize = 0;//size for total size of one type FV
/**
    AllocateMemory()
    
    This function allocates buffer.
    
    @param VOID
    
    @retval VOID
*/
void AllocateMemory()
{
    gBS->AllocatePool(EfiBootServicesData, FLASH_PAGE_SIZE * FLASH_PAGE_COUNT, (VOID**)&gpIntrBuf);
    
    gIntrBufPhyAddr = (UINTN)gpIntrBuf;

    MemSet(gpIntrBuf, FLASH_PAGE_SIZE * FLASH_PAGE_COUNT, 0);
        
    return;  
}

/**
    FreeMemory()
    
    This function frees buffer.
    
    @param VOID
    
    @retval VOID
*/
void FreeMemory()
{
    
    if (gpIntrBuf)
        pBS->FreePool((PBYTE)gpIntrBuf);
    
}

/**
    SendSmi()
    
    This function issues SMI.
    
    @param SMINumber - The smi number.
    
    @retval VOID
*/
void SendSmi( UINT8 SMINumber )
{
    UINT8 *pData = 0;
//  POFBD_STRUCT_V2 pOFBDV2 = 0;
    Buffer.Command = SMINumber;

    pData = (UINT8 *)&Buffer;
//  pOFBDV2 = (POFBD_STRUCT_V2)(VOID *)(pData + sizeof(UINT32));
    MemCpy((VOID *)(pData + sizeof(UINT32)), (VOID *)gpIntrBuf, sizeof(AFRI_FLASH_UTILITY_BUFFER) - sizeof(UINT32));
//  WriteOut("[DEBUG] Call SMI (0x%x)\n", Buffer.Command);
//  WriteOut("[DEBUG] A OFBD data : ddSignature = %X, dwVersion = %X\n", pOFBDV2->ddSignature, pOFBDV2->dwVersion);
    WRAP_OfbdApiWrapper((UINT8 *)&Buffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);
    MemCpy((VOID *)gpIntrBuf, (VOID *)(pData + sizeof(UINT32)), sizeof(AFRI_FLASH_UTILITY_BUFFER) - sizeof(UINT32));
//  WriteOut("[DEBUG] B OFBD data : ddSignature = %X, dwVersion = %X\n", pOFBDV2->ddSignature, pOFBDV2->dwVersion);
    return TRUE;
}

/**
    GetSystemFlashChipID()
    
    This function gets the ID of system flash chip.
    
    @param PtrRomInfo - The pointer to ROM buffer.
    @param ddSize - The size of AFRI_ROM_INFO.
    
    @retval void
*/
void GetSystemFlashChipID(AFRI_ROM_INFO *PtrRomInfo, UINT32 ddSize)
{
    MemSet(m_FlashChipName, MAX_FLASH_CHIP_NAME_LENGTH, 0);
    if (0 == MemCmp(&(PtrRomInfo->FlashChipInfo.Signature), "$FPS", 4))
    {
        MemCpy(m_FlashChipName, PtrRomInfo->FlashChipInfo.FlashChipName, MAX_FLASH_CHIP_NAME_LENGTH);
        AsciiStrToUnicodeStr(m_FlashChipName,m_FlashChipName_W);
    }
}

/**
    GetSystemROMIDLength()
    
    This function gets the length of system ROM ID.
    
    @param PtrRomInfo - The pointer to system ROM buffer.
    @param ddSize - The size of AFRI_ROM_INFO.
    
    @retval void
*/
void GetSystemROMIDLength(AFRI_ROM_INFO *PtrRomInfo, UINT32 ddSize)
{
    g_OnBoardROMProjectIDLength = 0xFF;
    if (0 == MemCmp(&(PtrRomInfo->TagLength.Signature), "$BPT", 4))
        g_OnBoardROMProjectIDLength = PtrRomInfo->TagLength.Length;
}

/**
    CalculateRomSize()
    
    This function calculate the size of system ROM.
    
    @param void
    
    @retval void
*/
void CalculateRomSize()
{
    AFRI_FLASH_BLOCK_DESC   *pBlkInfo = gpFlashInfo->Blocks;
    UINT32                  highestOffset = 0;
    UINT32 i;

    // Find out the highest block
    for (i = 0; i < gpFlashInfo->TotalBlocks; i++)
        if (pBlkInfo[i].OffsetDevice > pBlkInfo[highestOffset].OffsetDevice)
            highestOffset = i;

    gRomSize = pBlkInfo[highestOffset].OffsetDevice + pBlkInfo[highestOffset].Size;

    gFlashBlockSize = gpFlashInfo->FlashBlockSize;
}

/**
    GetBiosInfo()
    
    This function gets bios information for AARCH64.
    
    @param void
    
    @retval void
*/
void GetBiosInfo()
{
    EFI_STATUS  status;
    
    AFRI_ROM_INFO   *pRomInfo;
    
    if(bIsGotBiosInfo)
        return;
    
    Buffer.Command                              = WRAP_GET_FLASH_INFO;
    Buffer.ControlBlock.BiosInfo.Length         = sizeof(AFRI_ROM_INFO);
    Buffer.ControlBlock.BiosInfo.Implemented    = TRUE;

    CHECK_STATUS_AND_RETURN(status, FlashLibBeforeOperation(WRAP_GET_FLASH_INFO, 0, 0, (VOID *)&Buffer, 0));
    WRAP_FlashApiWrapper((UINT8 *)&Buffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);
    CHECK_STATUS_AND_RETURN(status, FlashLibAfterOperation(WRAP_GET_FLASH_INFO, 0, 0, (VOID *)&Buffer, 0));

    if (0 != Buffer.ControlBlock.BiosInfo.Implemented)
    {
        //Print(L"0 != Buffer.ControlBlock.BiosInfo.Implemented\n");
    }
    
    pRomInfo = &(Buffer.ControlBlock.BiosInfo);
    // Initialize Flash Chip ID
    GetSystemFlashChipID(pRomInfo, sizeof(AFRI_FLASH_UTILITY_BUFFER));
    // Get RrojectID Length
    GetSystemROMIDLength(pRomInfo, sizeof(AFRI_FLASH_UTILITY_BUFFER));
    gBS->AllocatePool(EfiBootServicesData, sizeof(AFRI_ROM_INFO), (VOID**)&gpFlashInfo);
    MemCpy((VOID *)gpFlashInfo, (VOID *)pRomInfo, sizeof(AFRI_ROM_INFO));
    CalculateRomSize();
    
    bIsGotBiosInfo = TRUE;
}

/**
    SetBiosInfo()
    
    This function sets bios information for AARCH64.
    
    @param pRomInfo - The pointer to AFRI_ROM_INFO.
    
    @retval EFI_STATUS, based on the result.
*/
EFI_STATUS SetBiosInfo(AFRI_ROM_INFO *pRomInfo)
{
    EFI_STATUS status = EFI_SUCCESS;

    Buffer.Command                              = WRAP_SET_FLASH_INFO;
    Buffer.ControlBlock.BiosInfo.Length         = sizeof(AFRI_ROM_INFO);
    Buffer.ControlBlock.BiosInfo.Implemented    = TRUE;

    MemCpy((VOID *)&(Buffer.ControlBlock.BiosInfo), (VOID *)pRomInfo, sizeof(AFRI_ROM_INFO));

    CHECK_STATUS_AND_RETURN(status, FlashLibBeforeOperation(WRAP_GET_FLASH_INFO, 0, 0, (VOID *)&Buffer, 0));
    WRAP_FlashApiWrapper((UINT8 *)&Buffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);
    CHECK_STATUS_AND_RETURN(status, FlashLibAfterOperation(WRAP_GET_FLASH_INFO, 0, 0, (VOID *)&Buffer, 0));

    if (0 != Buffer.ControlBlock.BiosInfo.Implemented)
        return ERROR_GET_BIOS_INFO;

    return EFI_SUCCESS;
}

/**
    DumpBiosInfo()
    
    This function dumps the bios information for AARCH64.
    
    @param void
    
    @retval void
*/
VOID DumpBiosInfo()
{
    UINT16                  i;
    AFRI_FLASH_BLOCK_DESC   *pBlockInfo = gpFlashInfo->Blocks;

    Print(L"+------------------------------------------------------------+\n");
    Print(L"| System BIOS Information                                    |\n");
    Print(L"+------------------+-----------------------------------------+\n");
    Print(L"|  Length          | %08X                                |\n", gpFlashInfo->Length);
    Print(L"|  Implemented     | %02X                                      |\n", gpFlashInfo->Implemented);
    Print(L"|  Version         | %02X                                      |\n", gpFlashInfo->Version);
    Print(L"|  TotalBlocks     | %04X                                    |\n", gpFlashInfo->TotalBlocks);
    Print(L"|  ECVersionOffset | %08X                                |\n", gpFlashInfo->ECVersionOffset);
    Print(L"|  ECVersionMask   | %08X                                |\n", gpFlashInfo->ECVersionMask);
    Print(L"+------------------+-----------------------------------------+\n");
    Print(L"| ROM Layout (Block Information)                             |\n");
    Print(L"+------+--------------+--------------+--------------+--------+\n");
    Print(L"|  No  |  File Offset |  Chip Offset |     Size     |  Type  |\n");
    Print(L"+------+--------------+--------------+--------------+--------+\n");
    for (i = 0; i < gpFlashInfo->TotalBlocks; i++)
        Print(L"|  %02d  |   %08X   |   %08X   |   %08X   |   %02X   |\n", i, pBlockInfo[i].OffsetFile, pBlockInfo[i].OffsetDevice, pBlockInfo[i].Size, pBlockInfo[i].Type);
    Print(L"+------+--------------+--------------+--------------+--------+\n");
    Print(L"|  ROM Size        : %08X                                |\n", gRomSize);
    Print(L"|  Block Size      : %08X                                |\n", gFlashBlockSize);
    Print(L"|  Flash Chip Name : %s", m_FlashChipName_W);
    for (i = 0; i < 40 - StrLen(m_FlashChipName_W); i++) Print(L" ");
    Print(L"|\n|  BIOS Tag Length : %d                                       |\n", g_OnBoardROMProjectIDLength);
    Print(L"+------------------------------------------------------------+\n");
}

/**
    EnableFlashIfc()
    
    This function enables flash interface for AARCH64.
    
    @param VOID 
    
    @retval int - the error code for EnableFlashIfc.
*/
int EnableFlashIfc()
{
    EFI_STATUS status  = EFI_SUCCESS;

    FlashEnabled        = FALSE;

    Buffer.Command                          = WRAP_FLASH_ENABLE;
    Buffer.ControlBlock.DataInfo.ErrorCode  = 0;

    CHECK_STATUS_AND_RETURN(status, FlashLibBeforeOperation(WRAP_FLASH_ENABLE, 0, 0, (VOID *)&Buffer, 0));
    WRAP_FlashApiWrapper((UINT8 *)&Buffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);
    CHECK_STATUS_AND_RETURN(status, FlashLibAfterOperation(WRAP_FLASH_ENABLE, 0, 0, (VOID *)&Buffer, 0));

    switch (Buffer.ControlBlock.DataInfo.ErrorCode) {
        case 1:
            return 1;
        case 2:
            return 2;
        case 3:
            return 3;
    }

    FlashEnabled = TRUE;
    return 0;
}

/**
    DisableFlashIfc()
    
    This function disables flash interface for AARCH64.
    
    @param VOID 
    
    @retval int - the error code for DisableFlashIfc.
*/
int DisableFlashIfc()
{
    if (TRUE == FlashEnabled)
    {
        FlashLibBeforeOperation(WRAP_FLASH_DISABLE, 0, 0, (VOID *)&Buffer, 0);

        Buffer.Command = WRAP_FLASH_DISABLE;
        WRAP_FlashApiWrapper((UINT8 *)&Buffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), FALSE);

        FlashLibAfterOperation(WRAP_FLASH_DISABLE, 0, 0, (VOID *)&Buffer, 0);
    }

    FlashEnabled = FALSE;
    
    return 0;
}



/**
    FLASH_EraseBlockEx()
    
    This function erases the ROM by block.
    
    @param Offset - The address for erasing.
    @param Length - The size for erasing.

    
    @retval EFI_STATUS
*/
EFI_STATUS FLASH_EraseBlockEx (
    UINT32          Offset,
    UINT32          Length
)
{
    EFI_STATUS         Status;

    Buffer.Command                          = WRAP_FLASH_ERASE;
    Buffer.ControlBlock.DataInfo.BlockAddr  = Offset;
    Buffer.ControlBlock.DataInfo.BlockSize  = Length;
    Buffer.ControlBlock.DataInfo.ErrorCode  = 1;

    FlashStatus     = FLASH_ERASE_RTNVHook;
    LastFlashAddr   = Offset;
    LastFlashSize   = Length;

    CHECK_STATUS_AND_RETURN(Status, FlashLibBeforeOperation(WRAP_FLASH_ERASE, Offset, Length, (VOID *)&Buffer, NULL));
    WRAP_FlashApiWrapper((UINT8 *)&Buffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);
    CHECK_STATUS_AND_RETURN(Status, FlashLibAfterOperation(WRAP_FLASH_ERASE, Offset, Length, (VOID *)&Buffer, NULL));
    
    Status = (0 == Buffer.ControlBlock.DataInfo.ErrorCode ? EFI_SUCCESS : EFI_DEVICE_ERROR);

    return Status;
}

/**
    FLASH_EraseBlock()
    
    This function erases the ROM.
    
    @param Offset - The starting address for erasing.
    @param Length - The size for erasing.
    @param Section - The FV type.
    @param Frequency - The executed frequency of call back function.
    @param CallBackFunc - The call back function.
    
    @retval EFI_STATUS
*/
EFI_STATUS FLASH_EraseBlock (
    UINT32          Offset,
    UINT32          Length,
    UINTN           Section,
    UINTN           Frequency,
    CallBackFn_T    CallBackFunc
)
{
    EFI_STATUS     Status;
    UINT32          Index, BufferSize = gFlashBlockSize;
    UINT64 Timer;
    UINTN Second;

    if(NULL != CallBackFunc)
    {
        Timer = 0;
        if(Frequency!= 0)
            Second = Frequency;
        else
            Second = (UINTN)CALLBACK_TIMER_Default;
    }
        
    for (Index = 0; Index < Length / BufferSize; Index++) {
        Status = FLASH_EraseBlockEx(Offset + BufferSize * Index, BufferSize);
        if (EFI_SUCCESS != Status) return Status;
        if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
        {
            Timer = GetCpuTimer();
            CallBackFunc(Offset + BufferSize * Index, Offset + TotalAreaSize - Accumulator, TotalAreaSize, (UINTN)(Section | ERASE_BLOCK));
            //CallBackFunc(Offset + BufferSize * Index, Offset + Length, Length, (UINTN)(Section | ERASE_BLOCK));
        }
    }

    // In case that Length cannot be totally divided by BufferSize...
    if (Length % BufferSize) {
        Status = FLASH_EraseBlockEx(Offset + BufferSize * Index, Length % BufferSize);
        if (EFI_SUCCESS != Status) return Status;
        if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
        {
            Timer = GetCpuTimer();
            CallBackFunc(Offset + BufferSize * Index, Offset + Length, Length, (UINTN)(Section | ERASE_BLOCK));
        }
    }

    if (Accumulator + Length == TotalAreaSize)
    {
        if(NULL != CallBackFunc)
            CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,(Section | ERASE_BLOCK));
    }
    
    return Status;
}

/**
    FLASH_WriteBlockEx()
    
    This function writes the ROM by block.
    
    @param Offset - The address for writing.
    @param Length - The size for writing.
    @param *Data - The buffer for writing.
    
    @retval EFI_STATUS
*/
EFI_STATUS FLASH_WriteBlockEx (
    UINT32          Offset,
    UINT32          Length,
    UINT8           *Data
)
{
    EFI_STATUS         Status;

    Buffer.Command                          = WRAP_FLASH_WRITE;
    Buffer.ControlBlock.DataInfo.BlockAddr  = Offset;
    Buffer.ControlBlock.DataInfo.BlockSize  = Length;
    Buffer.ControlBlock.DataInfo.ErrorCode  = 1;

    FlashStatus         = FLASH_WRITE_RTNVHook;
    LastFlashAddr       = Offset;
    LastFlashSize       = Length;
    LocalStaticData     = Data;

    CHECK_STATUS_AND_RETURN(Status, FlashLibBeforeOperation(WRAP_FLASH_WRITE, Offset, Length, (VOID *)Data, NULL));
    MemCpy((VOID *)(Buffer.ControlBlock.DataInfo.Data), (VOID *)Data, Length);
    WRAP_FlashApiWrapper((UINT8 *)&Buffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);
    CHECK_STATUS_AND_RETURN(Status, FlashLibAfterOperation(WRAP_FLASH_WRITE, Offset, Length, (VOID *)Data, NULL));

    Status = (0 == Buffer.ControlBlock.DataInfo.ErrorCode ? EFI_SUCCESS : EFI_DEVICE_ERROR);

    return Status;
}

/**
    FLASH_WriteBlock()
    
    This function writes the ROM.
    
    @param Offset - The starting address for writing.
    @param Length - The size for writing.
    @param *Data - The ROM file data buffer.
    @param Section - The FV type.
    @param Frequency - The executed frequency of call back function.
    @param CallBackFunc - The call back function.
    
    @retval EFI_STATUS
*/
EFI_STATUS FLASH_WriteBlock (
    UINT32          Offset,
    UINT32          Length,
    UINT8           *Data,
    UINTN           Section,
    UINTN           Frequency,
    CallBackFn_T    CallBackFunc
)
{
    EFI_STATUS     Status;
    UINT32          Index, blockIndex, BufferSize = AFRI_BUFFER_SIZE;
    UINT64 Timer;
    UINTN Second;

    if(NULL != CallBackFunc)
    {
        Timer = 0;
        if(Frequency!= 0)
            Second = Frequency;
        else
            Second = (UINTN)CALLBACK_TIMER_Default;
    }
        
    // Flash backward from last block...
    for (Index = Length / gFlashBlockSize; Index != 0; Index--) {
        for (blockIndex = 0; blockIndex < gFlashBlockSize / BufferSize; blockIndex++) {
            Status = FLASH_WriteBlockEx(
                        Offset + gFlashBlockSize * (Index - 1) + BufferSize * blockIndex,
                        BufferSize,
                        Data + gFlashBlockSize * (Index - 1) + BufferSize * blockIndex);
            if (EFI_SUCCESS != Status) return Status;
            if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
            {
                Timer = GetCpuTimer();
                CallBackFunc(Offset + (Length / gFlashBlockSize - Index) * gFlashBlockSize + BufferSize * blockIndex, Offset + TotalAreaSize - Accumulator, TotalAreaSize, (UINTN)(Section | WRITE_BLOCK));
                //CallBackFunc(Offset + (Length / gFlashBlockSize - Index) * gFlashBlockSize + BufferSize * blockIndex, Offset + Length, Length, (UINTN)(Section | WRITE_BLOCK));
            }
        }
    }

    // In case that Length cannot be totally divided by BufferSize...
    if (Length % BufferSize) {
        Status = FLASH_WriteBlockEx(
                    Offset + BufferSize * Index,
                    Length % BufferSize,
                    Data + BufferSize * Index);
        if (EFI_SUCCESS != Status) return Status;
        if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
        {
            Timer = GetCpuTimer();
            CallBackFunc(Offset + Length - Length % BufferSize, Offset + TotalAreaSize - Accumulator, TotalAreaSize, (UINTN)(Section | WRITE_BLOCK));
            //CallBackFunc(Offset + (Length / gFlashBlockSize - Index) * gFlashBlockSize + BufferSize * blockIndex, Offset + Length, Length, (UINTN)(Section | WRITE_BLOCK));
        }
    }

    if (Accumulator + Length == TotalAreaSize)
    {
        if(NULL != CallBackFunc)
            CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,(Section | WRITE_BLOCK));
    }
    
    return Status;
}

/**
    FLASH_ReadBlockEx()
    
    This function reads the ROM by block.
    
    @param Offset - The address for reading.
    @param Length - The size for reading.
    @param *Data - The buffer for reading.
    
    @retval EFI_STATUS
*/
EFI_STATUS FLASH_ReadBlockEx (
    UINT32          Offset,
    UINT32          Length,
    UINT8           *Data
)
{
    EFI_STATUS         Status;

    Buffer.Command                          = WRAP_FLASH_READ;
    Buffer.ControlBlock.DataInfo.BlockAddr  = Offset;
    Buffer.ControlBlock.DataInfo.BlockSize  = Length;
    Buffer.ControlBlock.DataInfo.ErrorCode  = 1;

    FlashStatus         = FLASH_ERASE_RTNVHook;
    LastFlashAddr       = Offset;
    LastFlashSize       = Length;
    LocalStaticData     = Data;

    CHECK_STATUS_AND_RETURN(Status, FlashLibBeforeOperation(WRAP_FLASH_READ, Offset, Length, (VOID *)Data, NULL));
    WRAP_FlashApiWrapper((UINT8 *)&Buffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);
    CHECK_STATUS_AND_RETURN(Status, FlashLibAfterOperation(WRAP_FLASH_READ, Offset, Length, (VOID *)Data, NULL));

    Status = (0 == Buffer.ControlBlock.DataInfo.ErrorCode ? EFI_SUCCESS : EFI_DEVICE_ERROR);

    MemCpy((VOID *)Data, (VOID *)(Buffer.ControlBlock.DataInfo.Data), Length);

    return Status;
}

/**
    FLASH_ReadBlock()
    
    This function reads the ROM.
    
    @param Offset - The starting address for reading.
    @param Length - The size for reading.
    @param *Data - The data buffer for reading.
    @param Section - The FV type.
    @param Frequency - The executed frequency of call back function.
    @param CallBackFunc - The call back function.
    
    @retval EFI_STATUS
*/
EFI_STATUS FLASH_ReadBlock (
    UINT32          Offset,
    UINT32          Length,
    UINT8           *Data,
    UINTN           Section,
    UINTN           Frequency,
    CallBackFn_T    CallBackFunc
)
{
    EFI_STATUS      Status;
    UINT32          Index, BufferSize = AFRI_BUFFER_SIZE;
    UINT64 Timer;
    UINTN Second;

    if(NULL != CallBackFunc)
    {
        Timer = 0;
        if(Frequency!= 0)
            Second = Frequency;
        else
            Second = (UINTN)CALLBACK_TIMER_Default;
    }
    
    for (Index = 0; Index < Length / BufferSize; Index++)
    {
        Status = FLASH_ReadBlockEx(
                    Offset + BufferSize * Index,
                    BufferSize,
                    Data + BufferSize * Index);
        if (EFI_SUCCESS != Status) return Status;
        if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
        {
            Timer = GetCpuTimer();
            CallBackFunc(Offset + BufferSize * Index, Offset + Length, Length, (UINTN)(Section | READ_BLOCK));
        }
    }

    // In case that Length cannot be totally divided by BufferSize...
    if (Length % BufferSize)
    {
        Status = FLASH_ReadBlockEx(
                    Offset + BufferSize * Index,
                    Length % BufferSize,
                    Data + BufferSize * Index);
        if (EFI_SUCCESS != Status) return Status;
        if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
        {
            Timer = GetCpuTimer();
            CallBackFunc(Offset + BufferSize * Index, Offset + Length, Length, (UINTN)(Section | READ_BLOCK));
        }
    }

    if(NULL != CallBackFunc)
        CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,(Section | READ_BLOCK));
    
    return Status;
}

/**
    FLASH_VerifyBlockEx()
    
    This function verifies the ROM by block.
    
    @param Offset - The address for verifying.
    @param Length - The size for verifying.
    @param *Data - The buffer for verifying.
    
    @retval EFI_STATUS
*/
EFI_STATUS FLASH_VerifyBlockEx (
    UINT32          Offset,
    UINT32          Length,
    UINT8           *Data
)
{
    EFI_STATUS         Status;
    BOOL                Result;

    Buffer.Command                          = WRAP_FLASH_READ;
    Buffer.ControlBlock.DataInfo.BlockAddr  = Offset;
    Buffer.ControlBlock.DataInfo.BlockSize  = Length;
    Buffer.ControlBlock.DataInfo.ErrorCode  = 1;

    FlashStatus         = FLASH_VERIFY_RTNVHook;
    LastFlashAddr       = Offset;
    LastFlashSize       = Length;
    LocalStaticData     = Data;

    WRAP_FlashApiWrapper((UINT8 *)&Buffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);

    Result = MemCmp((VOID *)Data, (VOID *)(Buffer.ControlBlock.DataInfo.Data), Length);
    Status = (0 == Result ? EFI_SUCCESS : EFI_DEVICE_ERROR);

    return Status;
}

/**
    FLASH_VerifyBlock()
    
    This function verifies the ROM.
    
    @param Offset - The starting address for verifying.
    @param Length - The size for verifying.
    @param *Data - The data buffer for verifying.
    @param Section - The FV type.
    @param Frequency - The executed frequency of call back function.
    @param CallBackFunc - The call back function.
    
    @retval EFI_STATUS
*/
EFI_STATUS FLASH_VerifyBlock (
    UINT32          Offset,
    UINT32          Length,
    UINT8           *Data,
    UINTN           Section,
    UINTN           Frequency,
    CallBackFn_T    CallBackFunc
)
{
    EFI_STATUS     Status;
    UINT32          Index, BufferSize = AFRI_BUFFER_SIZE;
    UINT64 Timer;
    UINTN Second;

    if(NULL != CallBackFunc)
    {
        Timer = 0;
        if(Frequency!= 0)
            Second = Frequency;
        else
            Second = (UINTN)CALLBACK_TIMER_Default;
    }
        
    for (Index = 0; Index < Length / BufferSize; Index++) {
        Status = FLASH_VerifyBlockEx(
                    Offset + BufferSize * Index,
                    BufferSize,
                    Data + BufferSize * Index);
        if (EFI_SUCCESS != Status) return Status;
        if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
        {
            Timer = GetCpuTimer();
            CallBackFunc(Offset + BufferSize * Index, Offset + TotalAreaSize - Accumulator, TotalAreaSize, (UINTN)(Section | VERIFY_BLOCK));
            //CallBackFunc(Offset + BufferSize * Index, Offset + Length, Length, (UINTN)(Section | VERIFY_BLOCK));
        }
    }

    // In case that Length cannot be totally divided by BufferSize...
    if (Length % BufferSize) {
        Status = FLASH_VerifyBlockEx(
                    Offset + BufferSize * Index,
                    Length % BufferSize,
                    Data + BufferSize * Index);
        if (EFI_SUCCESS != Status) return Status;
        if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
        {
            Timer = GetCpuTimer();
            CallBackFunc(Offset + BufferSize * Index, Offset + Length, Length, (UINTN)(Section | VERIFY_BLOCK));
        }
    }

    if (Accumulator + Length == TotalAreaSize)
    {
        if(NULL != CallBackFunc)
            CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,(Section | VERIFY_BLOCK));
    }
    
    return Status;
}

EFI_STATUS DumpSystemBios(CallBackFn_T CallBackFunc, UINTN Frequency)
{
    // check whether gpSystemBios is already initialized
    if (gpSystemBios) return EFI_SUCCESS;

    if (!gRomSize) return ERROR_NO_BIOS_SUPPORT;

    // allocate memory buffer for storage
    gBS->AllocatePool(EfiBootServicesData, gRomSize, (VOID**)&gpSystemBios);
    if (!gpSystemBios) return ERROR_MEM_ALLOC;

    return FLASH_ReadBlock(0, gRomSize, gpSystemBios, 0, Frequency, CallBackFunc);
}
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
//**********************************************************************

