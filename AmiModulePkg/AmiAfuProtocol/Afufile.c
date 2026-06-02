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
Afufile.c

This provides generic functions .

*///**********************************************************************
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

#include <Protocol/AmiAfuProtocol.h>
#include <AmiAfuProtocolElinks.h>

#include <Library/UefiBootServicesTableLib.h>
#include <Library/UefiLib.h>

#include <Guid/AmiRomLayout.h>
#include <Pi/PiFirmwareFile.h>

#include <Guid/FirmwareFileSystem2.h>
#include <Guid/FirmwareFileSystem3.h>

#include "flash/flashvar.h"

#include "Afufile.h"
#include "Afusysrom.h"
#include "afucommon.h"
#include "biosinfo.h"
#include "ofbd_cfg.h" //for AllocMem

static INT32            AFU_FileRHCnt;                  ///< AFU File Rom Hole Count.
static BOOLEAN          AFU_RomFile_bHaveSLP20 = FALSE; ///< AFU File Have SLP 2.0

extern BOOLEAN  bUseRomFile;

ROMHOLEREC   AFU_RomFileRHRECList[MAXNCBLK];        ///< AFU Rom File Rom Hole Record List.
ROMHOLEREC   AFU_RomFileSLPRHRECList[SLP_NUMBER];   ///< AFU Rom File SLP2.0 Record List.

static EFI_FFS_FILE_HEADER*   AFU_RomFile_RomLayout_pFFS_Hander;
static AMI_ROM_LAYOUT_HEADER*       AFU_RomFile_RomLayout_pHader;
static AMI_ROM_AREA*    AFU_RomFile_RomLayout_pRomArea;
static BOOLEAN          AFU_RomFile_RomLayout_bFindFFS;
static BOOLEAN          AFU_RomFile_RomLayout_bExist;

static BOOLEAN          AFU_RomFile_ME_FV_Exist;        ///< AFU Rom File ME FV Exist.
static UINT32           AFU_RomFile_ME_FV_StAddr;       ///< AFU Rom File ME FV Start Address.
static DWORD            AFU_RomFile_ME_FV_Size;         ///< AFU Rom File ME FV Size.


static PBYTE            AFU_RomFile_RomLayout_Data = (PBYTE)NULL;
static UINT32           AFU_RomFile_RomLayout_DataSize = 0;


/**
 *  Search Rom File NCB.
 *
 *  Search Rom File Rom Hole and NCB.
 *  
 *  @param[out] lpFilebuff Rom File Buffer.
 *  @retval TRUE Have Rom Hole or NCB.
 *  @retval FALSE Have not Rom Hole and NCB.
 */
BOOLEAN        AFU_RomFile_SearchNCB(PBYTE lpFilebuff)
{
    UINT32  StrAddr = 0;
    UINT32  BlockSize = 0;
    UINT8   HaveRH = 0;
    DWORD   MainRH = 0;
    DWORD   BootRH = 0;
    UINT16  PrevBlockIndex = 0;
    UINT16  TotalBlock = gpFlashInfo->TotalBlocks;
    BOOLEAN    bSacnEndFlag = FALSE;
    UINT8   SLPNumber = 0;

    DWORD i = 0;
    DWORD j = 0;
    
    ROMHOLEREC  TempRHRECList[MAXNCBLK] = {0};
    AFU_FileRHCnt = 0;
    AFU_RomFile_bHaveSLP20 = FALSE;

    
    
    do
    {
        i = MainRH;

        if (AFU_SysRom_GetFVRang(MAINBIOS, &StrAddr, &BlockSize, &PrevBlockIndex))
        {
            bUseRomFile = TRUE;
            MainRH += AFU_SysRom_GetRomHole(lpFilebuff, StrAddr, BlockSize, TempRHRECList);
            if (MainRH)
                HaveRH++;
        }
        //__AFUFILEDBG(WriteOut("[DBG]MainRH = %d\n", MainRH);)
        for ( ; i < MainRH ; i++)
        {
            if (RH_ROMHOLE == TempRHRECList[i].Type)
            {
                AFU_RomFileRHRECList[AFU_FileRHCnt] = TempRHRECList[i];
                AFU_FileRHCnt++;
            }
            else if (RH_SLP == TempRHRECList[i].Type)
            {
                AFU_RomFileSLPRHRECList[SLPNumber] = TempRHRECList[i];
                SLPNumber++;
            }
        }

        if (PrevBlockIndex >= TotalBlock)
            bSacnEndFlag = TRUE;
        else
            PrevBlockIndex++;

    }while(!bSacnEndFlag);

    bSacnEndFlag = FALSE;
    PrevBlockIndex = 0;
    MemSet(TempRHRECList, sizeof(ROMHOLEREC)*MAXNCBLK, 0);

    

    do
    {
        j = BootRH;        

        if (AFU_SysRom_GetFVRang(BOOTBLOCK, &StrAddr, &BlockSize, &PrevBlockIndex))
        {
            bUseRomFile = TRUE;
            BootRH += AFU_SysRom_GetRomHole(lpFilebuff, StrAddr, BlockSize, TempRHRECList);
    
            if (BootRH)
                HaveRH++;
        }
        //__AFUFILEDBG(WriteOut("[DBG]BootRH = %d\n", BootRH);)
        for ( ; j < BootRH ; j++)
        {
            if (RH_ROMHOLE == TempRHRECList[j].Type)
            {
                AFU_RomFileRHRECList[AFU_FileRHCnt] = TempRHRECList[j];
                AFU_FileRHCnt++;
            }
            else if (RH_SLP == TempRHRECList[j].Type)
            {
                AFU_RomFileSLPRHRECList[SLPNumber] = TempRHRECList[j];
                SLPNumber++;
            }

        }

        if (PrevBlockIndex >= TotalBlock)
            bSacnEndFlag = TRUE;
        else
            PrevBlockIndex++;

    }while(!bSacnEndFlag);

    //AFU_FileNCBCnt = AFU_SysRom_GetNCBNumber();

    if (AFU_FileRHCnt > MAXNCBLK)
        return FALSE;

    if (2 == SLPNumber) AFU_RomFile_bHaveSLP20 = TRUE;
    
    /*__AFUFILEDBG(
        WriteOut("AFU_FileRHCnt = %d, AFU_FileNCBCnt = %d\n", AFU_FileRHCnt, AFU_FileNCBCnt);
        WriteOut("HaveRH = %d\n", HaveRH);
    )*/
    
    if (AFU_FileRHCnt) return TRUE;

    //if (AFU_FileNCBCnt) return TRUE;

    return FALSE;
}

