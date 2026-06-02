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
//**********************************************************************
/** @file 
AmiAfuProtocol.c

This file is the main source file for  AmiAfuProtocol module.

Its entry point at AFUProtocolEntryPoint.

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
#include <Library/UefiBootServicesTableLib.h>
#include <Protocol/AmiAfuProtocol.h>
#include <AmiAfuProtocolElinks.h>
#include <AmiRomLayout.h>
#include <Pi/PiFirmwareFile.h>



#if FLASH_INTERFACE_TYPE == 7

#include "AmiRomIntegrityCheckLib/AmiRomIntegrityCheck.h"
#include "MeInterface.h"
//#include "ofbd_cfg.h"
#include "biosinfo.h"
#include "flash/flashvar.h"
#include "flash/flashInterface.h"

static AFRI_FLASH_UTILITY_BUFFER    AfriBuffer;

#else

#include "AfuDriver.h"
#include "flash/flashInterface.h"
#include "Afufile.h"
#include "Afusysrom.h"
#include "MeInterface.h"
#include "ofbd_cfg.h"
#include "afucommon.h"
#include "biosinfo.h"
#include "PldmHelper.h"
#include "flash/flashvar.h"
#include "Acau.h"

#endif

//---------------------------------------------------------------------------
// Module specific global variable
//----------------------------------------------------------------------
static EFI_GUID gAFUProtocolGuid = AMI_AFU_PROTOCOL_GUID;
//---------------------------------------------------------------------------
// Module defined global variables
//---------------------------------------------------------------------------


static UINT64 Freq;

UINT32 BootBlockSize;
UINT32 MainBlockSize;
UINT32 NvRamSize;
UINT32 EcBlockSize;
UINT32 OA3BlockSize = 0;



UINT32   BbStartAddress = 0xFFFFFFFF;
UINT32   MbStartAddress = 0xFFFFFFFF;
UINT32   NvRamStartAddress = 0xFFFFFFFF;
UINT32   EcStartAddress = 0xFFFFFFFF;
UINT32   OA3StartAddress = 0xFFFFFFFF;



FLASH_POLICY_INFO_BLOCK		*gpFlashPolicyInfo;
FUNC_BLOCK  *gpFuncBlock ;
FUNC_FLASH_SESSION_BLOCK *gpFlashSessionBlock;
UINT8 *gOFBDBuffer ;
UINTN pPhyAddr ;

BOOLEAN gMEEnabled = FALSE;

UINT8 * gpMEBuff = (UINT8 *)NULL;
UINT32  gMESize = 0;

UINT32  gMERealFlashSize = 0;

typedef VOID (BIOS_Pre_Update) (UINT32 Flag);
typedef VOID (BIOS_End_Update) (UINT32 Flag);
extern BIOS_Pre_Update BIOS_Pre_Update_List EndOfBIOSPreUpdateList;
extern BIOS_End_Update BIOS_End_Update_List EndOfBIOSEndUpdateList;
BIOS_Pre_Update* BIOSPreUpdate[] = {BIOS_Pre_Update_List NULL};
BIOS_End_Update* BIOSEndUpdate[] = {BIOS_End_Update_List NULL};

typedef VOID (ME_Pre_Update) (UINT32 Flag);
typedef VOID (ME_End_Update) (UINT32 Flag);
extern ME_Pre_Update ME_Pre_Update_List EndOfMEPreUpdateList;
extern ME_End_Update ME_End_Update_List EndOfMEEndUpdateList;
ME_Pre_Update* MEPreUpdate[] = {ME_Pre_Update_List NULL};
ME_End_Update* MEEndUpdate[] = {ME_End_Update_List NULL};
//----------------------------------------------------------------------

extern UINT8 *  gpIntrBuf;

FLASH_POLICY_INFO_BLOCK     gFlashPolicy ;
FUNC_BLOCK  *pFuncBlock = NULL;
FUNC_FLASH_SESSION_BLOCK  gFlashSessionBlock;

BOOLEAN gReStoreSMBIOS = FALSE;
BOOLEAN gReStoreSETUP = FALSE;

BOOLEAN         gRHFF_FV_BootEnable;
BOOLEAN         gRHFF_FV_MainEnable;

#if FLASH_INTERFACE_TYPE == 2

NCBREC   AFU_SysNCBRecList[MAXNCBLK];    ///< AFU System NCB Record List.
INT32    AFU_SysNCBCnt;                  ///< AFU System NCB Count.

extern ROMHOLEREC   AFU_SysRHRECList[MAXNCBLK];
extern ROMHOLEREC   AFU_RomFileRHRECList[MAXNCBLK];

extern ROMHOLEREC   AFU_SysSLPRHRECList[SLP_NUMBER];       ///< AFU System SLP2.0 Record List.
extern ROMHOLEREC   AFU_RomFileSLPRHRECList[SLP_NUMBER];   ///< AFU Rom File SLP2.0 Record List.

extern ROMHOLEREC  *gAFU_SysRom_DMIGuidList_Head;
extern ROMHOLEREC  *gAFU_SysRom_DMIGuidList_Current;
extern INT32        DmiNumber_SysRom;
extern ROMHOLEREC  *gAFU_RomFile_DMIGuidList_Head;
extern ROMHOLEREC  *gAFU_RomFile_DMIGuidList_Current;
extern INT32        DmiNumber_RomFile;


extern BOOLEAN  AFU_bMLAP_APL_Enable;   ///< AFU Acpi Table MLAP string is exist. and value = 0 APL platform
extern VOID    AFU_ACPITable_CheckFlow();
BOOLEAN AFU_GetBGTStatus();

#endif

extern UINT32 Accumulator;
extern UINT32 TotalAreaSize;

DWORD   ME_Size = 0;//meul
UINT32  ME_Addr = 0;

// Bios Guard support +++
#define AMI_BIOS_GUARD_NVS_AREA_PROTOCOL_GUID {0x7b7913f, 0x41e, 0x4eec, 0x93, 0xef, 0xbd, 0xda, 0xd, 0xd2, 0xd1, 0xec}
#define AMI_BGT_HEADER_SGNATURE    "_AMIPFAT"

//
// Bios Guard NVS Area Definition
//
#pragma pack (1)
typedef struct {
    //
    // BIOS Guard for Tool Interface
    //
    UINT64     AmiBiosGuardMemAddress;                         // BiosGuard Memory Address for Tool Interface
    UINT8      AmiBiosGuardMemSize;                            // BiosGuard Memory Size for Tool Interface
    UINT16     AmiBiosGuardIoTrapAddress;                      // IoTrap Address for Tool Interface
    UINT16     AmiBiosGuardIoTrapLength;                       // IoTrap Length for Tool Interface
    UINT32     AmiBiosGuardRecoveryAddress;                    // BiosGuard Recovery Address   
    UINT16     AmiBiosGuardRecoverySize;                       // BiosGuard Recovery Size
    UINT8      AmiBiosGuardFlashWearOutProtection;             // FlashWearOutProtection
    UINT16     AmiBiosGuardBgtSupportVersion;
} AMI_BIOS_GUARD_NVS_AREA;

typedef struct {
    //
    // AmiBiosGuardRecoveryAddress for Tool Interface
    //
    UINT64 Signature;               // _AMIBSGD
    UINT16 Version;                 // 0
    UINT16 ReoveryMode;             // 1: Recovery, 2: Capsule
    UINT32 ReoveryAddress;          // AP pointer;
} AMI_BIOS_GUARD_RECOVERY;

//
// Ami Bios Guard NVS Area Protocol
//
typedef struct _AMI_BIOS_GUARD_NVS_AREA_PROTOCOL {
    AMI_BIOS_GUARD_NVS_AREA     *Area;
} AMI_BIOS_GUARD_NVS_AREA_PROTOCOL;

#pragma pack ()

typedef struct _BGT_UNSIGNED_INFO{
    UINT32   Ami_Pfat_Total_Header_Size; // Byte 0x00 - 0x03
    UINT32   Ami_Pfat_Digital_Signature; // Byte 0x04 - 0x07
    BYTE    Ami_Pfat_Header_Signature[8];   // Byte 0x08 - 0x0F   _AMIPFAT
} BGT_UNSIGNED_INFO;

BOOLEAN  gBiosGuardEnable = FALSE;

UINT32 CheckBiosGuardDigitalSignature(UINT8 * RomData);
// Bios Guard support ---

//
BOOLEAN     gAmdNonBootCmdFlag = FALSE;
PCHAR       gAmdNonBootCmdString = 0;

EFI_STATUS SetFlashMethod_Internal(IN  FUNC_FLASH_SESSION_BLOCK *pFlashSessionBlock);

/**
	CallBackExecuteFrequency()
	
	Execute Frequency.
	
	@param MicroSecond -  Timer to run the call back function.
	@param Ticker -  The previous gotten CPU time.
	
	@retval BOOLEAN - The result to decide if runs call back function.
*/
BOOLEAN CallBackExecuteFrequency(
  IN UINTN		MicroSecond,
  IN UINT64		Ticker
)
{
	UINT64	CurrentTicker;
	UINTN	Second;
	
	if(Ticker == 0)
		return TRUE;

	CurrentTicker = GetCpuTimer() - Ticker;
	
	Second = (UINTN) Div64 (
                          CurrentTicker,
                          (UINT32) Freq,
                          NULL
                          );
	
	if(Second >=MicroSecond)
		return TRUE;

	return FALSE;
}

/**
	VerifyHeaderChecksum()
	
	Verify checksum of the FFS file header.
	
	@param *FfsHeader -  The FFS header buffer

	@retval BOOLEAN - The result
*/
BOOLEAN
VerifyHeaderChecksum (
  IN EFI_FFS_FILE_HEADER  *FfsHeader
  )
{
	UINT32            Index;
	UINT8             *ptr;
	UINT8             HeaderChecksum;
	
	ptr = (UINT8 *)FfsHeader;
	HeaderChecksum = 0;
	for (Index = 0; Index < sizeof(EFI_FFS_FILE_HEADER); Index++) {
	HeaderChecksum = (UINT8)(HeaderChecksum + ptr[Index]);
	}
	
	HeaderChecksum = HeaderChecksum - FfsHeader->State - FfsHeader->IntegrityCheck.Checksum.File;
	
	if (HeaderChecksum == 0) {
		return TRUE;
	} else {
		return FALSE;
	}
}

/**
	IsBufferErased()
	Check if a block of buffer is erased.
	@param ErasePolarity -  
	@param *InBuffer - The buffer to be checked
	@retval BOOLEAN - The result
*/
BOOLEAN
IsBufferErased (
  IN UINT8    ErasePolarity,
  IN VOID     *InBuffer,
  IN UINTN    BufferSize
  )
{
	UINTN   Count;
	UINT8   EraseByte;
	UINT8   *Buffer;
	
	if(ErasePolarity == 1) {
		EraseByte = 0xFF;
	} else {
		EraseByte = 0;
	}
	
	Buffer = InBuffer;
	for (Count = 0; Count < BufferSize; Count++) {
		if (Buffer[Count] != EraseByte) {
			return FALSE;
		}
	}
	
	return TRUE;
}
#if defined (AFU_MEUD_SUPPORT) && (AFU_MEUD_SUPPORT == 1)
//
//Reference from "Meud\Platform\CspMeud.c" file code +>>>
//
//----------------------------------------------------------------------------
// Local prototypes
typedef struct {
    UINT32  SpiBar;         // 
    UINT32  SpiRegrFdoc;    // 
    UINT32  SpiRegrFdod;    // 
    UINT32  HeciBus;        // 
    UINT32  HeciDevice;     // 
    UINT32  HeciFunction;   // 
    UINT32  HeciRegrHfs;   // 
    UINT32  MeDevCtrlBase;  // 
    UINT32  MeDisableBit;   // 
} ME_CFG;

#if !defined ME_DEFINITIONS
#define ME_DEFINITIONS {0, 0, 0, 0, 0, 0, 0, 0, 0}
#endif

const ME_CFG	MeCfg[] = ME_DEFINITIONS;

/**
	GetFlashCapacity()
	
	This function calculates the flash part size.
	
	@param VOID
	
	@retval UINT32 - Flash part size
*/
UINT32 GetFlashCapacity(VOID)
{	
	volatile UINT32 *FDOC;
	volatile UINT32 *FDOD;
	UINT32  FlashDescriptorSig = 0x0FF0A55A;
	static  FlashDensity = 0;
	UINT16  Components;
	UINT8   i,j;
	
	if(FlashDensity)
	return FlashDensity;
	
	FDOC = (UINT32*)(MeCfg->SpiBar + MeCfg->SpiRegrFdoc);
	FDOD = (UINT32*)(MeCfg->SpiBar + MeCfg->SpiRegrFdod);
	
	*FDOC = 0;
	
	if (*FDOD != FlashDescriptorSig)
	return 0;
	
	*FDOC = 0x04;
	Components = (*FDOD >> 8) & 0x03;
	
	*FDOC = 0x1000;
	j = *FDOD;
	
	for (i=0; i<(Components + 1); i++)
	{
		switch (j & 0x07)
		{
		case 0:
		    FlashDensity += 0x80000;
		    break;
		case 1:
		    FlashDensity += 0x100000;
		    break;
		case 2:
		    FlashDensity += 0x200000;
		    break;
		case 3:
		    FlashDensity += 0x400000;
		    break;
		case 4:
		    FlashDensity += 0x800000;
		    break;
		case 5:
		    FlashDensity += 0x1000000;
		    break;
		case 6:
		    FlashDensity += 0x2000000;
		    break;
		case 7:
		    FlashDensity += 0x4000000;
		    break;
		default:
		    break;
		}
		j = j >> 4;
	}
	
	return  FlashDensity;   
}
#endif
//
// Reference from "Meud\Platform\CspMeud.c" file code <<<+
//----------------------------------------------------------------------

/**
    FileSizeCheck()

    This function check the if the ROM file size is valid.
    
    @param FileSize -  The size of ROM file
    @param *FlashCapacity - The pointer of flash part size.
    
    @retval EFI_STATUS, based on the result.
*/
EFI_STATUS FileSizeCheck(UINT32 FileSize , UINT32 *FlashCapacity )
{
    UINT32 FlashPartSize = 0;

#if AFU_PROTOCOL_ARCH  == 1
    *FlashCapacity = FlashPartSize ;
    return EFI_SUCCESS;
#else


    if( FileSize < gRomSize)      
        return ERROR_FILE_SIZE;
#if defined (AFU_MEUD_SUPPORT) && (AFU_MEUD_SUPPORT == 1)
    FlashPartSize = ME_GetFlashCapacity();
    //FlashPartSize = GetFlashCapacity();   // Get Flash Base
    if((FileSize > gRomSize ) && (FileSize != FlashPartSize) )
        return ERROR_FILE_SIZE;
#endif      
    if((FileSize > gRomSize) && (FlashPartSize == 0))
        return ERROR_FILE_SIZE;

    *FlashCapacity = FlashPartSize ;
    return EFI_SUCCESS;

#endif

}
//----------------------------------------------------------------------


//---------------------------------------------------------------------------
// AFU Protocol Function Prototype Define
//---------------------------------------------------------------------------

EFI_STATUS  ValidateRomFile(
	IN	UINTN	RomFileBufAddr,
	IN	UINT32 	RomFileSize
);

EFI_STATUS  ValidateRomFileWithParameters(
    IN  UINTN   RomFileBufAddr,
    IN  UINT32  RomFileSize,
    IN  UINTN   Section,            
    IN  UINTN   Selection,
    IN  UINT32  UpdateFlag
);

EFI_STATUS  BiosUpdate(
	IN	UINTN	RomFileBufAddr,
	IN	UINT32	RomFileSize,
	IN	UINTN	RomSection,  	/* Providing /P /B /N options */
	IN	UINTN	Selection,  	/* RomHole/NCB  flash options */
	IN	CallBackFn_T	CallBackFunc,
	IN	UINTN	Frequency,	/* Unit is millisecond*/
	IN	UINT32	UpdateFlag		/* Check preserve data by user hook */
);

EFI_STATUS  ReadBiosRom(
    IN  VOID   **RomFileBufAddr,
    IN  UINTN  *RomFileSize,
    IN  CallBackFn_T    CallBackFunc,
    IN  UINTN   Frequency  /* Unit is millisecond*/
);


EFI_STATUS  OA3Update(
	IN	UINTN  OAFileBufAddr,
	IN	UINT32	OAFileSize,
	IN	CallBackFn_T CallBackFunc,
	IN	UINTN	Frequency	/* Unit is micro second*/
);

EFI_STATUS  OA3Delete(
    IN  CallBackFn_T CallBackFunc,
    IN  UINTN   Frequency   /* Unit is micro second*/
);

EFI_STATUS GetFlashPolicy(
	IN	FLASH_POLICY_INFO_BLOCK		*pFlashPolicy
);

EFI_STATUS LoadFirmwareImage (
	IN	FUNC_BLOCK			*pFuncBlock		
);

EFI_STATUS LoadBiosGuardFirmwareImage (
    IN  FUNC_BLOCK          *pFuncBlock     
);

EFI_STATUS SetFlashMethod (
	IN	FUNC_FLASH_SESSION_BLOCK	*pFlashSessionBlock
);

EFI_STATUS SetBiosGuardFlashMethod (
    IN  FUNC_FLASH_SESSION_BLOCK    *pFlashSessionBlock
);

EFI_STATUS SetNonBootUpdateCmd (
    IN  char    *pCmdString
);

AMI_AFU_PROTOCOL  gAFUProtocol = {
	ValidateRomFile,
	ValidateRomFileWithParameters,
	BiosUpdate,
	ReadBiosRom,
	OA3Update,
	OA3Delete,
	GetFlashPolicy,
	LoadFirmwareImage,
	SetFlashMethod,
	SetNonBootUpdateCmd
};
//---------------------------------------------------------------------------

/**
 	AFUProtocol.ValidateRomFile()

	This function validates RomFile for ROM IDD, FFS checksum and ROM Size 
	
	@param RomFileBufAddr -  The  address of RomFile buffer
	@param RomFileSize - The size of RomFile buffer
	
	@retval EFI_STATUS, based on the result.
*/ 
 
