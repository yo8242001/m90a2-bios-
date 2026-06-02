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
// $Header:\LenovoPkg\Include\Protocol\Udp4CommunicationProtocol.h   2012/11/1 10:17:01 lucifer $
//
// $Revision: 1 $
//
// $Date:2012/11/1 10:17:01  $
//**********************************************************************
// Revision History
// ----------------
// $Log:\LenovoPkg\Include\Protocol\Udp4CommunicationProtocol.h $
// 
// 1. 2012/11/1 10:17:01    lucifer
//   Initial Version.    
// 
//**********************************************************************
//<AMI_FHDR_START>
//
// Name: Udp4CommunicationProtocol.h
//
// Description: 
//        
//
//<AMI_FHDR_END>
//**********************************************************************
 
#ifndef _EFI_UDP4_COMMUNICATION_PROTOCOL_H_
#define _EFI_UDP4_COMMUNICATION_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/
//----------------------------------------------------------------------
// Include(s)
//----------------------------------------------------------------------
#include <token.h>

//----------------------------------------------------------------------
// Extern Functions
//----------------------------------------------------------------------

#define NET_IFTYPE_ETHERNET   0x01
                                   
#define UDPIN_DEFAULT_LIFETIME     1000000  //1000ms
#define UDPOUT_DEFAULT_LIFETIME    1000000  //1000ms

#define NOL_UDP_WRITE_TIMEOUT      30000000  // 3  seconds, unit is 100nanosecond
#define NOL_UDP_READ_TIMEOUT       100000000 // 10 seconds, unit is 100nanosecond

///
/// Default IP TTL and ToS.
///
#define DEFAULT_TTL 16
#define DEFAULT_ToS 0

#ifndef MIN
#define MIN(a,b)   (((a) < (b)) ? (a) : (b))
#endif

#ifndef MAX
#define MAX(a,b)   (((a) > (b)) ? (a) : (b))
#endif

#define EFI_IP4_EQUAL(Ip1, Ip2)  (CompareMem ((Ip1), (Ip2), sizeof (EFI_IPv4_ADDRESS)) == 0)

typedef UINT16  EFI_UDP_PORT;

#define EFI_UDP_OPFLAGS_ANY_SRC_IP    0x0001
#define EFI_UDP_OPFLAGS_ANY_SRC_PORT  0x0002
#define EFI_UDP_OPFLAGS_ANY_DEST_IP   0x0004
#define EFI_UDP_OPFLAGS_ANY_DEST_PORT 0x0008
#define EFI_UDP_OPFLAGS_USE_FILTER    0x0010
#define EFI_UDP_OPFLAGS_MAY_FRAGMENT  0x0020

#pragma pack(1)

#define EFI_UDP4_COMMUNICATION_PROTOCOL_GUID \
    {0xFF9565DD, 0x5FCC, 0x408D,  0xB5, 0x50, 0xD1, 0xF0, 0x4B, 0x29, 0x28, 0x27 }

extern EFI_GUID gEfiUpd4CommunicationProtocolGuid;
//----------------------------------------------------------------------
// Function Definitions
//----------------------------------------------------------------------
typedef
EFI_STATUS
(EFIAPI *EFI_UDP4_WRITE) (
    IN      UINT32   IPAddress,
    IN      UINT16   WritePort,
    IN      VOID    *WriteData,
    IN      UINT32   WriteSize
);

typedef
EFI_STATUS
(EFIAPI *EFI_UDP4_READ) (
    IN      UINT32   IPAddress,
    IN      UINT16   ReadPort,
    IN OUT  VOID    *ReadData,
    IN OUT  UINT32  *ReadSize
);

typedef struct {
    EFI_UDP4_WRITE          EfiUdp4Write;
    EFI_UDP4_READ           EfiUdp4Read;
} EFI_UDP4_COMMUNICATION_PROTOCOL;

#pragma pack()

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