UINT8   AFU_RomFile_GetRomHoleNumber()
{
    return AFU_FileRHCnt;
}

BOOLEAN AFU_RomFile_HaveSLP20()
{
    return AFU_RomFile_bHaveSLP20;
}


BOOLEAN AFU_RomFile_CheckRomLayoutData(PBYTE pFileBuffer, DWORD FileSize)
{    
    EFI_GUID    EFI_AMI_ROM_LAYOUT_FFS_FILE_GUID = AMI_ROM_LAYOUT_FFS_FILE_GUID;
    EFI_GUID    EFI_AMI_ROMLAYOUT_GUID = AMI_ROM_LAYOUT_GUID;
    UINT32      RomLayoutHeaderOffset = 0;
    UINT32      i = 0;
    
  
    UINT32      sz = 0;
    PBYTE       pRomData = (PBYTE)NULL; 

    
    AFU_RomFile_RomLayout_pFFS_Hander = (EFI_FFS_FILE_HEADER*)NULL;
    AFU_RomFile_RomLayout_pHader = (AMI_ROM_LAYOUT_HEADER*)NULL;
    AFU_RomFile_RomLayout_pRomArea = (AMI_ROM_AREA*)NULL;
    AFU_RomFile_RomLayout_bFindFFS = FALSE;
    AFU_RomFile_RomLayout_bExist = FALSE;

    for(i = 0 ; i < FileSize ; i++)
    {
        if (0 == MemCmp(pFileBuffer + i, &EFI_AMI_ROM_LAYOUT_FFS_FILE_GUID, sizeof(EFI_GUID)))
        {
            //Print(L"Find FILE Rom Layout FFS file GUID.\n");
            RomLayoutHeaderOffset = i + sizeof(EFI_FFS_FILE_HEADER) + sizeof(EFI_COMMON_SECTION_HEADER);
            
            if (0 == MemCmp(pFileBuffer + RomLayoutHeaderOffset, &EFI_AMI_ROMLAYOUT_GUID, sizeof(EFI_GUID)))
            {
                //Print(L"Find FILE AMI Rom Layout FFS GUID.\n");
                if (0 == MemCmp(pFileBuffer + RomLayoutHeaderOffset + sizeof(EFI_GUID), "ROML", sizeof(UINT32)))
                {
                    //Print(L"Find FILE AMI Rom Layout SIGNATURE : ROML.\n");
                    AFU_RomFile_RomLayout_bFindFFS = TRUE;
                    break;
                }
            }
        }
    }
    
    if (AFU_RomFile_RomLayout_bFindFFS)
    {
        AFU_RomFile_RomLayout_pFFS_Hander = (EFI_FFS_FILE_HEADER*)(pFileBuffer + i);
        
        RomLayoutHeaderOffset += sizeof(EFI_GUID);//offset RomLayout GUID size.
                
        AFU_RomFile_RomLayout_pHader = (AMI_ROM_LAYOUT_HEADER*)(pFileBuffer + RomLayoutHeaderOffset);
        
        RomLayoutHeaderOffset += sizeof(AMI_ROM_LAYOUT_HEADER);//offset romlayout header size.
       
        AFU_RomFile_RomLayout_pRomArea = (AMI_ROM_AREA*)(pFileBuffer + RomLayoutHeaderOffset);
        
        AFU_RomFile_RomLayout_bExist = TRUE;
        
        

        sz = ((*(UINT32 *)AFU_RomFile_RomLayout_pFFS_Hander->Size) & 0xffffff) -
                sizeof(EFI_FFS_FILE_HEADER) -
                sizeof(EFI_COMMON_SECTION_HEADER) -
                sizeof(EFI_GUID) - 
                sizeof(AMI_ROM_LAYOUT_HEADER);
                
        
        //Print(L"AFU_RomFile_RomLayout_pFFS_Hander Size %d %d\n", sz, (*(UINT32 *)AFU_RomFile_RomLayout_pFFS_Hander->Size) & 0xffffff );
        pRomData = AllocMem(sz);
        if(pRomData)
        {
            MemCpy(pRomData, pFileBuffer + RomLayoutHeaderOffset, sz);
            
            AFU_RomFile_RomLayout_Data = pRomData;
            AFU_RomFile_RomLayout_DataSize = sz;
            
        }
    
        
        return TRUE;
    }
    
    return FALSE;
}