EFI_STATUS ValidateRomFile(
    IN  UINTN   RomFileBufAddr,
    IN      UINT32  RomFileSize
)
{
    EFI_STATUS  Status = EFI_SUCCESS;   

    UINT8 Checksum8 = 0;
    UINT16 FvHeadSize = 0 , Checksum16 = 0;
    UINT32 BiosBase = 0 ,BiosSize = 0 ,FlashCapacity = 0;
    UINT32 FileLength ,OccupiedFileLength ,TailSize = 0 , TempRomSize = 0;
    UINT64 offset = 0 ,VolLength = 0 ,TempFfsSize = 0, i ,j;
    UINT64 OffsetForFVH = 0 ,TempMaxBlkSize = 0,SearchOffset = 0; 
    UINT8 *BiosBuf = NULL;
    UINT8 *TempBuf = NULL;
    UINT8 *FvTempBuf = NULL;
    EFI_FIRMWARE_VOLUME_HEADER *FVHeader;
    EFI_FFS_FILE_HEADER *FFSHeader;
    BOOLEAN ErasePolarity = FALSE;
    CHAR8  *RomId[32] = {0};
    CHAR8  *ProjectID = NULL;
    UINT16 Sun8 = 0 ,Sum16 = 0;

    UINT8        AFU_CheckRomIDCount;
    
    UINT32 BiosStartAddress = 0;
    UINT32 BiosBlockSize    = 0;
    
#if AFU_PROTOCOL_ARCH  == 1
    RomFileBufAddr = RomFileBufAddr + OEM_FIRMWARE_HEADER_SIZE;
    RomFileSize = RomFileSize - OEM_FIRMWARE_HEADER_SIZE;
#endif

#if AFU_PROTOCOL_ARCH  == 0
    
    if(AFU_GetBGTStatus())//When bios guard is enabled, validateRomFile is unnecessary
        return EFI_SUCCESS;
    
    AllocateMemory();
    GetBiosInfo();  //SMI 0x25 to get on board bios size and block info 
    
    if(ACAU_IsSupport())
    {
        RomFileSize = ACAU_GetSelectedBufSize();
        RomFileBufAddr = ACAU_GetSelectedBufAddr();
    }

    if (AFU_RomFile_CheckME_FV((PBYTE)RomFileBufAddr,RomFileSize, &ME_Addr, &ME_Size))
    {
        RomFileSize = RomFileSize - ME_Size;
    }
        
    Status = FileSizeCheck( RomFileSize , &FlashCapacity ); 
    if(Status != EFI_SUCCESS)
        goto Exit;
        
    if(!gMEEnabled)
    {
        Status = MERF_Check();
        if(Status == EFI_SUCCESS)
            gMEEnabled = TRUE;
    }
    
    if(RomFileSize != gRomSize)
    {
        if(gMEEnabled)
        {
            MER_GetBlkInfo(BIOS_BLK, &BiosStartAddress, &BiosBlockSize);
            ///debug+
            //Print(L"***SmiBiosUpdate()\n");
            //Print(L"   BiosStartAddress = 0x%08X\n", BiosStartAddress);
            //Print(L"   BiosBlockSize    = 0x%08X\n", BiosBlockSize);
        }
    }
    
    if(!BiosStartAddress)
    {
        if(FlashCapacity == RomFileSize)
            BiosStartAddress = FlashCapacity - gRomSize ;
    }
    
    BiosBase = BiosStartAddress;    
    BiosSize = gRomSize ;
        
#else
    Status = FileSizeCheck( RomFileSize , &FlashCapacity );
    if(Status != EFI_SUCCESS)
        goto Exit;
    /*
    if(FlashCapacity == RomFileSize)
        BiosStartAddress = FlashCapacity - gRomSize ;
    gRomSize = FLASH_SIZE;
    */
    BiosBase = 0;
    BiosSize = FLASH_SIZE;
#endif

    TempMaxBlkSize = MaxBlkSize;
    
    BiosBuf = Malloc(BiosSize);
    TempBuf = Malloc(TempMaxBlkSize);
    FvTempBuf = Malloc(TempMaxBlkSize);

    if(BiosBuf == NULL || TempBuf == NULL || FvTempBuf == NULL) 
    {
        Status = ERROR_BUFFER_ALLOC;
        goto Exit;
    }
    
    MemCpy(BiosBuf, (UINT8 *)(RomFileBufAddr + BiosBase),BiosSize);
    //Check FFS checksum

    for(OffsetForFVH = 0; OffsetForFVH < BiosSize;)
    {
        if((OffsetForFVH + TempMaxBlkSize) > BiosSize )
            TempMaxBlkSize = BiosSize - OffsetForFVH;

        MemCpy(TempBuf,BiosBuf + OffsetForFVH,TempMaxBlkSize);
        SearchOffset = 0;

        while(SearchOffset<TempMaxBlkSize)
        {
            if (0 == MemCmp (TempBuf + SearchOffset, "_FVH", 4))
            {//check FVH checksum

                if (SearchOffset < 40 )
                {
                    SearchOffset++;
                    continue;
                }

                MemCpy(TempBuf,BiosBuf + OffsetForFVH + SearchOffset - 40,TempMaxBlkSize);
                FVHeader = (EFI_FIRMWARE_VOLUME_HEADER *)TempBuf;

                if ((MemCmp(&FVHeader->FileSystemGuid, &gEfiFirmwareFileSystemGuid, sizeof(EFI_GUID)) != 0)&&
                    (MemCmp(&FVHeader->FileSystemGuid, &gEfiFirmwareFileSystem2Guid, sizeof(EFI_GUID)) != 0))
                {
                    SearchOffset++;
                    continue;
                }

                FvHeadSize = FVHeader->HeaderLength;

                if(FVHeader->Attributes & EFI_FVB_ERASE_POLARITY)
                    ErasePolarity = TRUE;
                else
                    ErasePolarity = FALSE;          
                Checksum16 = CalculateSum16 ((UINT16 *)TempBuf, FvHeadSize );
                if(Checksum16 != 0)
                    Status =  ERROR_FILE_CHECKSUM;

                offset = OffsetForFVH + SearchOffset - 40;
                break;
            }
            else
                SearchOffset++;

        }//while
        
        if( Status != EFI_SUCCESS)
        {
            break;
        }
        //EOF encounter
        if(SearchOffset >= TempMaxBlkSize)
        {
            OffsetForFVH += TempMaxBlkSize;
            continue;
        }
        offset += FVHeader->HeaderLength;
        VolLength = FVHeader->FvLength;

        for(i = FVHeader->HeaderLength; i<VolLength;)
        {
            if( (VolLength - i ) < sizeof (EFI_FFS_FILE_HEADER) )
                break;
            MemCpy(FvTempBuf,BiosBuf + offset,sizeof (EFI_FFS_FILE_HEADER));
            FFSHeader = (EFI_FFS_FILE_HEADER *)FvTempBuf;

            if(IsBufferErased(ErasePolarity,FFSHeader,sizeof (EFI_FFS_FILE_HEADER)))
                break;
            // Verify file header checksum
            if(VerifyHeaderChecksum(FFSHeader)== FALSE)
            {
                Status =  ERROR_FILE_CHECKSUM;
                break;
            }       
            // Verify file checksum
            FileLength = (*(UINT32 *)FFSHeader->Size) & 0xffffff;
            OccupiedFileLength  = (FileLength + 7) & ~7;

            if (FFSHeader->Attributes & FFS_ATTRIB_CHECKSUM ) 
            {
                // Verify file data checksum
                TempFfsSize = TempMaxBlkSize;
                Checksum8 = 0;

                for(j = 0; j < FileLength - TailSize; j += TempFfsSize)
                {
                    if((j + TempFfsSize) > FileLength - TailSize)
                        TempFfsSize = FileLength - TailSize - j;

                    MemCpy(TempBuf,BiosBuf + offset + j,TempFfsSize);
                    Checksum8 += CalculateSum8 ((UINT8 *)TempBuf, (UINT32)TempFfsSize);
                }               

                Checksum8 = (UINT8) (Checksum8 - FFSHeader->State);

                if (Checksum8 != 0)
                {
                    Status =  ERROR_FILE_CHECKSUM;
                    break;
                }
            } 
            else
            {
                // File does not have a checksum, Verify contents are 0x5A/0xAA as spec'd
                if (FFSHeader->IntegrityCheck.Checksum.File != FFS_FIXED_CHECKSUM && 
                     FFSHeader->IntegrityCheck.Checksum.File != FFS_FIXED_CHECKSUM_1_0)
                {
                    Status =  ERROR_FILE_CHECKSUM;
                    break;
                }
            }
            offset += OccupiedFileLength;
            i += OccupiedFileLength;
        }
        if( Status != EFI_SUCCESS)
            break;
        OffsetForFVH += VolLength;
        offset = OffsetForFVH ;
    }//FFS checksum end


    if( Status == EFI_SUCCESS)
    {
        Status = ERROR_ROM_ID;
        //Check the ROM ID from the file
        for( TempRomSize = BiosSize - PAGE_SIZE; TempRomSize < BiosSize;
        TempRomSize -= (PAGE_SIZE - sizeof(FW_VERSION)) )
        {
            MemCpy(TempBuf, BiosBuf + TempRomSize, PAGE_SIZE);      
            // Search FWID from ROM file
            for (i = 0; i < (PAGE_SIZE - sizeof(FW_VERSION)); i++)
            {
                if (0 == MemCmp (TempBuf + i, "$FID", FWID_SIG_LENGTH))
                {
#if AFU_PROTOCOL_ARCH  == 0 
                    if (g_OnBoardROMProjectIDLength != 0xFF)
                        AFU_CheckRomIDCount = g_OnBoardROMProjectIDLength;
                    else
                        AFU_CheckRomIDCount = FWROMPROJECTID_LENGTH;
#else
                    AFU_CheckRomIDCount = FWROMPROJECTID_LENGTH;
#endif
                    
                    MemSet(RomId, sizeof(RomId), 0);
                    
                    
                    MemCpy(RomId, &(((FW_VERSION *)(TempBuf+i))->BiosTag[0]), AFU_CheckRomIDCount + 1);
                    //MemCpy(RomId, &(((FW_VERSION *)(TempBuf+i))->BiosTag[2]), AFU_CheckRomIDCount + 1);
                    //it's a workaround, some arm projects write L" in the binary , so we have to set offset 2
                    //for example: L"0ACHD70 in rom file
                    

                    ProjectID = CONVERT_TO_STRING(PROJECT_TAG);

                    if( 0 == MemCmp(RomId,ProjectID ,AFU_CheckRomIDCount )){
                        Status =  EFI_SUCCESS;
                        break;
                    }

                }
            }
        }
    }//Check ROM ID end

Exit:
#if AFU_PROTOCOL_ARCH  == 0
    FreeMemory();
#endif
    
    if(FvTempBuf)
        pBS->FreePool(FvTempBuf);
    if(TempBuf)
        pBS->FreePool(TempBuf);
    if(BiosBuf)
        pBS->FreePool(BiosBuf);
    return Status;
}

/**
    AFUProtocol.ValidateRomFileWithParameters()

    This function validates RomFile for ROM IDD, FFS checksum and ROM Size 
    
    @param RomFileBufAddr -  The  address of RomFile buffer
    @param RomFileSize - The size of RomFile buffer
    
    @retval EFI_STATUS, based on the result.
*/ 
 
EFI_STATUS ValidateRomFileWithParameters(
    IN  UINTN   RomFileBufAddr,
    IN  UINT32  RomFileSize,
    IN  UINTN   Section,            
    IN  UINTN   Selection,
    IN  UINT32  UpdateFlag
)
{
    EFI_STATUS  Status = EFI_SUCCESS;   

    UINT8 Checksum8 = 0;
    UINT16 FvHeadSize = 0 , Checksum16 = 0;
    UINT32 BiosBase = 0 ,BiosSize = 0 ,FlashCapacity = 0;
    UINT32 FileLength ,OccupiedFileLength ,TailSize = 0 , TempRomSize = 0;
    UINT64 offset = 0 ,VolLength = 0 ,TempFfsSize = 0, i ,j;
    UINT64 OffsetForFVH = 0 ,TempMaxBlkSize = 0,SearchOffset = 0; 
    UINT8 *BiosBuf = NULL;
    UINT8 *TempBuf = NULL;
    UINT8 *FvTempBuf = NULL;
    EFI_FIRMWARE_VOLUME_HEADER *FVHeader;
    EFI_FFS_FILE_HEADER *FFSHeader;
    BOOLEAN ErasePolarity = FALSE;
    CHAR8  *RomId[32] = {0};
    CHAR8  *ProjectID = NULL;
    UINT16 Sun8 = 0 ,Sum16 = 0;

    UINT8        AFU_CheckRomIDCount;
    
    UINT32 BiosStartAddress = 0;
    UINT32 BiosBlockSize    = 0;
    
    // Acau
    INT32   AcauIndex = -1;
    VOID *  AcauRomFileBufAddr = 0;
    UINTN   AcauRomSize = 0;
    
#if AFU_PROTOCOL_ARCH  == 1
    RomFileBufAddr = RomFileBufAddr + OEM_FIRMWARE_HEADER_SIZE;
    RomFileSize = RomFileSize - OEM_FIRMWARE_HEADER_SIZE;
#endif

#if AFU_PROTOCOL_ARCH  == 0
    
    if(AFU_GetBGTStatus())//When bios guard is enabled, validateRomFile is unnecessary
        return EFI_SUCCESS;
    
    AllocateMemory();
    GetBiosInfo();  //SMI 0x25 to get on board bios size and block info 

    if(ACAU_IsSupport())
    {
        RomFileSize = ACAU_GetSelectedBufSize();
        RomFileBufAddr = ACAU_GetSelectedBufAddr();
    }
    
    if (AFU_RomFile_CheckME_FV((PBYTE)RomFileBufAddr,RomFileSize, &ME_Addr, &ME_Size))
    {
        RomFileSize = RomFileSize - ME_Size;
    }
    
    Status = FileSizeCheck( RomFileSize , &FlashCapacity ); 
    if(Status != EFI_SUCCESS)
        goto Exit;
        
    if(!gMEEnabled)
    {
        Status = MERF_Check();
        if(Status == EFI_SUCCESS)
            gMEEnabled = TRUE;
    }
    
    if(RomFileSize != gRomSize)
    {
        if(gMEEnabled)
        {
            MER_GetBlkInfo(BIOS_BLK, &BiosStartAddress, &BiosBlockSize);
            ///debug+
            //Print(L"***SmiBiosUpdate()\n");
            //Print(L"   BiosStartAddress = 0x%08X\n", BiosStartAddress);
            //Print(L"   BiosBlockSize    = 0x%08X\n", BiosBlockSize);
        }
    }
    
    if(!BiosStartAddress)
    {
        if(FlashCapacity == RomFileSize)
            BiosStartAddress = FlashCapacity - gRomSize ;
    }
    
    BiosBase = BiosStartAddress;    
    BiosSize = gRomSize ;
        
#else
    Status = FileSizeCheck( RomFileSize , &FlashCapacity );
    if(Status != EFI_SUCCESS)
        goto Exit;
    /*
    if(FlashCapacity == RomFileSize)
        BiosStartAddress = FlashCapacity - gRomSize ;
    gRomSize = FLASH_SIZE;
    */
    BiosBase = 0;
    BiosSize = FLASH_SIZE;
#endif

    TempMaxBlkSize = MaxBlkSize;
    
    BiosBuf = Malloc(BiosSize);
    TempBuf = Malloc(TempMaxBlkSize);
    FvTempBuf = Malloc(TempMaxBlkSize);

    if(BiosBuf == NULL || TempBuf == NULL || FvTempBuf == NULL) 
    {
        Status = ERROR_BUFFER_ALLOC;
        goto Exit;
    }
    
    MemCpy(BiosBuf, (UINT8 *)(RomFileBufAddr + BiosBase),BiosSize);
    //Check FFS checksum

    for(OffsetForFVH = 0; OffsetForFVH < BiosSize;)
    {
        if((OffsetForFVH + TempMaxBlkSize) > BiosSize )
            TempMaxBlkSize = BiosSize - OffsetForFVH;

        MemCpy(TempBuf,BiosBuf + OffsetForFVH,TempMaxBlkSize);
        SearchOffset = 0;

        while(SearchOffset<TempMaxBlkSize)
        {
            if (0 == MemCmp (TempBuf + SearchOffset, "_FVH", 4))
            {//check FVH checksum

                if (SearchOffset < 40 )
                {
                    SearchOffset++;
                    continue;
                }

                MemCpy(TempBuf,BiosBuf + OffsetForFVH + SearchOffset - 40,TempMaxBlkSize);
                FVHeader = (EFI_FIRMWARE_VOLUME_HEADER *)TempBuf;

                if ((MemCmp(&FVHeader->FileSystemGuid, &gEfiFirmwareFileSystemGuid, sizeof(EFI_GUID)) != 0)&&
                    (MemCmp(&FVHeader->FileSystemGuid, &gEfiFirmwareFileSystem2Guid, sizeof(EFI_GUID)) != 0))
                {
                    SearchOffset++;
                    continue;
                }

                FvHeadSize = FVHeader->HeaderLength;

                if(FVHeader->Attributes & EFI_FVB_ERASE_POLARITY)
                    ErasePolarity = TRUE;
                else
                    ErasePolarity = FALSE;          
                Checksum16 = CalculateSum16 ((UINT16 *)TempBuf, FvHeadSize );
                if(Checksum16 != 0)
                    Status =  ERROR_FILE_CHECKSUM;

                offset = OffsetForFVH + SearchOffset - 40;
                break;
            }
            else
                SearchOffset++;

        }//while
        
        if( Status != EFI_SUCCESS)
        {
            break;
        }
        //EOF encounter
        if(SearchOffset >= TempMaxBlkSize)
        {
            OffsetForFVH += TempMaxBlkSize;
            continue;
        }
        offset += FVHeader->HeaderLength;
        VolLength = FVHeader->FvLength;

        for(i = FVHeader->HeaderLength; i<VolLength;)
        {
            if( (VolLength - i ) < sizeof (EFI_FFS_FILE_HEADER) )
                break;
            MemCpy(FvTempBuf,BiosBuf + offset,sizeof (EFI_FFS_FILE_HEADER));
            FFSHeader = (EFI_FFS_FILE_HEADER *)FvTempBuf;

            if(IsBufferErased(ErasePolarity,FFSHeader,sizeof (EFI_FFS_FILE_HEADER)))
                break;
            // Verify file header checksum
            if(VerifyHeaderChecksum(FFSHeader)== FALSE)
            {
                Status =  ERROR_FILE_CHECKSUM;
                break;
            }       
            // Verify file checksum
            FileLength = (*(UINT32 *)FFSHeader->Size) & 0xffffff;
            OccupiedFileLength  = (FileLength + 7) & ~7;

            if (FFSHeader->Attributes & FFS_ATTRIB_CHECKSUM ) 
            {
                // Verify file data checksum
                TempFfsSize = TempMaxBlkSize;
                Checksum8 = 0;

                for(j = 0; j < FileLength - TailSize; j += TempFfsSize)
                {
                    if((j + TempFfsSize) > FileLength - TailSize)
                        TempFfsSize = FileLength - TailSize - j;

                    MemCpy(TempBuf,BiosBuf + offset + j,TempFfsSize);
                    Checksum8 += CalculateSum8 ((UINT8 *)TempBuf, (UINT32)TempFfsSize);
                }               

                Checksum8 = (UINT8) (Checksum8 - FFSHeader->State);

                if (Checksum8 != 0)
                {
                    Status =  ERROR_FILE_CHECKSUM;
                    break;
                }
            } 
            else
            {
                // File does not have a checksum, Verify contents are 0x5A/0xAA as spec'd
                if (FFSHeader->IntegrityCheck.Checksum.File != FFS_FIXED_CHECKSUM && 
                     FFSHeader->IntegrityCheck.Checksum.File != FFS_FIXED_CHECKSUM_1_0)
                {
                    Status =  ERROR_FILE_CHECKSUM;
                    break;
                }
            }
            offset += OccupiedFileLength;
            i += OccupiedFileLength;
        }
        if( Status != EFI_SUCCESS)
            break;
        OffsetForFVH += VolLength;
        offset = OffsetForFVH ;
    }//FFS checksum end


    if(( Status == EFI_SUCCESS) && ((UpdateFlag & DONTCHECK_ROMID) == 0))
    {
        Status = ERROR_ROM_ID;
        //Check the ROM ID from the file
        for( TempRomSize = BiosSize - PAGE_SIZE; TempRomSize < BiosSize;
        TempRomSize -= (PAGE_SIZE - sizeof(FW_VERSION)) )
        {
            MemCpy(TempBuf, BiosBuf + TempRomSize, PAGE_SIZE);      
            // Search FWID from ROM file
            for (i = 0; i < (PAGE_SIZE - sizeof(FW_VERSION)); i++)
            {
                if (0 == MemCmp (TempBuf + i, "$FID", FWID_SIG_LENGTH))
                {
#if AFU_PROTOCOL_ARCH  == 0 
                    if (g_OnBoardROMProjectIDLength != 0xFF)
                        AFU_CheckRomIDCount = g_OnBoardROMProjectIDLength;
                    else
                        AFU_CheckRomIDCount = FWROMPROJECTID_LENGTH;
#else
                    AFU_CheckRomIDCount = FWROMPROJECTID_LENGTH;
#endif
                    
                    MemSet(RomId, sizeof(RomId), 0);
                    
                    
                    MemCpy(RomId, &(((FW_VERSION *)(TempBuf+i))->BiosTag[0]), AFU_CheckRomIDCount + 1);
                    //MemCpy(RomId, &(((FW_VERSION *)(TempBuf+i))->BiosTag[2]), AFU_CheckRomIDCount + 1);
                    //it's a workaround, some arm projects write L" in the binary , so we have to set offset 2
                    //for example: L"0ACHD70 in rom file
                    

                    ProjectID = CONVERT_TO_STRING(PROJECT_TAG);

                    if( 0 == MemCmp(RomId,ProjectID ,AFU_CheckRomIDCount )){
                        Status =  EFI_SUCCESS;
                        break;
                    }

                }
            }
        }
    }//Check ROM ID end

Exit:
#if AFU_PROTOCOL_ARCH  == 0
    FreeMemory();
#endif
    
    if(FvTempBuf)
        pBS->FreePool(FvTempBuf);
    if(TempBuf)
        pBS->FreePool(TempBuf);
    if(BiosBuf)
        pBS->FreePool(BiosBuf);
    return Status;
}

