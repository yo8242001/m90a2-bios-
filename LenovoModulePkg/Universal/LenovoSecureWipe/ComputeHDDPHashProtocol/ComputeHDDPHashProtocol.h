//***********************************************************************
//*                                                                     *
//*   Copyright (c) 1985-2019, American Megatrends International LLC.   *
//*                                                                     *
//*      All rights reserved. Subject to AMI licensing agreement.       *
//*                                                                     *
//***********************************************************************
#ifndef __ComputeHDDPHashProtocol__H__
#define __ComputeHDDPHashProtocol__H__
#ifdef __cplusplus
extern "C" {
#endif

#define EFI_HDP_SEC_WIPE_ENCODE_PROTOCOL_GUID \
{0xB37F6057, 0x8CA9, 0x4729, 0x86, 0xEC, 0xBB, 0x9D, 0x24, 0x46, 0xB2, 0x62}

typedef struct _EFI_HDP_SEC_WIPE_ENCODE_PROTOCOL EFI_HDP_SEC_WIPE_ENCODE_PROTOCOL;

typedef EFI_STATUS (EFIAPI *EFI_HDP_SEC_WIPE_ENCODE) (
IN OUT CHAR8 *HDPSecWipeCommBuffer, 
// pointer to HDP_SECWIPE_COMM_BUFFER
IN UINTN HDPSecWipeCommBufferSize 
// 180-byte length
);

struct _EFI_HDP_SEC_WIPE_ENCODE_PROTOCOL {
EFI_HDP_SEC_WIPE_ENCODE EfiHdpSecWipeEncode;
};

typedef struct _HDP_SEC_WIPE_COMM_BUFFER{
    unsigned char HDPInput[128];    // HDP
    unsigned char HDDSerialNum[20]; // HDD Serial Numbersss
    unsigned char HashedBuffer[32]; // HashedBuffer 32 bytes.
    unsigned char PasswordType;     // Bit0: IsAtaPw  , Bit1: IsOpalPw
} HDP_SEC_WIPE_COMM_BUFFER;


/****** DO NOT WRITE BELOW THIS LINE *******/
#ifdef __cplusplus
}
#endif
#endif
