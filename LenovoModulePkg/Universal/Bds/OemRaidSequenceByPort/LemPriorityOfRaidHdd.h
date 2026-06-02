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

//*************************************************************************
// $Header:LenovoPkg\Universal\OemExBootOrder\LemPriorityOfRaidHdd.h  2015/07/17 15:42:37 IvanHu$
//
// $Revision:1 $
//
// $Date: 2015/07/17 15:42:37 $
//*************************************************************************
// Revision History
// ----------------
//
// 1. 2015/07/17 15:42:37 IvanHu
//   Initial Version.
//
//*************************************************************************
//<AMI_FHDR_START>
//
// Name:  LemPriorityOfRaidHdd.h
//
// Description:	
//
//<AMI_FHDR_END>
//*************************************************************************
#ifndef __LEM_PRIORITY_OF_RAID_HDD_H__
#define __LEM_PRIORITY_OF_RAID_HDD_H__
#ifdef __cplusplus
extern "C" {
#endif
#pragma pack(push, 1)
//------------------------------------------------------------------------------
// Include(s)
//------------------------------------------------------------------------------
#include <Token.h>
//------------------------------------------------------------------------------
// Global Variable Declaration
//------------------------------------------------------------------------------
#define RAID_CONFIG_TAB_VAR_NAME  L"RaidConfigTab"
#define RAID_CONFIG_TAB_VAR_COUNT   (MAX_SATAPORT_NUMBER * 4)

//------------------------------------------------------------------------------
// External Function/Variable Declaration
//------------------------------------------------------------------------------
extern EFI_GUID     gLenovoRaidCongigTableGuid;

//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
typedef struct _LEM_RAID_CONFIG_STRUC {
	UINT16	PrintedPort;
	UINT16  BBSIndex;
	UINT16  BootOptionNumber;
    // 0 - Visible; 1 - Invisible
    // as Lenovo request, Volume (RAID) show on the small (port number) port
    UINT8   Visible;    //if Volume 1(Port 1 & Port 3), then Port 1 Visible, Port 3 Invisible
}LEM_RAID_CONFIG_STRUC;

typedef struct _LEM_RAID_CONFIG_TAB {
	LEM_RAID_CONFIG_STRUC Port[RAID_CONFIG_TAB_VAR_COUNT];
}LEM_RAID_CONFIG_TAB;

#pragma pack(pop)
/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif  //#ifndef __RAID_DISK_INFO_H__

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2013, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**      5555 Oakbrook Parkway, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************