#if FLASH_INTERFACE_TYPE == 2
EFI_STATUS SmiNCBFlash(UINTN RomSection, UINT8 * pFlashBuffer, CallBackFn_T CallBackFunc, UINTN Frequency)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8 i;
    UINT32 TotalFlashSize = 0;
    UINT32 RemainFlashSize = 0;
    UINT32 BlockSize;
    UINT32 Offset;   
    UINTN   FlashRegion;
    BOOLEAN FlashNCB[MAXNCBLK-1];
    
    UINT64 Timer;
    UINTN Second;
    
    BOOLEAN FlashNCBExist = FALSE;
    
    MemSet(FlashNCB,sizeof(FlashNCB),FALSE);
    
    FlashRegion = (RomSection & 0x00FFFF00) >> 8;
    
    if(NULL != CallBackFunc)
    {
        Timer = 0;
        if(Frequency!= 0)
            Second = Frequency;
        else
            Second = (UINTN)CALLBACK_TIMER_Default;
    }
    
    if (RomSection & FLASH_NON_CRITICAL_BLOCK)
    {
        for(i = 0; i < AFU_SysNCBCnt; i++)
        {
            TotalFlashSize += AFU_SysNCBRecList[i].Size;
            FlashNCB[i] = TRUE;
            FlashNCBExist = TRUE;
        }
    }
    else if (FlashRegion)
    {
        for(i = 0; i < AFU_SysNCBCnt; i++)
        {
            if (FlashRegion & (UINTN)(1<<i))
            {
                TotalFlashSize += AFU_SysNCBRecList[i].Size;
                FlashNCB[i] = TRUE;
                FlashNCBExist = TRUE;
            }
        }
    }
    
    if (!FlashNCBExist)//no NCB to flash
        return EFI_SUCCESS;
    
    BlockSize = SmiBufferBlockSize;
    
    //erase
    RemainFlashSize = TotalFlashSize;
    
    for(i = 0; i < AFU_SysNCBCnt; i++)
    {
        if (FlashNCB[i])
        { 
            for(Offset = 0; Offset < AFU_SysNCBRecList[i].Size; Offset += BlockSize)
            {
                Status = FLASH_EraseBlock(AFU_SysNCBRecList[i].Offset + Offset, BlockSize, (UINTN)FLASH_NON_CRITICAL_BLOCK,(UINTN)Frequency, NULL);
                
                RemainFlashSize = RemainFlashSize - BlockSize;
                if (Status != EFI_SUCCESS)
                    return Status;
                
                if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
                {
                    Timer = GetCpuTimer();
                    CallBackFunc((UINT64)(AFU_SysNCBRecList[i].Offset + Offset),(AFU_SysNCBRecList[i].Offset + Offset + RemainFlashSize),(UINT64)TotalFlashSize,(UINTN)(FLASH_NON_CRITICAL_BLOCK | ERASE_BLOCK));
                }
            }
        }
    }
    
    if(NULL != CallBackFunc)
        CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,(FLASH_NON_CRITICAL_BLOCK | ERASE_BLOCK));
    
    //flash
    RemainFlashSize = TotalFlashSize;
        
    for(i = 0; i < AFU_SysNCBCnt; i++)
    {
        if (FlashNCB[i])
        {
            for(Offset = 0; Offset < AFU_SysNCBRecList[i].Size; Offset += BlockSize)
            {
                Status = FLASH_WriteBlock(AFU_SysNCBRecList[i].Offset + Offset, BlockSize, pFlashBuffer, (UINTN)FLASH_NON_CRITICAL_BLOCK,(UINTN)Frequency, NULL);
                
                RemainFlashSize = RemainFlashSize - BlockSize;
                if (Status != EFI_SUCCESS)
                    return Status;
                
                if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
                {
                    Timer = GetCpuTimer();
                    CallBackFunc((UINT64)(AFU_SysNCBRecList[i].Offset + Offset),(AFU_SysNCBRecList[i].Offset + Offset + RemainFlashSize),(UINT64)TotalFlashSize,(UINTN)(FLASH_NON_CRITICAL_BLOCK | WRITE_BLOCK));
                }
            }
        }
    }
    
    if(NULL != CallBackFunc)
        CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,(FLASH_NON_CRITICAL_BLOCK | WRITE_BLOCK));
    
    //verify
    RemainFlashSize = TotalFlashSize;
        
    for(i = 0; i < AFU_SysNCBCnt; i++)
    {
        if (FlashNCB[i])
        {
            for(Offset = 0; Offset < AFU_SysNCBRecList[i].Size; Offset += BlockSize)
            {
                Status = FLASH_VerifyBlock(AFU_SysNCBRecList[i].Offset + Offset, BlockSize, pFlashBuffer, (UINTN)FLASH_NON_CRITICAL_BLOCK,(UINTN)Frequency, NULL);
                
                RemainFlashSize = RemainFlashSize - BlockSize;
                if (Status != EFI_SUCCESS)
                    return Status;
                
                if(NULL != CallBackFunc && TRUE == CallBackExecuteFrequency(Second,Timer))
                {
                    Timer = GetCpuTimer();
                    CallBackFunc((UINT64)(AFU_SysNCBRecList[i].Offset + Offset),(AFU_SysNCBRecList[i].Offset + Offset + RemainFlashSize),(UINT64)TotalFlashSize,(UINTN)(FLASH_NON_CRITICAL_BLOCK | VERIFY_BLOCK));
                }
            }
        }
    }
    
    if(NULL != CallBackFunc)
        CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,(FLASH_NON_CRITICAL_BLOCK | VERIFY_BLOCK));
         

    return EFI_SUCCESS;
}
#endif

BOOLEAN IsSecureFlashSupported( UINT8  Policy)
{
            
    if (0 == (gFlashPolicy.FlUpdPolicy.FlashUpdate & Policy))
    {   
            return FALSE;
    }
    
    if (0 == (gFlashPolicy.FlUpdPolicy.BBUpdate & Policy))
    {   
        return FALSE;
    }
    
    return TRUE;
}

#if FLASH_INTERFACE_TYPE == 2
EFI_STATUS SecureFlashValidate  ( UINT8 *FileBuffer  ,UINT32 FileSize, UINT32 RomSection)
{

    EFI_STATUS  Status = EFI_SUCCESS;
     
    GetFlashPolicy( &gFlashPolicy );
                        
    if (IsSecureFlashSupported(FlRuntime))
    {     
        /* Load ROM image data block into BIOS. */ 
        pFuncBlock = Malloc(sizeof(FUNC_BLOCK));
        pFuncBlock->BufAddr = (UINTN)FileBuffer;
        pFuncBlock->BlockAddr = 0 ;
        pFuncBlock->BlockSize = FileSize ;
        pFuncBlock->ErrorCode = 1;

        Status = LoadFirmwareImage(  pFuncBlock );
            
        /* Inform BIOS which flash method will be taken. */
        /*  Runtime  Flash */
        gFlashSessionBlock.FlUpdBlock.FlashOpType = FlRuntime ;
        
        gFlashSessionBlock.FlUpdBlock.ROMSection = 0;
        if (RomSection & FLASH_MAIN_BLOCK)
            gFlashSessionBlock.FlUpdBlock.ROMSection |= (1 <<  MAIN_BLOCK);
        if (RomSection & FLASH_BOOT_BLOCK)
            gFlashSessionBlock.FlUpdBlock.ROMSection |= (1 <<  BOOT_BLOCK);
        if (RomSection & FLASH_NVRAM)
            gFlashSessionBlock.FlUpdBlock.ROMSection |= (1 <<  NV_BLOCK);

        
        //gFlashSessionBlock.FlUpdBlock.ROMSection = RomSection;
        gFlashSessionBlock.FlUpdBlock.ImageSize =  FileSize ;
        gFlashSessionBlock.ErrorCode = 1;
        Status = SetFlashMethod_Internal(  &gFlashSessionBlock );
        //Status = SetFlashMethod(  &gFlashSessionBlock );
        
        /*
        if(gFlashSessionBlock.ErrorCode == 1)
            Print(L" Error: Secure Flash Rom Verify fail.  \n");
        else
            Print(L" SECURE_FLASH_Validate success\n");
            */
            
    }
       

    return Status;
}
#endif

#if FLASH_INTERFACE_TYPE != 7
//--------------------------------------------------------------------------    
// Procedure:       RHF_Proc_CheckFlashAddr                                         
//
// Description:     Check need flash Rom Hole Flash's Address
//
// Parameter:       BlockInfo_T* pBlockInfo - system block
//                  LPROMHOLEREC lpInputRHREC - need updata rom hole info
//
// Return Value:    TRUE
//                  FALSE
//--------------------------------------------------------------------------    
BOOLEAN RomHoleCheckFlashAddr(BlockInfo_T* pBlockInfo, LPROMHOLEREC lpInputRHREC)
{
    DWORD  bs = 0;
    DWORD  be = 0;

    bs = pBlockInfo->StartAddress;
    be = bs + pBlockInfo->BlockSize - 1;


    if (lpInputRHREC->RomOffset >= bs)
    {
        if (lpInputRHREC->RomOffset <=  be)
        {
            return TRUE;
        }
    }
    else
    {
        if ((lpInputRHREC->RomOffset + lpInputRHREC->Size - 1) >= bs)
        {
            return TRUE;
        }
    }
                
    return FALSE;
}
#endif

#if FLASH_INTERFACE_TYPE != 7
//----------------------------------------------------------------------------
// Procedure: SWSMI_SETUP
//
// Description: 
//
// Input:   BYTE dbGetSts. 
//
// Output: ENUM_ERR_ID
//
//----------------------------------------------------------------------------
EFI_STATUS OFBD_SWSMI_SETUP(BYTE dbGetSts)
{
    PBYTE           pOFBD_Buffer = (PBYTE)NULL;
    DWORD           dwTCOffset = 0;
    POFBD_STRUCT_V2 pOFBDV2  = (POFBD_STRUCT_V2)NULL;
    POFBD_SETUP     pOFBD_SETUP= (POFBD_SETUP)NULL;
    WORD            dwOFBD_RS = 0x00;
    ENUM_ERR_ID     ErrorID = eEID_NO_ERROR;
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if (!Ofbd_GetVer())
    {          
        return ERROR_SETUP_UNSUPPORT;
    }

    pOFBD_Buffer = AllocMem(FLASH_PAGE_SIZE);
    if (pOFBD_Buffer == (PBYTE)NULL) return ERROR_BUFFER_ALLOC;         
    MemSet(pOFBD_Buffer, FLASH_PAGE_SIZE, 0);
    
    // Ofbd_Desc
    Ofbd_Desc_Header(pOFBD_Buffer, OFBD_FS_SETUP);
    // Ofbd_Ext
    Ofbd_Ext_Header(pOFBD_Buffer, OFBD_EXT_TC_SETUP, 1);
    
    dwTCOffset = ((POFBD_STRUCT_V2)pOFBD_Buffer)->dwSize;
    // Ofbd_TypeCode
    Ofbd_TC_End_Header(pOFBD_Buffer, OFBD_EXT_TC_SETUP, 1);
    
    pOFBD_SETUP = (POFBD_SETUP)((char *)pOFBD_Buffer + (UINT64) dwTCOffset);
    
    pOFBD_SETUP->dbGetSts = dbGetSts;
    pOFBD_SETUP->dbRetSts = 0x00;    
    //Copy Data To gpIntrBuf (Send SMI Buffer)
    MemCpy(gpIntrBuf, pOFBD_Buffer, FLASH_PAGE_SIZE);

    SendSmi (OFBD_SW_SMI_VALUE);
    
    dwOFBD_RS = ((POFBD_STRUCT_V2)gpIntrBuf)->dwRetuenStatus;
    
    if (!(dwOFBD_RS & OFBD_RS_SUPPORT)) {
        //__DBG(WriteOut("- OFBD_RS_SUPPORT : 0x%X , no support !!\n", dwOFBD_RS);)

        //WriteOut("Error: BIOS donn't support NVRAM/SETUP preserve funtion.\n");
        FreeMem(pOFBD_Buffer);
        //return eEID_COMMAND_LINE;
        return ERROR_SETUP_UNSUPPORT;
    }

    pOFBD_SETUP = (POFBD_SETUP)((UINT64)gpIntrBuf + (UINT64)dwTCOffset);
    //__DBG(WriteOut("- pOFBD_SETUP->dbRetSts : 0x%04X!!\n", pOFBD_SETUP->dbRetSts));

    switch(pOFBD_SETUP->dbRetSts)
    {
        case OFBD_TC_SETUP_OK:              // Bit 0
            Status = EFI_SUCCESS;
            break;
        case OFBD_TC_SETUP_NOT_SUPPORT:     // Bit 1
            Status = ERROR_SETUP_UNSUPPORT;           
            break;
        case OFBD_TC_SETUP_STORE_ERROR:     // Bit 2;
            Status = ERROR_SETUP_STORE;
            break;
        case OFBD_TC_SETUP_RESTORE_ERROR:   // Bit 3
            Status = ERROR_SETUP_RESTORE;
            break;
        case OFBD_TC_DMI_STORE_ERROR:       // Bit 4;
            Status = ERROR_DMI_STORE;
            break;
        case OFBD_TC_DMI_RESTORE_ERROR:     // Bit 5
            Status = ERROR_DMI_RESTORE;
            break;
        default:
            Status = ERROR_SETUP_UNSUPPORT;
            break;
    }

    FreeMem(pOFBD_Buffer);

    return Status;
}
#endif

