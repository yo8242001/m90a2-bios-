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
SmiInterface.c

This is the flash interface used for X86 platform.

*/
//---------------------------------------------------------------------------
// Include Files
//---------------------------------------------------------------------------
#include <AmiDxeLib.h>
#include <Token.h>
#include <Protocol/DevicePath.h>
#include <Protocol/LoadedImage.h>
#include <Protocol/FlashProtocol.h>
#include <Protocol/Cpu.h>
#include <Ppi/FwVersion.h>
#include <Flash.h>
#include <Setup.h>
#include <Ffs.h>
#include <AmiLib.h>
#include <Efi.h>
#include <Library/UefiLib.h>

#include <Protocol/AmiAfuProtocol.h>
#include <AmiAfuProtocolElinks.h>

#include <Library/UefiBootServicesTableLib.h>

#include "../flashvar.h"

#include "../../X64/AfuDriver.h"
#include "../flashInterface.h" 
#include "../../X64/MeInterface.h"
#include "../../ofbd_cfg.h"
#include "../../afucommon.h"


static BOOLEAN 	SmiFlashEnabled = FALSE;
UINT8 *	gpIntrBuf = (UINT8*)NULL;
UINTN 	gIntrBufPhyAddr = 0;

extern BOOLEAN gMEEnabled;

extern UINT32 	BbStartAddress;
extern UINT32 	MbStartAddress;
extern UINT32 	NvRamStartAddress;
extern UINT32 	EcStartAddress;
extern UINT32 	OA3StartAddress;
extern UINT32 	OA3BlockSize;


extern FUNC_BLOCK  *gpFuncBlock ;
extern UINTN pPhyAddr;
extern UINT32 BootBlockSize;
extern UINT32 MainBlockSize;
extern UINT32 NvRamSize;
extern UINT32 EcBlockSize;

extern NCBREC   AFU_SysNCBRecList[MAXNCBLK];    ///< AFU System NCB Record List.
extern INT32    AFU_SysNCBCnt;                  ///< AFU System NCB Count.

UINT32 gSmiMailBoxAddress;
UC2SmiMailbox gSmiMailBox;

extern BOOLEAN CallBackExecuteFrequency( UINTN MicroSecond, UINT64 Ticker );


typedef VOID (BIOS_Pre_Update) (UINT32 Flag);
typedef VOID (BIOS_End_Update) (UINT32 Flag);
extern BIOS_Pre_Update* BIOSPreUpdate[];
extern BIOS_End_Update* BIOSEndUpdate[];

/**
    AllocateMemory()
    
    This function allocates buffer for SMI.
    
    @param VOID
    
    @retval VOID
*/
void AllocateMemory()
{
    UC2RegBuffer regBuffer;
    UC2SmiMailbox * pMailBox = (UC2SmiMailbox *)NULL;

    MemSet(&regBuffer, sizeof(UC2RegBuffer), 0);
        
    regBuffer.Ecx = 0xC0000001; 
    regBuffer.Esi = FLASH_PAGE_SIZE * FLASH_PAGE_COUNT;
    regBuffer.Edi = 0x00;
    

    OutPortByte(SW_SMI_IO_ADDRESS, 0xD9, &regBuffer);


    if(regBuffer.Ecx==0)
    {
        gSmiMailBoxAddress = regBuffer.Esi;
        pMailBox = (UC2SmiMailbox *)((PBYTE)regBuffer.Esi);
        MemCpy(&gSmiMailBox, pMailBox, sizeof(UC2SmiMailbox));
    }
    else
        gSmiMailBoxAddress = 0;
    

    if (gSmiMailBoxAddress)
    {
        gpIntrBuf = (UINT8*)((PBYTE)pMailBox->PhysicalAddress);
        MemSet(pMailBox, sizeof(UC2SmiMailbox), 0);
    }
    else
    {
        gpIntrBuf = MallocZ(FLASH_PAGE_SIZE * FLASH_PAGE_COUNT);
    }
    
    gIntrBufPhyAddr = (UINTN)gpIntrBuf;
    pPhyAddr = gIntrBufPhyAddr;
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
    UC2RegBuffer regBuffer;
    UC2SmiMailbox * pMailBox = (UC2SmiMailbox *)NULL; 
    
    if(gSmiMailBoxAddress)
    {
        pMailBox = (UC2SmiMailbox *)gSmiMailBoxAddress;
        
        MemCpy(pMailBox, &gSmiMailBox, sizeof(UC2SmiMailbox));
    
        MemSet(&regBuffer, sizeof(UC2RegBuffer), 0);
    
        regBuffer.Ecx = 0xC0000002;
        
        OutPortByte(SW_SMI_IO_ADDRESS, 0xD9, &regBuffer);
        
        gSmiMailBoxAddress = 0;   
        gpIntrBuf = NULL;
        
        return;
    }
    else    
        pBS->FreePool((PBYTE)pPhyAddr);
}

