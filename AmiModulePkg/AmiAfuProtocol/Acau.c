//**        (C)Copyright 1985-2018, American Megatrends, Inc.         **
/** @file 
acau.c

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
#include "flash/flashInterface.h"

#include "Afufile.h"
#include "Afusysrom.h"
#include "afucommon.h"
#include "biosinfo.h"
#include "ofbd_cfg.h" //for AllocMem
#include "MeInterface.h"
#include "Acau.h"

extern UINT8 * gpIntrBuf;
extern UINT32  StringLength(const CHAR *Src);   // ofbd_cfg.c
extern BOOL    CallOemSmi(BYTE smi_value);      // ofbd_cfg.c

ConcatRomHeader *   gAcauConcatTable = 0;
BYTE *              gAcauRomBuff = (BYTE *)NULL;
WORD                gAcauVersion = 0;

INT32               gAcauSelectedIndex = -1;
UINTN               gAcauSelectedBufAddr = 0;
UINT32              gAcauSelectedSize = 0;

BYTE *              gAcauSsbBuff = (BYTE *)NULL;
static CHAR         SSB_Buffer[256] = {0};
static BOOLEAN      SSB_BuffISReady = FALSE;
static DWORD        SSB_Size = 0;

static CHAR         gAcauString[256] = {0};
static BOOL         bRS_DIS_STR = FALSE;
static BOOL         bRS_ERR_OUT = FALSE;

ConcatRomHeader *   ACAU_SearchAMIConcatTable(PBYTE lpFilebuff, DWORD filesize);
//BOOLEAN             ACAU_GetRomID(PBYTE lpFilebuff, DWORD filesize, LPROMIDREC lpRomIDData);
UINT32              ACAU_SearchFIDGuidOffset(PBYTE lpbuffer, DWORD buffsize);
ENUM_ERR_ID         ACAU_VersionCheck();

void                ACAU_Desc_Header(PBYTE pMemBuf, DWORD ddFS);
void                ACAU_Ext_Header(PBYTE pMemBuf, BYTE dbTypeID, BYTE dbNumHole);
void                ACAU_TC_End_Header(PBYTE pMemBuf, BYTE dbTypeID, BYTE dbNumHole);

ENUM_ERR_ID         ACAU_SSB_command(WORD dwFlashStatus);

extern BOOLEAN      ME_CheckSupport();

INT32 ACAU_GetCurrentRomDataIndex(PBYTE lpFilebuff, DWORD filesize)
{
    ConcatRomHeader *   ptrConcatTable = 0;
    ROMIDREC            SysRomID;
    ROMIDREC            FileRomID[2];
    UINT32              offset = 0;
    UINT32              i = 0;
    UINT32              j = 0;
    
    EFI_GUID            SysGuid = FW_VERSION_GUID;
    CHAR                SysBiosTag[9] = CONVERT_TO_STRING(BIOS_TAG);
    
    gAcauConcatTable = (ConcatRomHeader *)NULL;
    gAcauRomBuff = (BYTE *)NULL;
    
    gAcauSelectedBufAddr = 0;
    gAcauSelectedSize = 0;
    
    if(filesize<(gRomSize*2))
        return -1;
       
    if(ME_CheckSupport())
        return -1;

    if(ACAU_VersionCheck() != eEID_NO_ERROR)
        return -1; 

    ptrConcatTable = ACAU_SearchAMIConcatTable(lpFilebuff, filesize);
    
    if(!ptrConcatTable)
        return -1;

    if(ptrConcatTable->RomNumber != 2)
        return -1;

    MemSet(&SysRomID, sizeof(ROMIDREC), 0);
    MemSet(FileRomID, sizeof(ROMIDREC)*2, 0);
    
    MemCpy((VOID *)(SysRomID.FwGuid), (VOID *)&(SysGuid), FWGUID_LENGTH);
    
    /*
    Print(L"SysRomID - ");
    for(i=0; i<FWGUID_LENGTH; i++)
        Print(L"%02x ", SysRomID.FwGuid[i]);
    Print(L"\n");
    */
    
    MemCpy((VOID *)(SysRomID.FwId), (VOID *)SysBiosTag, FWID_LENGTH);
    
    /*
    Print(L"SysRomID - ");
    for(i=0; i<FWID_LENGTH; i++)
        Print(L"%02x ", SysRomID.FwId[i]);
    Print(L"\n");
    */
    
    if(!ACAU_GetRomID(lpFilebuff, ptrConcatTable->RomSize[0], &FileRomID[0]))
        return -1;
    
    if(!ACAU_GetRomID(lpFilebuff+ptrConcatTable->RomSize[0], ptrConcatTable->RomSize[1], &FileRomID[1]))
        return -1;
    
    if(!MemCmp(FileRomID[0].FwGuid, FileRomID[1].FwGuid, FWGUID_LENGTH) && !MemCmp(FileRomID[0].FwId, FileRomID[1].FwId, FWID_LENGTH))      
        return -1;
    
    /*
    for(i=0; i<2; i++)
    {
        Print(L"FileRomID %d - ", i);
        for(j=0; j<FWGUID_LENGTH; j++)
            Print(L"%02x ", FileRomID[i].FwGuid[j]);
        Print(L"\n");
        
        Print(L"FileRomID %d - ", i);
        for(j=0; j<FWID_LENGTH; j++)
            Print(L"%02x ", FileRomID[i].FwId[j]);
        Print(L"\n");
    }
    */
    
    for(i=0; i<2; i++)
    {
        if(!MemCmp(SysRomID.FwGuid, FileRomID[i].FwGuid, FWGUID_LENGTH) && !MemCmp(SysRomID.FwId, FileRomID[i].FwId, FWID_LENGTH))
        {
            gAcauConcatTable = ptrConcatTable;
            gAcauRomBuff = lpFilebuff;
            
            //Print(L"gAcauRomBuff 0x%x\n", gAcauRomBuff);
            
            return i;
        }
    }
    
    return -1;
}