#if FLASH_INTERFACE_TYPE != 7
EFI_STATUS PrePareFlashBuf(UINT8 *pFlashBuffer, UINT8 *pSysRomDataBuffer, UINT8 *pFileRomDataBuffer, UINTN RomSection, UINT32 UpdateFlag)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    
    DWORD i = 0;
    UINT8 MaxRomFileRHCnt = 0;
    
    UINT16          BlockIndex = 0;
    UINT16          TotalBlock = 0;
    BlockInfo_T*    pBlockInfo = (BlockInfo_T*)NULL;

    BOOLEAN  RhInputList[MAXNCBLK + SLP_NUMBER] = {0};
    BOOLEAN  RhValidList[MAXNCBLK + SLP_NUMBER] = {0};
    
    ROMHOLEREC  tmpRHREC;
    
    DWORD  bs = 0;
    DWORD  be = 0;
    
    BOOLEAN Store_re = FALSE;    
    BOOLEAN Restore_re = FALSE;
        
    UINT32 DMIFFSOffset = 0;
    UINT32 DMIFFSSize =  0;
    DWORD SearchEnd;
    LPDMIDATA lpdmidata = (LPDMIDATA)AllocMem(sizeof(LPDMIDATA));
    
    DWORD  DataLength = 0;
    DWORD   DMISize = 0;
    
    TotalBlock = gpFlashInfo->TotalBlocks;
    pBlockInfo = (BlockInfo_T *)&gpFlashInfo->BlockInfo;
        
    MaxRomFileRHCnt = AFU_RomFile_GetRomHoleNumber();
    
    gRHFF_FV_BootEnable = FALSE;
    gRHFF_FV_MainEnable = FALSE;
    
    //EIP 382530
    if (UpdateFlag & PRESERVE_SMBIOS)
    {
        if ((RomSection & FLASH_MAIN_BLOCK) || (RomSection & FLASH_BOOT_BLOCK)) 
        {
            //store DMI data
            if (gAFU_SysRom_DMIGuidList_Current)
            {
                DMIFFSOffset = gAFU_SysRom_DMIGuidList_Current->RomOffset;
                DMIFFSSize = gAFU_SysRom_DMIGuidList_Current->Size;
                SearchEnd = DMIFFSOffset + DMIFFSSize;
                
                if (SearchEnd > gRomSize)
                    SearchEnd = gRomSize;
                
                for (i = DMIFFSOffset ; i < (SearchEnd - 4) ; i++)
                {
                    if (0 == MemCmp(pSysRomDataBuffer + i, "BSA_", 4))
                    {
                        //dmi signature found
                        DataLength = ((struct sDMIStruct *)(pSysRomDataBuffer + i))->DataLength;
                        
                        DMISize = DataLength + sizeof(DMIBlock);                    
    
                        lpdmidata->lpData = AllocMem(DMISize);
    
                        if(lpdmidata->lpData == NULL)
                        {
                            return ERROR_BUFFER_ALLOC;//AFUExit (eEID_MEM_ALLOC);
                        }
    
                        MemCpy(lpdmidata->lpData, (pSysRomDataBuffer + i), DMISize);    //   write it
                        
                        lpdmidata->Size = DMISize;
                        
                        Store_re = TRUE;
                        break;
                    }
                }
            }
            
            //restore DMI data
            if ((gAFU_RomFile_DMIGuidList_Current) && (Store_re))
            {
                if (lpdmidata->DMIPlace == 0xFF)
                    return ERROR_DMI_DATA_STORE;
                
                DMIFFSOffset = gAFU_RomFile_DMIGuidList_Current->RomOffset;
                DMIFFSSize = gAFU_RomFile_DMIGuidList_Current->Size;
                SearchEnd = DMIFFSOffset + DMIFFSSize;
                
                if (SearchEnd > gRomSize)
                    SearchEnd = gRomSize;
                
                for (i = DMIFFSOffset ; i < (SearchEnd - 4) ; i++)
                {
                    if (0 == MemCmp(pFileRomDataBuffer + i, "BSA_", 4))
                    {
                        DataLength = (size_t)((struct sDMIStruct *)(pFileRomDataBuffer + i))->DataLength;

                        //if image's data length doesnt match source's data length do nothing
                        if(DataLength < ((struct sDMIStruct *)lpdmidata->lpData)->DataLength)
                        {
                            //__SMBDBG(WriteOut("if(DataLength != ((struct sDMIStruct *)gDmiDataBuf)->DataLength)\n");)               
                            return ERROR_DMI_DATA_STORE;
                        }
                        
                        DataLength = ((struct sDMIStruct *)lpdmidata->lpData)->DataLength;
                        
                        //__SMBDBG(WriteOut("lpDestbuff = %x, i = %x, DMIBlockSize = %x\n", (lpDestbuff + i + sizeof(DMIBlock)), i, sizeof(DMIBlock));)

                        MemCpy(pFlashBuffer + i, lpdmidata->lpData, DataLength);
                        
                        Restore_re = TRUE;
                        break;
                    }
                }
            }
            
            if ((Store_re) && (FALSE == Restore_re))
                return ERROR_DMI_DATA_STORE;
        }
        
        if (RomSection & ERROR_FLASH_NVRAM)
        {
            Status = OFBD_SWSMI_SETUP(OFBD_TC_DMI_STORE);
            
            if (Status == ERROR_SETUP_UNSUPPORT)
                gReStoreSMBIOS = FALSE;
            else if (Status == EFI_SUCCESS)
                gReStoreSMBIOS = TRUE;
            else
                return Status;
        }
    }
 
    //EIP 382530
    if (UpdateFlag & PRESERVE_SETUP)
    {
        Status = OFBD_SWSMI_SETUP(OFBD_TC_SETUP_SUPPORT);
        if (EFI_ERROR(Status))
            return Status;
        
        Status = OFBD_SWSMI_SETUP(OFBD_TC_SETUP_STORE);
        if (EFI_ERROR(Status))
            return Status;
        
        gReStoreSETUP = TRUE;
    }
            
    if ((RomSection & FLASH_BOOT_BLOCK) && (RomSection & FLASH_MAIN_BLOCK) && (RomSection & FLASH_ROM_HOLE))
        return EFI_SUCCESS;
    /*
    if (!(RomSection & FLASH_BOOT_BLOCK))
        MemCpy(pFlashBuffer + BbStartAddress, pSysRomDataBuffer + BbStartAddress, BootBlockSize);
    
    if (!(RomSection & FLASH_MAIN_BLOCK))
        MemCpy(pFlashBuffer + MbStartAddress, pSysRomDataBuffer + MbStartAddress, MainBlockSize);
    */    
    
    for (i = 0 ; i < MaxRomFileRHCnt ; i++)
    {
        if (  (RomSection & FLASH_ROM_HOLE) || ((UINT64)(1<<i) & (RomSection >> 24))   )//check if this ROM hole has to be flashed
            RhInputList[i] = TRUE;
    }
    
    for (i = 0 ; i < SLP_NUMBER ; i++)
    {
        RhInputList[i + MAXNCBLK] = TRUE;
    }
    
    for (i = 0 ; i < MaxRomFileRHCnt ; i++)
    {
        if (0 == MemCmp(&(AFU_SysRHRECList[i].Guid), &(AFU_RomFileRHRECList[i].Guid), sizeof(EFI_GUID)))
        {
            /*       Print(L"RomHole.....\n");
                                Print(L"AFU_SysRHRECList[%d].Size = %x, AFU_RomFileRHRECList[%d].Size = %x\n", i, AFU_SysRHRECList[i].Size, i, AFU_RomFileRHRECList[i].Size);
                                Print(L"AFU_SysRHRECList[%d].FileOffset = %x, AFU_RomFileRHRECList[%d].FileOffset = %x\n", i, AFU_SysRHRECList[i].FileOffset, i, AFU_RomFileRHRECList[i].FileOffset);
                                Print(L"AFU_SysRHRECList[%d].RomOffset = %x, AFU_RomFileRHRECList[%d].RomOffset = %x\n", i, AFU_SysRHRECList[i].RomOffset, i, AFU_RomFileRHRECList[i].RomOffset);
                        */
            if (AFU_SysRHRECList[i].Size == AFU_RomFileRHRECList[i].Size)
            {
                if (AFU_SysRHRECList[i].RomOffset == AFU_RomFileRHRECList[i].RomOffset)
                    RhValidList[i] = TRUE;
            }
        }
    }
    
    if (AFU_SysRom_HaveSLP20() && AFU_RomFile_HaveSLP20())
    {
        for (i = 0 ; i < SLP_NUMBER ; i++)
        {
            if (0 == MemCmp(&(AFU_SysSLPRHRECList[i].Guid), &(AFU_RomFileSLPRHRECList[i].Guid), sizeof(EFI_GUID)))
            {
                if (AFU_SysSLPRHRECList[i].Size == AFU_RomFileSLPRHRECList[i].Size)
                {
                    if (AFU_SysSLPRHRECList[i].RomOffset == AFU_RomFileSLPRHRECList[i].RomOffset)
                        RhValidList[i + MAXNCBLK] = TRUE;
                }
            }
        }
    }
    
    for (i = 0 ; (UINT8)i < MaxRomFileRHCnt + SLP_NUMBER ; i++)
    {
        if (RhValidList[i])
        {
            if (RhInputList[i])
            {
                if (i < MaxRomFileRHCnt)
                    MemCpy(&tmpRHREC, &(AFU_SysRHRECList[i]), sizeof(ROMHOLEREC));
                else
                    MemCpy(&tmpRHREC, &(AFU_SysSLPRHRECList[i]), sizeof(ROMHOLEREC));
                
                MemCpy(pFlashBuffer + tmpRHREC.RomOffset,
                        pFileRomDataBuffer + tmpRHREC.RomOffset, 
                        tmpRHREC.Size); 
                
                for (BlockIndex = 0; BlockIndex < TotalBlock; BlockIndex++)
                {
                    if (RomHoleCheckFlashAddr(&(pBlockInfo[BlockIndex]), &tmpRHREC) )
                    {
                        if ( (!(RomSection & FLASH_BOOT_BLOCK)) &&  (!(RomSection & FLASH_MAIN_BLOCK)) )
                        {
                            if (pBlockInfo[BlockIndex].Type = BOOT_BLOCK)
                                gRHFF_FV_BootEnable = TRUE;
                            if (pBlockInfo[BlockIndex].Type = MAIN_BLOCK)
                                gRHFF_FV_MainEnable = TRUE;
                        }
                        
                    }
                }
            }
            else
            {
                if (i < MaxRomFileRHCnt)
                    MemCpy(&tmpRHREC, &(AFU_SysRHRECList[i]), sizeof(ROMHOLEREC));
                else
                    MemCpy(&tmpRHREC, &(AFU_SysSLPRHRECList[i]), sizeof(ROMHOLEREC));
                
                MemCpy(pFlashBuffer + tmpRHREC.RomOffset,
                        pSysRomDataBuffer + tmpRHREC.RomOffset, 
                        tmpRHREC.Size);
            }
        }
    }
    
    return EFI_SUCCESS;
}
#endif

#if FLASH_INTERFACE_TYPE == 2
EFI_STATUS CheckRomSection(UINTN RomSection, BOOLEAN MEEnabled, UINT32 RomFileSize, UINT32 RomSize)
{

    if ((RomSection & FLASH_BOOT_BLOCK) && (BootBlockSize == 0))
        return ERROR_BOOTBLOCK_UNSUPPORT;
    
    if ((RomSection & FLASH_MAIN_BLOCK) && (MainBlockSize == 0))
        return ERROR_MAINBIOS_UNSUPPORT;
    
    if ((RomSection & FLASH_NVRAM) && (NvRamSize == 0))
        return ERROR_NVRAM_UNSUPPORT;
    

    if (RomSection & FLASH_FULL_ME)
    {
        if (!MEEnabled)
            return ERROR_ME_UNSUPPORT;
        
        AFU_bMLAP_APL_Enable = FALSE;
        AFU_ACPITable_CheckFlow();
        if (AFU_bMLAP_APL_Enable)
            return ERROR_ME_UNSUPPORT;
                
        if (RomFileSize <= RomSize)
            return ERROR_ME_FILE_SIZE;
        
        
    }
    
    return EFI_SUCCESS;
}
#endif

#if FLASH_INTERFACE_TYPE == 2
GlobalParametersInit()
{
    gAFU_SysRom_DMIGuidList_Head = NULL;
    gAFU_SysRom_DMIGuidList_Current = NULL;
    DmiNumber_SysRom = 0; 
    gAFU_RomFile_DMIGuidList_Head = NULL;
    gAFU_RomFile_DMIGuidList_Current = NULL;
    DmiNumber_RomFile = 0;
    
    gReStoreSMBIOS = FALSE;
    gReStoreSETUP = FALSE;
}
#endif


#if FLASH_INTERFACE_TYPE == 7

EFI_STATUS ConvertRomLayoutToRomInfo(AMI_ROM_LAYOUT_HEADER *RomLayout, AFRI_ROM_INFO *RomInfo)
{
    UINT32 i;
    AMI_ROM_AREA            *romArea = 0;
    
    if (!RomLayout || !RomInfo) return ERROR_NO_BIOS_SUPPORT;

    for (i = 0; i < RomLayout->NumberOfDescriptors; i++)
    {
        romArea = (AMI_ROM_AREA*)((void*)RomLayout + sizeof(AMI_ROM_LAYOUT_HEADER) + i*sizeof(AMI_ROM_AREA));
        RomInfo->Blocks[i].OffsetDevice     = romArea->Offset;
        RomInfo->Blocks[i].OffsetFile       = romArea->Offset;
        RomInfo->Blocks[i].Size             = romArea->Size;
        RomInfo->Blocks[i].Type             = AMI_FRI_FLASH_BLOCK_TYPE_UNKNOWN;
        RomInfo->TotalBlocks++;
    }

    return EFI_SUCCESS;
}

EFI_STATUS QueryRomAreasByType(AFRI_FLASH_BLOCK_DESC List[], UINT8 RequestType, UINT32 *AreaSize, UINT8 *Buffer)
{
    UINT16 i;
    UINT16 c = 0;
    
    *AreaSize = 0;
    for (i = 0; i < gpFlashInfo->TotalBlocks; i++) {
        if (gpFlashInfo->Blocks[i].Type == RequestType)
        {
            //List->push_back(&gpFlashInfo->Blocks[i]);
            MemCpy(&List[c],&gpFlashInfo->Blocks[i],sizeof(AFRI_FLASH_BLOCK_DESC));
            c += 1;
            *AreaSize += gpFlashInfo->Blocks[i].Size;

            // Now validating FV (NCB and NVRAM are skipped)
            if (RequestType < AMI_FRI_FLASH_BLOCK_TYPE_NVRAM && Buffer)
                if (UefiRomImageIntegrityCheck(Buffer + gpFlashInfo->Blocks[i].OffsetFile, gpFlashInfo->Blocks[i].Size) != EFI_SUCCESS)
                    return ERROR_BIOS_CHECKSUM;
        }
    }

    // Cannot find request type in RomLayout info
    if (!*AreaSize) return ERROR_NO_BIOS_SUPPORT;

    return EFI_SUCCESS;
}

EFI_STATUS QueryRomAreasByTypeForce(AFRI_FLASH_BLOCK_DESC *List, UINT8 RequestType, UINT32 *AreaSize, UINT8 *Buffer)
{
    EFI_STATUS              status = EFI_SUCCESS;
    EFI_GUID                typeGuid;
    EFI_GUID                typeGuidPei = {0x61c0f511, 0xa691, 0x4f54, {0x97, 0x4f, 0xb9, 0xa4, 0x21, 0x72, 0xce, 0x53}};
    EFI_GUID                typeGuidDxe = {0x5c60f367, 0xa505, 0x419a, {0x85, 0x9e, 0x2a, 0x4f, 0xf6, 0xca, 0x6f, 0xe5}};
    EFI_GUID                typeGuidNvRam = {0xfa4974fc, 0xaf1d, 0x4e5d, {0xbd, 0xc5, 0xda, 0xcd, 0x6d, 0x27, 0xba, 0xec}};
    AMI_ROM_LAYOUT_HEADER   *romLayout = 0;
    AFRI_FLASH_BLOCK_DESC   *descBlock = 0;
    AMI_ROM_AREA            *romArea = 0;
    AFRI_ROM_INFO           romInfo;
    UINT16 i;
    UINT16 c = 0;
    
    *AreaSize = 0;
    status = GetNewRomLayoutTable(&romLayout);
    if (EFI_SUCCESS != status) return status;

    switch (RequestType) {
        case AMI_FRI_FLASH_BLOCK_TYPE_PEI:
            typeGuid = typeGuidPei;
            break;
        case AMI_FRI_FLASH_BLOCK_TYPE_DXE:
            typeGuid = typeGuidDxe;
            break;
        case AMI_FRI_FLASH_BLOCK_TYPE_NVRAM:
            typeGuid = typeGuidNvRam;
            break;
        default:
            MemSet(&typeGuid, sizeof(EFI_GUID), 0);
            break;
    }

    for (i = 0; i < romLayout->NumberOfDescriptors; i++)
    {
        romArea = (AMI_ROM_AREA*)((void*)romLayout + sizeof(AMI_ROM_LAYOUT_HEADER) + i*sizeof(AMI_ROM_AREA));

        if ((romArea->Type == AmiRomAreaTypeFv && (MemCmp(&(romArea->Guid), &typeGuid, sizeof(EFI_GUID)) == 0)) ||
            (romArea->Type == AmiRomAreaTypeRaw && RequestType > AMI_FRI_FLASH_BLOCK_TYPE_NCB &&   // NCB
            (RequestType - AMI_FRI_FLASH_BLOCK_TYPE_NCB) == i))                                    // i-th
        {
            List[c].OffsetFile      = romArea->Offset;
            List[c].OffsetDevice    = romArea->Offset;
            List[c].Size            = romArea->Size;
            List[c].Type            = RequestType;
            
            *AreaSize += List[c].Size;

            // Now validating FV (NCB and NVRAM are skipped)
            if (RequestType < AMI_FRI_FLASH_BLOCK_TYPE_NVRAM && Buffer)
                if (UefiRomImageIntegrityCheck(Buffer + List[c].OffsetFile, List[c].Size) != EFI_SUCCESS)
                    return ERROR_BIOS_CHECKSUM;
            
            c += 1;
        }
    }

    // Cannot find request type in RomLayout info
    if (!*AreaSize) return ERROR_NO_BIOS_SUPPORT;

    // Set new RomInfo to BIOS
    status = ConvertRomLayoutToRomInfo(romLayout, &romInfo);
    if (EFI_SUCCESS != status) return status;
    status = SetBiosInfo(&romInfo);
    if (EFI_SUCCESS != status) return ERROR_GET_BIOS_INFO;
        
    return EFI_SUCCESS;
}

