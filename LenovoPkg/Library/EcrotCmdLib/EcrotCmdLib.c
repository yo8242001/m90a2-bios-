//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************

#include <Token.h>
#include <Efi.h>
#include <Library/EcrotOemPortingLib.h>
#include <Library/MemoryAllocationLib.h>    // Lenovo_Innovation EC_RoT +
#include <Library/BaseMemoryLib.h>          // Lenovo_Innovation EC_RoT +
#include <Library/EcrotCmdLib.h>
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update >>++
#include <Library/DebugLib.h>
#include <Library/IoLib.h>
#include <Library/TimerLib.h>
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update <<++

//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update >>++
/**
  Display the ProcessBar of EC Backup.
  
  @param Processing      The stage of ProgressBar.(Init,Update and Close)
  @param Option          At the stage of what command the BIOS sends to the EC.(Erase,Program,Verify)
  @param SendTotalCount  The total number of times a command needs to be sent to the EC
  @param CurrentCount    The current number of commands sent to the EC
  
  @retval VOID
**/
VOID ProcessBarForOption (
    IN UINT8        Processing,
    IN UINT8        FunctionNum,
    IN UINT8        CmdOption,
    IN UINT32       SendTotalCount,
    IN UINT32       CurrentCount,
    IN AMI_POST_MANAGER_PROTOCOL *AmiPostMgr
)
{
    static VOID                 *DisplayHandle = NULL;
    static UINT32               OnePercentSendCount = 0;
    AMI_POST_MGR_KEY            OutKey;
    UINT16                      *TitleMessage[2] = {L"Backup Bios FW to EC Process",L"Backup Me FW to EC Process"};
    UINT16                      *OptionMessage[4] = {L"Reading",L"Backing up",L"Erasing",L"Verifying"};
    
    if (AmiPostMgr == NULL )
        return;

    if (Processing == AMI_PROGRESS_BOX_UPDATE) {
        if (CurrentCount%OnePercentSendCount == 0 && SendTotalCount != 0) {
            AmiPostMgr->DisplayProgress(
                        AMI_PROGRESS_BOX_UPDATE,
                        TitleMessage[FunctionNum],
                        OptionMessage[CmdOption],
                        NULL,
                        CurrentCount * 100 / SendTotalCount,
                        &DisplayHandle,
                        &OutKey );
        }
    } else if (Processing == AMI_PROGRESS_BOX_INIT) {
        if (SendTotalCount > 100) {
            OnePercentSendCount = SendTotalCount / 100;
        } else {
            OnePercentSendCount = 1;
        }
        AmiPostMgr->DisplayProgress( AMI_PROGRESS_BOX_INIT, \
                        TitleMessage[FunctionNum], OptionMessage[CmdOption], NULL, 0, &DisplayHandle, &OutKey );
    } else if (Processing == AMI_PROGRESS_BOX_CLOSE) {
        AmiPostMgr->DisplayProgress( AMI_PROGRESS_BOX_CLOSE,\
                        TitleMessage[FunctionNum],NULL,NULL,0,&DisplayHandle,&OutKey );
    }
    
    return;
}