EFI_STATUS ACAU_GetRomAddress(UINTN Index, VOID ** RomFileBufAddr, UINTN * RomSize)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if(Index>gAcauConcatTable->RomNumber-1)
    {
        *RomFileBufAddr = 0;
        *RomSize = 0;
        
        return Status;
    }
        
    *RomSize = gAcauConcatTable->RomSize[Index];
    
    if(Index==1)
        *RomFileBufAddr = (VOID *)(gAcauRomBuff + gAcauConcatTable->RomSize[Index]);
    else
        *RomFileBufAddr = (VOID *)gAcauRomBuff;
   
    gAcauSelectedIndex = (INT32)Index;
    gAcauSelectedBufAddr = (UINTN)(*RomFileBufAddr);
    gAcauSelectedSize = gAcauConcatTable->RomSize[Index];
    
    //Print(L"ACAU_GetRomAddress - %d 0x%x 0x%x\n", gAcauSelectedIndex, gAcauSelectedBufAddr, gAcauSelectedSize);
    return Status;
}

WORD ACAU_GetVersion()
{
    return gAcauVersion;
}

BOOLEAN ACAU_IsSupport()
{
    if(gAcauSelectedBufAddr && gAcauSelectedSize)
        return TRUE;
    return FALSE;
}

INT32 ACAU_GetSelectedIndex()
{
    return gAcauSelectedIndex;
}

UINTN ACAU_GetSelectedBufAddr()
{
    return gAcauSelectedBufAddr;
}

UINT32 ACAU_GetSelectedBufSize()
{
    return gAcauSelectedSize;
}