/**
    AFUProtocol.BiosUpdate()

    This function programs BIOS region or ME region.
    
    @param RomFileBufAddr -  The  address of RomFile buffer
    @param RomFileSize - The size of RomFile buffer
    @param RomSection - The BIOS region which section would be update.
    @param Selection - The selection for RomHole and NCB 
    @param CallBackFunc - The CallBack function
    @param Frequency - The executed frequency of call back function.
    @param UpdateFlag - The ability to retain data.
    
    @retval EFI_STATUS, based on the result.
*/ 
EFI_STATUS BiosUpdate( UINTN RomFileBufAddr, UINT32 RomFileSize, UINTN RomSection, UINTN Selection, CallBackFn_T CallBackFunc, UINTN Frequency, UINT32 UpdateFlag )
{
    EFI_STATUS Status;
    AFRI_FLASH_BLOCK_DESC   DxeRegionList[DXE_BLOCK_NUMBER];
    AFRI_FLASH_BLOCK_DESC   PeiRegionList[PEI_BLOCK_NUMBER];
    AFRI_FLASH_BLOCK_DESC   NvramRegionList[NVRAM_BLOCK_NUMBER];
    AFRI_FLASH_BLOCK_DESC   NcbRegionList[NCB_TYPE_NUMBER][NCB_BLOCK_NUMBER];
    UINT32                  NcbRegionSize[NCB_TYPE_NUMBER];
    UINT8                   NcbRegionCount = 0;
    UINT32                  theNcbToUpdate;
    BOOLEAN                 isTheNcbToUpdateInList = FALSE;
    BOOLEAN                 forceUpdate = FALSE;
    UINT32                  AreaSize;
    UINT8                   i;
    UINT8                   BlockType;
    AFRI_ROM_INFO           romInfo;
    
    //check if the ROM sections are supported
    if (RomSection & FLASH_OA3_BLOCK) 
        return ERROR_OA3_UNSUPPORT;
    if ((RomSection & FLASH_EC_BLOCK) || (RomSection & FLASH_NEWER_EC_BLOCK))
        return ERROR_EC_UNSUPPORT;
    if ((RomSection & FLASH_ROM_HOLE) || (RomSection & FLASH_ALL_ROM_HOLE))
        return ERROR_RH_UNSUPPORT;
    if (RomSection & FLASH_FULL_ME)
        return ERROR_ME_UNSUPPORT;
    
    //check if the Selection is supported
    if (Selection)
        return ERROR_PLDM_UNSUPPORT;
    
    //check if the UpdateFlag is supported
    if (UpdateFlag & (PRESERVE_SMBIOS | PRESERVE_SETUP))
        return ERROR_SETUP_UNSUPPORT;
    
    GetBiosInfo();
    DumpSystemBios(CallBackFunc,Frequency);
    Status = AmiRomImageIntegrityCheck(RomFileBufAddr, RomFileSize);

    if (ERROR_ROMLAYOUT_CHANGE == Status)
    {
        if (UpdateFlag & ROMLAYOUT_CHANGE_ENTIRE)
        {
            // Set new RomInfo to BIOS
            romInfo.Blocks[0].OffsetDevice  = 0;
            romInfo.Blocks[0].OffsetFile    = 0;
            romInfo.Blocks[0].Size          = RomFileSize;
            romInfo.Blocks[0].Type          = AMI_FRI_FLASH_BLOCK_TYPE_UNKNOWN;
            romInfo.TotalBlocks             = 1;
            Status = SetBiosInfo(&romInfo);
            if (EFI_SUCCESS != Status) return ERROR_GET_BIOS_INFO;
                
            Accumulator = 0;
            TotalAreaSize = RomFileSize;
            Status = FLASH_EraseBlock(
                        0,
                        RomFileSize,
                        FLASH_ENTIRE_IMAGE,
                        Frequency,
                        CallBackFunc);
            if (EFI_SUCCESS != Status) return Status;

            Accumulator = 0;
            Status = FLASH_WriteBlock(
                        0,
                        RomFileSize,
                        RomFileBufAddr,
                        FLASH_ENTIRE_IMAGE,
                        Frequency,
                        CallBackFunc);
            if (EFI_SUCCESS != Status) return Status;

            Accumulator = 0;
            Status = FLASH_VerifyBlock(
                        0,
                        RomFileSize,
                        RomFileBufAddr,
                        FLASH_ENTIRE_IMAGE,
                        Frequency,
                        CallBackFunc);
            
            return Status;
        }
        else if (UpdateFlag & ROMLAYOUT_CHANGE_FORCE)
            forceUpdate = TRUE;
        else
            return ERROR_ROMLAYOUT_CHANGE;   
    }
    
    
    
    if (RomSection & FLASH_MAIN_BLOCK)
    {
        gBS->AllocatePool(EfiBootServicesData, sizeof(AFRI_FLASH_BLOCK_DESC) * DXE_BLOCK_NUMBER, (VOID**)DxeRegionList); 
        MemSet(DxeRegionList,sizeof(AFRI_FLASH_BLOCK_DESC) * DXE_BLOCK_NUMBER,0);
        AreaSize = 0;
        if (forceUpdate)
            Status = QueryRomAreasByTypeForce(DxeRegionList, AMI_FRI_FLASH_BLOCK_TYPE_DXE, &AreaSize, (UINT8*)RomFileBufAddr);
        else
            Status = QueryRomAreasByType(DxeRegionList, AMI_FRI_FLASH_BLOCK_TYPE_DXE, &AreaSize, (UINT8*)RomFileBufAddr);
           
        if (EFI_SUCCESS != Status) return Status;
        
        Accumulator = 0;
        TotalAreaSize = AreaSize;
        for (i = 0; i < DXE_BLOCK_NUMBER; i++)
        {
            if (DxeRegionList[i].Size)
            {
                Status = FLASH_EraseBlock(
                            DxeRegionList[i].OffsetDevice,
                            DxeRegionList[i].Size,
                            FLASH_MAIN_BLOCK,
                            Frequency,
                            CallBackFunc);
                if (EFI_SUCCESS != Status) return Status;
            }
            Accumulator += DxeRegionList[i].Size;
        }
    
        Accumulator = 0;
        for (i = 0; i < DXE_BLOCK_NUMBER; i++)
        {
            if (DxeRegionList[i].Size)
            {
                Status = FLASH_WriteBlock(
                            DxeRegionList[i].OffsetDevice,
                            DxeRegionList[i].Size,
                            RomFileBufAddr + DxeRegionList[i].OffsetFile,
                            FLASH_MAIN_BLOCK,
                            Frequency,
                            CallBackFunc);
                if (EFI_SUCCESS != Status) return Status;
            }
            Accumulator += DxeRegionList[i].Size;
        }
    
        Accumulator = 0;
        for (i = 0; i < DXE_BLOCK_NUMBER; i++)
        {
            if (DxeRegionList[i].Size)
            {
                Status = FLASH_VerifyBlock(
                            DxeRegionList[i].OffsetDevice,
                            DxeRegionList[i].Size,
                            RomFileBufAddr + DxeRegionList[i].OffsetFile,
                            FLASH_MAIN_BLOCK,
                            Frequency,
                            CallBackFunc);
                if (EFI_SUCCESS != Status) return Status;
            }
            Accumulator += DxeRegionList[i].Size;
        }
    }
    
    if (RomSection & FLASH_BOOT_BLOCK)
    {
        gBS->AllocatePool(EfiBootServicesData, sizeof(AFRI_FLASH_BLOCK_DESC) * PEI_BLOCK_NUMBER, (VOID**)PeiRegionList); 
        MemSet(PeiRegionList,sizeof(AFRI_FLASH_BLOCK_DESC) * PEI_BLOCK_NUMBER,0);
        AreaSize = 0;
        if (forceUpdate)
            Status = QueryRomAreasByTypeForce(PeiRegionList, AMI_FRI_FLASH_BLOCK_TYPE_PEI, &AreaSize, (UINT8*)RomFileBufAddr);
        else
            Status = QueryRomAreasByType(PeiRegionList, AMI_FRI_FLASH_BLOCK_TYPE_PEI, &AreaSize, (UINT8*)RomFileBufAddr);
            
        if (EFI_SUCCESS != Status) return Status;
        
        Accumulator = 0;
        TotalAreaSize = AreaSize;
        for (i = 0; i < PEI_BLOCK_NUMBER; i++)
        {
            if (PeiRegionList[i].Size)
            {
                Status = FLASH_EraseBlock(
                            PeiRegionList[i].OffsetDevice,
                            PeiRegionList[i].Size,
                            FLASH_BOOT_BLOCK,
                            Frequency,
                            CallBackFunc);
                if (EFI_SUCCESS != Status) return Status;
            }
            Accumulator += PeiRegionList[i].Size;
        }
    
        Accumulator = 0;
        for (i = 0; i < PEI_BLOCK_NUMBER; i++)
        {
            if (PeiRegionList[i].Size)
            {
                Status = FLASH_WriteBlock(
                            PeiRegionList[i].OffsetDevice,
                            PeiRegionList[i].Size,
                            RomFileBufAddr + PeiRegionList[i].OffsetFile,
                            FLASH_BOOT_BLOCK,
                            Frequency,
                            CallBackFunc);
                if (EFI_SUCCESS != Status) return Status;
            }
            Accumulator += PeiRegionList[i].Size;
        }
    
        Accumulator = 0;
        for (i = 0; i < PEI_BLOCK_NUMBER; i++)
        {
            if (PeiRegionList[i].Size)
            {
                Status = FLASH_VerifyBlock(
                            PeiRegionList[i].OffsetDevice,
                            PeiRegionList[i].Size,
                            (UINT8*)RomFileBufAddr + PeiRegionList[i].OffsetFile,
                            FLASH_BOOT_BLOCK,
                            Frequency,
                            CallBackFunc);
                if (EFI_SUCCESS != Status) return Status;
            }
            Accumulator += PeiRegionList[i].Size;
        }
    }

    if (RomSection & FLASH_NVRAM)
    {
        gBS->AllocatePool(EfiBootServicesData, sizeof(AFRI_FLASH_BLOCK_DESC) * NVRAM_BLOCK_NUMBER, (VOID**)NvramRegionList); 
        MemSet(NvramRegionList,sizeof(AFRI_FLASH_BLOCK_DESC) * NVRAM_BLOCK_NUMBER,0);
        AreaSize = 0;
        if (forceUpdate)
            Status = QueryRomAreasByTypeForce(NvramRegionList, AMI_FRI_FLASH_BLOCK_TYPE_NVRAM, &AreaSize, (UINT8*)RomFileBufAddr);
        else
            Status = QueryRomAreasByType(NvramRegionList, AMI_FRI_FLASH_BLOCK_TYPE_NVRAM, &AreaSize, (UINT8*)RomFileBufAddr);
            
        if (EFI_SUCCESS != Status) return Status;
        
        Accumulator = 0;
        TotalAreaSize = AreaSize;
        for (i = 0; i < NVRAM_BLOCK_NUMBER; i++)
        {
            if (NvramRegionList[i].Size)
            {
                Status = FLASH_EraseBlock(
                            NvramRegionList[i].OffsetDevice,
                            NvramRegionList[i].Size,
                            FLASH_NVRAM,
                            Frequency,
                            CallBackFunc);
                if (EFI_SUCCESS != Status) return Status;
            }
            Accumulator += NvramRegionList[i].Size;
        }
    
        Accumulator = 0;
        for (i = 0; i < NVRAM_BLOCK_NUMBER; i++)
        {
            if (NvramRegionList[i].Size)
            {
                Status = FLASH_WriteBlock(
                            NvramRegionList[i].OffsetDevice,
                            NvramRegionList[i].Size,
                            (UINT8*)RomFileBufAddr + NvramRegionList[i].OffsetFile,
                            FLASH_NVRAM,
                            Frequency,
                            CallBackFunc);
                if (EFI_SUCCESS != Status) return Status;
            }
            Accumulator += NvramRegionList[i].Size;
        }
    
        Accumulator = 0;
        for (i = 0; i < NVRAM_BLOCK_NUMBER; i++)
        {
            if (NvramRegionList[i].Size)
            {
                Status = FLASH_VerifyBlock(
                            NvramRegionList[i].OffsetDevice,
                            NvramRegionList[i].Size,
                            (UINT8*)RomFileBufAddr + NvramRegionList[i].OffsetFile,
                            FLASH_NVRAM,
                            Frequency,
                            CallBackFunc);
                if (EFI_SUCCESS != Status) return Status;
            }
            Accumulator += NvramRegionList[i].Size;
        }
    }

    if((RomSection & FLASH_NON_CRITICAL_BLOCK) || (RomSection & 0x00FFFF00) )// /K or K0~K15
    {
        Status = gBS->AllocatePool(EfiBootServicesData, sizeof(AFRI_FLASH_BLOCK_DESC) * NCB_TYPE_NUMBER * NCB_BLOCK_NUMBER, (VOID**)NcbRegionList); 
        MemSet(NcbRegionList,sizeof(AFRI_FLASH_BLOCK_DESC) * NCB_TYPE_NUMBER * NCB_BLOCK_NUMBER,0);
        MemSet(NcbRegionSize, sizeof(NcbRegionSize) * sizeof(UINT32), 0);
        NcbRegionCount = 0;

        for (BlockType = AMI_FRI_FLASH_BLOCK_TYPE_NCB; BlockType < 0xff; BlockType++)
        {
            if (forceUpdate)
                Status = QueryRomAreasByTypeForce(NcbRegionList[NcbRegionCount], 
                        BlockType, &NcbRegionSize[NcbRegionCount], (UINT8*)RomFileBufAddr);
            else
                Status = QueryRomAreasByType(NcbRegionList[NcbRegionCount], 
                        BlockType, &NcbRegionSize[NcbRegionCount], (UINT8*)RomFileBufAddr);
            
            if (EFI_SUCCESS == Status)
                NcbRegionCount += 1;
        }
        
        for (theNcbToUpdate = 0; theNcbToUpdate < NcbRegionCount; theNcbToUpdate++)
        {
            isTheNcbToUpdateInList = FALSE;
            if ((RomSection & FLASH_NON_CRITICAL_BLOCK) || (RomSection & (1<<(theNcbToUpdate+8))) ) //k0 ~ k15
                isTheNcbToUpdateInList = TRUE;

            /*
            if (isTheNcbToUpdateInList)
                for (i = 0; i < NCB_BLOCK_NUMBER; i++)
                Print(L"%x %x %x %x\n",
                            NcbRegionList[theNcbToUpdate][i].OffsetDevice,NcbRegionList[theNcbToUpdate][i].OffsetFile,
                            NcbRegionList[theNcbToUpdate][i].Size,NcbRegionList[theNcbToUpdate][i].Type);
            */
            if (isTheNcbToUpdateInList)
            {
                Accumulator = 0;
                TotalAreaSize = NcbRegionSize[theNcbToUpdate];

                for (i = 0; i < NCB_BLOCK_NUMBER; i++)
                {
                    if (NcbRegionList[theNcbToUpdate][i].Size)
                    {
                        Status = FLASH_EraseBlock(
                                    NcbRegionList[theNcbToUpdate][i].OffsetDevice,
                                    NcbRegionList[theNcbToUpdate][i].Size,
                                    FLASH_NON_CRITICAL_BLOCK,
                                    Frequency,
                                    CallBackFunc);
                        if (EFI_SUCCESS != Status) return Status;
                    }
                    Accumulator += NcbRegionList[theNcbToUpdate][i].Size;
                }
                
                Accumulator = 0;
                for (i = 0; i < NCB_BLOCK_NUMBER; i++)
                {
                    if (NcbRegionList[theNcbToUpdate][i].Size)
                    {
                        Status = FLASH_WriteBlock(
                                    NcbRegionList[theNcbToUpdate][i].OffsetDevice,
                                    NcbRegionList[theNcbToUpdate][i].Size,
                                    (UINT8*)RomFileBufAddr + NcbRegionList[theNcbToUpdate][i].OffsetFile,
                                    FLASH_NON_CRITICAL_BLOCK,
                                    Frequency,
                                    CallBackFunc);
                        if (EFI_SUCCESS != Status) return Status;
                    }
                    Accumulator += NcbRegionList[theNcbToUpdate][i].Size;
                }
                    
                Accumulator = 0;
                for (i = 0; i < NCB_BLOCK_NUMBER; i++)
                {
                    if (NcbRegionList[theNcbToUpdate][i].Size)
                    {
                        Status = FLASH_VerifyBlock(
                                    NcbRegionList[theNcbToUpdate][i].OffsetDevice,
                                    NcbRegionList[theNcbToUpdate][i].Size,
                                    (UINT8*)RomFileBufAddr + NcbRegionList[theNcbToUpdate][i].OffsetFile,
                                    FLASH_NON_CRITICAL_BLOCK,
                                    Frequency,
                                    CallBackFunc);
                        if (EFI_SUCCESS != Status) return Status;
                    }
                    Accumulator += NcbRegionList[theNcbToUpdate][i].Size;
                }
            }
            
        }
        
    }
  
    return EFI_SUCCESS;
}
#else


BOOLEAN AFU_GetBGTStatus()
{
    EFI_STATUS Status = EFI_SUCCESS;
    
#if defined (BiosGuard_SUPPORT) && (BiosGuard_SUPPORT == 1)
    
    EFI_GUID            gAmiBiosGuardNvsAreaProtocolGuid = AMI_BIOS_GUARD_NVS_AREA_PROTOCOL_GUID;
    AMI_BIOS_GUARD_NVS_AREA_PROTOCOL   *AmiBiosGuardNvsProtocol;
    
    Status = pBS->LocateProtocol (&gAmiBiosGuardNvsAreaProtocolGuid, NULL, &AmiBiosGuardNvsProtocol);
    if( EFI_ERROR(Status) ) 
    {
        gBiosGuardEnable = FALSE;
        return FALSE;
    }
    /*
    Print(L"mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardMemAddress = %X\n", AmiBiosGuardNvsProtocol->Area->AmiBiosGuardMemAddress);
    Print(L"mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardMemSize = %X\n", AmiBiosGuardNvsProtocol->Area->AmiBiosGuardMemSize);
    Print(L"mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardIoTrapAddress = %X\n", AmiBiosGuardNvsProtocol->Area->AmiBiosGuardIoTrapAddress);
    Print(L"mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardIoTrapLength = %X\n", AmiBiosGuardNvsProtocol->Area->AmiBiosGuardIoTrapLength);
    Print(L"mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardRecoveryAddress = %X\n", AmiBiosGuardNvsProtocol->Area->AmiBiosGuardRecoveryAddress);
    Print(L"mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardRecoverySize = %X\n", AmiBiosGuardNvsProtocol->Area->AmiBiosGuardRecoverySize);    
    Print(L"mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardFlashWearOutProtection = %X\n", AmiBiosGuardNvsProtocol->Area->AmiBiosGuardFlashWearOutProtection);    
    Print(L"mAmiBiosGuardNvsAreaProtocol.Area->AmiBiosGuardBgtSupportVersion = %X\n", AmiBiosGuardNvsProtocol->Area->AmiBiosGuardBgtSupportVersion); 
    */
    if( AmiBiosGuardNvsProtocol->Area->AmiBiosGuardMemAddress==0 || 
        AmiBiosGuardNvsProtocol->Area->AmiBiosGuardMemSize==0 || 
        AmiBiosGuardNvsProtocol->Area->AmiBiosGuardIoTrapAddress==0 || 
        AmiBiosGuardNvsProtocol->Area->AmiBiosGuardMemAddress==0xFFFFFFFF ||
        AmiBiosGuardNvsProtocol->Area->AmiBiosGuardMemSize==0xFFFFFFFF || 
        AmiBiosGuardNvsProtocol->Area->AmiBiosGuardIoTrapAddress==0xFFFFFFFF ||
        AmiBiosGuardNvsProtocol->Area->AmiBiosGuardMemAddress==0xFFFF0000 )    // OEM_TAG Add for EIP 254116 +++ 2016/01/28
    {
        gBiosGuardEnable = FALSE;
    }
    else
        gBiosGuardEnable = TRUE;
    
    return gBiosGuardEnable;
   
#endif
   
   gBiosGuardEnable = FALSE;
   return FALSE;
}

/**
 	AFUProtocol.BiosUpdate()

	This function programs BIOS region or ME region.
	
	@param RomFileBufAddr -  The  address of RomFile buffer
	@param RomFileSize - The size of RomFile buffer
	@param RomSection - The BIOS region which section would be update.
	@param Selection - The selection for RomHole and NCB 
	@param CallBackFunc - The CallBack function
	@param Frequency - The executed frequency of call back function.
	@param UpdateFlag - The ability to retain data.
	
	@retval EFI_STATUS, based on the result.
*/ 
EFI_STATUS BiosUpdate( UINTN RomFileBufAddr, UINT32 RomFileSize, UINTN RomSection, UINTN Selection, CallBackFn_T CallBackFunc, UINTN Frequency, UINT32 UpdateFlag )
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       *pFileRomDataBuffer = NULL;
    UINT8       *pSysRomDataBuffer = NULL;
    UINT8       *pFlashBuffer = NULL;
    UINT8       *MEBuf = NULL;
    UINT32      BiosSize = 0 ,BiosBase = 0;
    UINT32      FlashCapacity = 0,MEBase = 0 ,MESize = 0;
    UINTN       i = 0;
    int         FunctionRes = 0;
    // EIP 377144 +>>>
    DWORD BiosStartAddress = 0;
    DWORD BiosBlockSize    = 0;
    // EIP 377144 <<<+
    
    //
    BOOLEAN bCKSysRomLayout = FALSE;
    BOOLEAN bCKRomFileLayout = FALSE;
    EFI_FFS_FILE_HEADER* RomFileRLTFFSHeader;
    EFI_FFS_FILE_HEADER* SysRomRLTFFSHeader;
    UINT32  RomFileFFS_Size = 0;
    UINT32  SysRomFFS_Size = 0;
    UINT32  RomFileAreaData_Size = 0;
    UINT32  SysRomData_Size = 0;
    PBYTE pRomFileAreaData;
    PBYTE pSysRomAreaData ;
    BOOLEAN bRomLayoutChange = FALSE;
    
    // Acau
    INT32   AcauIndex = -1;
    VOID *  AcauRomFileBufAddr = 0;
    UINTN   AcauRomSize = 0;
    
    // Dump Rom ID
    /*
    ROMIDREC SysRomID;
    INT32 j = 0;
    */
    
