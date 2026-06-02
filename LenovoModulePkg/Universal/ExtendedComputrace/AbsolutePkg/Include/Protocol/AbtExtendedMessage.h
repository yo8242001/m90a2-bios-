

#ifndef __ABT_EXTENDED_MESSAGE_H__
#define __ABT_EXTENDED_MESSAGE_H__

#ifdef __cplusplus
extern "C" {
#endif
/****** DO NOT WRITE UPON THIS LINE *******/

//------------------------------------------------------------------------------
// Include Files
//------------------------------------------------------------------------------
#define ABT_STATUS_VAR_NAME               L"AbtStatus"
#define ABT_AUTH_KEY_MBOX_VAR_NAME        L"AuthKeyMailbox"
#define ABT_NONCE_VAR_NAME                L"Nonce"
#define ABT_MSG_MBOX_VAR_NAME             L"MessageMailbox"
#define ABT_CONFIG_VAR_NAME               L"AbtConfig"
#define ABT_EXT_MSG_STATUS_VAR_NAME       L"ExtMsgStatus"
#define ABT_EXT_MSG_STATUS_LIST_VAR_NAME  L"ExtMsgStatusList"
#define ABT_STATUS_VARIABLE_FLAGS_ACTIVATED           0x00000001U
#define ABT_STATUS_VARIABLE_FLAGS_AUTH_KEY_READY      0x00000002U
#define ABT_STATUS_VARIABLE_FLAGS_MSG_RECEIVED        0x00000004U
#define ABT_STATUS_VARIABLE_FLAGS_FORCED              0x00000008U
#define ABT_STATUS_VARIABLE_FLAGS_EXTENDED_MSG        0x00000010U
#define ABT_STATUS_VARIABLE_FLAGS_AUTH_KEY_SAVED      0x00000020U
#define ABT_STATUS_VARIABLE_FLAGS_LOCKED              0x00000040U


// Extended Common message types (commands) defined by Absolute, all other values are reserved.
#define ABT_EXTENDED_COMMON_TYPE_CUSTOM        0 // OEM-defined message.
#define ABT_EXTENDED_COMMON_TYPE_IDLE          1 // no message, an idle call.
#define ABT_EXTENDED_COMMON_TYPE_GET_STATUS    2 // get OEM handler status.
#define ABT_EXTENDED_COMMON_TYPE_ACK_STATUS    3 // server ACK receipt of status.

// {836C0C04-5A5E-49BC-84E6-C2C81F0186C4}
#define ABT_EXTENDED_MESSAGE_PROTOCOL_GUID \
	{0x836c0c04, 0x5a5e, 0x49bc, {0x84, 0xe6, 0xc2, 0xc8, 0x1f, 0x1, 0x86, 0xc4}}
	
#define ABT_VENDOR_GUID \
    {0xa0b1889e, 0x00eb, 0x445b, {0x8c, 0xa9, 0xe9, 0x1c, 0xe4, 0x3c, 0x90, 0x7d}}

typedef struct _ABT_EXTENDED_MESSAGE_PROTOCOL  ABT_EXTENDED_MESSAGE_PROTOCOL;

/**
Parameters

ExtendedMessageGuid
    Vendor GUID associated with this Extended Message handler.

ExtendedMessageHandler
    Vendor's Extended Message handler.

ExtendedMessageStatus
    Vendor's Extended Status information.

Signature
    An eight-byte "ABSOLUTE" signature for integrity checks.

Description
An OEM, IBV, or other 3rd party (a Vendor) can install this protocol to add a new Secure Message type to the
system. The Extended Message Protocol must be installed before Secure Messages are handled by AbtDxe.
Because Extended Message Protocols are optional, AbtDxe does not have dependency on them. After AbtDxe
validates the Extended Secure Message, it calls the Boot Service's LocateHandleBuffer service to find all installed
instances of ABT_EXTENDED_MESSAGE_PROTOCOL. As AbtDxe finds the correct protocol, it calls the
corresponding handler passing the entire message payload to it.

The Vendor's ExtendedMessageHandler may set the ExtendedMessageStatus field of this protocol to a
pointer to the Vendor's data structure to be passed back to the server, being a means of firmware
communication with the server.

After the protocol is opened, the Signature is checked. If it does not contain the eight-byte value, 'ABSOLUTE',
an error is returned and the Extended Message fails.
**/

//#pragma pack(push,1)

//Related Definitions
typedef struct {
    UINT32 DataSize;
    UINT8 *Data;
} EXTENDED_MESSAGE_STATUS;

//#pragma pack(pop)

/**
DataSize
    Size of Data in bytes.
Data
    Vendor-formatted data.
**/

/**
2.5.16.1 EFI_GUID.ExtendedMessageGuid()
A unique Vendor GUID that is saved as part of the protocol definition and is used on the server to generate the
Extended Secure Message for the specific Vendor. The GUID is used by AbtDxe to select the correct instance of
ABT_EXTENDED_MESSAGE_PROTOCOL and call its ExtendedMessageHandler.

2.5.16.2 EXTENDED_MESSAGE_HANDLER.ExtendedMessageHandler()
The Vendor creates this handler to receive control from AbtDxe when their Secure Message arrives and its
signage is validated. The layout of the message data is also defined by the Vendor. As such, the message data
may include a command field for selecting between multiple commands handled by the single
ExtendedMessageHandler.
**/

//Prototype
typedef
EFI_STATUS
(EFIAPI *EXTENDED_MESSAGE_HANDLER) (
  IN CONST ABT_EXTENDED_MESSAGE_PROTOCOL       *This,
  IN       UINT32                              MessageDataSize,
  IN       VOID                                *MessageData,
  IN       UINT32                              MessageType
);

/**
Parameters
This
    This protocol's instance.

MessageDataSize
    Size of message data buffer.

MessageData
    Pointer to message data buffer.

EFI_SUCCESS     Extended Message was handled.
EFI_ABORTED     Extended Message was not handled.
**/


typedef struct _ABT_EXTENDED_MESSAGE_PROTOCOL {
    EFI_GUID                    ExtendedMessageGuid;
    EXTENDED_MESSAGE_HANDLER    ExtendedMessageHandler;
    EXTENDED_MESSAGE_STATUS     ExtendedMessageStatus;
    UINT64                      Signature;
};
#define SETUP_PASSWORD_LENGTH   0x80


typedef struct _ABT_STATUS_VARIABLE{
UINT16 ApiVersion;
UINT8  Reserved[2];
UINT32 ProdVersion;
UINT32 LastAuthBlobTime;
UINT32 CryptoMechanism;
UINT32 PlatformId;
UINT32 ServerId;
UINT32 Flags;
UINT16 Status;
UINT16 EfiStatus;
UINT8 ESN[20];
EFI_GUID UUID;
UINT8 UpdateIndex[4];
} ABT_STATUS_VARIABLE;

typedef struct _ABT_STATE_VARIABLE{
UINT32 Flags;
UINT32 LastSecMsgTime;
UINT32 LastAuthBlobTime;
UINT8 ESN[20];
EFI_GUID UUID;
UINT32 ServerId;
UINT8 BootCount;
UINT8 MaxBootCount;
UINT8 Reserved[2];
UINT8 UpdateIndex[4];
UINT32 Checksum;
UINT8 RevokedKeysCnt;
UINT8 RedirectIp4AddrCnt;
UINT8 RedirectIp6AddrCnt;
UINT8 RedirectUrlCnt;
CHAR8 VarLengthData[];
} ABT_STATE_VARIABLE;





//------------------------------------------------------------------------------
// Internal Function Declaration
//------------------------------------------------------------------------------
extern EFI_GUID gAbtExtendedMessageProtocolGuid;

/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