/**
	SendSmi()
	
	This function issues SMI.
	
	@param SMINumber - 
	
	@retval VOID
*/
void SendSmi( UINT8 SMINumber )
{
	UC2RegBuffer	regBuffer;	
	
 	MemSet(&regBuffer, sizeof(UC2RegBuffer), 0);
	
	regBuffer.Ebx = (UINT32)(gIntrBufPhyAddr & 0xffffffff);
	regBuffer.Ecx = (UINT32)(gIntrBufPhyAddr >> 32);			
	
	OutPortByte(SW_SMI_IO_ADDRESS, SMINumber, &regBuffer);
}

    
/**
	EnableFlashIfc()
	
	This function enables flash interface for X86.
	
	@param VOID 
	
	@retval int - the error code for EnableFlashIfc.
*/
int EnableFlashIfc()
{
	
	((FUNC_BLOCK *)gpIntrBuf)->ErrorCode = 1;
	
	if(SmiFlashEnabled){
		return 0;
	}
	
	SendSmi(SMIFLASH_ENABLE_FLASH);
	
	switch (((FUNC_BLOCK *)gpIntrBuf)->ErrorCode) {
		case 1:
			return 1;
			break;
		case 2:
			return 2;
			break;
		case 3:
			return 3;
			break;
	}
	
	SmiFlashEnabled = TRUE;
	
	return 0;
}

/**
	DisableFlashIfc()
	
	This function disables flash interface for X86.
	
	@param VOID 
	
	@retval int - the error code for DisableFlashIfc.
*/
int DisableFlashIfc()
{
	
	((FUNC_BLOCK *)gpIntrBuf)->ErrorCode = 0;
	
	if(!SmiFlashEnabled){
		return 0;
	}
	
	SendSmi(SMIFLASH_DISABLE_FLASH);

	switch (((FUNC_BLOCK *)gpIntrBuf)->ErrorCode) {
		case 1:
			return 1;
			break;
		case 2:
			return 2;
			break;
		case 3:
			return 3;
			break;
	}
	
	SmiFlashEnabled = FALSE;
	
	return 0;
}

/**
	FLASH_EraseBlock()
	
	This function erases the ROM by block.
	
	@param Offset - The FV address.
	@param Length - The size of FV.
	@param Section - The FV type.
	@param Frequency - The executed frequency of call back function.
	@param CallBackFunc - The call back function.
	
	@retval EFI_STATUS
*/
EFI_STATUS FLASH_EraseBlock( UINT32 Offset, UINT32 Length, UINTN Section, UINTN Frequency, CallBackFn_T CallBackFunc )
{
    UINT32 BlockSize;
    UINT32 Position;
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
    
    //Erase flashpart by SMI
    //Each 4K size, erase once
    BlockSize = SmiBufferBlockSize;
    
    for(Position = 0; Position < Length; Position += BlockSize)  
    {
        if ( Length < (Position + BlockSize)){
            BlockSize = Length - Position;
        }

        gpFuncBlock = (FUNC_BLOCK *)gpIntrBuf;
        gpFuncBlock->ErrorCode = 0xFF;
        gpFuncBlock->BlockAddr = Offset + Position;
        gpFuncBlock->BlockSize = BlockSize;
        
        SendSmi(SMIFLASH_ERASE_FLASH);
        
        if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
        {
            Timer = GetCpuTimer();
            CallBackFunc((UINT64)(Offset + Position),(Offset + Length),(UINT64)Length,(UINTN)(Section | ERASE_BLOCK));
        }

        if (gpFuncBlock->ErrorCode != 0)
        {   
            return EFI_DEVICE_ERROR;
        }
    }   
    
    if(NULL != CallBackFunc)
        CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,(Section | ERASE_BLOCK));
    
    return EFI_SUCCESS;
}