#if EC_FIRMWARE_UPDATE_INTERFACE_SUPPORT && SMI_FLASH_INTERFACE_VERSION > 10
    UINT8 *EcBlockBuff = NULL;
    UINT32 RomEcVersion = 0 , FileEcVersion = 0;
#endif
    
    if ( AFU_GetBGTStatus() == TRUE )
        return ERROR_BGT_ENABLE;
    
    GlobalParametersInit();
    
    AllocateMemory();
    
    GetBiosInfo();  //SMI 0x25 to get on board bios size and block info 


    if (ME_Size)//meul
        RomFileSize = RomFileSize - ME_Size;
    
    if(ACAU_IsSupport())
    {
        RomFileSize = ACAU_GetSelectedBufSize();
        RomFileBufAddr = ACAU_GetSelectedBufAddr();
    }
   
    Status = FileSizeCheck( RomFileSize , &FlashCapacity ); 
    if(Status != EFI_SUCCESS)
        goto Exit;
    
    // EIP 377144 +>>>
    if(!gMEEnabled)
    {
        Status = MERF_Check();
        if(Status == EFI_SUCCESS)
            gMEEnabled = TRUE;
    }

    Status = CheckRomSection(RomSection,gMEEnabled,RomFileSize,gRomSize);
    if (EFI_ERROR(Status))
        goto Exit;
        
    if(RomFileSize != gRomSize)
    {
        if(gMEEnabled)
        {
            MER_GetBlkInfo(BIOS_BLK, &BiosStartAddress, &BiosBlockSize);
            ///debug+
            //Print(L"***SmiBiosUpdate()\n");
            //Print(L"   BiosStartAddress = 0x%08X\n", BiosStartAddress);
            //Print(L"   BiosBlockSize    = 0x%08X\n", BiosBlockSize);
        }
    }
    
    if(!BiosStartAddress)
    {
        if(FlashCapacity == RomFileSize)
            BiosStartAddress = FlashCapacity - gRomSize ;
    }
    
    BiosBase = BiosStartAddress;
    BiosSize = gRomSize ;
    
    
    
    ///debug+
    //Print(L"***SmiBiosUpdate()\n");
    //Print(L"   BiosBase = 0x%X, BiosSize = 0x%X\n", BiosBase, BiosSize);
    // EIP 377144 <<<+
    
    //Enable flash
    FunctionRes = EnableFlashIfc();
    if(FunctionRes != 0)
    {
        DisableFlashIfc();
        Status = EFI_DEVICE_ERROR;
        goto Exit;
    }
    
    //Start update BIOS 
    pFileRomDataBuffer = Malloc(BiosSize);  
    if(pFileRomDataBuffer == NULL) 
    {
        Status = ERROR_BUFFER_ALLOC;
        goto Exit;
    }
    
    pSysRomDataBuffer = Malloc(BiosSize);
    if(pSysRomDataBuffer == NULL) 
    {
        Status = ERROR_BUFFER_ALLOC;
        goto Exit;
    }
    
    pFlashBuffer = Malloc(BiosSize);
    if(pFlashBuffer == NULL) 
    {
        Status = ERROR_BUFFER_ALLOC;
        goto Exit;
    }
        
    MemCpy(pFileRomDataBuffer, (UINT8 *)(RomFileBufAddr + BiosBase), BiosSize);
    
    
    /*//EIP 382530
    for (i = 0; BIOSPreUpdate[i] != NULL; i++) 
        BIOSPreUpdate[i](UpdateFlag);
    */
    
    
    MemCpy(pFlashBuffer, (UINT8 *)(RomFileBufAddr + BiosBase), BiosSize);
    
    
    if(ACAU_IsSupport() && gAmdNonBootCmdFlag)
    {
        //Print(L"ACAU_SSB_BeginFlash\n");
        //if(ACAU_SSB_BeginFlash("NONBOOT16M")!=eEID_NO_ERROR)
        if(ACAU_SSB_BeginFlash(gAmdNonBootCmdString)!=eEID_NO_ERROR)
        {
            //Print(L"Err - ACAU_SSB_BeginFlash\n");
            gAmdNonBootCmdFlag = FALSE;
            Status = ERROR_ACAU_SWITCH;
            goto Exit;
        }
        
        if(ACAU_SSB_StartFlash()!=eEID_NO_ERROR)
        {
            //Print(L"Err - ACAU_SSB_StartFlash\n");
            gAmdNonBootCmdFlag = FALSE;
            Status = ERROR_ACAU_SWITCH;
            goto Exit;
        }
    }
    
    if (RomSection != FLASH_FULL_ME)
    {
        //read system rom
        Status = FLASH_ReadBlock(0, BiosSize, pSysRomDataBuffer, 0,(UINTN)Frequency, CallBackFunc);
       
        // Dump Rom ID
        /*
        if(ACAU_GetRomID(pSysRomDataBuffer, BiosSize, &SysRomID))
        {
            Print(L"SysRomID - ");
            for(j=0; j<FWGUID_LENGTH; j++)
                Print(L"%02x ", SysRomID.FwGuid[j]);
            Print(L"\n");
            
            Print(L"SysRomID - ");
            for(j=0; j<FWID_LENGTH; j++)
                Print(L"%02x ", SysRomID.FwId[j]);
            Print(L"\n");
        }
        */
        
        //Romlayout change check start=====================================================================================================
        // Get layout ffs data.
        
        bCKSysRomLayout = AFU_SysRom_CheckRomLayoutData(pSysRomDataBuffer, BiosSize);
        bCKRomFileLayout = AFU_RomFile_CheckRomLayoutData(pFlashBuffer, BiosSize);
        
        if (bCKSysRomLayout && bCKRomFileLayout)
        {
            RomFileRLTFFSHeader = AFU_RomFile_Get_RomLayout_pFFS_Hander();
            SysRomRLTFFSHeader = AFU_SysRom_Get_RomLayout_pFFS_Hander();
            
            pRomFileAreaData = AFU_RomFile_Get_RomLayout_pRomAreaData(&RomFileAreaData_Size);
            pSysRomAreaData = AFU_SysRom_Get_RomLayout_pRomAreaData(&SysRomData_Size);
            
            RomFileFFS_Size = (*(UINT32 *)RomFileRLTFFSHeader->Size) & 0xffffff;
            SysRomFFS_Size = (*(UINT32 *)SysRomRLTFFSHeader->Size) & 0xffffff;
            
            if (RomFileFFS_Size == SysRomFFS_Size)
            {
                if (0 == MemCmp((PBYTE)RomFileRLTFFSHeader, (PBYTE)SysRomRLTFFSHeader, SysRomFFS_Size))
                {
                    if(pRomFileAreaData && pSysRomAreaData)
                    {
                        if (0 != MemCmp((PBYTE)pRomFileAreaData, (PBYTE)pSysRomAreaData, RomFileAreaData_Size))
                            bRomLayoutChange = TRUE;
                    }
                }
                else
                {
                    if(pRomFileAreaData && pSysRomAreaData)
                    {
                        if (0 != MemCmp((PBYTE)pRomFileAreaData, (PBYTE)pSysRomAreaData, RomFileAreaData_Size))
                            bRomLayoutChange = TRUE;
                    }
                }
                
            }
            else
            {
                bRomLayoutChange = TRUE;
            }
                     
            if (bRomLayoutChange)
            {
                if (UpdateFlag & ROMLAYOUT_CHANGE_ENTIRE)
                {
                    FreeMemory();
                    Status = SecureFlashValidate(pFlashBuffer,BiosSize,(UINT32)RomSection);
                    if (EFI_ERROR(Status))
                        goto Exit;
                    AllocateMemory();
                    
                    //Erase All block
                    Status = FLASH_EraseBlock(0, BiosSize, (UINTN)FLASH_ENTIRE_IMAGE,(UINTN)Frequency, CallBackFunc);
                    if(EFI_SUCCESS != Status)
                    {
                        DisableFlashIfc();
                        Status = ERROR_ROMLAYOUT_CHANGE;
                    }
                    
                    //Write BootBlock
                    Status = FLASH_WriteBlock(0, BiosSize, pFlashBuffer, (UINTN)FLASH_ENTIRE_IMAGE,(UINTN)Frequency, CallBackFunc);
                    if(EFI_SUCCESS != Status)
                    {
                        DisableFlashIfc();
                        Status = ERROR_ROMLAYOUT_CHANGE;
                    }
                    
                    //Verify BootBlock
                    Status = FLASH_VerifyBlock(0, BiosSize, pFlashBuffer, (UINTN)FLASH_ENTIRE_IMAGE,(UINTN)Frequency, CallBackFunc);

                    if(EFI_SUCCESS != Status)
                    {
                        DisableFlashIfc();
                        Status = ERROR_ROMLAYOUT_CHANGE;
                    }
                }
                else if (UpdateFlag & ROMLAYOUT_CHANGE_FORCE)
                {
                }
                else
                    Status = ERROR_ROMLAYOUT_CHANGE;
                
                    
            }
            
            if(pRomFileAreaData)
                FreeMem(pRomFileAreaData);
            if(pSysRomAreaData)
                FreeMem(pSysRomAreaData);
        }
        
        if (bRomLayoutChange)
        {
            if (UpdateFlag & ROMLAYOUT_CHANGE_FORCE)
            {     
            }
            else
                goto Exit;
        }
            
            
        //Romlayout change check end=====================================================================================================
        AFU_SysRom_SearchNCB(pSysRomDataBuffer);
        AFU_RomFile_SearchNCB(pFileRomDataBuffer);

        Status = PrePareFlashBuf(pFlashBuffer, pSysRomDataBuffer, pFileRomDataBuffer, RomSection, UpdateFlag);
        if (EFI_ERROR(Status))
            goto Exit;

        FreeMemory();
        Status = SecureFlashValidate(pFlashBuffer,BiosSize,(UINT32)RomSection);

        if (EFI_ERROR(Status))
            goto Exit;
        AllocateMemory();

        
#if defined (BIOS_CONFIG_PRESERVE_BIN_SUPPORT) && (BIOS_CONFIG_PRESERVE_BIN_SUPPORT == 1)
        if (RomSection & FLASH_NVRAM )
        {
            if (!(Selection & CLRCFG))
                Status = CreatePldmTable(Selection, RUNTIME_FLASH_UPDATE);
            
            if (EFI_ERROR(Status))
                goto Exit;
        }
#endif
            
    }
    
    //Boot Block update
    if( ( (RomSection & FLASH_BOOT_BLOCK) || (gRHFF_FV_BootEnable) ) && (Status == EFI_SUCCESS))
    {    
        //Erase BootBlock
        Status = FLASH_EraseBlock(BbStartAddress, BootBlockSize, (UINTN)FLASH_BOOT_BLOCK,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_BOOTBLOCK;
        }
        
        //Write BootBlock
        Status = FLASH_WriteBlock(BbStartAddress, BootBlockSize, pFlashBuffer, (UINTN)FLASH_BOOT_BLOCK,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_BOOTBLOCK;
        }
        
        //Verify BootBlock
        Status = FLASH_VerifyBlock(BbStartAddress, BootBlockSize, pFlashBuffer, (UINTN)FLASH_BOOT_BLOCK,(UINTN)Frequency, CallBackFunc);

        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_BOOTBLOCK;
        }
    }

    //Main BIOS update
    if( ( (RomSection & FLASH_MAIN_BLOCK ) || (gRHFF_FV_MainEnable) ) && (Status == EFI_SUCCESS))
    {
        //Erase MainBlock
        Status = FLASH_EraseBlock(MbStartAddress, MainBlockSize, (UINTN)FLASH_MAIN_BLOCK,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_MAINBIOS;
        }
        
        //Write MainBlock
        Status = FLASH_WriteBlock(MbStartAddress, MainBlockSize, pFlashBuffer, (UINTN)FLASH_MAIN_BLOCK,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_MAINBIOS;  
        }
        
        //Verify BootBlock
        Status = FLASH_VerifyBlock(MbStartAddress, MainBlockSize, pFlashBuffer, (UINTN)FLASH_MAIN_BLOCK,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_MAINBIOS;
        }
    }
    
    
    //NVram update
    if((RomSection & FLASH_NVRAM ) && (Status == EFI_SUCCESS))
    {

        //Erase NVRAM
        Status = FLASH_EraseBlock(NvRamStartAddress, NvRamSize, (UINTN)FLASH_NVRAM,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_NVRAM; 
        }
        
        //Write NVRAM
        Status = FLASH_WriteBlock(NvRamStartAddress, NvRamSize, pFlashBuffer, (UINTN)FLASH_NVRAM,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_NVRAM; 
        }
        
        //Verify NVRAM
        Status = FLASH_VerifyBlock(NvRamStartAddress, NvRamSize, pFlashBuffer, (UINTN)FLASH_NVRAM,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_NVRAM; 
        }
    }
    
    if ((RomSection & FLASH_ROM_HOLE) || (RomSection & 0xFFFF000000))//Flash ROM hole
    {
        //Only display string
        //Erase ROM hole
        Status = FLASH_EraseBlock(0, 0, (UINTN)FLASH_ROM_HOLE,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_RH; 
        }
        
        //Write ROM hole
        Status = FLASH_WriteBlock(0, 0, pFlashBuffer, (UINTN)FLASH_ROM_HOLE,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_RH; 
        }
        
        //Verify ROM hole
        Status = FLASH_VerifyBlock(0, 0, pFlashBuffer, (UINTN)FLASH_ROM_HOLE,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_RH; 
        }
    }
    
    if((RomSection & FLASH_NEWER_EC_BLOCK) && (Status == EFI_SUCCESS))
    {   
#if EC_FIRMWARE_UPDATE_INTERFACE_SUPPORT && SMI_FLASH_INTERFACE_VERSION > 10    

            EcBlockBuff = Malloc(EcBlockSize + 1);
            Status = FLASH_ReadBlock(EcStartAddress, EcBlockSize, EcBlockBuff, (UINTN)FLASH_NEWER_EC_BLOCK,(UINTN)Frequency, NULL);
            
            if(Status == EFI_SUCCESS)
            {           
                RomEcVersion = *(UINT32*) (EcBlockBuff + EC_VERSION_OFFSET) ;
                FileEcVersion = *(UINT32*) ( RomFileBufAddr + EcBlockAdds + EC_VERSION_OFFSET) ;
                
                if ((RomEcVersion & EC_VERSION_MASK) < (FileEcVersion & EC_VERSION_MASK))  // newer version
                {
                    Status = FLASH_EraseBlock(EcStartAddress, EcBlockSize, (UINTN)FLASH_EC_BLOCK,(UINTN)Frequency, CallBackFunc);
                    if(EFI_SUCCESS != Status)
                    {
                        DisableFlashIfc();
                        Status = ERROR_FLASH_EC ;   
                    }
                    
                    Status = FLASH_WriteBlock(EcStartAddress, EcBlockSize, pFlashBuffer, (UINTN)FLASH_EC_BLOCK,(UINTN)Frequency, CallBackFunc);
                    if(EFI_SUCCESS != Status)
                    {
                        DisableFlashIfc();
                        Status = ERROR_FLASH_EC ;   
                    }
                    
                    Status = FLASH_VerifyBlock(EcStartAddress, EcBlockSize, pFlashBuffer, (UINTN)FLASH_EC_BLOCK,(UINTN)Frequency, CallBackFunc);
                    if(EFI_SUCCESS != Status)
                    {
                        DisableFlashIfc();
                        Status = ERROR_FLASH_EC ;   
                    }
                }
            }
            
            if(Status != EFI_SUCCESS)
                Status = ERROR_FLASH_EC ;
#else       
            Status =  ERROR_EC_UNSUPPORT;       
#endif
    }
    
    if((RomSection & FLASH_EC_BLOCK ) && (Status == EFI_SUCCESS))
    {
#if EC_FIRMWARE_UPDATE_INTERFACE_SUPPORT && SMI_FLASH_INTERFACE_VERSION > 10    
        Status = FLASH_EraseBlock(EcStartAddress, EcBlockSize, (UINTN)FLASH_EC_BLOCK,(UINTN)Frequency, CallBackFunc);
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_EC ;       
        }
        
        Status = FLASH_WriteBlock(EcStartAddress, EcBlockSize, pFlashBuffer, (UINTN)FLASH_EC_BLOCK,(UINTN)Frequency, CallBackFunc);   
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_EC ;   
        }
        
        Status = FLASH_VerifyBlock(EcStartAddress, EcBlockSize, pFlashBuffer, (UINTN)FLASH_EC_BLOCK,(UINTN)Frequency, CallBackFunc); 
        if(EFI_SUCCESS != Status)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_EC ;   
        }
#else       
        Status =  ERROR_EC_UNSUPPORT;       
#endif
    }
    
    if((RomSection & FLASH_NON_CRITICAL_BLOCK ) && (Status == EFI_SUCCESS))
    {
        Status = SmiNCBFlash(RomSection,pFlashBuffer,CallBackFunc,Frequency);
        if (Status != EFI_SUCCESS)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_NCB;
        }
    }
    
    if( ((RomSection & 0x00FFFF00)) && (Status == EFI_SUCCESS) )//K0~K15
    {
        Status = SmiNCBFlash(RomSection,pFlashBuffer,CallBackFunc,Frequency);
        if (Status != EFI_SUCCESS)
        {
            DisableFlashIfc();
            Status = ERROR_FLASH_NCB;
        }
    }
    
    if((RomSection & FLASH_FULL_ME ) && (Status == EFI_SUCCESS))
    {   
#if defined (AFU_MEUD_SUPPORT) && (AFU_MEUD_SUPPORT == 1)       
//TRACE((-1,"MERF_Check 3-1. %d\n", FlashCapacity));
        gpMEBuff = (UINT8 *)NULL;
///
        //Status = MERF_Check();
        //if(Status==EFI_SUCCESS)
        if(gMEEnabled)
        {
            /*if(RomFileSize>FLASH_SIZE)
                gMESize = RomFileSize - FLASH_SIZE;
            else*/
            
            gMESize = RomFileSize;
            gMERealFlashSize = RomFileSize - gRomSize;
            gpMEBuff = Malloc(gMESize);
                
            if(gpMEBuff)
            {
                MemCpy(gpMEBuff, (UINT8 *)RomFileBufAddr, gMESize); 
                Status = MERF_Flash(Frequency, CallBackFunc);
                
                if(Status==EFI_SUCCESS)
                {
                    if(NULL != CallBackFunc)
                        CallBackFunc((UINT64)0xffffffff,(UINT64)0,(UINT64)0,FLASH_FULL_ME | WRITE_BLOCK);
                }

                
                pBS->FreePool(gpMEBuff);
                gpMEBuff = (UINT8 *)NULL;
            }

        }
        else
            Status = ERROR_ME_UNSUPPORT ;
#else
        Status = ERROR_ME_UNSUPPORT ;
#endif
    }// update ME end

    /*//EIP 382530
    for (i = 0; BIOSEndUpdate[i] != NULL; i++) 
        BIOSEndUpdate[i](UpdateFlag);
     */
    if (gReStoreSMBIOS)
    {
        Status = OFBD_SWSMI_SETUP(OFBD_TC_DMI_RESTORE);
        if (EFI_ERROR(Status))
            goto Exit;
    }
    
    if (gReStoreSETUP)
    {
        Status = OFBD_SWSMI_SETUP(OFBD_TC_SETUP_RESTORE);
        if (EFI_ERROR(Status))
            goto Exit;
    }
    
    if(pFileRomDataBuffer)
        pBS->FreePool(pFileRomDataBuffer);
    
    if(pSysRomDataBuffer)
        pBS->FreePool(pSysRomDataBuffer);
    
    if(pFlashBuffer)
        pBS->FreePool(pFlashBuffer);
    
