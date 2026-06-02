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
// $Header:\LenovoPkg\Include\NOLCommon.h   2012/11/1 10:17:01 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/11/1 10:17:01  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\NOLCommon.h $
// 
// 1. 2012/11/1 10:17:01	lucifer
//   Initial Version.   
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: NOLCommon.h
//
// Description: 
// 
//
//<AMI_FHDR_END>
//**********************************************************************
#ifndef _NOL_COMMON_H_
#define _NOL_COMMON_H_
#ifdef __cplusplus
extern "C" {
#endif

#pragma pack(1)

typedef UINT32    NOL_STATUS;

typedef struct {
    UINT8	MachineID[16]; //DD 00000000h UUID   
}Machine_ID_INFO;

typedef struct {
    UINT32          PacketID;
    UINT32          ReservedPacketID[3];
    Machine_ID_INFO MachineID;
    EFI_TIME        TimeStamp;  
    UINT8           Key[8];
    UINT8           ReservedKey[8];
} NOL_UDP_DATA;

typedef struct {
    NOL_UDP_DATA    NOLUdpData;
} NOL_UDP_PACKET;


typedef struct {
    UINT32	IPAddress;      //DD      00000000h       ; IP Address
    UINT16	ServerPort;     //DW      0000h           ; Port Number
    UINT16	Reserved;       //DW      0000h           ; Reserved
} GET_SERVER_INFO;

typedef struct{
    UINT32  IPAddress;
    UINT16  ServerPort; 
    UINT16  Reserved;       //DW      0000h           ; Reserved                     
}NOL_SERVER_INFO;


#pragma pack()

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