ConcatRomHeader * ACAU_SearchAMIConcatTable(PBYTE lpFilebuff, DWORD filesize)
{
    UINT32              offset = 0;
    EFI_GUID            guidAmiRomConcat = CONCAT_ROM_HEADER_GUID;    
    ConcatRomHeader *   ptrConcatTable = 0;
    
    // Search for AmiRomConcat Header
    for (offset = 0; offset < filesize - sizeof(EFI_GUID); offset += TABLE_OFFSET_ALIGN)
    {
        if (!MemCmp((VOID *)(lpFilebuff + offset), (VOID *)&guidAmiRomConcat, sizeof(EFI_GUID))) 
        {
            ptrConcatTable = (PtrConcatRomHeader)(lpFilebuff + offset);
            break;
        }
    }    

    return ptrConcatTable;
}

BOOLEAN ACAU_GetRomID(PBYTE lpFilebuff, DWORD filesize, LPROMIDREC lpRomIDData)
{
    UINT32 SearchOffset = 0; 
    int j;
    
    SearchOffset = ACAU_SearchFIDGuidOffset(lpFilebuff, filesize);
    
    MemSet(lpRomIDData, sizeof(ROMIDREC), 0);
    
    for (j = SearchOffset ; j < (SearchOffset + sizeof(FW_VERSION)) ; j++)
    {
        //  FWID_SIG_LENGTH = 4, check 4 string.
        if (!MemCmp(lpFilebuff + j, "$FID", FWID_SIG_LENGTH))
        {
            MemCpy((VOID *)(lpRomIDData->FwGuid), (VOID *)&(((FW_VERSION *)(lpFilebuff + j))->FirmwareGuid), FWGUID_LENGTH); 
            MemCpy((VOID *)(lpRomIDData->FwId), (VOID *)&(((FW_VERSION *)(lpFilebuff + j))->BiosTag[0]), FWID_LENGTH-1);
            lpRomIDData->Offset = j;
            
            return TRUE;
        }
    }
    
    return FALSE;
}

UINT32 ACAU_SearchFIDGuidOffset(PBYTE lpbuffer, DWORD buffsize)
{
    UINT32 Offset = 0;
    
    EFI_GUID gEFI_FFS_FID_GUID = EFI_FID_MODULE_GUID;
    EFI_GUID gEFI_FFS_FID_SEC_GUID = EFI_FID_MODULE_SEC_GUID;
    
    LPFFSHDR pFIDFFSHead = 0;
    PBYTE pSECFIDGUID = 0;
  
    for (Offset = 0; Offset < buffsize - sizeof(FW_VERSION); Offset++)
    {
        if (!MemCmp(lpbuffer + Offset, &gEFI_FFS_FID_GUID, sizeof(EFI_GUID)))
        {
            pFIDFFSHead = (LPFFSHDR)(lpbuffer + Offset);
            pSECFIDGUID = (PBYTE)pFIDFFSHead + sizeof(FFSHDR) + sizeof(UINT32);

            if (!MemCmp(pSECFIDGUID, &gEFI_FFS_FID_SEC_GUID, sizeof(EFI_GUID)))
            {
                return Offset;
            }
        }
    }

    return 0;
}