Exit:

    if(ACAU_IsSupport() && gAmdNonBootCmdFlag)
    {
        gAmdNonBootCmdFlag = FALSE;
        gAmdNonBootCmdString = 0;
        
        if(ACAU_SSB_AfterFlash()==eEID_NO_ERROR)
        {
            if(ACAU_SSB_BeginEnd()!=eEID_NO_ERROR)
                Status = ERROR_ACAU_SWITCH;
        }
        else
            Status = ERROR_ACAU_SWITCH;
        
        // It is an open issue on platform. 
        // The ACAU version under 0x100 is unable to switch back to current boot BIOS region after flashing non-boot BIOS region 
        if(ACAU_GetVersion()<=0x100)
            Status = ERROR_ACAU_SWITCH;
            
    }
    //Disable flash
    //FunctionRes = DisableFlashIfc();
    //if(FunctionRes != 0)
    //    return EFI_DEVICE_ERROR;
    DisableFlashIfc();
    FreeMemory();

    gAmdNonBootCmdFlag = FALSE;
    gAmdNonBootCmdString = 0;
    
    return Status;
}

#endif

/**
    AFUProtocol.ReadBiosRom()

    This function reads BIOS.
    
    @param RomFileBufAddr -  The  address of RomFile buffer
    @param RomFileSize - The size of RomFile buffer
    @param CallBackFunc - The CallBack function
    @param Frequency - The executed frequency of call back function.
    
    @retval EFI_STATUS, based on the result.
*/ 
EFI_STATUS ReadBiosRom( VOID** RomFileBufAddr, UINTN* RomFileSize, CallBackFn_T CallBackFunc, UINTN Frequency )
{
#if FLASH_INTERFACE_TYPE == 7
    return EFI_SUCCESS;
#else
    EFI_STATUS  Status = EFI_SUCCESS;

    VOID       *pSysRomDataBuffer = NULL;
    UINT32      BiosSize = 0;
    int         FunctionRes = 0;
    
    AllocateMemory();
    
    GetBiosInfo();  //SMI 0x25 to get on board bios size and block info 


    //Enable flash
    FunctionRes = EnableFlashIfc();
    if(FunctionRes != 0)
    {
        DisableFlashIfc();
        Status = EFI_DEVICE_ERROR;
        goto Exit;
    }
    
    BiosSize = gRomSize;
    pSysRomDataBuffer = Malloc(gRomSize);  
    if(pSysRomDataBuffer == NULL) 
    {
        Status = ERROR_BUFFER_ALLOC;
        goto Exit;
    }
    
    
    Status = FLASH_ReadBlock(0, BiosSize, pSysRomDataBuffer, 0,(UINTN)Frequency, CallBackFunc);
    
    
    *RomFileSize = BiosSize;
    *RomFileBufAddr = pSysRomDataBuffer;
    //Print(L"*RomFileBufAddr:%x, *RomFileSize:%d\n",*RomFileBufAddr,*RomFileSize);
Exit:
    //Disable flash
    //FunctionRes = DisableFlashIfc();
    //if(FunctionRes != 0)
    //    return EFI_DEVICE_ERROR;
    DisableFlashIfc();
    FreeMemory();

    return Status;
#endif
}

/**
 	AFUProtocol.OA3Update()

	This function programs OEM Activation 3 Blocks.
	
	@param OAFileBufAddr -  The  address of RomFile buffer
	@param OAFileSize - The size of RomFile buffer
	@param CallBackFunc - The Call back function
	@param Frequency - The executed frequency of Call back function.
	
	@retval EFI_STATUS, based on the result.
*/


EFI_STATUS OA3Update( UINTN OAFileBufAddr, UINT32 OAFileSize, CallBackFn_T CallBackFunc, UINTN Frequency )
{
    
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       *pDataBuffer = NULL;
    UINT8       *MEBuf = NULL;
    UINT32      BiosSize = 0 ,BiosBase = 0;
    UINT32      FlashCapacity = 0,MEBase = 0 ,MESize = 0;
    UINTN       i = 0;
    int         FunctionRes = 0;

#if OEM_ACTIVATION_TABLE_LOCATION ==1
    
    AllocateMemory();
    
    GetBiosInfo();  //SMI 0x25 to get on board BIOS size and block info 
        
    //Start update BIOS 
    pDataBuffer = Malloc(OA3BlockSize); 
    if(pDataBuffer == NULL)
    {
        Status =  ERROR_BUFFER_ALLOC;
        goto Exit;
    }

    MemSet(pDataBuffer, OA3BlockSize, 0xFF);
    MemCpy(pDataBuffer, (UINT8 *)(OAFileBufAddr), OAFileSize);  

    //Enable flash
    FunctionRes = EnableFlashIfc();
    
    if(FunctionRes != 0)
    {
        DisableFlashIfc();
        Status = ERROR_FLASH_OA;
        goto Exit;
    }
    
    Status = FLASH_EraseBlock(OA3StartAddress, OA3BlockSize, (UINTN)FLASH_OA3_BLOCK,(UINTN)Frequency, CallBackFunc);
    if(EFI_SUCCESS != Status)
    {
        DisableFlashIfc();
        Status = ERROR_FLASH_OA;
        goto Exit;
    }
    
    Status = FLASH_WriteBlock(OA3StartAddress, OA3BlockSize, pDataBuffer, (UINTN)FLASH_OA3_BLOCK,(UINTN)Frequency, CallBackFunc);
    if(EFI_SUCCESS != Status)
    {
        DisableFlashIfc();
        Status = ERROR_FLASH_OA;
        goto Exit;
    }
    
    Status = FLASH_VerifyBlock(OA3StartAddress, OA3BlockSize, pDataBuffer, (UINTN)FLASH_OA3_BLOCK,(UINTN)Frequency, CallBackFunc);
    if(EFI_SUCCESS != Status)
    {
        DisableFlashIfc();
        Status = ERROR_FLASH_OA;
        goto Exit;
    }

    FunctionRes = DisableFlashIfc();
    
    if(FunctionRes != 0)
    {
        Status = ERROR_FLASH_OA;
        goto Exit;
    }
    
    pBS->FreePool(pDataBuffer);

Exit:
    FreeMemory();
    
    return Status;
#else
    return ERROR_OA3_UNSUPPORT;
#endif
}

/**
    AFUProtocol.OA3Delete()

    This function deletes OEM Activation 3 Blocks.
    
    @param CallBackFunc - The Call back function
    @param Frequency - The executed frequency of Call back function.
    
    @retval EFI_STATUS, based on the result.
*/
EFI_STATUS OA3Delete(CallBackFn_T CallBackFunc, UINTN Frequency )
{
    
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       *pDataBuffer = NULL;
    UINT8       *MEBuf = NULL;
    UINT32      BiosSize = 0 ,BiosBase = 0;
    UINT32      FlashCapacity = 0,MEBase = 0 ,MESize = 0;
    UINTN       i = 0;
    int         FunctionRes = 0;

#if OEM_ACTIVATION_TABLE_LOCATION ==1
    
    AllocateMemory();
    
    GetBiosInfo();  //SMI 0x25 to get on board BIOS size and block info 
        
    //Start update BIOS 
    pDataBuffer = Malloc(OA3BlockSize);   
    if(pDataBuffer == NULL)
    {
        Status =  ERROR_BUFFER_ALLOC;
        goto Exit;
    }

    MemSet(pDataBuffer, OA3BlockSize, 0xFF);
    //Enable flash
    FunctionRes = EnableFlashIfc();
    
    if(FunctionRes != 0)
    {
        DisableFlashIfc();
        Status = ERROR_FLASH_OA;
        goto Exit;
    }
    
    Status = FLASH_EraseBlock(OA3StartAddress, OA3BlockSize, (UINTN)FLASH_OA3_BLOCK,(UINTN)Frequency, CallBackFunc);
    if(EFI_SUCCESS != Status)
    {
        DisableFlashIfc();
        Status = ERROR_FLASH_OA;
        goto Exit;
    }
    
    Status = FLASH_WriteBlock(OA3StartAddress, OA3BlockSize, pDataBuffer, (UINTN)FLASH_OA3_BLOCK,(UINTN)Frequency, CallBackFunc);
    if(EFI_SUCCESS != Status)
    {
        DisableFlashIfc();
        Status = ERROR_FLASH_OA;
        goto Exit;
    }

    Status = FLASH_VerifyBlock(OA3StartAddress, OA3BlockSize, pDataBuffer, (UINTN)FLASH_OA3_BLOCK,(UINTN)Frequency, CallBackFunc);
    if(EFI_SUCCESS != Status)
    {
        DisableFlashIfc();
        Status = ERROR_FLASH_OA;
        goto Exit;
    }
    
    FunctionRes = DisableFlashIfc();
    
    if(FunctionRes != 0)
    {
        Status = ERROR_FLASH_OA;
        goto Exit;
    }
    
    pBS->FreePool(pDataBuffer);

Exit:
    FreeMemory();
    
    return Status;
#else
    return ERROR_OA3_UNSUPPORT;
#endif
}

#if FLASH_INTERFACE_TYPE != 7
/**
    OFBDHeaderGen()

    This function generates OFBD header.
    
    @param Command -  OFBD command

    @retval POFBD_STRUCT_V2
*/ 
static POFBD_STRUCT_V2 OFBDHeaderGen_SecureFlash(UINT8 Command, BOOLEAN CheckBiosGuard)
{
    PBYTE               pOFBD_Buffer = gpIntrBuf;
    POFBD_SECURE_FLASH  pOFBD_SecFlash;


    if (pOFBD_Buffer == NULL) return 0;

    MemSet(pOFBD_Buffer, FLASH_PAGE_SIZE * FLASH_PAGE_COUNT, 0);

    if((gBiosGuardEnable) && (CheckBiosGuard))
    {
        // Ofbd_Desc
        Ofbd_Desc_Header(pOFBD_Buffer, OFBD_FS_BGU);
        // Ofbd_Ext
        Ofbd_Ext_Header(pOFBD_Buffer, OFBD_EXT_TC_BGU, 1);
    }
    else
    {
        // Ofbd_Desc
        Ofbd_Desc_Header(pOFBD_Buffer, OFBD_FS_SECURE_FLASH);
        // Ofbd_Ext
        Ofbd_Ext_Header(pOFBD_Buffer, OFBD_EXT_TC_SECURE_FLASH, 1);
    }

    pOFBD_SecFlash = (POFBD_SECURE_FLASH)(pOFBD_Buffer + ((POFBD_STRUCT_V2)pOFBD_Buffer)->dwSize);

    // Ofbd_TypeCode
    if((gBiosGuardEnable) && (CheckBiosGuard))
        Ofbd_TC_End_Header(pOFBD_Buffer, OFBD_EXT_TC_BGU, 1);
    else    
        Ofbd_TC_End_Header(pOFBD_Buffer, OFBD_EXT_TC_SECURE_FLASH, 1);

    pOFBD_SecFlash->Command = Command;

    return (POFBD_STRUCT_V2)pOFBD_Buffer;
}
#endif

/**
 	AFUProtocol.GetFlashPolicy()

	This function Checks BIOS which policy is supported for secure flash.
	
	@param pFlashPolicy -  FLASH_POLICY_INFO_BLOCK structure

	@retval EFI_STATUS, based on the Secure SMI FLASH PROTOCOL.
*/ 
EFI_STATUS GetFlashPolicy(
		IN	FLASH_POLICY_INFO_BLOCK		*pFlashPolicy
)
{
#if FLASH_INTERFACE_TYPE == 7
    pFlashPolicy->FlUpdPolicy.BBUpdate = 0;
    pFlashPolicy->FlUpdPolicy.FlashUpdate = 0;
    return EFI_SUCCESS;
#else
	EFI_STATUS					Status = EFI_SUCCESS;

	UINT8 *OFBDBuffer = NULL;
	

	AllocateMemory();

	gOFBDBuffer = gpIntrBuf;

    OFBDBuffer = (UINT8*)OFBDHeaderGen_SecureFlash( OFBD_TC_SFU_GET_FLASH_UPDATE_POLICY, FALSE );

    gpFlashPolicyInfo = (FLASH_POLICY_INFO_BLOCK *)((UINTN )OFBDBuffer + ((POFBD_STRUCT_V2)OFBDBuffer)->dwSize );

    gpFlashPolicyInfo->ErrorCode = 1;

    SendSmi (OFBD_SW_SMI_VALUE);

    if (gpFlashPolicyInfo->ErrorCode == 1)
        Status = EFI_SECURITY_VIOLATION;

    MemCpy(pFlashPolicy, gpFlashPolicyInfo, sizeof(FLASH_POLICY_INFO_BLOCK));

    FreeMemory();

	return Status ;
#endif
}

#if FLASH_INTERFACE_TYPE == 7
BOOLEAN IsCapsuleSupported (
)
{
    EFI_STATUS     status;

    // Prepare AFRI Buffer and invoke wrapper
    AfriBuffer.Command      = AFRI_CAPSULE_OP_CHECK;
    status = WRAP_CapsuleApiWrapper((UINT8 *)&AfriBuffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);

    return (EFI_SUCCESS == status &&
            AFRI_CAPSULE_RETURN_SUCCESS == AfriBuffer.ControlBlock.CapsuleInfo.ReturnCode);
}

EFI_STATUS UploadCapsuleData (
    UINT32          Offset,
    UINT32          Length,
    UINT8           *Data
)
{
    EFI_STATUS      status;
    UINT32          index;

    for (index = 0; index < Length / AFRI_BUFFER_SIZE; index++) {
        // Prepare AFRI Buffer and invoke wrapper
        AfriBuffer.Command                              = AFRI_CAPSULE_OP_SEND;
        AfriBuffer.ControlBlock.CapsuleInfo.Offset      = Offset + index * AFRI_BUFFER_SIZE;
        AfriBuffer.ControlBlock.CapsuleInfo.Length      = AFRI_BUFFER_SIZE;
        AfriBuffer.ControlBlock.CapsuleInfo.ReturnCode  = AFRI_CAPSULE_RETURN_ERROR;
        MemCpy(
            (VOID *)(AfriBuffer.ControlBlock.CapsuleInfo.Data),
            (VOID *)(Data + index * AFRI_BUFFER_SIZE),
            AFRI_BUFFER_SIZE);
        status = WRAP_CapsuleApiWrapper((UINT8 *)&AfriBuffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);

        if (EFI_SUCCESS != status) return status;
    }

    // In case that Length cannot be totally divided by AFRI_BUFFER_SIZE...
    if (Length % AFRI_BUFFER_SIZE) {
        AfriBuffer.Command                              = AFRI_CAPSULE_OP_SEND;
        AfriBuffer.ControlBlock.CapsuleInfo.Offset      = Offset + index * AFRI_BUFFER_SIZE;
        AfriBuffer.ControlBlock.CapsuleInfo.Length      = Length % AFRI_BUFFER_SIZE;
        AfriBuffer.ControlBlock.CapsuleInfo.ReturnCode  = AFRI_CAPSULE_RETURN_ERROR;
        MemCpy(
            (VOID *)(AfriBuffer.ControlBlock.CapsuleInfo.Data),
            (VOID *)(Data + index * AFRI_BUFFER_SIZE),
            AFRI_BUFFER_SIZE);
        status = WRAP_CapsuleApiWrapper((UINT8 *)&AfriBuffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);

        if (EFI_SUCCESS != status) return status;
    }

    return status;
}

BOOLEAN CapsuleDoneSet (
)
{
    AfriBuffer.Command      = AFRI_CAPSULE_OP_SET;
    WRAP_CapsuleApiWrapper((UINT8 *)&AfriBuffer, sizeof(AFRI_FLASH_UTILITY_BUFFER), TRUE);

    if (AFRI_CAPSULE_RETURN_SUCCESS != AfriBuffer.ControlBlock.CapsuleInfo.ReturnCode)
        return FALSE;

    return TRUE;
}
#endif

#if FLASH_INTERFACE_TYPE != 7
/**
    LoadFirmwareImage_Ex()

    This function Loads ROM file into memory.
      
    @param RomData   -  The memory buffer stores ROM data block.
    @param BlockAddr -  The address of the block in ROM file.
    @param BlockSize -  The size of the buffer.

    @retval BOOL
*/ 
BOOL LoadFirmwareImage_Ex (
    IN  UINT8                   *RomData,
    IN  UINT32                  BlockAddr,
    IN  UINT32                  BlockSize
)
{

        UINT8 *OFBDBuffer = NULL;
        FUNC_BLOCK   *pFuncBlock = (FUNC_BLOCK*)NULL;
                
        // Prepare the OFBD header
        gOFBDBuffer = gpIntrBuf;
        OFBDBuffer = (UINT8*)OFBDHeaderGen_SecureFlash(OFBD_TC_SFU_LOAD_FIRMWARE_IMAGE, TRUE);
        if (NULL == OFBDBuffer) return FALSE;

        pFuncBlock = (FUNC_BLOCK *)((UINTN )OFBDBuffer + ((POFBD_STRUCT_V2)OFBDBuffer)->dwSize );
        pFuncBlock->BufAddr     = (UINT64)gpIntrBuf + ((POFBD_STRUCT_V2)OFBDBuffer)->dwSize + sizeof(FUNC_BLOCK);
        
        // Block offset in ROM file
        pFuncBlock->BlockAddr   = BlockAddr;
        // Block size
        pFuncBlock->BlockSize   = BlockSize;
        pFuncBlock->ErrorCode   = 1;

        MemCpy((UINT8 *)pFuncBlock + sizeof(FUNC_BLOCK), RomData, BlockSize);

        pFuncBlock->ErrorCode = 1;
                
        SendSmi (OFBD_SW_SMI_VALUE);
                
        if (pFuncBlock->ErrorCode == 1)
            return FALSE;
        
        return TRUE;
}
#endif

