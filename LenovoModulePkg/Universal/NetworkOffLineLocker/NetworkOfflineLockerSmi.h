//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2012, American Megatrends, Inc.            **
//**                                                                     **
//**                       All Rights Reserved.                          **
//**                                                                     **
//**         5555 Oakbrook Pkwy, Suite 200, Norcross, GA 30093           **
//**                                                                     **
//**                       Phone: (770)-246-8600                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
//*************************************************************************
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
// $Header:\LenovoPkg\Universal\NetworkOffLineLocker\NetworkOfflineLockerSmi.h   2012/11/1 10:17:01 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/11/1 10:17:01  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Universal\NetworkOffLineLocker\NetworkOfflineLockerSmi.h $
// 
// 1. 2012/11/1 10:17:01    lucifer
//   Initial Version.    
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: NetworkOfflineLockerSmi.h
//
// Description: 
//        Provide smi functions for network offline locker module
//
//<AMI_FHDR_END>
//**********************************************************************

#ifndef _NETWORK_OFFLINE_LOCKER_SMI_H
#define _NETWORK_OFFLINE_LOCKER_SMI_H

#ifdef __cplusplus
extern "C" {
#endif

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <Token.h>

#pragma pack(push,1)

//sub smi number
#define NTLKDisable             0x0001
#define NTLKEnable              0x0002
#define NTLKQueryStatus         0x0003
#define NTLKSetServerInfo       0x0004
#define NTLKCSMStatus           0x0006

//return status
#define NETLOCK_SUCCESS                         0x00000000
#define NETLOCK_ERROR                           0x80000000
#define NETLOCK_NOT_SUPPORTED                   0x80000001
#define NETLOCK_INVALID_FUNCTION                0x80000002
#define NETLOCK_INVALID_PARAMETER               0x80000003
#define NETLOCK_INSUFFICIENT_BUFFER_LENGTH      0x80000004
#define NETLOCK_PAP_NOTSET                      0x80000005
#define NETLOCK_PAP_NOT_MATCH                   0x80000006
#define NETLOCK_DISABLED                        0x80000010
#define NETLOCK_ENABLED                         0x80000020
#define NETLOCK_CSM_DISABLED                    0x80000030
#define NETLOCK_CSM_ENABLED                     0x80000040


//----------------------------------------------------------------------
// Extern Functions
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
typedef 
NOL_STATUS (*NOL_SUBSMI_HANDLER)(
  IN  UINT32 BufferAddr
);

typedef struct {
    UINT16              NOLSubSmiNum;
    NOL_SUBSMI_HANDLER  NOLSubSmiHandler;
}NOL_SUBSMI_TABLE;

NOL_STATUS NTLKDisableHandler(
    UINT32 BufferAddr
);

NOL_STATUS NTLKEnableHandler(
    UINT32 BufferAddr
);

NOL_STATUS NTLKQueryStatusHandler(
    UINT32 BufferAddr
);

NOL_STATUS NTLKSetServerInfoHandler(
    UINT32 BufferAddr
);

NOL_STATUS NTLKCSMStatusHandler(
    UINT32 BufferAddr
);

#pragma pack(pop)

#ifdef __cplusplus
}
#endif
#endif

//*************************************************************************
//*************************************************************************
//**                                                                     **
//**        (C)Copyright 1985-2008, American Megatrends, Inc.            **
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
//**                                                                     **
//**                 (C)Copyright 1984-2009  Lenovo Group                **
//**                                                                     **
//**                       All Rights Reserved                           **
//**                                                                     **
//**   No.6 Chuang Ye Road, Haidian District,Beijing China  100085       **
//**                                                                     **
//**                       Phone: 86-10-58868888                         **
//**                                                                     **
//*************************************************************************
//*************************************************************************