/**
    FLASH_ReadBlock()
    
    This function reads the rom by block.
    
    @param Offset - The FV address.
    @param Length - The size of FV.
    @param *Data - The data buffer.
    @param Section - The FV type.
    @param Frequency - The executed frequency of call back function.
    @param CallBackFunc - The call back function.
    
    @retval EFI_STATUS
*/
EFI_STATUS FLASH_ReadBlock( UINT32 Offset, UINT32 Length, UINT8 *Data, UINTN Section, UINTN Frequency, CallBackFn_T CallBackFunc )
{
    UINT32 BlockSize;
    UINT32 Position;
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
    
    BlockSize = SmiBufferBlockSize;

    for(Position = 0; Position < Length; Position += BlockSize)  
    {
        if ( Length < (Position + BlockSize)){
            BlockSize = Length - Position;
        }
    
        gpFuncBlock = (FUNC_BLOCK *)gpIntrBuf;
        gpFuncBlock->BufAddr = (UINT64)gpIntrBuf + sizeof(FUNC_BLOCK);
        gpFuncBlock->BlockAddr = Offset + Position;
        gpFuncBlock->BlockSize = BlockSize;
        gpFuncBlock->ErrorCode = 0xFF;

        SendSmi(SMIFLASH_READ_FLASH);
        
        MemCpy((VOID *)(Data + Offset + Position), (VOID *)(gpIntrBuf + sizeof(FUNC_BLOCK)), BlockSize);

        if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
        {
            Timer = GetCpuTimer();
            CallBackFunc((UINT64)(Offset + Position),(Offset + Length),(UINT64)Length,(UINTN)(Section | READ_BLOCK));
        }
        
        if (gpFuncBlock->ErrorCode != 0)
        {
            DisableFlashIfc();
            return EFI_DEVICE_ERROR;        
        }
    }
    
    if(NULL != CallBackFunc)
        CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,(Section | READ_BLOCK));
    
    return EFI_SUCCESS;
}

/**
	FLASH_WriteBlock()
	
	This function writes the ROM by block.
	
	@param Offset - The FV address.
	@param Length - The size of FV.
	@param *Data - The ROM file data buffer.
	@param Section - The FV type.
	@param Frequency - The executed frequency of call back function.
	@param CallBackFunc - The call back function.
	
	@retval EFI_STATUS
*/
EFI_STATUS FLASH_WriteBlock( UINT32 Offset, UINT32 Length, UINT8 *Data, UINTN Section, UINTN Frequency, CallBackFn_T CallBackFunc )
{
    UINT32 BlockSize;
    UINT32 Position;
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
    
    //Write flashpart by SMI
    //Each 4K size, write once
    BlockSize = SmiBufferBlockSize;

    for(Position = 0; Position < Length; Position += BlockSize)  
    {
        if ( Length < (Position + BlockSize)){
            BlockSize = Length - Position;
        }
        gpFuncBlock = (FUNC_BLOCK *)gpIntrBuf;
        gpFuncBlock->BufAddr = (UINT64)gpIntrBuf + sizeof(FUNC_BLOCK);
        gpFuncBlock->BlockAddr = Offset + Position;
        gpFuncBlock->BlockSize = BlockSize;
        gpFuncBlock->ErrorCode = 0xFF;

        if (Section & FLASH_OA3_BLOCK)
            MemCpy((VOID *)(gpIntrBuf + sizeof(FUNC_BLOCK)), (VOID *)(Data + Position), BlockSize);
        else
            MemCpy((VOID *)(gpIntrBuf + sizeof(FUNC_BLOCK)), (VOID *)(Data + Offset + Position), BlockSize);
        
        SendSmi(SMIFLASH_WRITE_FLASH);
        
        if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
        {
            Timer = GetCpuTimer();
            CallBackFunc((UINT64)(Offset + Position),(Offset + Length),(UINT64)Length,(UINTN)(Section | WRITE_BLOCK));
        }
        
        if (gpFuncBlock->ErrorCode != 0)
        {
            DisableFlashIfc();
            return EFI_DEVICE_ERROR;        
        }
    }
    
    if(NULL != CallBackFunc)
        CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,(Section | WRITE_BLOCK));
    
    return EFI_SUCCESS;
}