ENUM_ERR_ID ACAU_VersionCheck()
{
    PBYTE       pACAU_Buffer = (PBYTE)NULL;
    WORD        wACAU_RS = 0;
    DWORD       dwSize = 0;
    UINT32      strlen = 0; 
/*
    // For debug
    PACAU_STRUCT_V1 pACAUV1;
    PACAU_TYPECODE_V1 pACAUTCV1;
    PACAU_EXTHDR_END pACAU_ExtEnd;
*/    
    gAcauVersion = 0;
    
    pACAU_Buffer = AllocMem (FLASH_PAGE_SIZE+4);        // 1024
    
    if (pACAU_Buffer == NULL)
        return eEID_MEM_ALLOC;  
    
    MemSet(pACAU_Buffer, FLASH_PAGE_SIZE, 0);
    
    ACAU_Desc_Header(pACAU_Buffer, 0);
    ACAU_Ext_Header(pACAU_Buffer, 0, 1);
    ACAU_TC_End_Header(pACAU_Buffer, 0, 1);
    //Copy Data To gpIntrBuf (Send SMI Buffer)
    MemCpy(gpIntrBuf, pACAU_Buffer, FLASH_PAGE_SIZE);
    
/*    
    // For debug +++
    Print(L"Before Send 2A\n");
    pACAUV1 = (PACAU_STRUCT_V1)pACAU_Buffer;
    Print(L"pACAUV1->ddSignature = 0x%X\n", pACAUV1->ddSignature);
    Print(L"pACAUV1->dwVersion = 0x%X\n", pACAUV1->dwVersion);
    Print(L"pACAUV1->ddFlashStatus = 0x%X\n", pACAUV1->ddFlashStatus);
    Print(L"pACAUV1->dwRetuenStatus = 0x%X\n", pACAUV1->dwRetuenStatus);
    Print(L"pACAUV1->dwSize = 0x%X\n", pACAUV1->dwSize);
    Print(L"pACAUV1->dwHdrSize = 0x%X\n", pACAUV1->dwHdrSize);
    Print(L"pACAUV1->dwOS = 0x%X\n", pACAUV1->dwOS);
    
    pACAUTCV1 = (PACAU_TYPECODE_V1)(pACAU_Buffer + sizeof(ACAU_STRUCT_V1));
    Print(L"pACAUTCV1->dbCode = 0x%X\n", pACAUTCV1->dbCode);
    Print(L"pACAUTCV1->dbNumHole = 0x%X\n", pACAUTCV1->dbNumHole);
    Print(L"pACAUTCV1->dwTCStructSize = 0x%8X\n", pACAUTCV1->dwTCStructSize);
    
    pACAU_ExtEnd = (PACAU_EXTHDR_END)((UINT64)pACAU_Buffer + (UINT64)sizeof(ACAU_STRUCT_V1) + (UINT64)sizeof(ACAU_TYPECODE_V1));
    Print(L"pACAU_ExtEnd->ddHdrEnd = 0x%8X\n", pACAU_ExtEnd->ddHdrEnd);       
    // For debug ---
*/    
    // SMI 0x2A
    CallOemSmi(ACAU_SWSMI_PORT);
/*    
    // For debug +++
    Print(L"After Send 2A\n");
    MemCpy(pACAU_Buffer, gpIntrBuf, FLASH_PAGE_SIZE);
    Print(L"pACAUV1->ddSignature = 0x%X\n", pACAUV1->ddSignature);
    Print(L"pACAUV1->dwVersion = 0x%X\n", pACAUV1->dwVersion);
    Print(L"pACAUV1->ddFlashStatus = 0x%X\n", pACAUV1->ddFlashStatus);
    Print(L"pACAUV1->dwRetuenStatus = 0x%X\n", pACAUV1->dwRetuenStatus);
    Print(L"pACAUV1->dwSize = 0x%X\n", pACAUV1->dwSize);
    Print(L"pACAUV1->dwHdrSize = 0x%X\n", pACAUV1->dwHdrSize);
    Print(L"pACAUV1->dwOS = 0x%X\n", pACAUV1->dwOS);      
    Print(L"pACAUTCV1->dbCode = 0x%X\n", pACAUTCV1->dbCode);
    Print(L"pACAUTCV1->dbNumHole = 0x%X\n", pACAUTCV1->dbNumHole);
    Print(L"pACAUTCV1->dwTCStructSize = 0x%8X\n", pACAUTCV1->dwTCStructSize);     
    Print(L"pACAU_ExtEnd->ddHdrEnd = 0x%8X\n", pACAU_ExtEnd->ddHdrEnd);       
    // For debug ---
*/    
    wACAU_RS = ((PACAU_STRUCT_V1)gpIntrBuf)->dwRetuenStatus;
    
    if (!(((PACAU_STRUCT_V1)gpIntrBuf)->dwRetuenStatus & ACAU_RS_SUPPORT))
    {
        //Print(L"No Support ACAU.\n");
        FreeMem(pACAU_Buffer);
        gAcauVersion = 0;
        return eEID_ACAU_ERROR;
    }
    
    if(wACAU_RS & ACAU_RS_DIS_OEMSTR) 
    {
        //Print(L"Display ACAU String.\n");
        dwSize = ((PACAU_STRUCT_V1)gpIntrBuf)->dwSize;
        strlen = StringLength((CHAR *)gpIntrBuf + dwSize);
        if (strlen > 0)
        {
            bRS_DIS_STR = TRUE;
            MemCpy(gAcauString, (PCHAR)gpIntrBuf + dwSize, sizeof(CHAR)*strlen);
        }
    }
    
    if(wACAU_RS & ACAU_RS_ERR_OUT)
    {
        //Print(L"ACAU have Error.\n");
        bRS_ERR_OUT = TRUE;
        FreeMem(pACAU_Buffer);
        return eEID_ACAU_ERROR;
    }

    FreeMem(pACAU_Buffer);
    gAcauVersion = ((PACAU_STRUCT_V1)gpIntrBuf)->dwVersion;

    return eEID_NO_ERROR;
}

