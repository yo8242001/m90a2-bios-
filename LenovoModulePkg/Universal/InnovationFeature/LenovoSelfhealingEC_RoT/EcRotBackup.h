//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2020, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef __EC_NCT6692D__H__
#define __EC_NCT6692D__H__
#ifdef __cplusplus
extern "C" {
#endif


#define MAX_EACH_SEND_DATA_SIZE MAX_WINDOWS_RW_SIZE

#define ROMLAYOUT_SIZE 0x32
#define ECROT_IBB_SIGNATURE SIGNATURE_32 ('_', 'I', 'B', 'B')
#define ECROT_WBB_SIGNATURE SIGNATURE_32 ('W', 'B', 'I', 'O')

#define NV_RSV_IBB_INFO_OFFSET  0x0
#define NV_RSV_WBIO_INFO_OFFSET  0x10

#define ECROT_FUNCTION_BACKUP_BIOS 0x00
#define ECROT_FUNCTION_BACKUP_ME 0x01

#define ECROT_SPI_BAK_ME_FW_SIZE 0xD00000

//#define ECROT_FLASH_UNIT_64K 0x10000		//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update -

typedef struct   _EC_ROT_ROM_LAYOUT EC_ROT_ROM_LAYOUT;
typedef struct   _ECROT_BACKUPED_ROM_INFO ECROT_BACKUPED_ROM_INFO;

#pragma pack(1)

typedef enum  {
    EcRotOnlyIbbRegion = 0x0,
    EcRotIbbAndOibbRegion,
    EcRotMeRegion,
    EcRotNvRsvRegion,
    EcRotBiosRegion
} TARGET_REGION;

struct _EC_ROT_ROM_LAYOUT {
    UINT32      Signature;
    UINT16      Svn;
    UINT16      Size;
    UINT32      RomOffset;
    UINT32      SigOffset;
};

struct _ECROT_BACKUPED_ROM_INFO {
    UINT32          RomSize;
    TARGET_REGION   TargetRegion;
    UINT8           *PointerBuffer;
};

#pragma pack()


EFI_STATUS BackupMeFwToECWrapper(VOID);		//EIP588870 [Lenovo][USI][M90a-2] EC Rot - ME Backup after ME capsule update *
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