/**
    FLASH_VerifyBlock()
    
    This function reads the rom by block.
    
    @param Offset - The FV address.
    @param Length - The size of FV.
    @param *Data - The data buffer.
    @param Section - The FV type.
    @param Frequency - The executed frequency of call back function.
    @param CallBackFunc - The call back function.
    
    @retval EFI_STATUS
*/
EFI_STATUS FLASH_VerifyBlock( UINT32 Offset, UINT32 Length, UINT8 *Data, UINTN Section, UINTN Frequency, CallBackFn_T CallBackFunc )
{
    UINT32 BlockSize;
    UINT32 Position;
    UINT64 Timer;
    UINTN Second;
    INTN Result;
    
    if(NULL != CallBackFunc)
    {
        Timer = 0;
        if(Frequency!= 0)
            Second = Frequency;
        else
            Second = (UINTN)CALLBACK_TIMER_Default;
    }
    
    BlockSize = SmiBufferBlockSize;

    for(Position = 0; Position < Length; Position += BlockSize)  
    {
        if ( Length < (Position + BlockSize)){
            BlockSize = Length - Position;
        }
    
        gpFuncBlock = (FUNC_BLOCK *)gpIntrBuf;
        gpFuncBlock->BufAddr = (UINT64)gpIntrBuf + sizeof(FUNC_BLOCK);
        gpFuncBlock->BlockAddr = Offset + Position;
        gpFuncBlock->BlockSize = BlockSize;
        gpFuncBlock->ErrorCode = 0xFF;

        SendSmi(SMIFLASH_READ_FLASH);
        
        if (Section & FLASH_OA3_BLOCK)
            Result = MemCmp((VOID *)(Data + Position) , (VOID *)(gpIntrBuf + sizeof(FUNC_BLOCK)), BlockSize);
        else
            Result = MemCmp((VOID *)(Data + Offset + Position) , (VOID *)(gpIntrBuf + sizeof(FUNC_BLOCK)), BlockSize);
      
        
        if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
        {
            Timer = GetCpuTimer();
            CallBackFunc((UINT64)(Offset + Position),(Offset + Length),(UINT64)Length,(UINTN)(Section | VERIFY_BLOCK));
        }
        
        if ((gpFuncBlock->ErrorCode != 0) || (Result != 0))
        {
            DisableFlashIfc();
            return EFI_DEVICE_ERROR;        
        }
        
    }
    
    if(NULL != CallBackFunc)
        CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,(Section | VERIFY_BLOCK));
    
    return EFI_SUCCESS;
}

/**
    RomInfoEx2RomInfo()
    
    This function transfers RomInfoEx to RomInfo.
    
    @param pRomInfoEX - The pointer to RomInfoEx.
    @param pBlockInfo - The pointer to BlockInfo_T.
    
    @retval VOID
*/
VOID RomInfoEx2RomInfo(ROMInfoEX* pRomInfoEX, BlockInfo_T* pBlockInfo)
{
    UINT32 TotalBlock = 0;
    UINT32 i = 0,j = 0;
    BlockInfo_T* pRomInfoExBlockInfo = &(pRomInfoEX->BlockInfo);
    
    UINT32 BlockIndexSt = 0;
    UINT32 BlockIndexEd;
    UINT32 Basecnt;
        
    TotalBlock = pRomInfoEX->TotalBlocks;
            
    for (i = 0 ; i < TotalBlock ; i++)
    {
        BlockIndexEd = BlockIndexSt + pRomInfoExBlockInfo[i].BlockSize / pRomInfoEX->BaseBlockSize;
        Basecnt = BlockIndexSt;
        
        for(j = BlockIndexSt ; j < BlockIndexEd ; j++)
        {           
            pBlockInfo[j].StartAddress = pRomInfoExBlockInfo[i].StartAddress + (pRomInfoEX->BaseBlockSize * (j - Basecnt));
            pBlockInfo[j].BlockSize = pRomInfoEX->BaseBlockSize;
            pBlockInfo[j].Type = pRomInfoExBlockInfo[i].Type;
            
            BlockIndexSt++;
        }       
    }
    
    gpFlashInfo->TotalBlocks = pRomInfoEX->BiosRomSize / pRomInfoEX->BaseBlockSize;
    gFlashBlockSize = pRomInfoEX->BaseBlockSize;
    
}

