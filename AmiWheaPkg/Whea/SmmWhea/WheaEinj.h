//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************

//*************************************************************************
// $Header: /Alaska/SOURCE/Modules/Whea/WheaEinj.h 5     9/21/11 2:42a Manishj $
//
// $Revision: 5 $
//
// $Date: 9/21/11 2:42a $
//*************************************************************************
// Revision History
// ----------------
// $Log: /Alaska/SOURCE/Modules/Whea/WheaEinj.h $
// 
// 5     9/21/11 2:42a Manishj
// [TAG]  		EIP69326
// [Description]  	WHEA hardcoded to set up ICH registers for Error
// Injection.
// Moved the implementation of BiosWriteAccess() function from the porting
// section to the Generic part of the code.
// [Files]  		SbEinj.c
// WheaEinj.h
// WheaErst.h
// WheaErst.c
// 
//*************************************************************************
//<AMI_FHDR_START>
//
// Name:		WheaEinj.h
//
// Description:	Contains structures for Error injection
//
//----------------------------------------------------------------------------
//<AMI_FHDR_END>

#ifndef _EFI_EINJ_H
#define _EFI_EINJ_H

#include "SmmWheaInit.h"
#include "InitWheaNmiHook.h"

//
//Table signature
//
#define EINJ_SIG    0x4A4E4945
#define AMI_EINJ    0x4a4e494520494d41

//
//  Injection Actions Definition
//
#define BEGIN_INJECT_OPERATION          0x0
#define GET_TRIGGER_ERROR_ACTION_TABLE  0x01
#define SET_ERROR_TYPE                  0x02
#define GET_ERROR_TYPE                  0x03
#define END_OPERATION                   0x04
#define EXECUTE_OPERATION               0x05
#define CHECK_BUSY_STATUS               0x06
#define GET_COMMAND_STATUS              0x07
#define TRIGGER_ERROR                   0xff

//
// EINJ Command Status Definition
//
#define EINJ_CMD_SUCCEESS           0x0
#define EINJ_CMD_UNKNOWN_FAIL       0x01
#define EINJ_CMD_INVALID_ACCESS     0x02

//
//Busy bits
//
#define WHEA_RESET_BUSY_BIT     0X0
#define WHEA_SET_BUSY_BIT       0x01


//
//EINJ Injection Action Reg of memory location definition
//
#define EINJ_BEGIN_INJ_OFFSET       0
#define EINJ_GET_TRI_ACT_TBL        2
#define EINJ_SET_ERR_TYPE_OFFSET    10
#define EINJ_CHK_BUSY_STATUS_OFFSET 14
#define EINJ_GET_CMD_STATUS_OFFSET  14
#define EINJ_GET_ERR_TYPE_OFFSET    16 + 0
#define EINJ_END_OPER_OFFSET        16 + 4


#pragma pack(1)

//
//Trigger Error Action Struct
//
typedef struct { 
  UINT32    HeaderSize;
  UINT32    Revsion;
  UINT32    TableSize;
  UINT32    EntryCount;
} TRIG_ERR_ACT; 

typedef struct {
  UINT16    EinjBeginInjReg;
  UINT64    EinjGetTriActTblReg; 
  UINT32    EinjSetErrTypeReg;
  UINT16    EinjChkBusyStsReg;
  UINT16    EinjCmdStsReg;
  UINT32    EinjGetErrTypeReg;
  UINT16    EinjEndOperReg;
} WHEA_EINJ_REGISTERS;

#pragma pack()	


EFI_STATUS
WheaEinjInit(
);

EFI_STATUS 
EinjSWSMIHandler (
  IN EFI_HANDLE                        DispatchHandle,
  IN CONST EFI_SMM_SW_REGISTER_CONTEXT *RegisterContext,
  IN OUT EFI_SMM_SW_CONTEXT            *SwContext,
  IN OUT UINTN                         *CommBufferSize
);

#endif

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2017, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