/*=========================================================================
 *  BIOS ACAU interfcae. SMI 0x2A
 *  AFU: acaulib.cpp
 ==========================================================================*/
void ACAU_Desc_Header(PBYTE pMemBuf, DWORD ddFS)
{
    PACAU_STRUCT_V1 pACAUV1 = (PACAU_STRUCT_V1)pMemBuf;

    pACAUV1->ddSignature = 0x55414341;              // "ACAU" Signature
    pACAUV1->dwVersion = gAcauVersion;
    pACAUV1->ddFlashStatus = ddFS;
    pACAUV1->dwSize = sizeof(ACAU_STRUCT_V1);       // update size
    pACAUV1->dwHdrSize = sizeof(ACAU_STRUCT_V1);
    pACAUV1->dwOS = 0x10;
}

void ACAU_Ext_Header(PBYTE pMemBuf, BYTE dbTypeID, BYTE dbNumHole)
{
    PACAU_STRUCT_V1 pACAUV1 = (PACAU_STRUCT_V1)pMemBuf;
    PACAU_TYPECODE_V1 pACAUTCV1 = (PACAU_TYPECODE_V1)(pMemBuf + pACAUV1->dwSize);

    switch (dbTypeID) {     
        case ACAU_EXT_TC_SSB :  // 0x57
            pACAUTCV1->dwTCStructSize = sizeof(ACAU_SSB);
            break;          
    }
    pACAUV1->dwSize += sizeof(ACAU_TYPECODE_V1);

    pACAUTCV1->dbCode = dbTypeID;
    pACAUTCV1->dbNumHole = dbNumHole;
}

void ACAU_TC_End_Header(PBYTE pMemBuf, BYTE dbTypeID, BYTE dbNumHole)
{
    PACAU_STRUCT_V1 pACAUV1 = (PACAU_STRUCT_V1)pMemBuf;
    PACAU_EXTHDR_END pACAU_ExtEnd = (PACAU_EXTHDR_END)pMemBuf;

    switch (dbTypeID) {
        case ACAU_EXT_TC_SSB :  // 0x57
            pACAUV1->dwSize += (WORD)(sizeof(ACAU_SSB) * dbNumHole);
            break;        
    }

    pACAU_ExtEnd = (PACAU_EXTHDR_END)((UINT64)pACAU_ExtEnd + (UINT64) pACAUV1->dwSize);
    pACAU_ExtEnd->ddHdrEnd = ACAU_EXT_TBL_END;      // fill end value
    pACAUV1->dwSize += sizeof(ACAU_EXT_TBL_END);    // update size
}

/*=========================================================================
 *  BIOS ACAU SSB command interfcae.
 *  AFU: ssblib.cpp
 ==========================================================================*/
