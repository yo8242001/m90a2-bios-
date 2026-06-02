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
//**                    (C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                            All Rights Reserved                           **
//**                                                                          **
//**           No.6 Chuang Ye Road, Haidian District,Beijing China  100085    **
//**                                                                          **
//**                         Phone: 86-10-58868888                            **
//**                                                                          **
//******************************************************************************
//******************************************************************************

//******************************************************************************
// $Header:\LenovoPkg\Include\LEMSystemEventLog.h   2017/1/10 10:06:42  IvanGu$
//
// $Revision: 1 $
//
// $Date: 2017/1/10 10:06:53 $
//******************************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\LEMSystemEventLog.h $
//
// 1. 2017/1/10 10:06:59  IvanGu
//   Initial Version.
// 
//******************************************************************************
//<AMI_FHDR_START>
//
// Name:  LEMSystemEventLog.h
//
// Description:    
//
//<AMI_FHDR_END>
//******************************************************************************
#ifndef _LEM_SYSTEM_EVENT_LOG_H_
#define _LEM_SYSTEM_EVENT_LOG_H_
#ifdef __cplusplus
extern "C" {
#endif


//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#include "EFI.h"
#include <AmiDxeLib.h>

//------------------------------------------------------------------------------
// Macro/Type/Constants/Structure Definition
//------------------------------------------------------------------------------
//Public Lenovo System Event Log Variable GUID definiton
// {193545DC-3550-4d14-BDBA-B7D426C6B019}
#define LEM_SYSTEM_EVENT_LOG_VARIABLE_GUID \
    { 0x193545dc, 0x3550, 0x4d14, 0xbd, 0xba, 0xb7, 0xd4, 0x26, 0xc6, 0xb0, 0x19 };
//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
#pragma pack(1)

typedef struct {
    UINT16      Year;
    UINT8       Month;
    UINT8       Day;
    UINT8       Hour;
    UINT8       Minute;
    UINT8       Second;
    UINT8       ELogNum;   
}ELOG_VARIABLE_STRUC;

typedef struct {
    UINT8    ELogNum; 
    CHAR16   *ElogString;
}ELOG_STRING_STRUC;

static ELOG_STRING_STRUC EventLogString[]={
        {5, L"Setup data integrity check failure"},
        {12, L"Memory Configuration Change Has Occurred"},
        {28, L"Fan failure"},
        {30, L"Power supply overload"},
        {31, L"BIOS password changed"},
        {32, L"BIOS Setup data changed"},
        {33, L"Chassis intrusion"},
        {34, L"Password retry count exceeded"},
        {35, L"SATA device configuration changed"},
        {36, L"BIOS updated"},
        {37, L"Option ROM over Shadow RAM size"},
        {38, L"Hard disk password changed"},
        {39, L"PCI Mem Conflict"}
};

#pragma pack()

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
//******************************************************************************
//******************************************************************************
//**                                                                          **
//**                 	(C)Copyright 1984-2009  Lenovo Group                  **
//**                                                                          **
//**                       	    All Rights Reserved                           **
//**                                                                          **
//**   	    No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                          **
//**                       	 Phone: 86-10-58868888                            **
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
