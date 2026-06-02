//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                     (C)Copyright 1984-2009  Lenovo Group                 **
//**                                                                          **
//**                               All Rights Reserved                        **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                            Phone: 86-10-58868888                         **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
// $Header:\LenovoPkg\Universal\ExBootSequence\ExBootSequenceCommon.h $
//
// $Revision: 1 $
//
// $Date: 2018/04/23 11:20:49 IvanHu $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\ExBootSequence\ExBootSequenceCommon.h $
//
// 1. 2018/04/23 11:20:49 IvanHu $
//    Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: ExBootSequenceCommon.h
//
// Description: 
//
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _EX_BOOT_SEQUENCE_COMMON_H_
#define _EX_BOOT_SEQUENCE_COMMON_H_
#ifdef __cplusplus
extern "C" {
#endif

/****** DO NOT WRITE UPON THIS LINE *******/

//-------------------------------------------------------------------------
// Include Files
//-------------------------------------------------------------------------

//-------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//-------------------------------------------------------------------------
#define gExBootSequenceItem gDefaultExBootSequence_Table
#define gExBootSequencString gExBootSequencString_Table

#define EX_BOOT_SEQUENCE_NUMBER 1
#define EX_PRIMARY_SEQUENCE 0
#define EX_ERROR_SEQUENCE 1
#define EX_AUTO_SEQUENCE 2
#define EX_MANUFACTURE_SEQUENCE 3

//Flag
#define EX_END 0xFF

//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>**
//Device
//#define EX_SATA_DEVICE 0x20
//#define EX_USB_STORAGE_DEVICE 0x21
//#define EX_USB_CD_DEVICE 0x22
//#define EX_NETWORK_DEVICE 0x23
//#define EX_PCIE_SLOT_DEVICE  0x24
//#define EX_VMD_DEVICE 0x25

//Define the ItemType(Title type & Device type)
typedef enum {
    EX_UEFI_SUBTITLE = 0x0c,
    EX_LEGACY_SUBTITLE = 0x0d,
    EX_EXCLUDE_SUBTITLE = 0x0e,
    EX_BLANK_SUBTITLE = 0x0f,
    
    EX_USB_STORAGE_DEVICE = 0x10,
    EX_USB_CD_DEVICE = 0x1a,
    EX_NETWORK_DEVICE = 0x20,
    EX_SATA_DEVICE = 0x30,
    EX_PCIE_SLOT_DEVICE = 0x40,
    EX_VMD_DEVICE = 0x60
};

//Subtitle
//#define EX_UEFI_SUBTITLE 0x55
//#define EX_LEGACY_SUBTITLE 0x4c
//#define EX_EXCLUDE_SUBTITLE 0x45
//#define EX_BLANK_SUBTITLE 0x42
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<**
//Define UINT16 Status : 2 
#define EX_VISABLE_TITLE 0x00
#define EX_INVISABLE_TITLE 0x01
#define EX_UEFI_ITEM 0x02
#define EX_LEGACY_ITEM 0x03

//Define UINT16 Block : 2 
#define EX_UEFI_BLOCK 0x00
#define EX_LEGACY_BLOCK 0x01
#define EX_EXCLUDE_BLOCK 0x02
#define EX_UNDEFINED_BLOCK 0x03

#pragma pack(1)

typedef struct _EX_BOOT_SEQUENCE_ITEM {
  UINT8 ItemType;
  union {
      UINT8 Junction;
      UINT8 Index;
  }ItemLinked;
  UINT8 PreIndex;
  UINT8 PostIndex;
  UINT16 OptionNum; 
  UINT16 Status : 2; 
  UINT16 Block : 2; 
  UINT16 Reserved : 12;
} EX_BOOT_SEQUENCE_ITEM;

typedef struct _EX_BOOT_SEQUENCE_STRING {
  UINT8 StringType;
  STRING_REF StrName;
} EX_BOOT_SEQUENCE_STRING;

typedef struct _BACKUP_EX_BOOT_SEQUENCE_ITEM {
  UINT8 Type;
  UINT8 Index;
  UINT16 BootOption;
  BOOLEAN IsActive;
} BACKUP_EX_BOOT_SEQUENCE_ITEM;

//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003>>++
typedef struct _STORE_EX_BOOT_ITEM {
    UINT8 Type;
    UINT8 Index;
    UINT16 BootOption;
} STORE_EX_BOOT_ITEM;

typedef struct _DEFAULT_EXCLUDE_DEVICE_STURCT{
    UINT8 DeviceType;
    UINT8 Index;
} DEFAULT_EXCLUDE_DEVICE_STURCT;
//EIP580004[USI][Lenovo-AIO][M90a-2] Add ExBootSequence_PatchV003<<++
#pragma pack()
//-------------------------------------------------------------------------
// Internal Function Declaration
//-------------------------------------------------------------------------


//-------------------------------------------------------------------------
// External Function/Variable Declaration
//-------------------------------------------------------------------------
extern EX_BOOT_SEQUENCE_ITEM gDefaultExBootSequence_Table[];
extern EX_BOOT_SEQUENCE_STRING gExBootSequencString_Table[];
extern UINTN gDefaultExBootSequence_TableSize;
                                                          
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**        No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**      Rm501,#3 Bldg,177 ChangJiang Rd.(M) KunShan City,JiangSu,China      **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************
