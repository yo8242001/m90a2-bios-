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
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Universal\UpdateSerial_NUM\UpdateSerial_NUM.h   2012/12/4 11:00:11 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/12/4 11:00:17  $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\UpdateSerial_NUM\UpdateSerial_NUM.h $
//
// 1. 2012/12/4 11:00:11 lucifer $
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name: UpdateSerial_NUM.h
//
// Description: 
//
//<AMI_FHDR_END>
//******************************************************************************

//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------


#ifndef	_UPDATE_SERIAL_NUM_H_
#define	_UPDATE_SERIAL_NUM_H_
#ifdef __cplusplus
extern "C" {
#endif
#include <Dxe.h>
#include "token.h"
#include <Efi.h>
#include <Setup.h>
//define global  variable
//#define AMI_SERIAL_NUMBER_BACKUP_GUID \
//		{0xfa57df64, 0x79d2, 0x42f3,0x84, 0xa2, 0x42, 0x73, 0x5, 0x2d, 0xba, 0xb3}
//typedef struct {
//  UINT8                         Machine_NUM[7];	
//  UINT8                         Serial_NUM[20];
//} BACKUP_SERIAL_NUM; 

#pragma pack(1)
typedef struct {
  UINT8   Type;
  UINT8   Length;
  UINT16  Handle;
} LEM_SMBIOS_STRUCTURE;
#pragma pack()

//define global GUID

EFI_GUID 	gSetupGuid	     = SETUP_GUID;

#ifdef __cplusplus
}
#endif
#endif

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
//**                                                                          **
//**  (C)Copyright 1985-2012, American Megatrends Software(KunShan) Co.,Ltd.  **
//**                                                                          **
//**                           All Rights Reserved.                           **
//**                                                                          **
//**           15F,180 QianJin Road(M) KunShan City, JiangSu, China           **
//**                                                                          **
//**                         Phone (86)-512-57360204                          **
//**                                                                          **
//******************************************************************************
//******************************************************************************

