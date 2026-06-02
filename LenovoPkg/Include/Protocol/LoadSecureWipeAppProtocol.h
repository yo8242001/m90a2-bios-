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

#ifndef _LOAD_SECURE_WIPE_APP_PROTOCOL_H_
#define _LOAD_SECURE_WIPE_APP_PROTOCOL_H_
#ifdef __cplusplus
extern "C" {
#endif

#include <Token.h>


#define LOAD_SECURE_WIPE_APP_PROTOCOL_GUID \
        {0x934400c6, 0x3346, 0x46bc, {0x97, 0x58, 0x2e, 0x8, 0x6d, 0x1e, 0x8b, 0x42}}

#define SECUREWIPE_USB_HIDDEN_PROTOCOL_GUID \
        {0x53d6645f, 0x8bfa, 0x4f4d, {0x93, 0x46, 0xbf, 0x5f, 0xa0, 0x8f, 0xd4, 0x30}}

#pragma pack(push,1)
typedef struct _SECUREWIPE_USB_HIDDEN_PROTOCOL {
  BOOLEAN bShow;
} SECUREWIPE_USB_HIDDEN_PROTOCOL;

typedef struct _LOAD_SECURE_WIPE_APP_PROTOCOL    LOAD_SECURE_WIPE_APP_PROTOCOL;

typedef EFI_STATUS  (EFIAPI *LOAD_SECURE_WIPE_APP ) ();

typedef struct _LOAD_SECURE_WIPE_APP_PROTOCOL {
    LOAD_SECURE_WIPE_APP LoadSecureWipeApp; 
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