EFI_FFS_FILE_HEADER*  AFU_RomFile_Get_RomLayout_pFFS_Hander()
{
    if (AFU_RomFile_RomLayout_bExist)    
        return AFU_RomFile_RomLayout_pFFS_Hander;

    return 0;
}


PBYTE           AFU_RomFile_Get_RomLayout_pRomAreaData(UINT32 * Size)
{           
    if (AFU_RomFile_RomLayout_Data)
    {
        *Size = AFU_RomFile_RomLayout_DataSize;
        return AFU_RomFile_RomLayout_Data;
    }
    
    return 0;
}


/**
 *  Search Rom File ME FV.
 *
 *  Search Rom File ME FV.
 *  
 *  @param[out] lpFilebuff Rom File Buffer.
 *  @retval TRUE Have ME FV.
 *  @retval FALSE Have not ME FV.
 */
BOOLEAN         AFU_RomFile_CheckME_FV(PBYTE lpFilebuff, UINT32 FileSize, UINT32 * ME_Addr, DWORD * ME_Size)
{
    EFI_GUID    gEFI_FFS_GUID = EFI_FFS_GUID;
    EFI_GUID    gEFI_FFS_GUID2 = EFI_FIRMWARE_FILE_SYSTEM2_GUID;
    EFI_GUID    gEFI_FFS_GUID3 = EFI_FIRMWARE_FILE_SYSTEM3_GUID;
    EFI_GUID    ME_FV_Guid = FV_ME_CAPSULE_GUID;
    FVHDR       FvHand;
    UINT8       ZeroVector[16];
    DWORD       i,j,k;

    MemSet(ZeroVector, sizeof(ZeroVector), 0x0);

    AFU_RomFile_ME_FV_Exist = FALSE;

    for(i = 0 ; i < FileSize ; i++)
    {
        if (0 == MemCmp(lpFilebuff + i, &ME_FV_Guid, sizeof(EFI_GUID)))
        {
            for(j = i ; j > 0 ; j--)
            {
                if ((0 == MemCmp(lpFilebuff + j, &gEFI_FFS_GUID, sizeof(EFI_GUID)))||
                    (0 == MemCmp(lpFilebuff + j, &gEFI_FFS_GUID2, sizeof(EFI_GUID)))||
                    (0 == MemCmp(lpFilebuff + j, &gEFI_FFS_GUID3, sizeof(EFI_GUID))))
                {
                    for (k = j ; k > 0 ; k--)
                    {
                        if (0 == MemCmp(lpFilebuff + k, ZeroVector, sizeof(ZeroVector)))
                        {
                            AFU_RomFile_ME_FV_Exist = TRUE;
                            MemCpy(&FvHand, lpFilebuff + k, sizeof(FVHDR));
                            AFU_RomFile_ME_FV_StAddr = k;
                            AFU_RomFile_ME_FV_Size = FvHand.FvLength;
                            
                            *ME_Addr = AFU_RomFile_ME_FV_StAddr;
                            *ME_Size = AFU_RomFile_ME_FV_Size;
                            
                            return AFU_RomFile_ME_FV_Exist;
                        }
                    }            
                }        
            } 
        }        
    }
    
    return AFU_RomFile_ME_FV_Exist;    
}
/*
BOOLEAN         AFU_RomFile_GetME_FV_BIOSAddrSeting(PBYTE* pBIOSBuf, DWORD* BIOSSize, PBYTE* pMEBuf, DWORD* MESize)
{
    if (AFU_RomFile_ME_FV_Exist)
    {
        *pMEBuf = *pBIOSBuf + AFU_RomFile_ME_FV_StAddr;
        *BIOSSize = *BIOSSize - AFU_RomFile_ME_FV_Size;
        *MESize = AFU_RomFile_ME_FV_Size;

        return TRUE;
    }
    
    return FALSE;
}
*/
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