/**
 	AFUProtocol.LoadFirmwareImage()

	This function Loads ROM file into memory for secure flash.
	
	@param pFuncBlock -  FUNC_BLOCK structure

	@retval EFI_STATUS, based on the Secure SMI FLASH PROTOCOL.
*/ 
EFI_STATUS LoadFirmwareImage(
    IN  FUNC_BLOCK      *pFuncBlock
)
{
#if FLASH_INTERFACE_TYPE == 7
    EFI_STATUS      Status = EFI_SUCCESS;

    Status = UploadCapsuleData(0, pFuncBlock->BlockSize, pFuncBlock->BufAddr);

    if (EFI_SUCCESS != Status)
        return Status;

    if (!CapsuleDoneSet())
        return ERROR_OFBD_OEM_ERROR;
    
    return EFI_SUCCESS;
#else
    EFI_STATUS                  Status = EFI_SUCCESS;

    // EIP 377144 +>>>
    DWORD BiosStartAddress = 0;
    DWORD BiosBlockSize    = 0;
    // EIP 377144 <<<+

    BOOL    bMEState = FALSE;
    
    
    
    UINT32 i,FlashCapacity,BufferSize = FLASH_PAGE_SIZE * FLASH_PAGE_COUNT / 2;
    
    // Acau
    INT32   AcauIndex = -1;
    VOID *  AcauRomFileBufAddr = 0;
    UINTN   AcauRomSize = 0;
    
    if(AFU_GetBGTStatus())
        return LoadBiosGuardFirmwareImage(pFuncBlock);
    
    AllocateMemory();
    GetBiosInfo();  //SMI 0x25 to get on board bios size and block info 
    
    if(pFuncBlock->BlockSize>=(gRomSize*2))
    {
        AcauIndex = ACAU_GetCurrentRomDataIndex((UINT8*)(pFuncBlock->BufAddr), pFuncBlock->BlockSize);
     
        if(AcauIndex>=0)
        {
            if(gAmdNonBootCmdFlag)
            {
                if(AcauIndex==1)
                    ACAU_GetRomAddress(0, (VOID **)&AcauRomFileBufAddr, &AcauRomSize);
                else
                    ACAU_GetRomAddress(1, (VOID **)&AcauRomFileBufAddr, &AcauRomSize);
            }
            else
                ACAU_GetRomAddress(AcauIndex, (VOID **)&AcauRomFileBufAddr, &AcauRomSize);
            
            pFuncBlock->BufAddr = (UINT64)AcauRomFileBufAddr;
            pFuncBlock->BlockSize = (UINT32)AcauRomSize;
        }
        else
        {
            gAmdNonBootCmdFlag = FALSE;
            gAmdNonBootCmdString = 0;
            
            Status = EFI_UNSUPPORTED;
            goto Exit;
        }
    }
    
    //MEUL checking
    if (AFU_RomFile_CheckME_FV((PBYTE)pFuncBlock->BufAddr,pFuncBlock->BlockSize, &ME_Addr, &ME_Size))
    {
        pFuncBlock->BlockSize = pFuncBlock->BlockSize - ME_Size;
    }


    if( pFuncBlock->BlockSize  !=  gRomSize )
    {
        Status = FileSizeCheck( pFuncBlock->BlockSize , &FlashCapacity );
        if(Status != EFI_SUCCESS)
            goto Exit;
                
        // EIP 377144 +>>>
        Status = MERF_Check();
        if(Status == EFI_SUCCESS)
        {
            gMEEnabled = TRUE;
            MER_GetBlkInfo(BIOS_BLK, &BiosStartAddress, &BiosBlockSize);
            ///debug+
            //Print(L"***LoadFirmwareImage()\n");
            //Print(L"   BiosStartAddress = 0x%08X\n", BiosStartAddress);
            //Print(L"   BiosBlockSize    = 0x%08X\n", BiosBlockSize);
        }
        
        if(!BiosStartAddress)
        {
            if(FlashCapacity == pFuncBlock->BlockSize)
                BiosStartAddress = FlashCapacity - gRomSize ;
        }
        
        pFuncBlock->BlockSize = gRomSize ;
        //pFuncBlock->BufAddr = pFuncBlock->BufAddr + FlashCapacity - FLASH_SIZE ;
        pFuncBlock->BufAddr = pFuncBlock->BufAddr + BiosStartAddress;
        // EIP 377144 <<<+
    }


    for (i = 0; i < pFuncBlock->BlockSize / BufferSize; i++)
    {
        if (FALSE == LoadFirmwareImage_Ex(
                        (UINT8*)(pFuncBlock->BufAddr + BufferSize * i),       // ROM Data
                        pFuncBlock->BlockAddr + BufferSize * i,     // Offset in ROM file
                        BufferSize))                    // Size of each block
        {
            Status =  EFI_SECURITY_VIOLATION;
            goto Exit;
        }
    }
    
    if (pFuncBlock->BlockSize % BufferSize)
    {
        if (FALSE == LoadFirmwareImage_Ex(
                        (UINT8*)(pFuncBlock->BufAddr + BufferSize * i),       // ROM Data
                        pFuncBlock->BlockAddr + BufferSize * i,     // Offset in ROM file
                        pFuncBlock->BlockSize % BufferSize))           // Size of each block
        {
            Status =  EFI_SECURITY_VIOLATION;
            goto Exit;
        }
    }
    
    if (ME_Size)//meul
    {
        Status = MERF_Check();
                
        ME_CheckSysRomSupport();
        bMEState = ME_Full_FlashStart();
        
        if (FALSE == MEUL_BIOS_ME_Use_Capsule_Update(ME_Size))
        {
            Status = ERROR_FLASH_MEUL;
            goto Exit;
        }
        
        if (FALSE == MEUL_PushData((PBYTE)(pFuncBlock->BufAddr + ME_Addr), ME_Size, NULL))
        {
            Status = ERROR_FLASH_MEUL;
            goto Exit;
        }
    }

Exit:
    FreeMemory();
    
    return Status ;
#endif
}

#if AFU_PROTOCOL_ARCH  == 0
EFI_STATUS LoadBiosGuardFirmwareImage(
    IN  FUNC_BLOCK      *pFuncBlock
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT32      i = 0;
    UINT32      FlashCapacity = 0;
    UINT32      BufferSize = FLASH_PAGE_SIZE * FLASH_PAGE_COUNT / 2;
    
    // Check ROM image validated for BIOS Guard.
    if(CheckBiosGuardDigitalSignature((UINT8*)(pFuncBlock->BufAddr))==0)
        return ERROR_BGT_ENABLE;
    
    AllocateMemory();
    
    for (i = 0; i < pFuncBlock->BlockSize / BufferSize; i++)
    {
        if (FALSE == LoadFirmwareImage_Ex(
                        (UINT8*)(pFuncBlock->BufAddr + BufferSize * i),       // ROM Data
                        pFuncBlock->BlockAddr + BufferSize * i,     // Offset in ROM file
                        BufferSize))                    // Size of each block
        {
            Status =  EFI_SECURITY_VIOLATION;
            goto Exit;
        }
    }
    
    if (pFuncBlock->BlockSize % BufferSize)
    {
        if (FALSE == LoadFirmwareImage_Ex(
                        (UINT8*)(pFuncBlock->BufAddr + BufferSize * i),       // ROM Data
                        pFuncBlock->BlockAddr + BufferSize * i,     // Offset in ROM file
                        pFuncBlock->BlockSize % BufferSize))           // Size of each block
        {
            Status =  EFI_SECURITY_VIOLATION;
            goto Exit;
        }
    }
Exit:
    FreeMemory();
    
    return Status ;
}

UINT32 CheckBiosGuardDigitalSignature( UINT8 * RomData)
{
    UINT32 i = 0;
    UINT32 sz = 0;

    BGT_UNSIGNED_INFO HdrInfo;
    BYTE * pFileBuf = (BYTE *)NULL;
    
    UINT32 AmiPrivateKey = 0x2192;
    UINT32 HeadefChkSum = 0;
    

    MemSet(&HdrInfo, sizeof(BGT_UNSIGNED_INFO), 0);
    MemCpy(&HdrInfo, RomData, sizeof(BGT_UNSIGNED_INFO));
        
    sz = HdrInfo.Ami_Pfat_Total_Header_Size;
    if(sz>0)
    {
        if(MemCmp((const char *)HdrInfo.Ami_Pfat_Header_Signature, AMI_BGT_HEADER_SGNATURE, 7))
        {
            sz = 0;
            return 0;
        }
    }
    else
        return 0;
    
    pFileBuf = RomData+sizeof(BGT_UNSIGNED_INFO); 
    
    for(i=0; i<sz-sizeof(BGT_UNSIGNED_INFO); i++)
        HeadefChkSum += pFileBuf[i];
    HeadefChkSum += AmiPrivateKey;

    if(HdrInfo.Ami_Pfat_Digital_Signature != HeadefChkSum)
        return 0;
    
    return sz;
}


EFI_STATUS SetFlashMethod_Internal(
    IN  FUNC_FLASH_SESSION_BLOCK        *pFlashSessionBlock
)
{

    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8 *OFBDBuffer = NULL;

    UINT32 FlashCapacity;
    UINT32 BiosSize = 0,FlashBase = 0;   
    

    AllocateMemory();
    
    if( pFlashSessionBlock->FlUpdBlock.ImageSize  !=  gRomSize )
    {
        Status = FileSizeCheck( pFlashSessionBlock->FlUpdBlock.ImageSize , &FlashCapacity );

        if(Status != EFI_SUCCESS)
            goto Exit;          
    
        pFlashSessionBlock->FlUpdBlock.ImageSize = gRomSize ;
    }
    
    
    gOFBDBuffer = gpIntrBuf;
    
    OFBDBuffer =  (UINT8*)OFBDHeaderGen_SecureFlash( OFBD_TC_SFU_SET_FLASH_UPDATE_METHOD, TRUE );

    gpFlashSessionBlock = (FUNC_FLASH_SESSION_BLOCK *)((UINTN )OFBDBuffer + ((POFBD_STRUCT_V2)OFBDBuffer)->dwSize );
        
    MemCpy(gpFlashSessionBlock, pFlashSessionBlock, sizeof(FUNC_FLASH_SESSION_BLOCK));

    SendSmi (OFBD_SW_SMI_VALUE);

    if (gpFlashSessionBlock->ErrorCode == 1)
        Status = EFI_SECURITY_VIOLATION;

    MemCpy(pFlashSessionBlock, gpFlashSessionBlock, sizeof(FUNC_FLASH_SESSION_BLOCK));

Exit:

    FreeMemory();
    
    return Status ;
}
#endif

/**
	AFUProtocol.SetFlashMethod()

	This function informs BIOS which flash method will be taken.
	
	@param pFlashSessionBlock -  FUNC_FLASH_SESSION_BLOCK structure

	@retval EFI_STATUS, based on the Secure SMI FLASH PROTOCOL.
*/ 
EFI_STATUS SetFlashMethod(
    IN  FUNC_FLASH_SESSION_BLOCK        *pFlashSessionBlock
)
{
#if AFU_PROTOCOL_ARCH  == 1
    

    if (FlCapsule != pFlashSessionBlock->FlUpdBlock.FlashOpType) 
        return ERROR_NO_BIOS_SUPPORT;

    if (!IsCapsuleSupported()) return ERROR_NO_BIOS_SUPPORT;

    return EFI_SUCCESS;
    
#else
    EFI_STATUS                  Status = EFI_SUCCESS;
    UINT8 *OFBDBuffer = NULL;

    UINT32 FlashCapacity;
    UINT32 BiosSize = 0,FlashBase = 0;   

    UINT8   Selection = 0;
    
#if defined (BIOS_CONFIG_PRESERVE_BIN_SUPPORT) && (BIOS_CONFIG_PRESERVE_BIN_SUPPORT == 1)
    UINT8   FlashOpType = RECOVERY_FLASH_UPDATE;
#endif
    
    int         FunctionRes = 0;
    
    if(AFU_GetBGTStatus())
        return SetBiosGuardFlashMethod(pFlashSessionBlock);
    
    AllocateMemory();
    GetBiosInfo();  //SMI 0x25 to get on board bios size and block info 
         
    Selection = (UINT8)(pFlashSessionBlock->FlUpdBlock.ROMSection >> 24);//get the highest byte of ROMSection
    if (Selection)
        pFlashSessionBlock->FlUpdBlock.ROMSection = pFlashSessionBlock->FlUpdBlock.ROMSection & 0x00FFFFFF;
    
#if defined (BIOS_CONFIG_PRESERVE_BIN_SUPPORT) && (BIOS_CONFIG_PRESERVE_BIN_SUPPORT == 1)
    if (pFlashSessionBlock->FlUpdBlock.FlashOpType == FlRecovery)
        FlashOpType = RECOVERY_FLASH_UPDATE;
    else if (pFlashSessionBlock->FlUpdBlock.FlashOpType == FlCapsule)
        FlashOpType = CAPSULE_FLASH_UPDATE;
    
    if (pFlashSessionBlock->FlUpdBlock.FlashOpType != FlRuntime)
    {
        if (pFlashSessionBlock->FlUpdBlock.ROMSection & FLASH_NVRAM)
        {
            if (!(Selection & CLRCFG))
            {
                //Enable flash
                FunctionRes = EnableFlashIfc();
                if(FunctionRes != 0)
                {
                    DisableFlashIfc();
                    Status = EFI_DEVICE_ERROR;
                    goto Exit;
                }
                
                CreatePldmTable(Selection,FlashOpType);
                
                //Disable flash
                FunctionRes = DisableFlashIfc();
                if(FunctionRes != 0)
                {
                    Status = EFI_DEVICE_ERROR;
                    goto Exit;
                }
            }
        }
    }
#endif
    

    pFlashSessionBlock->FlUpdBlock.ImageSize = pFlashSessionBlock->FlUpdBlock.ImageSize - ME_Size;
    
    if(ACAU_IsSupport())
        pFlashSessionBlock->FlUpdBlock.ImageSize = ACAU_GetSelectedBufSize();

    if( pFlashSessionBlock->FlUpdBlock.ImageSize  !=  gRomSize )
    {
        Status = FileSizeCheck( pFlashSessionBlock->FlUpdBlock.ImageSize , &FlashCapacity );

        if(Status != EFI_SUCCESS)
            goto Exit;          
    
        pFlashSessionBlock->FlUpdBlock.ImageSize = gRomSize ;
    }
    
    
    gOFBDBuffer = gpIntrBuf;
    
    OFBDBuffer =  (UINT8*)OFBDHeaderGen_SecureFlash( OFBD_TC_SFU_SET_FLASH_UPDATE_METHOD, TRUE );

    gpFlashSessionBlock = (FUNC_FLASH_SESSION_BLOCK *)((UINTN )OFBDBuffer + ((POFBD_STRUCT_V2)OFBDBuffer)->dwSize );
        
    MemCpy(gpFlashSessionBlock, pFlashSessionBlock, sizeof(FUNC_FLASH_SESSION_BLOCK));

    SendSmi (OFBD_SW_SMI_VALUE);

    if (gpFlashSessionBlock->ErrorCode == 1)
        Status = EFI_SECURITY_VIOLATION;

    MemCpy(pFlashSessionBlock, gpFlashSessionBlock, sizeof(FUNC_FLASH_SESSION_BLOCK));

Exit:

    FreeMemory();
    
    return Status ;
#endif
}

#if AFU_PROTOCOL_ARCH  == 0
EFI_STATUS SetBiosGuardFlashMethod(
    IN  FUNC_FLASH_SESSION_BLOCK        *pFlashSessionBlock
)
{
    EFI_STATUS  Status = EFI_SUCCESS;
    UINT8       *OFBDBuffer = NULL;


    AllocateMemory();

    gOFBDBuffer = gpIntrBuf;
    
    OFBDBuffer =  (UINT8*)OFBDHeaderGen_SecureFlash( OFBD_TC_SFU_SET_FLASH_UPDATE_METHOD, TRUE );

    gpFlashSessionBlock = (FUNC_FLASH_SESSION_BLOCK *)((UINTN )OFBDBuffer + ((POFBD_STRUCT_V2)OFBDBuffer)->dwSize );
        
    MemCpy(gpFlashSessionBlock, pFlashSessionBlock, sizeof(FUNC_FLASH_SESSION_BLOCK));

    SendSmi (OFBD_SW_SMI_VALUE);

    if (gpFlashSessionBlock->ErrorCode == 1)
        Status = EFI_SECURITY_VIOLATION;

    MemCpy(pFlashSessionBlock, gpFlashSessionBlock, sizeof(FUNC_FLASH_SESSION_BLOCK));

//Exit:

    FreeMemory();
    
    return Status;
}
#endif

EFI_STATUS SetNonBootUpdateCmd (
    IN  char    *pCmdString
)
{
#if AFU_PROTOCOL_ARCH  == 0
    EFI_STATUS  Status = EFI_SUCCESS;
    
    if(pCmdString)
    {
        gAmdNonBootCmdFlag = TRUE;
        gAmdNonBootCmdString = pCmdString;
    }
    else
    {
        gAmdNonBootCmdFlag = FALSE;
        gAmdNonBootCmdString = 0;
    }
    
    return Status ;
#else
    return EFI_SUCCESS;
#endif
}


/**
 	AFUProtocolInit()

	This function initializes all variables
	
	@param VOID

	@retval VOID
*/ 
VOID AFUProtocolInit()
{
	UINT64 CurrentTicker;
	UINT64 TimerPeriod;
	EFI_CPU_ARCH_PROTOCOL *Cpu;
		
	//Get CPU Frequency
	pBS->LocateProtocol (
          &gEfiCpuArchProtocolGuid,
          NULL,
          &Cpu
          );

	Cpu->GetTimerValue (Cpu, 0, &(CurrentTicker), &TimerPeriod);

	Freq = Div64(1000000000000, (UINTN) TimerPeriod, NULL);
	
	return;
}
/**
 	AFUProtocolEntryPoint()

	Entry point of the AFUProtocol
	
	@param ImageHandle - Image handle
	@param SystemTable - Pointer to the system table

	@retval EFI_STATUS, based on the result.
*/ 
EFI_STATUS AFUProtocolEntryPoint(
	IN EFI_HANDLE ImageHandle,
	IN EFI_SYSTEM_TABLE *SystemTable
)
{
	EFI_STATUS Status;
	EFI_HANDLE  DummyHandle = NULL;
	
	InitAmiLib(ImageHandle,SystemTable);
	
	//VERIFY_EFI_ERROR(pBS->LocateProtocol(&gFlashProtocolGuid,NULL, &Flash));

	Status = pBS->InstallMultipleProtocolInterfaces(
                 &DummyHandle,
                 &gAFUProtocolGuid,
                 &gAFUProtocol,
                 NULL
             );
   
	ASSERT_EFI_ERROR(Status);

	AFUProtocolInit();

	return Status;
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