/**
  Initialize the erase process, in order to erase the ROM faster.
  
  @param Size       The size to be erased.
  @param BlockSize  The pointer to the size of each block to be erased.
  
  @retval UINT32 Number of erases.
**/
UINT32
EcRotInitEraseProcess (
    IN UINT32   Size,
    IN UINT32   *BlockSize
)
{
    UINT32        FvSize;
    UINT32        Counter = 0;
    UINT32        UpdateBlockSize;
    
    if (Size % FLASH_BLOCK_SIZE) {
        Size = (Size/FLASH_BLOCK_SIZE + 1) * FLASH_BLOCK_SIZE;
    }
    FvSize = Size;
	//EIP593907 [Lenovo][USI][M90a-2] EC Rot - BIOS Backup update 512 bytes data interface >>*
    do{
#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 1
        UpdateBlockSize = FLASH_BLOCK_SIZE;
#endif
#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 2
        if ((FvSize >= ECROT_FLASH_UNIT_64K * 16)) {
            //use  FLASH_UNIT_64K * 16 as block,
            UpdateBlockSize = ECROT_FLASH_UNIT_64K *16;
        } else if ((FvSize >= ECROT_FLASH_UNIT_64K * 8)) {
            //use  FLASH_UNIT_64K * 8 as block,
            UpdateBlockSize = ECROT_FLASH_UNIT_64K *8;
        } else if ((FvSize >= ECROT_FLASH_UNIT_64K * 4)) {
            //use  FLASH_UNIT_64K * 4 as block,
            UpdateBlockSize = ECROT_FLASH_UNIT_64K *4;
        } else if ((FvSize >= ECROT_FLASH_UNIT_64K * 2)) {
            //use  FLASH_UNIT_64K * 2 as block,
            UpdateBlockSize = ECROT_FLASH_UNIT_64K *2;
        } else if ((FvSize >= ECROT_FLASH_UNIT_64K)) {
            //if left size larger than FLASH_UNIT_64K,
            UpdateBlockSize = ECROT_FLASH_UNIT_64K;
        } else{
            UpdateBlockSize = ECROT_FLASH_UNIT_64K;
        }
#endif
        
        FvSize -= UpdateBlockSize;
        if(BlockSize)
            BlockSize[Counter] = UpdateBlockSize;
        Counter++;
#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 1
    }while (FvSize > FLASH_BLOCK_SIZE);
#endif
#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 2
    }while (FvSize > ECROT_FLASH_UNIT_64K);
#endif
	//EIP593907 [Lenovo][USI][M90a-2] EC Rot - BIOS Backup update 512 bytes data interface <<*
    return Counter;
}
//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update <<++

//Lenovo_Innovation EC_RoT + >>
/**
 Check EC chipset vendor
 
 @retval UINT16 Return EC Vendor.
**/ 
UINT16 CheckEcVendorIdWrapper(VOID) {
    return CheckEcVendorId();
}

/**
  Check if EC supports EC ROT function

  @param VOID
  
  @retval TRUE  Supported
  @retval FALSE Not Supported
**/
BOOLEAN CheckSupportEcModelWrapper (VOID) {
    return CheckSupportEcModel();
}

/**
  Send command to EC 

  @param CmdType
            00 Lock
            01 SEC_PROT_EN
            02 CRC_ERROR
            03 recovery
  @param CmdOpration Operation corresponding to Command
  @param LoadSave TRUE:  Load data from EC
                  FALSE: Save data to EC
     
  @retval UINT8 Status(offset F1h)
            00h is no error
            01h is format error
            04h is not support error
            05h is not response error
            06h is timeout error
            07h is unknow error
**/
UINT8 EcRotSendCmdToEC (
    IN  EC_ROT_CMD_TYPE     CmdType,
    IN  UINT8               CmdOpration,
    IN  BOOLEAN             LoadSave
) {

    EFI_STATUS                      Status = EFI_SUCCESS;
    UINT16                          EcVid = 0;
    UINT8                           ErrorCode = 0;
    EC_WIN1_MESSAGE_REQUEST_ZONE    *RequestData = NULL;
    
    RequestData = AllocateZeroPool(sizeof(EC_WIN1_MESSAGE_REQUEST_ZONE));
    if(RequestData == NULL)
        return EC_ROT_CMD_UNKNOW;
    
    RequestData->Data[0] = CmdOpration;
    RequestData->Control.ModuleNum = EC_MODULE_LENOVO_SYSTEM_PFR;
    RequestData->Control.CType = CmdType;
    RequestData->Control.LoadOrSave = (LoadSave)?0x80:0x40;
    
    EcVid = CheckEcVendorId();
    if(EcVid == EC_VID_NUVOTON)
        ErrorCode = NuvEcWindows1MesChl(RequestData);
    else if (EcVid == EC_VID_ITE) {
        ErrorCode = IteSendCommandToEc(CmdType, CmdOpration, LoadSave);
    }
    
    if(RequestData)
        FreePool(RequestData);
    return ErrorCode;
}

