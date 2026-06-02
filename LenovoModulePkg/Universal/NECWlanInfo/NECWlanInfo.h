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

#ifndef _NEC_WLAN_PROMPT_PROTOCOL_H_
#define _NEC_WLAN_PROMPT_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

#include <Token.h>

#define NEC_WLAN_PROMPT_PROTOCOL_GUID \
      {0x6d04ae58, 0x9449, 0x4cfd, {0x99, 0xaa, 0x88, 0x9c, 0x48, 0x91, 0xb6, 0x80}}

#define NEC_WLAN_PIC_GUID \
    {0x5f9ccbcd, 0xe115, 0x47d3, 0x84, 0xa5, 0x3c, 0x78, 0x56, 0x7e, 0x41, 0x6b}

#pragma pack(push,1)

typedef struct _NEC_WLAN_PROMPT_PROTOCOL    NEC_WLAN_PROMPT_PROTOCOL;

typedef EFI_STATUS  (EFIAPI *NEC_WLAN_PROMPT_DRAW ) (
    IN INTN X, // Offset from the left edge
    IN INTN Y // Offset from the top edge
);

typedef struct _NEC_WLAN_PROMPT_PROTOCOL {
    NEC_WLAN_PROMPT_DRAW DrawPrompt; // Draw
};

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