ENUM_ERR_ID ACAU_SSB_command(WORD dwFlashStatus)
{
    PBYTE               pACAU_Buffer = (PBYTE)NULL;
    DWORD               ddTCOffset = 0;
    DWORD               m_dwSize = 0;
    WORD                m_dwACAU_RS = 0x00;
    PACAU_SSB           pACAU_SSB = (PACAU_SSB)NULL;
    ENUM_ERR_ID         m_dwACAU_SSB_RS = eEID_NO_ERROR;
    
    // For debug
    /*
    PACAU_STRUCT_V1 pACAUV1;
    PACAU_TYPECODE_V1 pACAUTCV1;
    PACAU_EXTHDR_END pACAU_ExtEnd;
    */
    
    pACAU_Buffer = gAcauSsbBuff;
    if (!pACAU_Buffer)
    {
        pACAU_Buffer = AllocMem(FLASH_PAGE_SIZE);
        gAcauSsbBuff = pACAU_Buffer;
        
        if (pACAU_Buffer == NULL)
            return eEID_MEM_ALLOC;
    }   
    
    MemSet(pACAU_Buffer, FLASH_PAGE_SIZE, 0);
    MemSet(gpIntrBuf, FLASH_PAGE_SIZE, 0);

    // Ofbd_Desc
    ACAU_Desc_Header(pACAU_Buffer, ACAU_FS_SSB);
    // Ofbd_Ext
    ACAU_Ext_Header(pACAU_Buffer, ACAU_EXT_TC_SSB, 1);
        
    ddTCOffset = ((PACAU_STRUCT_V1)pACAU_Buffer)->dwSize;
    
    // Ofbd_TypeCode
    ACAU_TC_End_Header(pACAU_Buffer, ACAU_EXT_TC_SSB, 1);
    
    pACAU_SSB = (PACAU_SSB)((char *)pACAU_Buffer + (UINT64) ddTCOffset);
    
    // Setting OEM CMD
    pACAU_SSB->dwFlaSts = dwFlashStatus;
  
    MemSet(gpIntrBuf, FLASH_PAGE_SIZE + SSB_Size + 1, 0);
    MemCpy(&gpIntrBuf[FLASH_PAGE_SIZE], SSB_Buffer, SSB_Size);
    pACAU_SSB->ddCMD = FLASH_PAGE_SIZE;
    pACAU_SSB->ddReserve = SSB_Size;
    if (pACAU_SSB->dwFlaSts == ACAU_TC_SSB_BUF_BF)
    {
        //Print(L" - Send String to BIOS : %s\n", (char *)gpIntrBuf + FLASH_PAGE_SIZE);
    }
    // Clear to '0'
    pACAU_SSB->dwRetSts = 0xFF;
        
    MemCpy(gpIntrBuf, pACAU_Buffer, FLASH_PAGE_SIZE);
    //Print(L"0x2A in dwFlashStatus : %x\n", dwFlashStatus);
    
    // For debug +++
    /*
    Print(L"Before Send 2A\n");
    
    pACAUV1 = (PACAU_STRUCT_V1)pACAU_Buffer;
    Print(L"pACAUV1->ddSignature = 0x%X\n", pACAUV1->ddSignature);
    Print(L"pACAUV1->dwVersion = 0x%X\n", pACAUV1->dwVersion);
    Print(L"pACAUV1->ddFlashStatus = 0x%X\n", pACAUV1->ddFlashStatus);
    Print(L"pACAUV1->dwRetuenStatus = 0x%X\n", pACAUV1->dwRetuenStatus);
    Print(L"pACAUV1->dwSize = 0x%X\n", pACAUV1->dwSize);
    Print(L"pACAUV1->dwHdrSize = 0x%X\n", pACAUV1->dwHdrSize);
    Print(L"pACAUV1->dwOS = 0x%X\n", pACAUV1->dwOS);
    
    pACAUTCV1 = (PACAU_TYPECODE_V1)(pACAU_Buffer + sizeof(ACAU_STRUCT_V1));
    Print(L"pACAUTCV1->dbCode = 0x%X\n", pACAUTCV1->dbCode);
    Print(L"pACAUTCV1->dbNumHole = 0x%X\n", pACAUTCV1->dbNumHole);
    Print(L"pACAUTCV1->dwTCStructSize = 0x%8X\n", pACAUTCV1->dwTCStructSize);
    
    pACAU_ExtEnd = (PACAU_EXTHDR_END)((UINT64)pACAU_Buffer + (UINT64)sizeof(ACAU_STRUCT_V1) + (UINT64)sizeof(ACAU_TYPECODE_V1));
    Print(L"pACAU_ExtEnd->ddHdrEnd = 0x%8X\n", pACAU_ExtEnd->ddHdrEnd); 
    
    Print(L"pACAU_SSB->dwFlaSts = 0x%X\n", pACAU_SSB->dwFlaSts);     // 0: Before Flash, 1: After Flash, 2: Before End
    Print(L"pACAU_SSB->dwRetSts = 0x%X\n", pACAU_SSB->dwRetSts);     // 0: Failure, 1: Successfully
    Print(L"pACAU_SSB->ddCMD = 0x%8X\n", pACAU_SSB->ddCMD);          // Bit 0~15: OEM CMD, For /CMD: Command String Offset
    Print(L"pACAU_SSB->ddReserve = 0x%8X\n", pACAU_SSB->ddReserve);  // For /CMD: Command String Length
    */
    // For debug ---
    
    // SMI 0x2A
    CallOemSmi(ACAU_SWSMI_PORT);
    
    // For debug +++
    /*
    Print(L"0x2A out dwFlashStatus : %x\n", dwFlashStatus);
    
    Print(L"After Send 2A\n");
    MemCpy(pACAU_Buffer, gpIntrBuf, FLASH_PAGE_SIZE);
    Print(L"pACAUV1->ddSignature = 0x%X\n", pACAUV1->ddSignature);
    Print(L"pACAUV1->dwVersion = 0x%X\n", pACAUV1->dwVersion);
    Print(L"pACAUV1->ddFlashStatus = 0x%X\n", pACAUV1->ddFlashStatus);
    Print(L"pACAUV1->dwRetuenStatus = 0x%X\n", pACAUV1->dwRetuenStatus);
    Print(L"pACAUV1->dwSize = 0x%X\n", pACAUV1->dwSize);
    Print(L"pACAUV1->dwHdrSize = 0x%X\n", pACAUV1->dwHdrSize);
    Print(L"pACAUV1->dwOS = 0x%X\n", pACAUV1->dwOS);      
    Print(L"pACAUTCV1->dbCode = 0x%X\n", pACAUTCV1->dbCode);
    Print(L"pACAUTCV1->dbNumHole = 0x%X\n", pACAUTCV1->dbNumHole);
    Print(L"pACAUTCV1->dwTCStructSize = 0x%8X\n", pACAUTCV1->dwTCStructSize);     
    Print(L"pACAU_ExtEnd->ddHdrEnd = 0x%8X\n", pACAU_ExtEnd->ddHdrEnd); 
    
    Print(L"pACAU_SSB->dwFlaSts = 0x%X\n", pACAU_SSB->dwFlaSts);     // 0: Before Flash, 1: After Flash, 2: Before End
    Print(L"pACAU_SSB->dwRetSts = 0x%X\n", pACAU_SSB->dwRetSts);     // 0: Failure, 1: Successfully
    Print(L"pACAU_SSB->ddCMD = 0x%8X\n", pACAU_SSB->ddCMD);          // Bit 0~15: OEM CMD, For /CMD: Command String Offset
    Print(L"pACAU_SSB->ddReserve = 0x%8X\n", pACAU_SSB->ddReserve);  // For /CMD: Command String Length
    */
    // For debug ---

    m_dwACAU_RS = ((PACAU_STRUCT_V1)gpIntrBuf)->dwRetuenStatus;
        
    if (!(m_dwACAU_RS & ACAU_RS_SUPPORT) || (ddTCOffset <= 0))
        return eEID_ACAU_NOT_SUPPORT;
    
    pACAU_SSB = (PACAU_SSB)((char *)gpIntrBuf + (UINT64)ddTCOffset);
    //Print(L"- [SSBLIB] pACAU_SSB->dwRetSts: 0x%X\n",pACAU_SSB->dwRetSts);
    
    m_dwACAU_SSB_RS = eEID_SSB_ERROR;
    
    switch(pACAU_SSB->dwRetSts)
    {
    case ACAU_TC_SSB_OK:            // Bit00
        m_dwACAU_SSB_RS = eEID_NO_ERROR;
        break;    
    case ACAU_TC_SSB_ERROR:         // Bit02
        m_dwACAU_SSB_RS = eEID_SSB_ERROR;
        break;
    case ACAU_TC_SSB_NOT_SUPPORT:   // Bit01
    default:
        m_dwACAU_SSB_RS = eEID_SSB_NOT_SUPPORT;
    }
    
    if (m_dwACAU_SSB_RS == eEID_SSB_ERROR)
    {
        if((m_dwACAU_RS & ACAU_RS_DIS_OEMSTR)) 
        {
            m_dwSize = ((PACAU_STRUCT_V1)gpIntrBuf)->dwSize;
            if (AsciiStrLen((char *)gpIntrBuf + m_dwSize) > 0)
            {
                //Print(L" - %s\n", (char *)gpIntrBuf + m_dwSize);
            }
        }
        else
        {
            //Print(L" - Error: An unknown error has occurred in the BIOS ACAU-SSB module.\n");
        }
        
        return eEID_SSB_ERROR; 
    }
        
    if((m_dwACAU_RS & ACAU_RS_DIS_OEMSTR)) 
    {
        m_dwSize = ((PACAU_STRUCT_V1)gpIntrBuf)->dwSize;
        if (AsciiStrLen((char *)gpIntrBuf + m_dwSize) > 0)
        {
            //Print(L" - %s\n", (char *)gpIntrBuf + m_dwSize);
        }
    }
    
    return m_dwACAU_SSB_RS;
}