/**
  Send SPI_BACK Flash operation command (Command Type: 0x4) to EC.
  It can send 0x00: Read
              0x01: Program and verify
              0x02: Erase 4K-byte space
              0x03: Verify signature and version(must larger and equal with SVN)
              0x5A: Start(used for program TARGET[IBB+OIBB] and signature)
              0xA5: Finish(used for program TARGET[IBB+OIBB] and signature)
  
  @param Operation       0x00,0x01,0x02,0x03,0x5A,,0xA5.
  @param TargetOffset   Offset based on TARGET region.
  @param DataLength     Data length that the host wants to program or read the flash with Max.
  @param TargetRegion   IBB,IBB+OIBB,ME,NV_RSV,whole BIOS.
  @param Data           Pointer to data.
  
  @retval  UINT8 Status(offset F1h)
              0x00: no error
              0x01: format error
              0x04: not support error
              0x05: not response error
              0x06: timeout error
              0x07: unknow error
**/
UINT8
SendEcBackupFlashCmd (
  IN UINT8       Operation,
  IN UINT32      TargetOffset   OPTIONAL,
  IN UINT16      DataLength     OPTIONAL,
  IN UINT8       TargetRegion   OPTIONAL,
  IN OUT UINT8   *Data          OPTIONAL
) {
    UINT16                          EcVid = 0xFFFF;
    UINT8                           ErrorCode;
    EC_MESSAGE_REQUEST_DATA         *RequestData = NULL;
    BOOLEAN                         ErrorInputParam = FALSE;
    BOOLEAN                         ReadBackDataFlag = FALSE;
    UINT32                      BaseOffset = 0;		//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update +
    
#ifndef ECROT_USED_WINDOWS
    return 0xFF;
#endif
#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 1
    EC_WIN1_MESSAGE_REQUEST_ZONE    *RequestZone1 = NULL;
#endif
#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 2
    EC_WIN2_MESSAGE_REQUEST_ZONE    *RequestZone2 = NULL;
#endif
    
    RequestData = AllocatePool(sizeof(EC_MESSAGE_REQUEST_DATA));	//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update *
    if(RequestData == NULL)
        return EC_ROT_CMD_UNKNOW;
    SetMem(RequestData,sizeof(EC_MESSAGE_REQUEST_DATA),0xFF);		//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update +
    RequestData->Operation = Operation;
    switch(Operation) {
    case ECROT_OPERATION_READ:
        ReadBackDataFlag = TRUE;
        break;
    case ECROT_OPERATION_PROGRAM_VERIFY:
        if(Data == NULL || DataLength > MAX_WINDOWS_RW_SIZE)
            ErrorInputParam = TRUE;
        else
            CopyMem(RequestData->Data,Data,DataLength);
        break;
    case ECROT_OPERATION_ERASE:
        break;
    case ECROT_OPERATION_VERIFY:
        if(Data == NULL)
            ErrorInputParam = TRUE;
        else
            ReadBackDataFlag = TRUE;
        break;
    case ECROT_OPERATION_START:
			//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update >>++
            IoWrite8(0x66,0x54);
            MicroSecondDelay(100*1000);  //Delay 100ms
            return 0;
			//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update <<++
        break;
    case ECROT_OPERATION_END:
			//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update >>++
            IteSetEcValue8(0xEC, 0x00);
            IoWrite8(0x66,0x55);
            return 0;
			//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update <<++
        break;
    default:
        ErrorInputParam = TRUE;
        break;
    }
    
    if (ErrorInputParam) {
        if(RequestData) 
            FreePool(RequestData);
        return EC_ROT_CMD_UNKNOW;
    }
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update >>++
    RequestData->Length = DataLength;
#if (defined ECROT_EDBUG_EC_FW) && (ECROT_EDBUG_EC_FW == 1)
    RequestData->Target = 0x5;
    switch(TargetRegion) {
    case 0://IBB
        BaseOffset = ECROT_IBB_OFFSET;
        //BaseOffset = 0x1B01000; //Length= 0x200000,
        break;
    case 1://WBIO
        BaseOffset = ECROT_WBIO_OFFSET;
        //BaseOffset = 0xE31000;  //Length= 0xED0000, 
        break;
    case 2://ME
        BaseOffset = ECROT_ME_OFFSET;
        //BaseOffset = 0x001000;  //Length= 0xD00000, 
        break;
    case 3://NV_RSV
        BaseOffset = ECROT_NV_RSV_OFFSET;
        //BaseOffset = 0xD21000;  //Length= 0x10000,
        break;
    case 4://16MB-4K
        BaseOffset = ECROT_16MB_4K_OFFSET;
        //BaseOffset = 0xD01000;  //Length= 0x1000000,
        break;
    default:
        break;
    }
    RequestData->Offset = BaseOffset + TargetOffset;
#else
    RequestData->Offset = TargetOffset;
    RequestData->Target = TargetRegion;
#endif
//EIP588437 [Lenovo][USI][M90a-2] EC Rot - Backup after BIOS capsule update <<++

#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 1
    RequestZone1 = AllocateZeroPool(sizeof(EC_WIN1_MESSAGE_REQUEST_ZONE));
    if(RequestZone1 == NULL)
        return EC_ROT_CMD_UNKNOW;
    
    RequestZone1->Control.ModuleNum = EC_MODULE_LENOVO_SYSTEM_PFR;
    RequestZone1->Control.CType = 0x04;
    RequestZone1->Control.LoadOrSave = 0x40;
    CopyMem(RequestZone1->Data, (UINT8 *)RequestData, sizeof(EC_MESSAGE_REQUEST_DATA));
    
    EcVid = CheckEcVendorId();
    if(EcVid == EC_VID_NUVOTON) {
        ErrorCode = NuvEcWindows1MesChl(RequestZone1);
    } else if(EcVid == EC_VID_ITE) {
        ErrorCode = IteEcCommunicationChl(RequestZone1);
    }
#endif
    
#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 2
    RequestZone2 = AllocateAlignedPages(1,sizeof(UINT64));
    if(RequestZone2 == NULL)
        return EC_ROT_CMD_UNKNOW;
    
    RequestZone2->Control.ModuleNum = EC_MODULE_LENOVO_SYSTEM_PFR;
    RequestZone2->Control.CType = 0x04;
    RequestZone2->Control.LoadOrSave = 0x40;
    CopyMem(RequestZone2->Data, (UINT8 *)RequestData, sizeof(EC_MESSAGE_REQUEST_DATA));
	//EIP593907 [Lenovo][USI][M90a-2] EC Rot - BIOS Backup update 512 bytes data interface >>*
    EcVid = CheckEcVendorId();
    if(EcVid == EC_VID_NUVOTON) {
        ErrorCode = NuvEcWindows2MesChl(RequestZone2,ReadBackDataFlag);
    } else if(EcVid == EC_VID_ITE) {
        ErrorCode = IteEcCommunicationChl2(RequestZone2, ReadBackDataFlag);            
    }
	//EIP593907 [Lenovo][USI][M90a-2] EC Rot - BIOS Backup update 512 bytes data interface <<*
#endif
    
    if(Operation == ECROT_OPERATION_READ || Operation == ECROT_OPERATION_VERIFY) {
        if(DataLength != 0 && Data != NULL && ErrorCode == EC_ROT_CMD_NO_ERROR) {
#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 1
            CopyMem(Data, (UINT8 *)RequestZone1->Data + 0x8, DataLength);
            if(RequestZone1)
                FreePool(RequestZone1);
#endif
#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 2
            CopyMem(Data, RequestZone2->Data + 0x8, DataLength);
            FreeAlignedPages(RequestZone2,1);
#endif
        }
    }

    if(RequestData)
        FreePool(RequestData);
    return ErrorCode;
}

//Lenovo_Innovation EC_RoT + <<
