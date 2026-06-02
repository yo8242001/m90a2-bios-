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
// $Header:\LenovoPkg\Include\Protocol\NOLProtocol.h   2012/11/1 10:17:01 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/11/1 10:17:01  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\Protocol\NOLProtocol.h $
// 
// 1. 2012/11/1 10:17:01	lucifer
//   Initial Version.    
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: NOLProtocol.h
//
// Description: 
//		
//
//<AMI_FHDR_END>
//**********************************************************************
#ifndef _NETWORK_OFFLINE_LOCKER_PROTOCOL_H__
#define _NETWORK_OFFLINE_LOCKER_PROTOCOL_H__

#ifdef __cplusplus
extern "C" {
#endif

//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <NOLCommon.h>

#define  NOL_PROTOCOL_GUID \
    {0x9CAA0A18, 0x1366, 0x4546, 0xB9, 0xFA, 0x3B, 0x08, 0x83, 0x79, 0x2E, 0x3F}

extern EFI_GUID  gNetworkOfflineLockerProtocolGuid;
//----------------------------------------------------------------------
// Extern Functions
//----------------------------------------------------------------------

//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
#pragma pack(push,1)

typedef
EFI_STATUS
(EFIAPI *SEND_NOL_MSG_TO_SERVER) (
    IN      UINT32    IPAddress,
    IN      UINT16    WritePort,
    IN      VOID      *WriteData,
    IN      UINT32    WriteSize
);

typedef
EFI_STATUS
(EFIAPI *RECEIVE_NOL_MSG_FROM_SERVER) (
    IN      UINT32    IPAddress,
    IN      UINT16    ReadPort,
    IN OUT  VOID      *ReadData,
    IN OUT  UINT32    *ReadSize
);

typedef
EFI_STATUS
(EFIAPI *GET_NOL_SERVER_INFO) (
    IN OUT  NOL_SERVER_INFO  *NOLServerInfo
);

typedef struct {
    SEND_NOL_MSG_TO_SERVER         SendNOLMsgToServer;
    RECEIVE_NOL_MSG_FROM_SERVER    ReceiveNOLMsgFromServer;
    GET_NOL_SERVER_INFO            GetNOLServerInfo;
} NOL_PROTOCOL;

EFI_STATUS
SendNOLMsgToServer (
    IN      UINT32    IPAddress,
    IN      UINT16    WritePort,
    IN      VOID      *WriteData,
    IN      UINT32    WriteSize
);

EFI_STATUS
ReceiveNOLMsgFromServer (
    IN      UINT32   IPAddress,
    IN      UINT16   ReadPort,
    IN OUT  VOID     *ReadData,
    IN OUT  UINT32   *ReadSize
);

EFI_STATUS
GetNOLServerInfo(
    IN OUT  NOL_SERVER_INFO  *NOLServerInfo
);

#pragma pack(pop)

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif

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