ENUM_ERR_ID ACAU_SSB_BeginFlash(PCHAR CmdString)
{
    ENUM_ERR_ID ErrorID = eEID_ACAU_ERROR;

    MemSet(SSB_Buffer, sizeof(SSB_Buffer), 0);

    if (CmdString)
    {
        AsciiStrCpy(SSB_Buffer, CmdString);
    
        SSB_Size = (DWORD)AsciiStrLen(CmdString);
    
        SSB_BuffISReady = TRUE;

        ErrorID = ACAU_SSB_command(ACAU_TC_SSB_BUF_BF);        
    }

    return ErrorID;
}

ENUM_ERR_ID ACAU_SSB_StartFlash()
{
    ENUM_ERR_ID ErrorID = eEID_ACAU_ERROR;

    if (SSB_BuffISReady)
    {
        ErrorID = ACAU_SSB_command(ACAU_TC_SSB_BUF_SF);
    }

    return ErrorID;
}

ENUM_ERR_ID ACAU_SSB_AfterFlash()
{
    ENUM_ERR_ID ErrorID = eEID_ACAU_ERROR;

    if (SSB_BuffISReady)    
        ErrorID = ACAU_SSB_command(ACAU_TC_SSB_BUF_AF);            

    return ErrorID;
}

ENUM_ERR_ID ACAU_SSB_BeginEnd()
{
    ENUM_ERR_ID ErrorID = eEID_ACAU_ERROR;

    if (SSB_BuffISReady)
    {
        ErrorID = ACAU_SSB_command(ACAU_TC_SSB_BUF_BE);
        
        if (ErrorID == eEID_NO_ERROR)
        {
            FreeMem(gAcauSsbBuff);
            gAcauSsbBuff = (BYTE *)NULL;
            MemSet(SSB_Buffer, sizeof(SSB_Buffer), 0);
            SSB_BuffISReady = FALSE;
        }
    }

    return ErrorID;
}

