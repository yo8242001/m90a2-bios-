//***********************************************************************
//*                                                                     *
//*                  Copyright (c) 1985-2020, AMI.                      *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef __ECROT_CMD_LIB__H__
#define __ECROT_CMD_LIB__H__
#ifdef __cplusplus
extern "C" {
#endif

#include "EcrotOemPortingLib.h"
#include <Protocol/AMIPostMgr.h>	//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update +

#define EC_MODULE_LENOVO_SYSTEM_PFR 0x11

#define ECROT_VERIFY_VALID      0
#define ECROT_VERIFY_INVALID    1

//EC Opration of Command
#define EC_ROT_CMD_LOCK_EC      0x01
#define EC_ROT_CMD_UNLOCK_EC    0x00
#define EC_ROT_CMD_SET_SECPROT  0x01
#define EC_ROT_CMD_CLR_SECPROT  0x00
#define EC_ROT_CMD_CLR_CRCERROR 0x00
#define EC_ROT_CMD_RECOVERY     0x00

//EC Returned Status Code
#define EC_ROT_CMD_NO_ERROR     0x00
#define EC_ROT_CMD_FORMAT_ERROR 0x01
#define EC_ROT_CMD_NOT_SUPPORT  0x04
#define EC_ROT_CMD_NOT_RESPONSE 0x05
#define EC_ROT_CMD_TIMEOUT      0x06
#define EC_ROT_CMD_UNKNOW       0x07

//EC Command SPI_BAK Flash Operation (0x04)
#define ECROT_OPERATION_READ 0x0
#define ECROT_OPERATION_PROGRAM_VERIFY 0x1
#define ECROT_OPERATION_ERASE 0x2
#define ECROT_OPERATION_VERIFY 0x3
#define ECROT_OPERATION_START 0x5A
#define ECROT_OPERATION_END 0xA5

// EC Target region
#define ECROT_TARGET_REGION_IBB     0
#define ECROT_TARGET_REGION_WBIO    1
#define ECROT_TARGET_REGION_ME      2
#define ECROT_TARGET_REGION_NVRSV   3
#define ECROT_TARGET_REGION_TOTAL_BIOS 4

#define ECROT_LOAD_REGISTER TRUE
#define ECROT_SAVE_REGISTER FALSE

#define ECROT_VERIFY_RESULT_INVALID   0xEEEE

#if defined ECROT_USED_WINDOWS && ECROT_USED_WINDOWS == 2
#define MAX_WINDOWS_RW_SIZE     MAX_WINDOWS2_RW_SIZE
#define MAX_WINDOWS_DATA_LENGTH MAX_WINDOWS2_DATA_SIZE
#define RESPONSE_ZONE_SIZE      RESPONSE_ZONE_WINDOWS2
#else
#define MAX_WINDOWS_RW_SIZE     MAX_WINDOWS1_RW_SIZE
#define MAX_WINDOWS_DATA_LENGTH MAX_WINDOWS1_DATA_SIZE
#define RESPONSE_ZONE_SIZE      RESPONSE_ZONE_WINDOWS1
#endif

#define ECROT_FLASH_UNIT_64K 0x10000	//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update +

typedef enum {
    EcRotCommandLock = 0x0,
    EcRotCommandSecProtEn,
    EcRotCommandCrcError,
    EcRotCommandRecovery
} EC_ROT_CMD_TYPE;

typedef struct  _ECROT_FLASH_OPERATION      ECROT_FLASH_OPERATION;
typedef struct  _ECROT_ME_FW_INFO           ECROT_ME_FW_INFO;

typedef struct  _EC_MESSAGE_REQUEST_CONTROL EC_MESSAGE_REQUEST_CONTROL;
typedef struct  _EC_MESSAGE_REQUEST_DATA    EC_MESSAGE_REQUEST_DATA;

#pragma pack(1)

typedef struct _EC_MESSAGE_REQUEST_CONTROL {
    UINT8    ModuleNum;
    UINT8    CType;
    UINT8    Select;
    UINT8    LoadOrSave;
};

typedef struct _EC_MESSAGE_REQUEST_DATA {
   UINT8    Operation;
   UINT32   Offset;
   UINT16   Length;
   UINT8    Target;
   UINT8    Data[MAX_WINDOWS_RW_SIZE];
};

typedef struct _ECROT_ME_FW_INFO {
   UINT32   MeFwSize;
   UINT8    Reserved[8];
   UINT32   Crc32;
};

#pragma pack()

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
);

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
);
//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update <<++

/**
  Check if EC supports EC ROT function

  @param VOID
  
  @retval TRUE  Supported
  @retval FALSE Not Supported
**/
BOOLEAN CheckSupportEcModelWrapper (VOID);

/**
  Send command to EC 

  @param CmdType
            00 Lock
            01 SEC_PROT_EN
            02 CRC_ERROR
            03 recovery
  @param CmdOpration Operation corresponding to Command
     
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
);

/**
  Send SPI_BACK Flash operation command (Command Type: 0x4) to EC.
  It can send 0x00: Read
              0x01: Program and verify
              0x02: Erase 4K-byte space
              0x03: Verify signature and version(must larger and equal with SVN)
              0x5A: Start(used for program TARGET[IBB+OIBB] and signature)
              0xA5: Finish(used for program TARGET[IBB+OIBB] and signature)
  
  @param Operation      0x00,0x01,0x02,0x03,0x5A,,0xA5.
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
);
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