/**
    GetSystemROMIDLength()
    
    This function gets the length of project id.
    
    @param pBuffer - The pointer to ROM buffer.
    @param ddSize - The size of buffer.
    
    @retval VOID
*/
VOID GetSystemROMIDLength(PBYTE pBuffer, DWORD ddSize)
{
    DWORD i;
    g_OnBoardROMProjectIDLength = 0xFF;
    
    for (i = 0; i < ddSize - 4; i++) 
    {
        if (0 == MemCmp (pBuffer + i, "$BPT", 4)) 
        {
            // Get $BPT information ...
            g_OnBoardROMProjectIDLength = *(BYTE*)(&pBuffer[i+4]);
            
            g_OnBoardRomIsAptioV = FALSE;

            // Get AptioV
            if (i < ddSize - 5)
            {
                if (0 == MemCmp(pBuffer + i + 5, "V", 1))
                {
                    g_OnBoardRomIsAptioV = TRUE;                
                }
            }

            
            break;
        }
    }
}

/**
    GetBiosInfo()
    
    This function gets bios information for X86.
    
    @param void
    
    @retval void
*/
void GetBiosInfo()
{
    ROMInfoEX   *pRomInfoEX = 0;
    ROMInfo     *pRomInfo = (ROMInfo *)NULL;
    BlockInfo_T *pBlkInfo = (BlockInfo_T *)NULL;
    UINT32      RomSize = 0;
    UINT32      i = 0;
    
    DWORD       LastType = 0;
    
    int         FunctionRes = 0;
    
    UINT32      BlockCount, FlashInfoSize;
    
    BOOLEAN  bOnBoardRomIsLarge = FALSE;
    
    if(bIsGotBiosInfo)
        return; 
    
    pRomInfo = (ROMInfo *)gpIntrBuf;

    pRomInfo->Length    = FLASH_PAGE_SIZE * FLASH_PAGE_COUNT;
    pRomInfo->Implemented   = TRUE;
    
    SendSmi(SMIFLASH_GET_FLASH_INFO);   //SMI 0x25 to get bios info
    
    if (0 != (pRomInfo)->Implemented)
    {
        if (14 == (pRomInfo)->Version)
        {
            pRomInfoEX = (ROMInfoEX *)gpIntrBuf;
            pRomInfoEX->Version = 14;
            SendSmi(SMIFLASH_GET_FLASH_INFO);
            
            if (0 == pRomInfoEX->Implemented)
            {
                bOnBoardRomIsLarge = TRUE;
            }
        }
    }
    
    if ((bOnBoardRomIsLarge)&&(pRomInfo->Version == 14))
    {
        BlockCount = pRomInfoEX->BiosRomSize / pRomInfoEX->BaseBlockSize;
        FlashInfoSize = sizeof(ROMInfoEX) + (BlockCount * sizeof(BlockInfo_T));
    }
    else
    {
        BlockCount      = pRomInfo->TotalBlocks;                                // total number of blocks
        FlashInfoSize   = sizeof(ROMInfo) + (BlockCount * sizeof(BlockInfo_T)); // total size of total flash info
    }
    
    gpFlashInfo = (ROMInfo *)AllocMem(FlashInfoSize);
    MemSet(gpFlashInfo, FlashInfoSize, 0);
    
    if (pRomInfo->Version <= 10)
    {
        ROMInfo_Old *RomInfoOld     = (ROMInfo_Old *)pRomInfo;
        gpFlashInfo->Length         = RomInfoOld->Length;
        gpFlashInfo->Implemented    = RomInfoOld->Implemented;
        gpFlashInfo->TotalBlocks    = BlockCount;
        gpFlashInfo->Version        = RomInfoOld->Version;
        MemCpy((VOID *)&gpFlashInfo->BlockInfo, (VOID *)&RomInfoOld->BlockInfo, BlockCount * sizeof(BlockInfo_T));
    }
    else if ((bOnBoardRomIsLarge)&&(pRomInfo->Version == 14))
    {
        ROMInfoEX* pRomInfoEX       = (ROMInfoEX*)pRomInfo;
        gpFlashInfo->Length         = pRomInfoEX->Length;
        gpFlashInfo->Implemented    = pRomInfoEX->Implemented;
        gpFlashInfo->TotalBlocks    = pRomInfoEX->TotalBlocks;
        gpFlashInfo->Version        = pRomInfoEX->Version;
        gpFlashInfo->ECVersionOffset = pRomInfoEX->ECVersionOffset;
        gpFlashInfo->ECVersionMask  = pRomInfoEX->ECVersionMask;
        
        RomInfoEx2RomInfo(pRomInfoEX, (BlockInfo_T*)&(gpFlashInfo->BlockInfo));
    }
    else
        MemCpy((VOID *)gpFlashInfo, (VOID *)pRomInfo, FlashInfoSize);
    
    pBlkInfo = (BlockInfo_T *)&gpFlashInfo->BlockInfo;

    AFU_SysNCBCnt = 0;
    for (i = 0 ; i < MAXNCBLK ; i++)
    {
        AFU_SysNCBRecList[i].Offset = 0xffffffff;
    }

    for (i = 0; i < gpFlashInfo->TotalBlocks; i++){
        RomSize += pBlkInfo[i].BlockSize;
        
        //To get BB, main block, NVRAM size and address
        if(pBlkInfo[i].Type == BOOT_BLOCK){
            
            BootBlockSize += pBlkInfo[i].BlockSize;
            
            if (pBlkInfo[i].StartAddress < BbStartAddress)
                BbStartAddress = pBlkInfo[i].StartAddress;
        }
        
        if(pBlkInfo[i].Type == MAIN_BLOCK){
            MainBlockSize += pBlkInfo[i].BlockSize;
            
            if (pBlkInfo[i].StartAddress < MbStartAddress)
                MbStartAddress = pBlkInfo[i].StartAddress;
        }
        
        if(pBlkInfo[i].Type == NV_BLOCK){
            NvRamSize += pBlkInfo[i].BlockSize;
            
            if (pBlkInfo[i].StartAddress < NvRamStartAddress)
                NvRamStartAddress = pBlkInfo[i].StartAddress;
        }
        
        if(pBlkInfo[i].Type == EC_BLOCK){
            EcBlockSize += pBlkInfo[i].BlockSize;
            
            if (pBlkInfo[i].StartAddress < EcStartAddress)
                EcStartAddress = pBlkInfo[i].StartAddress;
        }
        
        if(pBlkInfo[i].Type == OA3_FLASH_BLOCK_DESC_TYPE){
            OA3BlockSize += pBlkInfo[i].BlockSize;
            
            if (pBlkInfo[i].StartAddress < OA3StartAddress)
                OA3StartAddress = pBlkInfo[i].StartAddress;
        }
        
        if (pBlkInfo[i].Type >= NC_BLOCK)
        {
            if (pBlkInfo[i].Type != LastType)
            {
                AFU_SysNCBRecList[AFU_SysNCBCnt].BlockType = pBlkInfo[i].Type;

                if(AFU_SysNCBRecList[AFU_SysNCBCnt].Offset == 0xffffffff)
                    AFU_SysNCBRecList[AFU_SysNCBCnt].Offset = pBlkInfo[i].StartAddress;

                AFU_SysNCBRecList[AFU_SysNCBCnt].Size += pBlkInfo[i].BlockSize;

                LastType = pBlkInfo[i].Type;
                AFU_SysNCBCnt++;
            }
            else if (pBlkInfo[i].Type == LastType)
            {
                AFU_SysNCBRecList[AFU_SysNCBCnt].Size += pBlkInfo[i].BlockSize;
            }
        }
    }
    
    gRomSize = RomSize;

    // Get RrojectID Length
    GetSystemROMIDLength(gpIntrBuf, FLASH_PAGE_SIZE * FLASH_PAGE_COUNT);
      
    bIsGotBiosInfo = TRUE;
    return;
}

void DumpBiosInfo()
{
    Print(L"gRomSize: %x\n",gRomSize);
    Print(L"BbStartAddress: %x BootBlockSize:%x\n",BbStartAddress,BootBlockSize);
    Print(L"MbStartAddress: %x MainBlockSize:%x\n",MbStartAddress,MainBlockSize);
    Print(L"NvRamStartAddress: %x NvRamSize:%x\n",NvRamStartAddress,NvRamSize);
    Print(L"EcStartAddress: %x EcBlockSize:%x\n",EcStartAddress,EcBlockSize);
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
